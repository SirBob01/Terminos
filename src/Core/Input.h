#ifndef INPUT_H
#define INPUT_H

#include <Core/Display.h>
#include <Math/Vec2.h>

/**
 * @brief Supported keyboard keys.
 *
 */
typedef enum {
    // Letters
    KEY_A,
    KEY_B,
    KEY_C,
    KEY_D,
    KEY_E,
    KEY_F,
    KEY_G,
    KEY_H,
    KEY_I,
    KEY_J,
    KEY_K,
    KEY_L,
    KEY_M,
    KEY_N,
    KEY_O,
    KEY_P,
    KEY_Q,
    KEY_R,
    KEY_S,
    KEY_T,
    KEY_U,
    KEY_V,
    KEY_W,
    KEY_X,
    KEY_Y,
    KEY_Z,

    // Numbers
    KEY_0,
    KEY_1,
    KEY_2,
    KEY_3,
    KEY_4,
    KEY_5,
    KEY_6,
    KEY_7,
    KEY_8,
    KEY_9,

    // Numbers
    KEY_PAD_0,
    KEY_PAD_1,
    KEY_PAD_2,
    KEY_PAD_3,
    KEY_PAD_4,
    KEY_PAD_5,
    KEY_PAD_6,
    KEY_PAD_7,
    KEY_PAD_8,
    KEY_PAD_9,

    // Special characters
    KEY_BACKTICK,
    KEY_DASH,
    KEY_EQUAL,

    KEY_LBRACKET,
    KEY_RBRACKET,
    KEY_BACKSLASH,

    KEY_SEMICOLON,
    KEY_QUOTE,

    KEY_COMMA,
    KEY_PERIOD,
    KEY_SLASH,

    // Action keys
    KEY_ESCAPE,
    KEY_TAB,
    KEY_SPACE,
    KEY_BACKSPACE,
    KEY_ENTER,

    // Modifiers
    KEY_LSHIFT,
    KEY_LCTRL,
    KEY_RSHIFT,
    KEY_RCTRL,

    // Arrow keys
    KEY_LEFT,
    KEY_RIGHT,
    KEY_UP,
    KEY_DOWN,
} input_key_t;

/**
 * @brief Supported mouse buttons.
 *
 */
typedef enum {
    MOUSE_LEFT,
    MOUSE_MIDDLE,
    MOUSE_RIGHT,
} input_mouse_t;

/**
 * @brief Input state.
 *
 */
typedef struct {
    bool keystate[KEY_DOWN + 1];
    bool mousestate[MOUSE_RIGHT + 1];
    vec2_t cursor;
    int scroll;
} input_t;

/**
 * @brief Create the input state.
 *
 * @param input
 */
void create_input(input_t *input);

/**
 * @brief Poll for input events.
 *
 * @param input
 * @param display
 */
void poll_input(input_t *input, display_t *display);

#endif