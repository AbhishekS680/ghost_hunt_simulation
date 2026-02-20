#include <stdio.h>
#include <stdlib.h>
#include "hunter.h"
#include "helpers.h"
#include "utils.h"
#include <string.h>

void hunter_init(struct House* house, const char* name, int id) {
    struct Hunter* hunter = malloc(sizeof(struct Hunter));

    if (hunter == NULL) {
        printf("ERROR: Cannot allocate memory for hunter %s\n", name);
        exit(1);
    }

    strncpy(hunter->name, name, MAX_HUNTER_NAME - 1);
    hunter->name[MAX_HUNTER_NAME - 1] = '\0'; // Last element is null-termination

    hunter->id = id;
    hunter->room = house->starting_room; // The van
    hunter->fear = 0;
    hunter->exited = false;
    hunter->boredom = 0;
    hunter->return_to_exit = false;
    hunter->device = evidence_random();

    stack_init(&hunter->path);
    hunter->casefile = &house->casefile; //storing pointer to the shared casefile b/w hunters
    collection_add(&house->hunters, hunter);

    // Putting the hunter at the van
    struct Room* current_room = hunter->room;
    int room_index = current_room->hunter_count;
    current_room->hunters[room_index] = hunter;
    current_room->hunter_count++;

    log_hunter_init(id, hunter->room->name, name, hunter->device);
}

void* hunter_thread_function(void* arg) {
    struct Hunter* hunter = (struct Hunter*)arg;

    while (!hunter->exited) {
        hunter_turn(hunter);
    }
    return NULL;
}

void hunter_turn(struct Hunter* hunter) {
    struct Room* current_room = hunter->room;

    sem_wait(&current_room->mutex);
    // ghost is in the room
    if (current_room->ghost != NULL) {
        hunter->fear++;
        hunter->boredom = 0; // reset boredom
    } else {
        hunter->boredom++;
    }
    sem_post(&current_room->mutex);

    bool bore_fear_max = false;
    enum LogReason reason;

    if (hunter->boredom >= ENTITY_BOREDOM_MAX) {
        reason = LR_BORED;
        bore_fear_max = true;
    } else if (hunter->fear >= HUNTER_FEAR_MAX) {
        reason = LR_AFRAID;
        bore_fear_max = true;
    }

    // Remove hunter from room if its boredom or fear level is max
    if (bore_fear_max) {
        sem_wait(&current_room->mutex);

        for (int i = 0; i < current_room->hunter_count; i++) {
            // fill in the removed hunter with the last hunter
            if (current_room->hunters[i] == hunter) {
                int last_index = current_room->hunter_count - 1;
                struct Hunter* last_hunter = current_room->hunters[last_index];
                current_room->hunters[i] = last_hunter;
                current_room->hunter_count--;
                break;
            }
        }

        sem_post(&current_room->mutex);
        hunter->exited = true;
        hunter->exit_reason = reason;
        log_exit(hunter->id, hunter->boredom, hunter->fear, current_room->name, hunter->device, reason);
        return;
    }
    // if hunters are currently at the van
    if (current_room->is_exit) {
        if (hunter->return_to_exit) {
            hunter->return_to_exit = false;
            log_return_to_van(hunter->id, hunter->boredom, hunter->fear, current_room->name, hunter->device, false);
        }
        stack_clear(&hunter->path);
        hunter->boredom = 0;
        hunter->fear = 0;

        // Checking if the hunters won
        sem_wait(&hunter->casefile->mutex);
        if (evidence_is_valid_ghost(hunter->casefile->collected)) {
            sem_post(&hunter->casefile->mutex);

            sem_wait(&current_room->mutex);
            for (int i = 0; i < current_room->hunter_count; i++) {
                if (current_room->hunters[i] == hunter) {
                    int last_index = current_room->hunter_count - 1;
                    struct Hunter* last_hunter = current_room->hunters[last_index];
                    current_room->hunters[i] = last_hunter;
                    current_room->hunter_count--;
                    break;
                }
            }

            sem_post(&current_room->mutex);

            hunter->exited = true;
            hunter->exit_reason = LR_EVIDENCE;
            log_exit(hunter->id, hunter->boredom, hunter->fear, current_room->name, hunter->device, LR_EVIDENCE);
            return;
        }
        sem_post(&hunter->casefile->mutex);

        // Changing the hunter's device
        enum EvidenceType old_device = hunter->device;
        hunter->device = evidence_random();
        log_swap(hunter->id, hunter->boredom, hunter->fear, old_device, hunter->device);
    }
    if (!current_room->is_exit) { // Any room that is not the van
        sem_wait(&current_room->mutex);
        //Collecting evidence
        if ((current_room->current_evidence & hunter->device) == hunter->device) {
            log_evidence(hunter->id, hunter->boredom, hunter->fear, current_room->name, hunter->device);
            current_room->current_evidence = current_room->current_evidence & ~hunter->device; // Removing the evidence from the room
            sem_post(&current_room->mutex);

            sem_wait(&hunter->casefile->mutex);
            hunter->casefile->collected = hunter->casefile->collected | hunter->device; // Adding evidence to the casefile
            sem_post(&hunter->casefile->mutex);

            if (!hunter->return_to_exit) { // Making the hunter return back to the van
                hunter->return_to_exit = true;
                log_return_to_van(hunter->id, hunter->boredom, hunter->fear, current_room->name, hunter->device, true);
            }
        } else {
            if (rand_int_threadsafe(0, 100) < 5) { // There is a small change the hunter will return back to the van if no evidence found
                hunter->return_to_exit = true;
                log_return_to_van(hunter->id, hunter->boredom, hunter->fear, current_room->name, hunter->device, true);
            }
            sem_post(&current_room->mutex);
        }
    }

    // Moving the hunter (breadcrumb stack)
    struct Room* room_move_attempt = NULL;

    if (hunter->return_to_exit) {
        room_move_attempt = stack_pop(&hunter->path);

        while (room_move_attempt == current_room) {
            room_move_attempt = stack_pop(&hunter->path);
        }

        if (room_move_attempt == NULL) {
            if (current_room->connection_count > 0) {
                int random_index = rand_int_threadsafe(0, current_room->connection_count);
                room_move_attempt = current_room->connections[random_index];
            }
        }
    } else {
        if (current_room->connection_count > 0) {
            int random_index = rand_int_threadsafe(0, current_room->connection_count);
            room_move_attempt = current_room->connections[random_index];
        }
    }
    if (room_move_attempt != NULL) {
        // Lock both rooms to prevent a deadlock
        struct Room* x = current_room;
        struct Room* y = room_move_attempt;

        if (x > y) {
            x = room_move_attempt;
            y = current_room;
        }

        sem_wait(&x->mutex);
        sem_wait(&y->mutex);

        if (room_move_attempt->hunter_count < MAX_ROOM_OCCUPANCY) {
            for (int i = 0; i < current_room->hunter_count; i++) {
                if (current_room->hunters[i] == hunter) {
                    int last_index = current_room->hunter_count - 1;
                    struct Hunter* last_hunter = current_room->hunters[last_index];
                    current_room->hunters[i] = last_hunter;
                    current_room->hunter_count--;
                    break;
                }
            }

            room_move_attempt->hunters[room_move_attempt->hunter_count++] = hunter;
            hunter->room = room_move_attempt;

            log_move(hunter->id, hunter->boredom, hunter->fear, current_room->name, room_move_attempt->name, hunter->device);

            if (!hunter->return_to_exit) {
                // Having room_move_attempt causes an issue in validate.logs.py, so I will use the current room instead.
                // I explained this further in my README.md
                stack_push(&hunter->path, current_room);
            }
        }
        sem_post(&y->mutex);
        sem_post(&x->mutex);
    }
}