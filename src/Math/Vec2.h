#ifndef MATH_VEC2_H
#define MATH_VEC2_H

#include <stdbool.h>

/**
 * @brief 2D cartesian vector.
 *
 */
typedef struct {
    float x;
    float y;
} vec2_t;

/**
 * @brief Compute the sum of vectors.
 *
 * @param a
 * @param b
 * @return vec2_t
 */
vec2_t add_vec2(vec2_t a, vec2_t b);

/**
 * @brief Compute the difference of vectors.
 *
 * @param a
 * @param b
 * @return vec2_t
 */
vec2_t sub_vec2(vec2_t a, vec2_t b);

/**
 * @brief Multiply a vector by a vector.
 *
 * @param a
 * @param b
 * @return vec2_t
 */
vec2_t mul_vec2(vec2_t a, vec2_t b);

/**
 * @brief Divide a vector by a vector.
 *
 * @param a
 * @param b
 * @return vec2_t
 */
vec2_t div_vec2(vec2_t a, vec2_t b);

/**
 * @brief Multiply a vector by a scalar.
 *
 * @param a
 * @param scale
 * @return vec2_t
 */
vec2_t scale_vec2(vec2_t a, float scale);

/**
 * @brief Add a scaled vector (a + b * scale).
 *
 * @param a
 * @param b
 * @param scale
 * @return vec2_t
 */
vec2_t add_scaled_vec2(vec2_t a, vec2_t b, float scale);

/**
 * @brief Negate a vector.
 *
 * @param a
 */
vec2_t negate_vec2(vec2_t a);

/**
 * @brief Normalize a vector.
 *
 * @param a
 * @return vec2_t
 */
vec2_t normalize_vec2(vec2_t a);

/**
 * @brief Apply min on each vector component.
 *
 * @param a
 * @param b
 * @return vec2_t
 */
vec2_t min_vec2(vec2_t a, vec2_t b);

/**
 * @brief Apply max on each vector component.
 *
 * @param a
 * @param b
 * @return vec2_t
 */
vec2_t max_vec2(vec2_t a, vec2_t b);

/**
 * @brief Apply clamp on each vector component.
 *
 * @param a
 * @param min
 * @param max
 * @return vec2_t
 */
vec2_t clamp_vec2(vec2_t a, vec2_t min, vec2_t max);

/**
 * @brief Apply round on each vector component.
 *
 * @param a
 * @return vec2_t
 */
vec2_t round_vec2(vec2_t a);

/**
 * @brief Compute the cross product of vectors.
 *
 * @param a
 * @param b
 * @return float
 */
float cross_vec2(vec2_t a, vec2_t b);

/**
 * @brief Compute the dot product of vectors.
 *
 * @param a
 * @param b
 * @return float
 */
float dot_vec2(vec2_t a, vec2_t b);

/**
 * @brief Compute the length of a vector.
 *
 * @param a
 * @return float
 */
float length_vec2(vec2_t a);

/**
 * @brief Compute the squared length of a vector.
 *
 * @param a
 * @return float
 */
float length_sq_vec2(vec2_t a);

/**
 * @brief Compute the distance between two vectors.
 *
 * @param a
 * @param b
 * @return float
 */
float distance_vec2(vec2_t a, vec2_t b);

/**
 * @brief Compute the squared distance between two vectors.
 *
 * @param a
 * @param b
 * @return float
 */
float distance_sq_vec2(vec2_t a, vec2_t b);

/**
 * @brief Compute the angle formed by two vectors.
 *
 * @param a
 * @param b
 * @return float
 */
float angle_vec2(vec2_t a, vec2_t b);

/**
 * @brief Get the scalar minimum of a vector.
 *
 * @param a
 * @return float
 */
float scalar_min_vec2(vec2_t a);

/**
 * @brief Get the scalar maximum of a vector.
 *
 * @param a
 * @return float
 */
float scalar_max_vec2(vec2_t a);

/**
 * @brief Get the left normal perpendicular to this vector.
 *
 * @param a
 * @return vec2_t
 */
vec2_t left_normal_vec2(vec2_t a);

/**
 * @brief Get the right normal perpendicular to this vector.
 *
 * @param a
 * @return vec2_t
 */
vec2_t right_normal_vec2(vec2_t a);

/**
 * @brief Rotate a vector relative to (0,0).
 *
 * @param a
 * @param radians
 * @return vec2_t
 */
vec2_t rotate_vec2(vec2_t a, float radians);

/**
 * @brief Rotate a vector relative to the provided origin.
 *
 * @param a
 * @param radians
 * @param origin
 * @return vec2_t
 */
vec2_t rotate_local_vec2(vec2_t a, float radians, vec2_t origin);

/**
 * @brief Test if the vectors are equal.
 *
 * @param a
 * @param b
 * @return true
 * @return false
 */
bool equals_vec2(vec2_t a, vec2_t b);

#endif