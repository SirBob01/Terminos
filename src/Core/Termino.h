#ifndef CORE_TERMINO_H
#define CORE_TERMINO_H

#include <stdint.h>

#include <Math/Color.h>

/**
 * @brief Packed termino.
 *
 *  8 bits : text (L)
 * 24 bits : foreground
 * 24 bits : background
 *  8 bits : text (R)
 */
typedef uint64_t termino64_t;

/**
 * @brief Termino cell.
 *
 */
typedef struct {
    uint8_t text;
    color_t foreground;
    color_t background;
} termino_t;

/**
 * @brief Pack a termino into a 64-bit integer
 *
 * @param termino
 * @return termino64_t
 */
termino64_t pack_termino(termino_t termino);

/**
 * @brief Default "null" termino.
 *
 */
static const termino_t TERMINO_NULL = {' ', COLOR_WHITE, COLOR_BLACK};

#endif