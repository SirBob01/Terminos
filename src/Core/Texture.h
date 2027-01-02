#ifndef CORE_TEXTURE_H
#define CORE_TEXTURE_H

#include <Math/Color.h>
#include <Math/Vec2.h>

/**
 * @brief 2D Texture.
 *
 */
typedef struct {
    color_t *buffer;
    vec2_t size;
} texture_t;

/**
 * @brief Create a texture.
 *
 * @param texture
 * @param width
 * @param height
 */
void create_texture(texture_t *texture, int width, int height);

/**
 * @brief Create a color texture.
 *
 * @param texture
 * @param color
 * @param width
 * @param height
 */
void create_color_texture(texture_t *texture,
                          color_t color,
                          int width,
                          int height);

/**
 * @brief Destroy a texture.
 *
 * @param texture
 */
void destroy_texture(texture_t *texture);

/**
 * @brief Read a color from a texture.
 *
 * @param texture
 * @param uv
 * @return color_t
 */
color_t read_texture(texture_t *texture, vec2_t uv);

#endif