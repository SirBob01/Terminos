#ifndef MATH_SEGMENT_H
#define MATH_SEGMENT_H

#include <Math/Vec2.h>

/**
 * @brief 2D segment.
 *
 */
typedef struct {
    vec2_t a;
    vec2_t b;
} segment2_t;

/**
 * @brief Test if segments are parallel.
 *
 * @param a
 * @param b
 * @return true
 * @return false
 */
bool parallels_segment2(segment2_t a, segment2_t b);

#endif