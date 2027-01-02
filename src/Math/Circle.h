#ifndef MATH_CIRCLE_H
#define MATH_CIRCLE_H

#include <Math/Vec2.h>

/**
 * @brief 2D circle.
 *
 */
typedef struct {
    vec2_t center;
    float radius;
} circle_t;

/**
 * @brief Compute the circumference of the circle.
 *
 * @param a
 * @return float
 */
float circumference_circle(circle_t a);

/**
 * @brief Compute the area of the circle.
 *
 * @param a
 * @return float
 */
float area_circle(circle_t a);

/**
 * @brief Translate the circle.
 *
 * @param a
 * @param offset
 * @return circle_t
 */
circle_t translate_circle(circle_t a, vec2_t offset);

/**
 * @brief Test if a point is in the circle.
 *
 * @param a
 * @param point
 * @return true
 * @return false
 */
bool contains_point_circle(circle_t a, vec2_t point);

/**
 * @brief Test if a parent circle contains a child circle.
 *
 * @param parent
 * @param child
 * @return true
 * @return false
 */
bool contains_circle(circle_t parent, circle_t child);

/**
 * @brief Test if two circles intersect.
 *
 * @param a
 * @param b
 * @return true
 * @return false
 */
bool intersects_circle(circle_t a, circle_t b);

/**
 * @brief Test if the circles are equal.
 *
 * @param a
 * @param b
 * @return true
 * @return false
 */
bool equals_circle(circle_t a, circle_t b);

/**
 * @brief Test if the circle is valid (radius >= 0).
 *
 * @param a
 * @return true
 * @return false
 */
bool validate_circle(circle_t a);

#endif