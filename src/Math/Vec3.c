#include <math.h>

#include <Math/Utils.h>
#include <Math/Vec3.h>

vec3_t add_vec3(vec3_t a, vec3_t b) {
    vec3_t c;
    c.x = a.x + b.x;
    c.y = a.y + b.y;
    c.z = a.z + b.z;
    return c;
}

vec3_t sub_vec3(vec3_t a, vec3_t b) {
    vec3_t c;
    c.x = a.x - b.x;
    c.y = a.y - b.y;
    c.z = a.z - b.z;
    return c;
}

vec3_t mul_vec3(vec3_t a, vec3_t b) {
    vec3_t c;
    c.x = a.x * b.x;
    c.y = a.y * b.y;
    c.z = a.z * b.z;
    return c;
}

vec3_t div_vec3(vec3_t a, vec3_t b) {
    vec3_t c;
    c.x = a.x / b.x;
    c.y = a.y / b.y;
    c.z = a.z / b.z;
    return c;
}

vec3_t scale_vec3(vec3_t a, float scale) {
    vec3_t b;
    b.x = a.x * scale;
    b.y = a.y * scale;
    b.z = a.z * scale;
    return b;
}

vec3_t add_scaled_vec3(vec3_t a, vec3_t b, float scale) {
    vec3_t c;
    c.x = a.x + b.x * scale;
    c.y = a.y + b.y * scale;
    c.z = a.z + b.z * scale;
    return c;
}

vec3_t negate_vec3(vec3_t a) {
    vec3_t b;
    b.x = -a.x;
    b.y = -a.y;
    b.z = -a.z;
    return b;
}

vec3_t normalize_vec3(vec3_t a) {
    float inv_length = 1.0 / length_vec3(a);
    return scale_vec3(a, inv_length);
}

vec3_t min_vec3(vec3_t a, vec3_t b) {
    vec3_t c;
    c.x = min(a.x, b.x);
    c.y = min(a.y, b.y);
    c.z = min(a.z, b.z);
    return c;
}

vec3_t max_vec3(vec3_t a, vec3_t b) {
    vec3_t c;
    c.x = max(a.x, b.x);
    c.y = max(a.y, b.y);
    c.z = max(a.z, b.z);
    return c;
}

vec3_t clamp_vec3(vec3_t a, vec3_t min, vec3_t max) {
    vec3_t b;
    b.x = clamp(a.x, min.x, max.x);
    b.y = clamp(a.y, min.y, max.y);
    b.z = clamp(a.z, min.z, max.z);
    return b;
}

vec3_t round_vec3(vec3_t a) {
    vec3_t b;
    b.x = round(a.x);
    b.y = round(a.y);
    b.z = round(a.z);
    return b;
}

vec3_t cross_vec3(vec3_t a, vec3_t b) {
    vec3_t c;
    c.x = a.y * b.z - a.z * b.y;
    c.y = a.z * b.x - a.x * b.z;
    c.z = a.x * b.y - a.y * b.x;
    return c;
}

float dot_vec3(vec3_t a, vec3_t b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

float length_vec3(vec3_t a) { return sqrt(length_sq_vec3(a)); }

float length_sq_vec3(vec3_t a) { return dot_vec3(a, a); }

float distance_vec3(vec3_t a, vec3_t b) { return length_vec3(sub_vec3(a, b)); }

float distance_sq_vec3(vec3_t a, vec3_t b) {
    return length_sq_vec3(sub_vec3(a, b));
}

float scalar_min_vec3(vec3_t a) { return min3(a.x, a.y, a.z); }

float scalar_max_vec3(vec3_t a) { return max3(a.x, a.y, a.z); }

bool equals_vec3(vec3_t a, vec3_t b) {
    return a.x == b.x && a.y == b.y && a.z == b.z;
}