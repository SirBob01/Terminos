#ifndef MATH_UTILS_H
#define MATH_UTILS_H

/**
 * @brief Compute the minimum of two floats.
 *
 * @param a
 * @param b
 * @return float
 */
float min(float a, float b);

/**
 * @brief Compute the maximum of two floats.
 *
 * @param a
 * @param b
 */
float max(float a, float b);

/**
 * @brief Compute the minimum of three floats.
 *
 * @param a
 * @param b
 * @param c
 * @return float
 */
float min3(float a, float b, float c);

/**
 * @brief Compute the maximum of three floats.
 *
 * @param a
 * @param b
 * @param c
 * @return float
 */
float max3(float a, float b, float c);

/**
 * @brief Clamp a value between min and max.
 *
 * @param v
 * @param min_v
 * @param max_v
 * @return float
 */
float clamp(float v, float min_v, float max_v);

/**
 * @brief Convert degrees to radians
 *
 * @param degrees
 * @return float
 */
float degrees_to_radians(float degrees);

/**
 * @brief Convert radians to degrees
 *
 * @param radians
 * @return float
 */
float radians_to_degrees(float radians);

/**
 * @brief Get the sign of a float.
 *
 * @param f
 * @return float
 */
float sign(float f);

#endif