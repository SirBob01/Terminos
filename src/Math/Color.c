#include <Math/Color.h>

color32_t pack_color(color_t color) {
    color32_t r = color.r * 255;
    color32_t g = color.g * 255;
    color32_t b = color.b * 255;

    return (r << 16) | (g << 8) | b;
}

color_t scale_color(color_t color, float scale) {
    color_t scaled;
    scaled.r = color.r * scale;
    scaled.g = color.g * scale;
    scaled.b = color.b * scale;
    return scaled;
}

color_t lerp_color(color_t a, color_t b, float t) {
    color_t c;
    c.r = a.r + (b.r - a.r) * t;
    c.g = a.g + (b.g - a.g) * t;
    c.b = a.b + (b.b - a.b) * t;
    return c;
}

bool equals_color(color_t a, color_t b) {
    return a.r == b.r && a.g == b.g && a.b == b.b;
}