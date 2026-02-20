#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "house.h"
#include "utils.h"

void house_init(struct House* house) {
    house->room_count = 0;
    collection_init(&house->hunters); // Initialize the hunter collection using functions from utils.c
    house->casefile.collected = 0;
    house->casefile.solved = false;

    if (sem_init(&house->casefile.mutex, 0, 1) != 0) { // sem_init is a built-in funciton in C
        printf("ERROR: Cannot initialize casefile semaphore\n");
        exit(1);
    }

    house->starting_room = NULL; // Will be changed later
    house->ghost.id = DEFAULT_GHOST_ID;
    house->ghost.boredom = 0;
    house->ghost.exited = false;
    house->ghost.room = NULL;

}

void house_cleanup(struct House* house) {
    // Freeing each hunter
    for (int i = 0; i < house->hunters.count; i++) {
        struct Hunter* hunter = house->hunters.hunters[i];
        stack_clear(&hunter->path); // Clearing the hunter's path stack
        free(hunter);
    }
    collection_cleanup(&house->hunters);
    sem_destroy(&house->casefile.mutex);

    for (int i = 0; i < house->room_count; i++) {
        sem_destroy(&house->rooms[i].mutex);
    }
}

// Helper functions down here (needed because they are using in helpers.c)
void room_init(struct Room* room, const char* name, bool is_exit) {
    strncpy(room->name, name, MAX_ROOM_NAME);
    room->ghost = NULL;
    room->hunter_count = 0;
    room->connection_count = 0;
    room->is_exit = is_exit;
    room->current_evidence = 0;

    // Initializing semaphore for the specific room to avoid race conditions
    if (sem_init(&room->mutex, 0, 1) != 0) {
        printf("ERROR: Cannot initialize room semaphore for %s\n", name);
        exit(1);
    }
}

// Functions that connects two rooms together (allows the hunters to walk around)
void room_connect(struct Room* x, struct Room* y) {
    // Connect room y to room x
    if (x->connection_count < MAX_CONNECTIONS) {
        x->connections[x->connection_count++] = y;
    }

    // Connect room x to room y
    if (y->connection_count < MAX_CONNECTIONS) {
        y->connections[y->connection_count++] = x;
    }
}