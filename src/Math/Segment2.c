#include <math.h>

#include <Math/Segment2.h>

bool parallels_segment2(segment2_t a, segment2_t b) {
    vec2_t da = sub_vec2(a.b, a.a);
    vec2_t db = sub_vec2(b.b, b.a);

    float cross = cross_vec2(da, db);
    return fabs(cross) < 1e-9;
}
