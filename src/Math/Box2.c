#include <Math/Box2.h>
#include <Math/Utils.h>
#include <stdint.h>

typedef enum : uint8_t {
    CLIP_INSIDE = 0b0000,
    CLIP_LEFT = 0b0001,
    CLIP_RIGHT = 0b0010,
    CLIP_BOTTOM = 0b0100,
    CLIP_TOP = 0b1000,
} CLIP_OUTCODE;

CLIP_OUTCODE _compute_outcode(vec2_t point, box2_t bounds) {
    CLIP_OUTCODE result = CLIP_INSIDE;
    if (point.x < bounds.min.x) {
        result |= CLIP_LEFT;
    } else if (point.x > bounds.max.x) {
        result |= CLIP_RIGHT;
    }

    if (point.y < bounds.min.y) {
        result |= CLIP_BOTTOM;
    } else if (point.y > bounds.max.y) {
        result |= CLIP_TOP;
    }

    return result;
}

box2_t create_box2(vec2_t center, float width, float height) {
    vec2_t halfdim = {width * 0.5, height * 0.5};
    box2_t box;
    box.min = sub_vec2(center, halfdim);
    box.max = add_vec2(center, halfdim);
    return box;
}

vec2_t center_box2(box2_t box) {
    return scale_vec2(add_vec2(box.min, box.max), 0.5);
}

vec2_t size_box2(box2_t box) { return sub_vec2(box.max, box.min); }

float width_box2(box2_t box) { return box.max.x - box.min.x; }

float height_box2(box2_t box) { return box.max.y - box.min.y; }

float area_box2(box2_t box) { return width_box2(box) * height_box2(box); }

box2_t translate_box2(box2_t box, vec2_t offset) {
    box2_t b;
    b.min = add_vec2(box.min, offset);
    b.max = add_vec2(box.max, offset);
    return b;
}

vec2_t clamp_point_box2(box2_t box, vec2_t point) {
    vec2_t c;
    c.x = clamp(point.x, box.min.x, box.max.x);
    c.y = clamp(point.y, box.min.y, box.max.y);
    return c;
}

bool contains_point_box2(box2_t box, vec2_t point) {
    bool h = point.x >= box.min.x && point.x <= box.max.x;
    bool v = point.y >= box.min.y && point.y <= box.max.y;
    return h && v;
}

bool intersects_box2(box2_t a, box2_t b) {
    bool h = a.max.x < b.min.x || a.min.x > b.max.x;
    bool v = a.max.y < b.min.y || a.min.y > b.max.y;
    return !(h || v);
}

bool contains_box2(box2_t parent, box2_t child) {
    bool h = child.min.x >= parent.min.x && child.max.x <= parent.max.x;
    bool v = child.min.y >= parent.min.y && child.max.y <= parent.max.y;
    return h && v;
}

bool equals_box2(box2_t a, box2_t b) {
    return equals_vec2(a.min, b.min) && equals_vec2(a.max, b.max);
}

bool validate_box2(box2_t box) {
    return width_box2(box) >= 0 && height_box2(box) >= 0;
}

void get_segments_box2(box2_t box, segment2_t segments[4]) {
    // Left side
    segments[0].a.x = box.min.x;
    segments[0].a.y = box.min.y;

    segments[0].b.x = box.min.x;
    segments[0].b.y = box.max.y;

    // Right side
    segments[1].a.x = box.max.x;
    segments[1].a.y = box.min.y;

    segments[1].b.x = box.max.x;
    segments[1].b.y = box.max.y;

    // Top side
    segments[2].a.x = box.min.x;
    segments[2].a.y = box.min.y;

    segments[2].b.x = box.max.x;
    segments[2].b.y = box.min.y;

    // Bottom side
    segments[3].a.x = box.min.x;
    segments[3].a.y = box.max.y;

    segments[3].b.x = box.max.x;
    segments[3].b.y = box.max.y;
}

bool clip_segment_box2(box2_t bounds, segment2_t *segment) {
    vec2_t p;
    vec2_t a = segment->a;
    vec2_t b = segment->b;

    CLIP_OUTCODE a_out = _compute_outcode(a, bounds);
    CLIP_OUTCODE b_out = _compute_outcode(b, bounds);

    int iters = 10000000;
    while (--iters >= 0) {
        // Early exit if the segment is completely within or outside the bounds
        if (!(a_out | b_out)) return true;
        if (a_out & b_out) return false;

        CLIP_OUTCODE o = b_out > a_out ? b_out : a_out;
        if (o & CLIP_TOP) { // point is above the clip window
            p.x = a.x + (b.x - a.x) * (bounds.max.y - a.y) / (b.y - a.y);
            p.y = bounds.max.y;
        } else if (o & CLIP_BOTTOM) { // point is below the clip window
            p.x = a.x + (b.x - a.x) * (bounds.min.y - a.y) / (b.y - a.y);
            p.y = bounds.min.y;
        } else if (o & CLIP_RIGHT) { // point is to the right of clip window
            p.y = a.y + (b.y - a.y) * (bounds.max.x - a.x) / (b.x - a.x);
            p.x = bounds.max.x;
        } else if (o & CLIP_LEFT) { // point is to the left of clip window
            p.y = a.y + (b.y - a.y) * (bounds.min.x - a.x) / (b.x - a.x);
            p.x = bounds.min.x;
        }

        // Now we move outside point to intersection point to clip
        // and get ready for next pass.
        if (o == a_out) {
            a = segment->a = p;
            a_out = _compute_outcode(p, bounds);
        } else {
            b = segment->b = p;
            b_out = _compute_outcode(p, bounds);
        }
    }

    return false;
}