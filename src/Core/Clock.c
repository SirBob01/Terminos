#include <errno.h>

#include <Core/Clock.h>

static inline double get_time(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    uint64_t time = (uint64_t)ts.tv_sec * 1000000000ULL + (uint64_t)ts.tv_nsec;
    return time * 1e-9;
}

void create_clock(tclock_t *clock) {
    clock->frame = 0;
    clock->dt = 0;
    clock->now = get_time();
}

void tick_clock(tclock_t *clock, int fps) {
    // Sleep to cap framerate
    if (fps > 0) {
        double ft_s = 1.0 / fps;
        double remaining = clock->now + ft_s - get_time();
        if (remaining > 0) {
            struct timespec req;
            req.tv_sec = (time_t)remaining;
            req.tv_nsec = (remaining - req.tv_sec) * 1e9;
            while (nanosleep(&req, &req) == -1 && errno == EINTR);
        }
    }

    // Update the clock state
    double next = get_time();
    clock->dt = next - clock->now;
    clock->now = next;
    clock->frame++;
}