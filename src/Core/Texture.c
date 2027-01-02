#include <math.h>
#include <stdlib.h>

#include <Core/Texture.h>

void create_texture(texture_t *texture, int width, int height) {
    create_color_texture(texture, COLOR_BLACK, width, height);
}

void create_color_texture(texture_t *texture,
                          color_t color,
                          int width,
                          int height) {
    int area = width * height;
    texture->buffer = malloc(area * sizeof(color_t));
    texture->size.x = width;
    texture->size.y = height;

    for (int i = 0; i < area; i++) {
        texture->buffer[i] = color;
    }
}

void destroy_texture(texture_t *texture) { free(texture->buffer); }

color_t read_texture(texture_t *texture, vec2_t uv) {
    uv.x = uv.x - floorf(uv.x);
    uv.y = uv.y - floorf(uv.y);

    int sx = texture->size.x;
    int sy = texture->size.y;

    int x = (int)(uv.x * sx) % sx;
    int y = (int)(uv.y * sy) % sy;

    int i = y * texture->size.x + x;
    return texture->buffer[i];
}
