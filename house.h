#ifndef HOUSE_H
#define HOUSE_H

#include "defs.h"

/**
 * @brief Initializes the house structure
 * Initializes the hunter collection and the shared casefile
 * @param[in,out] house pointer to the house structure to initialize
 */
void house_init(struct House* house);

/**
 * @brief frees the house memory
 * Also frees the hunter collection, hunters, and their path stacks
 * @param[in,out] house pointer to the house structure to clean
 */
void house_cleanup(struct House* house);

#endif // HOUSE_H