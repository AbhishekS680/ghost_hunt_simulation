#ifndef GHOST_H
#define GHOST_H

#include "defs.h"

/**
 * @brief Initializes the ghost structure
 * sets the ghost's ID, its random ghost type, and its starting room
 * @param[in,out] house pointer to the house that contains the ghost
 */
void ghost_init(struct House* house);

/**
 * @brief The entry point for the ghost thread
 * Repeatedly calls ghost_turn until it exits
 * @param[in] arg pointer to the ghost structure
 * @return NULL
 */
void* ghost_thread_function(void* arg);

/**
 * @brief Makes a single turn for the ghost
 * Decides if it wants to stay idle, move, or haunt (leave evidence)
 * If hunters are already in the room, it will not move
 * Increases boredom if alone
 * @param[in,out] ghost pointer to the ghost structure that will take action
 */
void ghost_turn(struct Ghost* ghost);

#endif // GHOST_H