#ifndef MATH_COLOR_H
#define MATH_COLOR_H

#include <stdint.h>

/**
 * @brief Packed color.
 *
 */
typedef uint32_t color32_t;

/**
 * @brief Raw RGBA color.
 *
 */
typedef struct {
    float r;
    float g;
    float b;
} color_t;

/**
 * @brief Pack a color to a 32-bit integer (only 24 used).
 *
 * @param color
 * @return color32_t
 */
color32_t pack_color(color_t color);

/**
 * @brief Scale a color.
 *
 * @param color
 * @param scale
 * @return color_t
 */
color_t scale_color(color_t color, float scale);

/**
 * @brief Interpolate between two colors (0 <= t <= 1).
 *
 * @param a
 * @param b
 * @param t
 * @return color_t
 */
color_t lerp_color(color_t a, color_t b, float t);

/**
 * @brief Test if the colors are equal.
 *
 * @param a
 * @param b
 * @return true
 * @return false
 */
bool equals_color(color_t a, color_t b);

/**
 * @brief Common colors.
 *
 */
static const color_t COLOR_BLACK = {0, 0, 0};
static const color_t COLOR_WHITE = {1, 1, 1};
static const color_t COLOR_RED = {1, 0, 0};
static const color_t COLOR_GREEN = {0, 1, 0};
static const color_t COLOR_BLUE = {0, 0, 1};
static const color_t COLOR_YELLOW = {1, 1, 0};
static const color_t COLOR_PURPLE = {1, 0, 1};
static const color_t COLOR_CYAN = {0, 1, 1};

#endif