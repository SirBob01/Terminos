#ifndef MATH_vec3_H
#define MATH_vec3_H

#include <stdbool.h>

/**
 * @brief 3D cartesian vector.
 *
 */
typedef struct {
    float x;
    float y;
    float z;
} vec3_t;

/**
 * @brief Compute the sum of vectors.
 *
 * @param a
 * @param b
 * @return vec3_t
 */
vec3_t add_vec3(vec3_t a, vec3_t b);

/**
 * @brief Compute the difference of vectors.
 *
 * @param a
 * @param b
 * @return vec3_t
 */
vec3_t sub_vec3(vec3_t a, vec3_t b);

/**
 * @brief Multiply a vector by a vector.
 *
 * @param a
 * @param b
 * @return vec3_t
 */
vec3_t mul_vec3(vec3_t a, vec3_t b);

/**
 * @brief Divide a vector by a vector.
 *
 * @param a
 * @param b
 * @return vec3_t
 */
vec3_t div_vec3(vec3_t a, vec3_t b);

/**
 * @brief Multiply a vector by a scalar.
 *
 * @param a
 * @param scale
 * @return vec3_t
 */
vec3_t scale_vec3(vec3_t a, float scale);

/**
 * @brief Add a scaled vector (a + b * scale).
 *
 * @param a
 * @param b
 * @param scale
 * @return vec3_t
 */
vec3_t add_scaled_vec3(vec3_t a, vec3_t b, float scale);

/**
 * @brief Negate a vector.
 *
 * @param a
 */
vec3_t negate_vec3(vec3_t a);

/**
 * @brief Normalize a vector.
 *
 * @param a
 * @return vec3_t
 */
vec3_t normalize_vec3(vec3_t a);

/**
 * @brief Apply min on each vector component.
 *
 * @param a
 * @param b
 * @return vec3_t
 */
vec3_t min_vec3(vec3_t a, vec3_t b);

/**
 * @brief Apply max on each vector component.
 *
 * @param a
 * @param b
 * @return vec3_t
 */
vec3_t max_vec3(vec3_t a, vec3_t b);

/**
 * @brief Apply clamp on each vector component.
 *
 * @param a
 * @param min
 * @param max
 * @return vec3_t
 */
vec3_t clamp_vec3(vec3_t a, vec3_t min, vec3_t max);

/**
 * @brief Apply round on each vector component.
 *
 * @param a
 * @return vec3_t
 */
vec3_t round_vec3(vec3_t a);

/**
 * @brief Compute the cross product of vectors.
 *
 * @param a
 * @param b
 * @return vec3_t
 */
vec3_t cross_vec3(vec3_t a, vec3_t b);

/**
 * @brief Compute the dot product of vectors.
 *
 * @param a
 * @param b
 * @return float
 */
float dot_vec3(vec3_t a, vec3_t b);

/**
 * @brief Compute the length of a vector.
 *
 * @param a
 * @return float
 */
float length_vec3(vec3_t a);

/**
 * @brief Compute the squared length of a vector.
 *
 * @param a
 * @return float
 */
float length_sq_vec3(vec3_t a);

/**
 * @brief Compute the distance between two vectors.
 *
 * @param a
 * @param b
 * @return float
 */
float distance_vec3(vec3_t a, vec3_t b);

/**
 * @brief Compute the squared distance between two vectors.
 *
 * @param a
 * @param b
 * @return float
 */
float distance_sq_vec3(vec3_t a, vec3_t b);

/**
 * @brief Get the scalar minimum of a vector.
 *
 * @param a
 * @return float
 */
float scalar_min_vec3(vec3_t a);

/**
 * @brief Get the scalar maximum of a vector.
 *
 * @param a
 * @return float
 */
float scalar_max_vec3(vec3_t a);

/**
 * @brief Test if the vectors are equal.
 *
 * @param a
 * @param b
 * @return true
 * @return false
 */
bool equals_vec3(vec3_t a, vec3_t b);

#endif