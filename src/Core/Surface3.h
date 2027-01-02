#ifndef CORE_SURFACE3_H
#define CORE_SURFACE3_H

#include <stdint.h>

#include <Core/Mesh.h>
#include <Core/Surface.h>
#include <Core/Termino.h>
#include <Core/Texture.h>
#include <Math/Mat4.h>
#include <Math/Vec2.h>

#define Z_NEAR 0.01

/**
 * @brief Surface.
 *
 */
typedef struct {
    surface_t color;
    float *depth;
} surface3_t;

/**
 * @brief Create a 3D surface.
 *
 * @param surface
 * @param width
 * @param height
 */
void create_surface3(surface3_t *surface, int width, int height);

/**
 * @brief Destroy a 3D surface.
 *
 * @param surface
 */
void destroy_surface3(surface3_t *surface);

/**
 * @brief Draw a 3D mesh on a surface.
 *
 * @param surface
 * @param mesh
 * @param model
 * @param view
 * @param projection
 * @param cull_back
 */
void draw_mesh_surface3(surface3_t *surface,
                        mesh_t *mesh,
                        mat4_t model,
                        mat4_t view,
                        mat4_t projection,
                        bool cull_back);

/**
 * @brief Clear a 3D surface.
 *
 * @param surface
 * @param clear_value
 */
void clear_surface3(surface3_t *surface, termino_t clear_value);

#endif