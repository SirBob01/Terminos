#ifndef CORE_SURFACE_H
#define CORE_SURFACE_H

#include <stdint.h>

#include <Core/Termino.h>
#include <Math/Box2.h>
#include <Math/Circle.h>
#include <Math/Color.h>
#include <Math/Vec2.h>

/**
 * @brief Surface.
 *
 */
typedef struct {
    termino64_t *buffer;
    vec2_t size;
} surface_t;

/**
 * @brief Create a surface.
 *
 * @param surface
 * @param width
 * @param height
 */
void create_surface(surface_t *surface, int width, int height);

/**
 * @brief Destroy a surface.
 *
 * @param surface
 */
void destroy_surface(surface_t *surface);

/**
 * @brief Clear the surface with a termino.
 *
 * @param surface
 * @param termino
 */
void clear_surface(surface_t *surface, termino_t termino);

/**
 * @brief Draw a single termino.
 *
 * @param surface
 * @param termino
 * @param point
 */
void draw_point_surface(surface_t *surface, termino_t termino, vec2_t point);

/**
 * @brief Draw a set of terminos.
 *
 * @param surface
 * @param termino
 * @param points
 * @param count
 */
void draw_points_surface(surface_t *surface,
                         termino_t termino,
                         vec2_t *points,
                         int n);

/**
 * @brief Draw a line.
 *
 * @param surface
 * @param termino
 * @param a
 * @param b
 */
void draw_line_surface(surface_t *surface,
                       termino_t termino,
                       vec2_t a,
                       vec2_t b);

/**
 * @brief Draw a box.
 *
 * @param surface
 * @param termino
 * @param box
 * @param thickness
 * @param color
 */
void draw_box2_surface(surface_t *surface, termino_t termino, box2_t box);

/**
 * @brief Draw a filled box.
 *
 * @param surface
 * @param termino
 * @param box
 */
void draw_fill_box2_surface(surface_t *surface, termino_t termino, box2_t box);

/**
 * @brief Draw a circle.
 *
 * @param surface
 * @param termino
 * @param circle
 */
void draw_circle_surface(surface_t *surface,
                         termino_t termino,
                         circle_t circle);

/**
 * @brief Draw a filled circle.
 *
 * @param surface
 * @param termino
 * @param circle
 */
void draw_fill_circle_surface(surface_t *surface,
                              termino_t termino,
                              circle_t circle);

/**
 * @brief Draw a filled arc.
 *
 * @param surface
 * @param termino
 * @param circle
 * @param radians0
 * @param radians1
 */
void draw_fill_arc_surface(surface_t *surface,
                           termino_t termino,
                           circle_t circle,
                           float radians0,
                           float radians1);

/**
 * @brief Draw a filled polygon.
 *
 * @param surface
 * @param termino
 * @param vertices
 * @param vertex_count
 * @param indices
 * @param index_count
 */
void draw_fill_polygon_surface(surface_t *surface,
                               termino_t termino,
                               vec2_t *vertices,
                               int vertex_count,
                               int *indices,
                               int index_count);

/**
 * @brief Draw text onto a surface.
 *
 * @param surface
 * @param text
 * @param foreground
 * @param background
 * @param position
 */
void draw_text_surface(surface_t *surface,
                       const char *text,
                       color_t foreground,
                       color_t background,
                       vec2_t position);

#endif