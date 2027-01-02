#ifndef CORE_CLOCK_H
#define CORE_CLOCK_H

#include <stdint.h>
#include <time.h>

/**
 * @brief Engine clock.
 *
 */
typedef struct {
    int frame;
    double dt;
    double now;
} tclock_t;

/**
 * @brief Create a clock.
 *
 * @param clock
 */
void create_clock(tclock_t *clock);

/**
 * @brief Tick the clock locked to an FPS cap (uncapped if FPS is 0).
 *
 * @param clock
 * @param fps
 */
void tick_clock(tclock_t *clock, int fps);

#endif