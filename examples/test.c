#include <Terminos.h>
#include <math.h>

static const char ASCII_RAMP[] = "@%#*+=-:.";
// ".:`\'-,;~_!\"?c\\^<>|=sr1Jo*(C)utia3zLvey75jST{lx}"
// "IfY]qp9n0G62Vk8UXhZ4bgdPEKA$wQm&#HDR@WNBM";

int main(int argc, char **argv) {
    vec3_t BOX_VERTICES[8] = {
        {-1.0f, -1.0f, 1.0f},  // 0: front-bottom-left
        {1.0f, -1.0f, 1.0f},   // 1: front-bottom-right
        {1.0f, 1.0f, 1.0f},    // 2: front-top-right
        {-1.0f, 1.0f, 1.0f},   // 3: front-top-left
        {-1.0f, -1.0f, -1.0f}, // 4: back-bottom-left
        {1.0f, -1.0f, -1.0f},  // 5: back-bottom-right
        {1.0f, 1.0f, -1.0f},   // 6: back-top-right
        {-1.0f, 1.0f, -1.0f},  // 7: back-top-left
    };

    vec2_t BOX_UVS[8] = {
        {0.0f, 0.0f}, // 0: front-bottom-left
        {1.0f, 0.0f}, // 1: front-bottom-right
        {1.0f, 1.0f}, // 2: front-top-right
        {0.0f, 1.0f}, // 3: front-top-left
        {0.0f, 0.0f}, // 4: back-bottom-left
        {1.0f, 0.0f}, // 5: back-bottom-right
        {1.0f, 1.0f}, // 6: back-top-right
        {0.0f, 1.0f}, // 7: back-top-left
    };

    vec3_t BOX_NORMALS[8];
    for (int i = 0; i < 8; i++) {
        BOX_NORMALS[i] = normalize_vec3(BOX_VERTICES[i]);
    }

    vertex_color_t BOX_COLORS[8] = {
        {COLOR_RED, COLOR_WHITE},
        {COLOR_GREEN, COLOR_BLACK},
        {COLOR_BLUE, COLOR_WHITE},
        {COLOR_WHITE, COLOR_BLACK},

        {COLOR_GREEN, COLOR_WHITE},
        {COLOR_BLUE, COLOR_BLACK},
        {COLOR_RED, COLOR_BLACK},
        {COLOR_WHITE, COLOR_BLACK},
    };

    texture_t foreground;
    texture_t background;

    create_color_texture(&foreground, COLOR_RED, 4, 4);
    create_color_texture(&background, COLOR_BLACK, 1, 1);
    for (int x = 0; x < 4; x++) {
        for (int y = 0; y < 4; y++) {
            int i = y * foreground.size.x + x;
            foreground.buffer[i] = BOX_COLORS[x % 4].foreground;
            foreground.buffer[i] = BOX_COLORS[y % 4].foreground;
        }
    }

    vertex_array_t vertices;
    vertices.position = BOX_VERTICES;
    vertices.normal = BOX_NORMALS;
    vertices.color = BOX_COLORS;
    vertices.uv = BOX_UVS;

    // 36 indices (12 triangles, CCW outward winding in right-handed coords)
    int BOX_INDICES[36] = {
        // Front (+Z)
        0,
        1,
        2,
        0,
        2,
        3,
        // Back (-Z)
        5,
        4,
        7,
        5,
        7,
        6,
        // Left (-X)
        4,
        0,
        3,
        4,
        3,
        7,
        // Right (+X)
        1,
        5,
        6,
        1,
        6,
        2,
        // Top (+Y)
        3,
        2,
        6,
        3,
        6,
        7,
        // Bottom (-Y)
        4,
        5,
        1,
        4,
        1,
        0,
    };

    vec2_t TRI2D_VERTICES[3] = {
        {0, 0},
        {3, 8},
        {8, 4},
    };
    int TRI2D_INDICES[3] = {2, 1, 0};

    terminos_t terminos;
    create_terminos(&terminos);

    // Camera vectors
    vec3_t eye = {2, 2, 2};
    vec3_t up = {0, 1, 0};
    vec3_t forward = {-2, -2, -2};
    forward = normalize_vec3(forward);

    // Coordinate space matrices
    float aspect = (float)terminos.display.width / terminos.display.height;
    float fovy = degrees_to_radians(45.0);
    mat4_t projection = make_perspective_mat4(aspect, fovy, 0.1, 10000);

    // Model orientation correction rotation
    vec3_t rotation_axis = {1, 0, 0};
    quat_t correction_rotation = make_axis_angle_quat(rotation_axis, -M_PI_2);

    float x = 0;
    float y = 0;
    while (true) {
        surface3_t *surface = get_surface3_display(&terminos.display);
        float w = surface->color.size.x;
        float h = surface->color.size.y;

        draw_text_surface(&surface->color,
                          "Hello, world",
                          COLOR_CYAN,
                          COLOR_WHITE,
                          (vec2_t){x - 3, y - 1});
        draw_text_surface(&surface->color,
                          "Another Line",
                          COLOR_CYAN,
                          COLOR_WHITE,
                          (vec2_t){x - 3, y + 1});

        float angle = terminos.clock.now;
        draw_circle_surface(&surface->color,
                            (termino_t){'a', COLOR_WHITE, COLOR_BLACK},
                            (circle_t){{w * 0.5, h * 0.5}, 13});

        draw_fill_arc_surface(&surface->color,
                              (termino_t){'b', COLOR_YELLOW, COLOR_BLACK},
                              (circle_t){{w * 0.5, h * 0.5}, 13},
                              0,
                              angle);

        draw_box2_surface(&surface->color,
                          (termino_t){'@', COLOR_PURPLE, COLOR_BLACK},
                          (box2_t){{x, y}, {x + 8, y + 8}});

        vec2_t a = {w * 0.5, h * 0.5};
        vec2_t b = add_scaled_vec2(a, (vec2_t){cosf(angle), sinf(angle)}, 13);
        draw_line_surface(&surface->color,
                          (termino_t){'*', COLOR_CYAN, COLOR_BLACK},
                          a,
                          b);

        draw_fill_polygon_surface(&surface->color,
                                  (termino_t){'$', COLOR_BLUE, COLOR_WHITE},
                                  TRI2D_VERTICES,
                                  3,
                                  TRI2D_INDICES,
                                  3);

        x = terminos.input.cursor.x;
        y = terminos.input.cursor.y;

        // Set up the cube mesh
        mesh_t mesh;
        mesh.vertices = vertices;
        mesh.vertex_count = 8;
        mesh.indices = BOX_INDICES;
        mesh.index_count = 36;
        mesh.layout = VERTEX_LAYOUT_POS_NORM_COLOR;
        mesh.ascii = ASCII_RAMP;
        mesh.texture.foreground = &foreground;
        mesh.texture.background = &background;

        mat4_t view = make_view_mat4(eye, forward, up);

        vec3_t position = {0, 0, -2};
        vec3_t scale = {.75, .75, .75};
        vec3_t rotation_axis = {0, 1, 0};
        quat_t rotation = multiply_quat(
            make_axis_angle_quat(rotation_axis, terminos.clock.now),
            correction_rotation);
        mat4_t model = make_transform_mat4(position, rotation, scale);

        draw_mesh_surface3(surface, &mesh, model, view, projection, true);

        // Refresh the engine
        refresh_terminos(&terminos, TERMINO_NULL, 60);
    }

    destroy_terminos(&terminos);
    return 0;
}