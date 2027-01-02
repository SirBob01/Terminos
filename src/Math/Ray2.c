#include <math.h>

#include <Math/Ray2.h>

bool intersects_segment_ray(ray2_t ray,
                            segment2_t segment,
                            ray_intersection_t *result) {
    vec2_t v1 = sub_vec2(ray.origin, segment.a);
    vec2_t v2 = sub_vec2(segment.b, segment.a);
    vec2_t v3 = {-ray.direction.y, ray.direction.x};

    float dot = dot_vec2(v2, v3);
    if (fabs(dot) < 1e-9) return false;

    float t1 = cross_vec2(v2, v1) / dot;
    float t2 = dot_vec2(v1, v3) / dot;

    if (t1 >= 0.0 && (t2 >= 0.0 && t2 <= 1.0)) {
        result->param = t1;
        result->position = add_vec2(ray.origin, scale_vec2(ray.direction, t1));
        return true;
    }

    return false;
}