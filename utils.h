#ifndef UTILS_H
#define UTILS_H

#include "defs.h"

/**
 * @brief Initializes a room stack
 * @param[in,out] stack pointer to the stack that will be initialized
 */
void stack_init(struct RoomStack* stack);

/**
 * @brief Pushes a new room to the top of the stack
 * @param[in,out] stack pointer to the stack
 * @param[in] room pointer to the room where it will be stored
 */
void stack_push(struct RoomStack* stack, struct Room* room);

/**
 * @brief pops the top room from the stack
 * @param[in,out] stack pointer to the stack
 * @return pointer to the room that was popped. If stack is empty, it will return NULL
 */
struct Room* stack_pop(struct RoomStack* stack);

/**
 * @brief Clears all the nodes from the stack and frees its memory
 * @param[in,out] stack pointer to the stack that will be cleared
 */
void stack_clear(struct RoomStack* stack);

/**
 * @brief initializes a hunter collection array
 * @param[in,out] collection pointer to the collection that will be initialized
 */
void collection_init(struct HunterCollection* collection);

/**
 * @brief Adds a hunter to the hunter collection. If full, the array will be resized
 * @param[in,out] collection pointer to the collection
 * @param[in] hunter pointer to the hunter that will be added
 */
void collection_add(struct HunterCollection* collection, struct Hunter* hunter);

/**
 * @brief Cleans the hunter collection and frees all hunters
 * @param[in,out] collection pointer to the collection that will be cleaned
 */
void collection_cleanup(struct HunterCollection* collection);

/**
 * @brief Generates a random evidence type
 * @return random EvidenceType
 */
enum EvidenceType evidence_random();

/**
 * @brief Gets a random evidence type that is valid for a specific ghost type
 * @param[in] ghost_type type of the ghost
 * @return EvidenceType for the ghost
 */
enum EvidenceType evidence_for_ghost(enum GhostType ghost_type);

#endif // UTILS_H