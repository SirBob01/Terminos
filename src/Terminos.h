#ifndef TERMINOS_H
#define TERMINOS_H

#include <Math/Box2.h>
#include <Math/Circle.h>
#include <Math/Color.h>
#include <Math/Random.h>
#include <Math/Ray2.h>
#include <Math/Segment2.h>
#include <Math/Utils.h>
#include <Math/Vec2.h>
#include <Math/Vec3.h>

#include <Core/Clock.h>
#include <Core/Display.h>
#include <Core/Input.h>
#include <Core/Mesh.h>
#include <Core/Surface.h>
#include <Core/Surface3.h>
#include <Core/Termino.h>
#include <Core/Texture.h>

/**
 * @brief Terminos engine state.
 *
 */
typedef struct {
    display_t display;
    input_t input;
    tclock_t clock;
} terminos_t;

/**
 * @brief Create the Terminos engine.
 *
 * @param terminos
 */
void create_terminos(terminos_t *terminos);

/**
 * @brief Destroy the Terminos engine.
 *
 * @param terminos
 */
void destroy_terminos(terminos_t *terminos);

/**
 * @brief Refresh the Terminos engine.
 *
 * @param terminos
 * @param clear_value
 * @param fps
 */
void refresh_terminos(terminos_t *terminos, termino_t clear_value, int fps);

#endif