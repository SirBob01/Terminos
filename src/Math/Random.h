#ifndef MATH_RANDOM_H
#define MATH_RANDOM_H

/**
 * @brief Generate a random number between [0, 1].
 *
 * @return float
 */
float grandom();

/**
 * @brief Generate a random number between [min, max].
 *
 * @param min
 * @param max
 * @return float
 */
float grandrange(float min, float max);

#endif