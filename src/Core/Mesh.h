#ifndef CORE_MESH_H
#define CORE_MESH_H

#include <Core/Texture.h>
#include <Math/Color.h>
#include <Math/Vec2.h>
#include <Math/Vec3.h>

/**
 * @brief Supported vertex layouts.
 *
 */
typedef enum {
    VERTEX_LAYOUT_POS_NORM_COLOR,
    VERTEX_LAYOUT_POS_NORM_UV,
} vertex_layout_t;

/**
 * @brief Vertex color.
 *
 */
typedef struct {
    color_t foreground;
    color_t background;
} vertex_color_t;

/**
 * @brief Mesh texture.
 *
 */
typedef struct {
    texture_t *foreground;
    texture_t *background;
} mesh_texture_t;

/**
 * @brief 3D vertex array.
 *
 */
typedef struct {
    vec3_t *position;
    vec3_t *normal;
    vec2_t *uv;
    vertex_color_t *color;
} vertex_array_t;

/**
 * @brief 3D mesh.
 *
 */
typedef struct {
    vertex_layout_t layout;
    vertex_array_t vertices;
    int vertex_count;
    int *indices;
    int index_count;
    mesh_texture_t texture;
    const char *ascii;
} mesh_t;

#endif