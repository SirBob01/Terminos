#ifndef MATH_RAY2_H
#define MATH_RAY2_H

#include <Math/Segment2.h>

/**
 * @brief 2D ray.
 *
 */
typedef struct {
    vec2_t origin;
    vec2_t direction;
} ray2_t;

/**
 * @brief Segment intersection result.
 *
 */
typedef struct {
    vec2_t position;
    float param;
} ray_intersection_t;

/**
 * @brief Test if a ray intersects with a segment.
 *
 * @param ray
 * @param segment
 * @param result
 * @return true
 * @return false
 */
bool intersects_segment_ray(ray2_t ray,
                            segment2_t segment,
                            ray_intersection_t *result);

#endif