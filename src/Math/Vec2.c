#include <math.h>

#include <Math/Utils.h>
#include <Math/Vec2.h>

vec2_t add_vec2(vec2_t a, vec2_t b) {
    vec2_t c;
    c.x = a.x + b.x;
    c.y = a.y + b.y;
    return c;
}

vec2_t sub_vec2(vec2_t a, vec2_t b) {
    vec2_t c;
    c.x = a.x - b.x;
    c.y = a.y - b.y;
    return c;
}

vec2_t mul_vec2(vec2_t a, vec2_t b) {
    vec2_t c;
    c.x = a.x * b.x;
    c.y = a.y * b.y;
    return c;
}

vec2_t div_vec2(vec2_t a, vec2_t b) {
    vec2_t c;
    c.x = a.x / b.x;
    c.y = a.y / b.y;
    return c;
}

vec2_t scale_vec2(vec2_t a, float scale) {
    vec2_t b;
    b.x = a.x * scale;
    b.y = a.y * scale;
    return b;
}

vec2_t add_scaled_vec2(vec2_t a, vec2_t b, float scale) {
    vec2_t c;
    c.x = a.x + b.x * scale;
    c.y = a.y + b.y * scale;
    return c;
}

vec2_t negate_vec2(vec2_t a) {
    vec2_t b;
    b.x = -a.x;
    b.y = -a.y;
    return b;
}

vec2_t normalize_vec2(vec2_t a) {
    float inv_length = 1.0 / length_vec2(a);
    return scale_vec2(a, inv_length);
}

vec2_t min_vec2(vec2_t a, vec2_t b) {
    vec2_t c;
    c.x = min(a.x, b.x);
    c.y = min(a.y, b.y);
    return c;
}

vec2_t max_vec2(vec2_t a, vec2_t b) {
    vec2_t c;
    c.x = max(a.x, b.x);
    c.y = max(a.y, b.y);
    return c;
}

vec2_t clamp_vec2(vec2_t a, vec2_t min, vec2_t max) {
    vec2_t b;
    b.x = clamp(a.x, min.x, max.x);
    b.y = clamp(a.y, min.y, max.y);
    return b;
}

vec2_t round_vec2(vec2_t a) {
    vec2_t b;
    b.x = round(a.x);
    b.y = round(a.y);
    return b;
}

float cross_vec2(vec2_t a, vec2_t b) { return a.x * b.y - a.y * b.x; }

float dot_vec2(vec2_t a, vec2_t b) { return a.x * b.x + a.y * b.y; }

float length_vec2(vec2_t a) { return sqrt(length_sq_vec2(a)); }

float length_sq_vec2(vec2_t a) { return dot_vec2(a, a); }

float distance_vec2(vec2_t a, vec2_t b) { return length_vec2(sub_vec2(a, b)); }

float distance_sq_vec2(vec2_t a, vec2_t b) {
    return length_sq_vec2(sub_vec2(a, b));
}

float angle_vec2(vec2_t a, vec2_t b) {
    float y = b.y - a.y;
    float x = b.x - a.x;
    return atan2(y, x);
}

float scalar_min_vec2(vec2_t a) { return min(a.x, a.y); }

float scalar_max_vec2(vec2_t a) { return max(a.x, a.y); }

vec2_t left_normal_vec2(vec2_t a) {
    vec2_t b = {-a.y, a.x};
    return b;
}

vec2_t right_normal_vec2(vec2_t a) {
    vec2_t b = {a.y, -a.x};
    return b;
}

vec2_t rotate_vec2(vec2_t a, float radians) {
    const float c = cos(radians);
    const float s = sin(radians);

    vec2_t b;
    b.x = c * a.x - s * a.y;
    b.y = s * a.x + c * a.y;
    return b;
}

vec2_t rotate_local_vec2(vec2_t a, float radians, vec2_t origin) {
    const float c = cos(radians);
    const float s = sin(radians);

    vec2_t b;
    b.x = (c * (a.x - origin.x) - s * (a.y - origin.y)) + origin.x;
    b.y = (s * (a.x - origin.x) + c * (a.y - origin.y)) + origin.y;
    return b;
}

bool equals_vec2(vec2_t a, vec2_t b) { return a.x == b.x && a.y == b.y; }