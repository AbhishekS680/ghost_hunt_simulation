#ifndef HUNTER_H
#define HUNTER_H

#include "defs.h"

/**
 * @brief Initializes a new hunter
 * Allocates memory for the hunter using malloc
 * sets their name, id, assigns a random device, and sets them at the exit (van)
 * @param[in,out] house pointer to the house where the hunter is added
 * @param[in] name the name of the hunter
 * @param[in] id the id of the hunter (integer)
 */
void hunter_init(struct House* house, const char* name, int id);

/**
 * @brief entry point for the hunter thread
 * keeps calling hunter_turn until the hunter exits
 * @param[in] arg void pointer to the hunter structure
 * @return NULL
 */
void* hunter_thread_function(void* arg);

/**
 * @brief makes a single turn for the hunter
 * if ghost present, increase fear, otherwise increase boredom
 * collects evidence if the device matches the room's evidence
 * moves to a new room or returns to the van
 * @param[in,out] hunter pointer to the hunter that's taking the turn
 */
void hunter_turn(struct Hunter* hunter);

#endif // HUNTER_H