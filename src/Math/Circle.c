#include <math.h>

#include <Math/Circle.h>

float circumference_circle(circle_t a) { return 2 * M_PI * a.radius; }

float area_circle(circle_t a) { return M_PI * a.radius * a.radius; }

circle_t translate_circle(circle_t a, vec2_t offset) {
    circle_t b;
    b.center = add_vec2(a.center, offset);
    b.radius = a.radius;
    return b;
}

bool contains_point_circle(circle_t a, vec2_t point) {
    float d_sq = distance_sq_vec2(a.center, point);
    float r_sq = a.radius * a.radius;
    return d_sq <= r_sq;
}

bool contains_circle(circle_t parent, circle_t child) {
    float d = distance_vec2(parent.center, child.center);
    return child.radius + d <= parent.radius;
}

bool intersects_circle(circle_t a, circle_t b) {
    float d_sq = distance_sq_vec2(a.center, b.center);
    float r_sum = a.radius + b.radius;
    float r_sq = r_sum * r_sum;
    return d_sq <= r_sq;
}

bool equals_circle(circle_t a, circle_t b) {
    return equals_vec2(a.center, b.center) && a.radius == b.radius;
}

bool validate_circle(circle_t a) { return a.radius >= 0; }