#ifndef CORE_DISPLAY_H
#define CORE_DISPLAY_H

#include <Core/Surface3.h>

typedef struct {
    surface3_t swapchain[2];
    char *buffer;
    int width;
    int height;
    int swapindex;
} display_t;

/**
 * @brief Create a display.
 *
 * @param display
 */
void create_display(display_t *display);

/**
 * @brief Destroy a display.
 *
 * @param display
 */
void destroy_display(display_t *display);

/**
 * @brief Get the current active 3D surface for drawing.
 *
 * @param display
 * @return surface3_t*
 */
surface3_t *get_surface3_display(display_t *display);

/**
 * @brief Present the active 3D surface to the display.
 *
 * @param display
 * @param clear_value
 */
void refresh_display(display_t *display, termino_t clear_value);

#endif