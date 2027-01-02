#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>

#include <Core/Display.h>

#define MAX_BYTES_PER_CELL 64

// Terminal state
static struct termios terminal;

static inline void _restore_terminal() {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &terminal);

    fwrite("\033[?1003l\033[?1006l", 1, 16, stdout);
    fwrite("\x1b[?25h\x1b[?1049l", 1, 14, stdout);
    fwrite("\x1b[0m", 1, 4, stdout);
    fflush(stdout);
}

static inline void _handle_signal(int sig) {
    _restore_terminal();
    _exit(128 + sig);
}

static inline void _setup_terminal(display_t *display) {
    tcgetattr(STDIN_FILENO, &terminal);

    struct termios raw = terminal;
    raw.c_lflag &= ~(ICANON | ECHO);
    raw.c_iflag &= ~(IXON | ICRNL);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);

    fwrite("\x1b[?1049h\x1b[?25l", 1, 14, stdout);
    fwrite("\033[?1003h\033[?1006h", 1, 16, stdout);
    fflush(stdout);

    // Register cleanup routines
    atexit(_restore_terminal);
    signal(SIGINT, _handle_signal);
    signal(SIGTERM, _handle_signal);
}

static inline void _query_size_terminal(int *width, int *height) {
    struct winsize size;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &size);
    *width = 0.5 * size.ws_col; // To account for 1:2 cell aspect ratio
    *height = size.ws_row - 1;
}

void create_display(display_t *display) {
    // Query the size of the terminal
    int width, height;
    _query_size_terminal(&width, &height);

    // Initialize double-buffered surfaces
    create_surface3(&display->swapchain[0], width, height);
    create_surface3(&display->swapchain[1], width, height);

    // Initialize the terminal write buffer
    int area = width * height;
    display->buffer = calloc(area * MAX_BYTES_PER_CELL, sizeof(uint8_t));

    display->width = width;
    display->height = height;
    display->swapindex = 0;

    // Initialize buffer so first refresh draws the every cell
    for (int i = 0; i < area; i++) {
        display->swapchain[1].color.buffer[i] = UINT64_MAX;
    }

    _setup_terminal(display);
}

void destroy_display(display_t *display) {
    destroy_surface3(&display->swapchain[0]);
    destroy_surface3(&display->swapchain[1]);
    free(display->buffer);
}

surface3_t *get_surface3_display(display_t *display) {
    return &display->swapchain[display->swapindex];
}

void refresh_display(display_t *display, termino_t clear_value) {
    // Build the output buffer
    surface3_t *curr_surface = &display->swapchain[display->swapindex];
    surface3_t *prev_surface = &display->swapchain[1 - display->swapindex];

    // Track last drawn color
    uint32_t last_foreground = UINT32_MAX;
    uint32_t last_background = UINT32_MAX;

    // Track last cursor position
    int last_cx = -1;
    int last_cy = -1;

    int buffer_size = display->width * display->height * MAX_BYTES_PER_CELL;
    int buffer_length = 0;

    for (int y = 0; y < display->height; y++) {
        int src_offset = y * display->width;
        for (int x = 0; x < display->width; x++) {
            termino64_t curr = curr_surface->color.buffer[src_offset + x];
            termino64_t prev = prev_surface->color.buffer[src_offset + x];

            // Skip cells that are exactly the same
            if (curr == prev) continue;

            uint8_t l = curr;
            uint8_t r = (curr >> 56);
            color32_t foreground = (curr >> 8) & 0xffffff;
            color32_t background = (curr >> 32) & 0xffffff;

            if ((l != ' ' || r != ' ') && foreground != last_foreground) {
                uint8_t r = (foreground >> 16) & 255;
                uint8_t g = (foreground >> 8) & 255;
                uint8_t b = foreground & 255;

                buffer_length += snprintf(display->buffer + buffer_length,
                                          buffer_size - buffer_length,
                                          "\x1b[38;2;%d;%d;%dm",
                                          r,
                                          g,
                                          b);

                // Update previous foreground color
                last_foreground = foreground;
            }
            if (background != last_background) {
                uint8_t r = (background >> 16) & 255;
                uint8_t g = (background >> 8) & 255;
                uint8_t b = background & 255;

                buffer_length += snprintf(display->buffer + buffer_length,
                                          buffer_size - buffer_length,
                                          "\x1b[48;2;%d;%d;%dm",
                                          r,
                                          g,
                                          b);

                // Update previous background color
                last_background = background;
            }

            // Terminal cells have a 1:2 aspect ratio, so write 2 characters
            if (y != last_cy || x != last_cx + 1) {
                buffer_length += snprintf(display->buffer + buffer_length,
                                          buffer_size - buffer_length,
                                          "\x1b[%d;%dH",
                                          1 + y,
                                          1 + x * 2);
            }
            display->buffer[buffer_length++] = l;
            display->buffer[buffer_length++] = r;

            // Update prev cursor position
            last_cx = x;
            last_cy = y;
        }
    }

    // Write the buffer
    if (buffer_length) {
        fwrite(display->buffer, sizeof(uint8_t), buffer_length, stdout);
        fflush(stdout);
    }

    // Advance the swap index for the next processing frame
    display->swapindex = 1 - display->swapindex;

    // Clear the surface
    clear_surface3(prev_surface, clear_value);
}
