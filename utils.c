#include <stdio.h>
#include <stdlib.h>
#include "utils.h"
#include "helpers.h" // Called helpers since we can use helpers.c to generate a random number for the evidence

void stack_init(struct RoomStack* stack) {
    stack->top = NULL; // Make the top pointer null to indicate an empty stack
}

void stack_push(struct RoomStack* stack, struct Room* room) {
    struct RoomNode* new_node = malloc(sizeof(struct RoomNode)); // Allocating memory for a new node
    if (new_node == NULL) {
        printf("ERROR: Cannot allocate memory for a new node\n");
        exit(1); // Exiting program since there was an error
    }
    new_node->room = room;
    new_node->next = stack->top;
    stack->top = new_node;
}

struct Room* stack_pop(struct RoomStack* stack) {
    // returns a pointer to a struct room
    // param is a pointer to a room stack
    if (stack->top == NULL) {
        return NULL;
    }
    struct RoomNode* temporary_node = stack->top; // Storing the node we're about to remove
    struct Room* room = temporary_node->room;
    stack->top = stack->top->next;

    free(temporary_node); // Freeing the allocated memory for the removed node

    return room;
}

void stack_clear(struct RoomStack* stack) {
    while (stack->top != NULL) {
        stack_pop(stack);
    }
}

void collection_init(struct HunterCollection* collection) {
    collection->hunters = NULL;
    collection->count = 0;
    collection->capacity = 0;
}

void collection_add(struct HunterCollection* collection, struct Hunter* hunter) {
    if (collection->count >= collection->capacity) {
        int new_capacity;
        if (collection->capacity == 0) {
            new_capacity = 1;
        } else {
            new_capacity = collection->capacity * 2;
        }

        struct Hunter** hunter_array = realloc(collection->hunters, new_capacity * sizeof(struct Hunter*)); // Using realloc keeps the existing data
        if (hunter_array == NULL) {
            printf("ERROR: Cannot reallocate memory for the hunter collection\n");
            exit(1);
        }
        collection->hunters = hunter_array;
        collection->capacity = new_capacity;
    }
    collection->hunters[collection->count] = hunter;
    collection->count++;
}

void collection_cleanup(struct HunterCollection* collection) {
    if (collection->hunters != NULL) {
        free(collection->hunters); // The individual hunters will be freed in house_cleanup
        collection->hunters = NULL;
    }

    collection->count = 0;
    collection->capacity = 0;
}

enum EvidenceType evidence_random() {
    int num = rand_int_threadsafe(0, 7);
    return (1 << num);
}

enum EvidenceType evidence_for_ghost(enum GhostType ghost_type) {
    enum EvidenceType ghost_evidence[3];
    int count = 0;

    for (int i = 0; i < 7; i++) {
        enum EvidenceType evidence_check = (1 << i);

        if ((ghost_type & evidence_check) == evidence_check) {
            ghost_evidence[count] = evidence_check;
            count++;
        }
    }

    int random_index = rand_int_threadsafe(0, count);
    return ghost_evidence[random_index];
}