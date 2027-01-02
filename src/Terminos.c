#include <Terminos.h>

void create_terminos(terminos_t *terminos) {
    create_display(&terminos->display);
    create_input(&terminos->input);
    create_clock(&terminos->clock);
}

void destroy_terminos(terminos_t *terminos) {
    // Only display allocates buffers
    destroy_display(&terminos->display);
}

void refresh_terminos(terminos_t *terminos, termino_t clear_value, int fps) {
    refresh_display(&terminos->display, clear_value);
    tick_clock(&terminos->clock, fps);
    poll_input(&terminos->input, &terminos->display);
}
