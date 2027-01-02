#include <ApplicationServices/ApplicationServices.h>
#include <Carbon/Carbon.h>

#include <Core/Input.h>

static char buffer[256];
static int buflen = 0;

CGKeyCode _to_CGKeyCode(input_key_t key) {
    switch (key) {
    case KEY_A:
        return kVK_ANSI_A;
    case KEY_B:
        return kVK_ANSI_B;
    case KEY_C:
        return kVK_ANSI_C;
    case KEY_D:
        return kVK_ANSI_D;
    case KEY_E:
        return kVK_ANSI_E;
    case KEY_F:
        return kVK_ANSI_F;
    case KEY_G:
        return kVK_ANSI_G;
    case KEY_H:
        return kVK_ANSI_H;
    case KEY_I:
        return kVK_ANSI_I;
    case KEY_J:
        return kVK_ANSI_J;
    case KEY_K:
        return kVK_ANSI_K;
    case KEY_L:
        return kVK_ANSI_L;
    case KEY_M:
        return kVK_ANSI_M;
    case KEY_N:
        return kVK_ANSI_N;
    case KEY_O:
        return kVK_ANSI_O;
    case KEY_P:
        return kVK_ANSI_P;
    case KEY_Q:
        return kVK_ANSI_Q;
    case KEY_R:
        return kVK_ANSI_R;
    case KEY_S:
        return kVK_ANSI_S;
    case KEY_T:
        return kVK_ANSI_T;
    case KEY_U:
        return kVK_ANSI_U;
    case KEY_V:
        return kVK_ANSI_V;
    case KEY_W:
        return kVK_ANSI_W;
    case KEY_X:
        return kVK_ANSI_X;
    case KEY_Y:
        return kVK_ANSI_Y;
    case KEY_Z:
        return kVK_ANSI_Z;
    case KEY_0:
        return kVK_ANSI_0;
    case KEY_1:
        return kVK_ANSI_1;
    case KEY_2:
        return kVK_ANSI_2;
    case KEY_3:
        return kVK_ANSI_3;
    case KEY_4:
        return kVK_ANSI_4;
    case KEY_5:
        return kVK_ANSI_5;
    case KEY_6:
        return kVK_ANSI_6;
    case KEY_7:
        return kVK_ANSI_7;
    case KEY_8:
        return kVK_ANSI_8;
    case KEY_9:
        return kVK_ANSI_9;
    case KEY_PAD_0:
        return kVK_ANSI_Keypad0;
    case KEY_PAD_1:
        return kVK_ANSI_Keypad1;
    case KEY_PAD_2:
        return kVK_ANSI_Keypad2;
    case KEY_PAD_3:
        return kVK_ANSI_Keypad3;
    case KEY_PAD_4:
        return kVK_ANSI_Keypad4;
    case KEY_PAD_5:
        return kVK_ANSI_Keypad5;
    case KEY_PAD_6:
        return kVK_ANSI_Keypad6;
    case KEY_PAD_7:
        return kVK_ANSI_Keypad7;
    case KEY_PAD_8:
        return kVK_ANSI_Keypad8;
    case KEY_PAD_9:
        return kVK_ANSI_Keypad9;
    case KEY_BACKTICK:
        return kVK_ANSI_Grave;
    case KEY_DASH:
        return kVK_ANSI_Minus;
    case KEY_EQUAL:
        return kVK_ANSI_Equal;
    case KEY_LBRACKET:
        return kVK_ANSI_LeftBracket;
    case KEY_RBRACKET:
        return kVK_ANSI_RightBracket;
    case KEY_BACKSLASH:
        return kVK_ANSI_Backslash;
    case KEY_SEMICOLON:
        return kVK_ANSI_Semicolon;
    case KEY_QUOTE:
        return kVK_ANSI_Quote;
    case KEY_COMMA:
        return kVK_ANSI_Comma;
    case KEY_PERIOD:
        return kVK_ANSI_Period;
    case KEY_SLASH:
        return kVK_ANSI_Slash;
    case KEY_ESCAPE:
        return kVK_Escape;
    case KEY_TAB:
        return kVK_Tab;
    case KEY_SPACE:
        return kVK_Space;
    case KEY_BACKSPACE:
        return kVK_Delete;
    case KEY_ENTER:
        return kVK_Return;
    case KEY_LSHIFT:
        return kVK_Shift;
    case KEY_LCTRL:
        return kVK_Control;
    case KEY_RSHIFT:
        return kVK_RightShift;
    case KEY_RCTRL:
        return kVK_RightControl;
    case KEY_LEFT:
        return kVK_LeftArrow;
    case KEY_RIGHT:
        return kVK_RightArrow;
    case KEY_UP:
        return kVK_UpArrow;
    case KEY_DOWN:
        return kVK_DownArrow;
    }
}

CGMouseButton _to_CGMouseButton(input_mouse_t mouse) {
    switch (mouse) {
    case MOUSE_LEFT:
        return kCGMouseButtonLeft;
    case MOUSE_MIDDLE:
        return kCGMouseButtonCenter;
    case MOUSE_RIGHT:
        return kCGMouseButtonRight;
    }
}

void _setup_mac_input() {
    if (CGPreflightListenEventAccess()) return;
    CGRequestListenEventAccess();
}

void _poll_mac_input(input_t *input) {
    CGEventSourceStateID stateId = kCGEventSourceStateCombinedSessionState;
    for (int key = 0; key <= KEY_DOWN; key++) {
        CGKeyCode code = _to_CGKeyCode(key);
        input->keystate[key] = CGEventSourceKeyState(stateId, code);
    }
    for (int key = 0; key <= MOUSE_RIGHT; key++) {
        CGMouseButton code = _to_CGMouseButton(key);
        input->mousestate[key] = CGEventSourceButtonState(stateId, code);
    }
}

void _poll_cursor_position(input_t *input) {
    // Reset scroll
    input->scroll = 0;

    // Parse mouse state directly from the terminal
    while (true) {
        int remaining = sizeof(buffer) - 1 - buflen;
        int n = read(STDIN_FILENO, buffer + buflen, remaining);
        if (n <= 0) break;

        buflen += n;
        buffer[buflen] = '\0';

        char *p = buffer;
        while ((p = strstr(p, "\033[<"))) {
            char *end = p + strcspn(p, "Mm");
            if (*end == '\0') break; // incomplete, wait for more bytes

            int button, x, y;
            char state;
            if (sscanf(p, "\033[<%d;%d;%d%c", &button, &x, &y, &state) == 4) {
                input->cursor.x = (x - 1) * 0.5;
                input->cursor.y = y - 1;

                button &= ~(4 | 8 | 16); // ignore modifiers
                if (button == 64) input->scroll--;
                if (button == 65) input->scroll++;
            }
            p = end + 1;
        }

        // Keep an incomplete sequence for the next read
        buflen = p ? strlen(p) : 0;
        if (p) memmove(buffer, p, buflen + 1);
    }
}

void create_input(input_t *input) {
    memset(input->keystate, 0, sizeof(input->keystate));
    memset(input->mousestate, 0, sizeof(input->mousestate));
    input->cursor.x = 0;
    input->cursor.y = 0;
    input->scroll = 0;
    _setup_mac_input();
}

void poll_input(input_t *input, display_t *display) {
    _poll_mac_input(input);
    _poll_cursor_position(input);
}
