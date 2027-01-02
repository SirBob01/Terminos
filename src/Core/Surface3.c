#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include <Core/Surface3.h>
#include <Math/Utils.h>
#include <Math/Vec4.h>

typedef struct {
    vec2_t position;
    vec4_t normal;
    vec2_t uv;
    vertex_color_t color;
    vertex_layout_t layout;
    float i_w;
} raster_vertex_t;

static inline int _buffer_index(int x, int y, surface_t *surface) {
    return y * surface->size.x + x;
}

void _rasterize_surface3(surface3_t *surface,
                         vertex_layout_t layout,
                         const char *ascii,
                         int ramp_length,
                         raster_vertex_t a,
                         raster_vertex_t b,
                         raster_vertex_t c,
                         mesh_texture_t texture) {
    vec2_t size = surface->color.size;
    int minx = max(min3(a.position.x, b.position.x, c.position.x), 0);
    int miny = max(min3(a.position.y, b.position.y, c.position.y), 0);
    int maxx = min(max3(a.position.x, b.position.x, c.position.x), size.x - 1);
    int maxy = min(max3(a.position.y, b.position.y, c.position.y), size.y - 1);

    // Precompute barycentric scratch values
    vec2_t e0 = sub_vec2(b.position, a.position);
    vec2_t e1 = sub_vec2(c.position, b.position);
    vec2_t e2 = sub_vec2(a.position, c.position);
    float area = cross_vec2(e2, e0);
    float i_area = 1 / area;

    bool t0 = (e0.y == 0 && e0.x > 0) || e0.y > 0;
    bool t1 = (e1.y == 0 && e1.x > 0) || e1.y > 0;
    bool t2 = (e2.y == 0 && e2.x > 0) || e2.y > 0;

    termino_t termino;
    for (int y = miny; y <= maxy; y++) {
        for (int x = minx; x <= maxx; x++) {
            vec2_t ap = {x - a.position.x, y - a.position.y};
            float w0 = cross_vec2(e0, ap) * i_area;
            float w1 = cross_vec2(e2, ap) * i_area;
            float w2 = 1 - (w0 + w1);

            // Check if the cell overlaps with the triangle
            bool overlaps = true;
            overlaps &= (w0 == 0 ? t0 : w0 > 0);
            overlaps &= (w1 == 0 ? t2 : w1 > 0);
            overlaps &= (w2 == 0 ? t1 : w2 > 0);
            if (!overlaps) {
                continue;
            }

            // Compute depth
            float a_ww = a.i_w * w2;
            float b_ww = b.i_w * w1;
            float c_ww = c.i_w * w0;
            float z = 1 / (a_ww + b_ww + c_ww);

            // Depth test
            int i = _buffer_index(x, y, &surface->color);
            if (z >= surface->depth[i] || z < 0) {
                continue;
            }

            // Perspective correct surface normal
            // Skips z-scale since it's normalized
            vec3_t normal = normalize_vec3((vec3_t){
                a.normal.x * a_ww + b.normal.x * b_ww + c.normal.x * c_ww,
                a.normal.y * a_ww + b.normal.y * b_ww + c.normal.y * c_ww,
                a.normal.z * a_ww + b.normal.z * b_ww + c.normal.z * c_ww,
            });

            // Compute luminance to get the correct ASCII representation
            float luminance = clamp(normal.z, 0, 1);
            int ramp_index = roundf(luminance * (ramp_length - 1));
            termino.text = ascii[ramp_index];

            // Compute colors depending on vertex layout
            if (layout == VERTEX_LAYOUT_POS_NORM_UV) {
                // Perspective correct UV
                vec2_t uv;
                uv.x = z * (a.uv.x * a_ww + b.uv.x * b_ww + c.uv.x * c_ww);
                uv.y = z * (a.uv.y * a_ww + b.uv.y * b_ww + c.uv.y * c_ww);

                // Query texture colors
                termino.foreground = read_texture(texture.foreground, uv);
                termino.background = read_texture(texture.background, uv);
            } else if (layout == VERTEX_LAYOUT_POS_NORM_COLOR) {
                // Perspective correct foreground color
                termino.foreground.r = a.color.foreground.r * a_ww +
                                       b.color.foreground.r * b_ww +
                                       c.color.foreground.r * c_ww;
                termino.foreground.g = a.color.foreground.g * a_ww +
                                       b.color.foreground.g * b_ww +
                                       c.color.foreground.g * c_ww;
                termino.foreground.b = a.color.foreground.b * a_ww +
                                       b.color.foreground.b * b_ww +
                                       c.color.foreground.b * c_ww;
                termino.foreground = scale_color(termino.foreground, z);

                // Perspective correct background color
                termino.background.r = a.color.background.r * a_ww +
                                       b.color.background.r * b_ww +
                                       c.color.background.r * c_ww;
                termino.background.g = a.color.background.g * a_ww +
                                       b.color.background.g * b_ww +
                                       c.color.background.g * c_ww;
                termino.background.b = a.color.background.b * a_ww +
                                       b.color.background.b * b_ww +
                                       c.color.background.b * c_ww;
                termino.background = scale_color(termino.background, z);
            }

            // Write to the buffers
            surface->color.buffer[i] = pack_termino(termino);
            surface->depth[i] = z;
        }
    }
}

void create_surface3(surface3_t *surface, int width, int height) {
    create_surface(&surface->color, width, height);
    surface->depth = malloc(sizeof(float) * width * height);
}

void destroy_surface3(surface3_t *surface) {
    destroy_surface(&surface->color);
    free(surface->depth);
}

void draw_mesh_surface3(surface3_t *surface,
                        mesh_t *mesh,
                        mat4_t model,
                        mat4_t view,
                        mat4_t projection,
                        bool cull_back) {
    vec2_t size = surface->color.size;
    mat4_t mv = mul_mat4(view, model);
    mat4_t mvp = mul_mat4(projection, mv);
    int ramp_length = strlen(mesh->ascii);

    // Iterate over each triangle
    for (int i = 0; i < mesh->index_count; i += 3) {
        int i0 = mesh->indices[i + 0];
        int i1 = mesh->indices[i + 1];
        int i2 = mesh->indices[i + 2];

        // Read vertex positions
        vec4_t a_model = make_vec3_vec4(mesh->vertices.position[i0], 1);
        vec4_t b_model = make_vec3_vec4(mesh->vertices.position[i1], 1);
        vec4_t c_model = make_vec3_vec4(mesh->vertices.position[i2], 1);

        // Read vertex normals
        vec4_t a_normal = make_vec3_vec4(mesh->vertices.normal[i0], 0);
        vec4_t b_normal = make_vec3_vec4(mesh->vertices.normal[i1], 0);
        vec4_t c_normal = make_vec3_vec4(mesh->vertices.normal[i2], 0);

        // Transform vertex positions from model space to clip space
        vec4_t a_clip = apply_mat4_vec4(a_model, mvp);
        vec4_t b_clip = apply_mat4_vec4(b_model, mvp);
        vec4_t c_clip = apply_mat4_vec4(c_model, mvp);

        // Skip the triangle if any vertex is closer than Z_NEAR
        // TODO: Actually clip the triangle
        if (a_clip.w < Z_NEAR || b_clip.w < Z_NEAR || c_clip.w < Z_NEAR) {
            continue;
        }

        // Prepare vertices for rasterization
        raster_vertex_t a;
        raster_vertex_t b;
        raster_vertex_t c;

        // Transform vertex positions from clip space to raster space
        a.position = clip_to_raster_vec4(a_clip, size);
        b.position = clip_to_raster_vec4(b_clip, size);
        c.position = clip_to_raster_vec4(c_clip, size);

        // Backface culling
        if (cull_back) {
            vec2_t ab = sub_vec2(b.position, a.position);
            vec2_t ac = sub_vec2(c.position, a.position);
            if (cross_vec2(ab, ac) >= 0) {
                continue;
            }
        }

        // Transform normals to camera space
        a.normal = apply_mat4_vec4(a_normal, mv);
        b.normal = apply_mat4_vec4(b_normal, mv);
        c.normal = apply_mat4_vec4(c_normal, mv);

        // Store inverse-W
        a.i_w = 1 / a_clip.w;
        b.i_w = 1 / b_clip.w;
        c.i_w = 1 / c_clip.w;

        // Store other vertex attributes
        a.layout = mesh->layout;
        if (mesh->layout == VERTEX_LAYOUT_POS_NORM_COLOR) {
            a.color = mesh->vertices.color[i0];
            b.color = mesh->vertices.color[i1];
            c.color = mesh->vertices.color[i2];
        } else if (mesh->layout == VERTEX_LAYOUT_POS_NORM_UV) {
            a.uv = mesh->vertices.uv[i0];
            b.uv = mesh->vertices.uv[i1];
            c.uv = mesh->vertices.uv[i2];
        }

        // Rasterize the triangle
        _rasterize_surface3(surface,
                            mesh->layout,
                            mesh->ascii,
                            ramp_length,
                            a,
                            b,
                            c,
                            mesh->texture);
    }
}

void clear_surface3(surface3_t *surface, termino_t clear_value) {
    // Clear the color buffer
    clear_surface(&surface->color, clear_value);

    // Clear the depth buffer
    int area = surface->color.size.x * surface->color.size.y;
    for (int i = 0; i < area; i++) {
        surface->depth[i] = FLT_MAX;
    }
}