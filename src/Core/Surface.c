#include <math.h>
#include <stdlib.h>
#include <string.h>

#include <Core/Surface.h>
#include <Math/Utils.h>

static inline int _buffer_index(int x, int y, surface_t *surface) {
    return y * surface->size.x + x;
}

static inline bool _in_bounds_surface(surface_t *surface, vec2_t point) {
    return point.x >= 0 && point.x < surface->size.x && point.y >= 0 &&
           point.y < surface->size.y;
}

static inline void _draw_packed_points_surface(surface_t *surface,
                                               termino64_t packed,
                                               vec2_t *points,
                                               int n) {
    for (int i = 0; i < n; i++) {
        if (!_in_bounds_surface(surface, points[i])) continue;

        int x = points[i].x;
        int y = points[i].y;
        int i = _buffer_index(x, y, surface);
        surface->buffer[i] = packed;
    }
}

static inline void _draw_packed_row_surface(surface_t *surface,
                                            termino64_t packed,
                                            int x0,
                                            int x1,
                                            int y) {
    int i0 = _buffer_index(x0, y, surface);
    int i1 = _buffer_index(x1, y, surface);
    for (int i = i0; i <= i1; i++) {
        surface->buffer[i] = packed;
    }
}

static inline void _draw_packed_col_surface(surface_t *surface,
                                            termino64_t packed,
                                            int y0,
                                            int y1,
                                            int x) {
    for (int y = y0; y <= y1; y++) {
        int i = _buffer_index(x, y, surface);
        surface->buffer[i] = packed;
    }
}

static inline void _draw_packed_bresenham_surface(surface_t *surface,
                                                  termino64_t packed,
                                                  int x0,
                                                  int x1,
                                                  int y0,
                                                  int y1) {
    int dx = abs(x1 - x0);
    int sx = x0 < x1 ? 1 : -1;
    int dy = -abs(y1 - y0);
    int sy = y0 < y1 ? 1 : -1;
    int error = dx + dy;

    int iters = 10000000;
    while (--iters >= 0) {
        int i = _buffer_index(x0, y0, surface);
        surface->buffer[i] = packed;

        int e2 = 2 * error;
        if (e2 >= dy) {
            if (x0 == x1) break;
            error += dy;
            x0 += sx;
        }
        if (e2 <= dx) {
            if (y0 == y1) break;
            error += dx;
            y0 += sy;
        }
    }
}

static inline void _draw_packed_arc_row_surface(surface_t *surface,
                                                termino64_t packed,
                                                int x0,
                                                int x1,
                                                int y,
                                                vec2_t c,
                                                vec2_t d0,
                                                vec2_t d1,
                                                float sweep) {
    bool small_sweep = sweep <= M_PI;
    for (int x = x0; x <= x1; x++) {
        vec2_t p = {x - c.x, y - c.y};

        bool a = cross_vec2(d0, p) >= 0;
        bool b = cross_vec2(p, d1) >= 0;
        bool inside = small_sweep ? (a && b) : (a || b);
        if (!inside) continue;

        int i = _buffer_index(x, y, surface);
        surface->buffer[i] = packed;
    }
}

void create_surface(surface_t *surface, int width, int height) {
    int area = width * height;
    surface->buffer = malloc(area * sizeof(termino_t));
    surface->size.x = width;
    surface->size.y = height;

    termino64_t packed = pack_termino(TERMINO_NULL);
    for (int i = 0; i < area; i++) {
        surface->buffer[i] = packed;
    }
}

void destroy_surface(surface_t *surface) { free(surface->buffer); }

void clear_surface(surface_t *surface, termino_t termino) {
    int area = surface->size.x * surface->size.y;
    termino64_t packed = pack_termino(termino);
    for (int i = 0; i < area; i++) {
        surface->buffer[i] = packed;
    }
}

void draw_point_surface(surface_t *surface, termino_t termino, vec2_t point) {
    if (!_in_bounds_surface(surface, point)) return;
    int i = _buffer_index(point.x, point.y, surface);
    surface->buffer[i] = pack_termino(termino);
}

void draw_points_surface(surface_t *surface,
                         termino_t termino,
                         vec2_t *points,
                         int n) {
    termino64_t packed = pack_termino(termino);
    _draw_packed_points_surface(surface, packed, points, n);
}

void draw_line_surface(surface_t *surface,
                       termino_t termino,
                       vec2_t a,
                       vec2_t b) {
    // {0,0} -> {sx - 1, sy - 1}
    box2_t bounds;
    bounds.min.x = 0;
    bounds.min.y = 0;
    bounds.max.x = surface->size.x - 1;
    bounds.max.y = surface->size.y - 1;

    // Clip the line and check if it's in bounds
    segment2_t segment = {a, b};
    bool in_bounds = clip_segment_box2(bounds, &segment);
    if (!in_bounds) return;

    // Round to pixel coordinates
    int x0 = roundf(segment.a.x);
    int x1 = roundf(segment.b.x);
    int y0 = roundf(segment.a.y);
    int y1 = roundf(segment.b.y);

    // Slope
    int dx = x1 - x0;
    int dy = y1 - y0;

    // Skip if line is empty
    if (dx == 0 && dy == 0) return;

    termino64_t packed = pack_termino(termino);
    if (dy == 0) {
        if (x0 > x1) {
            int x = x0;
            x0 = x1;
            x1 = x;
        }
        return _draw_packed_row_surface(surface, packed, x0, x1, y0);
    } else if (dx == 0) {
        if (y0 > y1) {
            int y = y0;
            y0 = y1;
            y1 = y;
        }
        return _draw_packed_col_surface(surface, packed, y0, y1, x0);
    } else {
        return _draw_packed_bresenham_surface(surface, packed, x0, x1, y0, y1);
    }
}

void draw_box2_surface(surface_t *surface, termino_t termino, box2_t box) {
    box2_t l;
    l.min.x = box.min.x;
    l.min.y = box.min.y;
    l.max.x = box.min.x;
    l.max.y = box.max.y - 1;

    box2_t r;
    r.min.x = box.max.x - 1;
    r.min.y = box.min.y;
    r.max.x = box.max.x - 1;
    r.max.y = box.max.y - 1;

    box2_t t;
    t.min.x = box.min.x + 1;
    t.min.y = box.min.y;
    t.max.x = box.max.x - 2;
    t.max.y = box.min.y;

    box2_t b;
    b.min.x = box.min.x + 1;
    b.min.y = box.max.y - 1;
    b.max.x = box.max.x - 2;
    b.max.y = box.max.y - 1;

    draw_fill_box2_surface(surface, termino, l);
    draw_fill_box2_surface(surface, termino, r);
    draw_fill_box2_surface(surface, termino, t);
    draw_fill_box2_surface(surface, termino, b);
}

void draw_fill_box2_surface(surface_t *surface, termino_t termino, box2_t box) {
    int minx = max(box.min.x, 0);
    int miny = max(box.min.y, 0);

    int maxx = min(box.max.x, surface->size.x - 1);
    int maxy = min(box.max.y, surface->size.y - 1);

    termino64_t packed = pack_termino(termino);
    for (int y = miny; y <= maxy; y++) {
        int base = y * surface->size.x;
        for (int i = base + minx; i <= base + maxx; i++) {
            surface->buffer[i] = packed;
        }
    }
}

void draw_circle_surface(surface_t *surface,
                         termino_t termino,
                         circle_t circle) {
    vec2_t c = circle.center;
    int r = circle.radius;
    int x = 0;
    int y = r;
    int d = 3 - 2 * r;

    int iter_break = 1000000;
    vec2_t points[8];
    termino64_t packed = pack_termino(termino);
    while (y >= x && iter_break-- >= 0) {
        // Draw the points
        if (x) {
            points[0].x = c.x + x;
            points[0].y = c.y + y;
            points[1].x = c.x + x;
            points[1].y = c.y - y;
            points[2].x = c.x - x;
            points[2].y = c.y + y;
            points[3].x = c.x - x;
            points[3].y = c.y - y;

            points[4].x = c.x + y;
            points[4].y = c.y + x;
            points[5].x = c.x + y;
            points[5].y = c.y - x;
            points[6].x = c.x - y;
            points[6].y = c.y + x;
            points[7].x = c.x - y;
            points[7].y = c.y - x;

            if (equals_vec2(points[0], points[4]) ||
                equals_vec2(points[1], points[5]) ||
                equals_vec2(points[2], points[6]) ||
                equals_vec2(points[3], points[7])) {
                _draw_packed_points_surface(surface, packed, points, 4);
            } else {
                _draw_packed_points_surface(surface, packed, points, 8);
            }
        } else {
            points[0].x = c.x + r;
            points[0].y = c.y;
            points[1].x = c.x - r;
            points[1].y = c.y;
            points[2].x = c.x;
            points[2].y = c.y + r;
            points[3].x = c.x;
            points[3].y = c.y - r;

            _draw_packed_points_surface(surface, packed, points, 4);
        }

        if (d > 0) {
            d = d + 4 * (x - y) + 10;
            y--;
        } else {
            d = d + 4 * x + 6;
        }
        x++;
    }
}

void draw_fill_circle_surface(surface_t *surface,
                              termino_t termino,
                              circle_t circle) {
    vec2_t c = circle.center;
    int r = circle.radius;
    int x = 0;
    int y = r;
    int d = 3 - 2 * r;

    int iter_break = 1000000;
    termino64_t packed = pack_termino(termino);
    while (y >= x && iter_break-- >= 0) {
        int x0 = max(c.x - y, 0);
        int x1 = min(c.x + y, surface->size.x - 1);
        int y0 = c.y - x;
        int y1 = c.y + x;

        if (y0 >= 0 && y0 < surface->size.y) {
            _draw_packed_row_surface(surface, packed, x0, x1, y0);
        }
        if ((!y || x) && y1 >= 0 && y1 < surface->size.y) {
            _draw_packed_row_surface(surface, packed, x0, x1, y1);
        }

        if (d > 0) {
            int x2 = max(c.x - x, 0);
            int y2 = c.y - y;

            if (!(x2 == x0 && y2 == y0)) {
                int x3 = min(c.x + x, surface->size.x - 1);
                int y3 = c.y + y;

                if (y2 >= 0 && y2 < surface->size.y) {
                    _draw_packed_row_surface(surface, packed, x2, x3, y2);
                }
                if (y3 >= 0 && y3 < surface->size.y) {
                    _draw_packed_row_surface(surface, packed, x2, x3, y3);
                }
            }
        }

        if (d > 0) {
            d = d + 4 * (x - y) + 10;
            y--;
        } else {
            d = d + 4 * x + 6;
        }
        x++;
    }
}

void draw_fill_arc_surface(surface_t *surface,
                           termino_t termino,
                           circle_t circle,
                           float radians0,
                           float radians1) {
    const float M_PI2 = M_PI * 2;
    radians0 = fmod(radians0 + M_PI2, M_PI2);
    radians1 = fmod(radians1 + M_PI2, M_PI2);

    // Compute the "inverse circle"
    circle_t inv_c;
    inv_c.center = circle.center;
    inv_c.radius = 1.0 / circle.radius;

    vec2_t c = circle.center;
    int r = circle.radius;
    int x = 0;
    int y = r;
    int d = 3 - 2 * r;

    vec2_t d0 = {cosf(radians0), sinf(radians0)};
    vec2_t d1 = {cosf(radians1), sinf(radians1)};
    float sweep = fmodf(radians1 - radians0 + M_PI2, M_PI2);

    int iter_break = 1000000;
    termino64_t packed = pack_termino(termino);
    while (y >= x && iter_break-- >= 0) {
        int x0 = max(c.x - y, 0);
        int x1 = min(c.x + y, surface->size.x - 1);
        int y0 = c.y - x;
        int y1 = c.y + x;

        if (y0 >= 0 && y0 < surface->size.y) {
            _draw_packed_arc_row_surface(surface,
                                         packed,
                                         x0,
                                         x1,
                                         y0,
                                         c,
                                         d0,
                                         d1,
                                         sweep);
        }
        if ((!y || x) && y1 >= 0 && y1 < surface->size.y) {
            _draw_packed_arc_row_surface(surface,
                                         packed,
                                         x0,
                                         x1,
                                         y1,
                                         c,
                                         d0,
                                         d1,
                                         sweep);
        }

        if (d > 0) {
            int x2 = max(c.x - x, 0);
            int y2 = c.y - y;

            if (!(x2 == x0 && y2 == y0)) {
                int x3 = min(c.x + x, surface->size.x - 1);
                int y3 = c.y + y;

                if (y2 >= 0 && y2 < surface->size.y) {
                    _draw_packed_arc_row_surface(surface,
                                                 packed,
                                                 x2,
                                                 x3,
                                                 y2,
                                                 c,
                                                 d0,
                                                 d1,
                                                 sweep);
                }
                if (y3 >= 0 && y3 < surface->size.y) {
                    _draw_packed_arc_row_surface(surface,
                                                 packed,
                                                 x2,
                                                 x3,
                                                 y3,
                                                 c,
                                                 d0,
                                                 d1,
                                                 sweep);
                }
            }
        }

        x++;
        if (d > 0) {
            y--;
            d = d + 4 * (x - y) + 10;
        } else {
            d = d + 4 * x + 6;
        }
    }
}

void draw_fill_polygon_surface(surface_t *surface,
                               termino_t termino,
                               vec2_t *vertices,
                               int vertex_count,
                               int *indices,
                               int index_count) {
    termino64_t packed = pack_termino(termino);
    for (int i = 0; i < index_count; i += 3) {
        vec2_t a = vertices[indices[i + 0]];
        vec2_t b = vertices[indices[i + 1]];
        vec2_t c = vertices[indices[i + 2]];

        int minx = max(min3(a.x, b.x, c.x), 0);
        int miny = max(min3(a.y, b.y, c.y), 0);
        int maxx = min(max3(a.x, b.x, c.x), surface->size.x - 1);
        int maxy = min(max3(a.y, b.y, c.y), surface->size.y - 1);

        // Precompute barycentric scratch values
        vec2_t e0 = sub_vec2(b, a);
        vec2_t e1 = sub_vec2(c, b);
        vec2_t e2 = sub_vec2(a, c);
        float area = cross_vec2(e2, e0);

        bool t0 = (e0.y == 0 && e0.x > 0) || e0.y > 0;
        bool t1 = (e1.y == 0 && e1.x > 0) || e1.y > 0;
        bool t2 = (e2.y == 0 && e2.x > 0) || e2.y > 0;

        for (int y = miny; y <= maxy; y++) {
            for (int x = minx; x <= maxx; x++) {
                vec2_t ap = {x - a.x, y - a.y};
                float w0 = cross_vec2(e0, ap);
                float w1 = cross_vec2(e2, ap);
                float w2 = area - (w0 + w1);

                bool overlaps = true;
                overlaps &= (w0 == 0 ? t0 : w0 > 0);
                overlaps &= (w1 == 0 ? t2 : w1 > 0);
                overlaps &= (w2 == 0 ? t1 : w2 > 0);

                if (overlaps) {
                    int i = _buffer_index(x, y, surface);
                    surface->buffer[i] = packed;
                }
            }
        }
    }
}

void draw_text_surface(surface_t *surface,
                       const char *text,
                       color_t foreground,
                       color_t background,
                       vec2_t position) {
    if (position.y < 0 || position.y >= surface->size.y) return;

    uint64_t l, r;
    uint64_t pfg = pack_color(foreground);
    uint64_t pbg = pack_color(background);

    int n = strlen(text);
    for (int v = 0; v < n; v += 2) {
        int x = position.x + (v >> 1);

        // Skip out of bounds text
        if (x < 0) continue;
        if (x >= surface->size.x) break;

        // Get L and R text
        l = text[v + 0];
        r = v + 1 >= n ? ' ' : text[v + 1];

        // Custom packed termino with separate L and R characters
        int i = _buffer_index(x, position.y, surface);
        surface->buffer[i] = l | (pfg << 8) | (pbg << 32) | (r << 56);
    }
}