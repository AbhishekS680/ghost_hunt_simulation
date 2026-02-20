#include <stdio.h>
#include <stdlib.h>
#include "ghost.h"
#include "helpers.h"
#include "utils.h"

void ghost_init(struct House* house) {
    // Getting a random ghost type
    const enum GhostType* all_types = NULL;
    int types = get_all_ghost_types(&all_types); // Function from helper.c
    int type_index = rand_int_threadsafe(0, types);
    house->ghost.type = all_types[type_index];

    // getting a random room
    int room_index = rand_int_threadsafe(1, house->room_count); // Starting at 1 to avoid the van
    house->ghost.room = &house->rooms[room_index];
    house->rooms[room_index].ghost = &house->ghost;

    log_ghost_init(house->ghost.id, house->ghost.room->name, house->ghost.type);
}

void* ghost_thread_function(void* arg) {
    struct Ghost* ghost = (struct Ghost*)arg;

    while (!ghost->exited) {
        ghost_turn(ghost);
    }
    return NULL;
}

void ghost_turn(struct Ghost* ghost) {
    struct Room* current_room = ghost->room;
    sem_wait(&current_room->mutex); // We are locking the current room so we can read it safely

    if (current_room->hunter_count > 0) {
        ghost->boredom = 0; // Hunters present
    } else {
        ghost->boredom++;
    }

    if (ghost->boredom >= ENTITY_BOREDOM_MAX) {
        ghost->exited = true;
        current_room->ghost = NULL;
        log_ghost_exit(ghost->id, ghost->boredom, current_room->name);
        sem_post(&current_room->mutex); // Unlocking the room so the waiting thread can continue

        return;
    }
    sem_post(&current_room->mutex);

    int ghost_action = rand_int_threadsafe(0, 3); // Randomly choosing a ghost action
    // 0 = idle, 1 = move, 2 = HAUNT

    if (ghost_action == 0) {
        log_ghost_idle(ghost->id, ghost->boredom, current_room->name);
    } else if (ghost_action == 1) {
        if (current_room->connection_count == 0) { // Error check
            return;
        }
        int move_index = rand_int_threadsafe(0, current_room->connection_count);
        struct Room* next_room = current_room->connections[move_index];

        // Now we will need to lock both rooms
        // Lock the room with a smaller memory address first to prevent a deadlock
        struct Room* x = current_room;
        struct Room* y = next_room;
        
        if (x > y) {
            x = next_room;
            y = current_room;
        }

        sem_wait(&x->mutex);
        sem_wait(&y->mutex);

        if (current_room->hunter_count > 0) {
            // If hunters are already in the room the ghost cannot leave
            sem_post(&y->mutex);
            sem_post(&x->mutex);
            return;
        }

        current_room->ghost = NULL;
        next_room->ghost = ghost;
        ghost->room = next_room;

        log_ghost_move(ghost->id, ghost->boredom, current_room->name, next_room->name);
        sem_post(&y->mutex);
        sem_post(&x->mutex);
    } else if (ghost_action == 2) {
        enum EvidenceType evidence = evidence_for_ghost(ghost->type);
        sem_wait(&current_room->mutex);
        current_room->current_evidence = current_room->current_evidence | evidence; // Adding the evidence bit
        log_ghost_evidence(ghost->id, ghost->boredom, current_room->name, evidence);
        sem_post(&current_room->mutex);
    }
}