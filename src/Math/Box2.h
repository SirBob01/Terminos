#ifndef MATH_BOX2_H
#define MATH_BOX2_H

#include <Math/Segment2.h>
#include <Math/Vec2.h>

/**
 * @brief Axis-aligned bounding box.
 *
 */
typedef struct {
    vec2_t min;
    vec2_t max;
} box2_t;

/**
 * @brief Create a box from a center point and dimensions.
 *
 * @param center
 * @param width
 * @param height
 * @return box2_t
 */
box2_t create_box2(vec2_t center, float width, float height);

/**
 * @brief Get the center of the box.
 *
 * @param box
 * @return vec2_t
 */
vec2_t center_box2(box2_t box);

/**
 * @brief Get the width and height of the box.
 *
 * @param box
 * @return vec2_t
 */
vec2_t size_box2(box2_t box);

/**
 * @brief Get the width of the box.
 *
 * @param box
 * @return float
 */
float width_box2(box2_t box);

/**
 * @brief Get the height of the box.
 *
 * @param box
 * @return float
 */
float height_box2(box2_t box);

/**
 * @brief Get the area of the box.
 *
 * @param box
 * @return float
 */
float area_box2(box2_t box);

/**
 * @brief Translate the box.
 *
 * @param box
 * @param offset
 * @return box2_t
 */
box2_t translate_box2(box2_t box, vec2_t offset);

/**
 * @brief Clamp a point to be contained within the box.
 *
 * @param box
 * @param point
 * @return vec2_t
 */
vec2_t clamp_point_box2(box2_t box, vec2_t point);

/**
 * @brief Test if a box contains a point.
 *
 * @param box
 * @param point
 * @return true
 * @return false
 */
bool contains_point_box2(box2_t box, vec2_t point);

/**
 * @brief Test if the boxes are intersecting.
 *
 * @param a
 * @param b
 * @return true
 * @return false
 */
bool intersects_box2(box2_t a, box2_t b);

/**
 * @brief Test if a parent box contains a child box.
 *
 * @param parent
 * @param child
 * @return true
 * @return false
 */
bool contains_box2(box2_t parent, box2_t child);

/**
 * @brief Test if the boxes are equal.
 *
 * @param a
 * @param b
 * @return true
 * @return false
 */
bool equals_box2(box2_t a, box2_t b);

/**
 * @brief Test if the box is valid (min <= max).
 *
 * @param box
 * @return true
 * @return false
 */
bool validate_box2(box2_t box);

/**
 * @brief Get the segments of the box sides (LRTB order).
 *
 * @param box
 * @param segments
 */
void get_segments_box2(box2_t box, segment2_t segments[4]);

/**
 * @brief Clip a segment and return whether it is in bounds.
 *
 * @param bounds
 * @param segment
 * @return true
 * @return false
 */
bool clip_segment_box2(box2_t bounds, segment2_t *segment);

#endif