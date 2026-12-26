// SPDX-License-Identifier: GPL-3.0-only
#ifndef JL_WEATHER_CYCLE_H
#define JL_WEATHER_CYCLE_H
#include <stdint.h>

enum { JL_WEATHER_COUNT = 17 };
typedef struct {
    uint32_t rng;
    unsigned remaining, index;
    int active;
} jl_cycle;

static inline unsigned jl_interval(jl_cycle *c) {
    uint32_t x = c->rng;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    c->rng = x;
    return 600u + x % 301u;
}

// Returns a desired slot (1..17), or zero to release control.
// Supply elapsed simulation seconds, excluding pauses and clock jumps.
// Freeze elapsed time while a mission owns the weather.
static inline unsigned jl_weather_tick(jl_cycle *c, int enabled,
        int mission, unsigned elapsed, uint32_t seed) {
    if (!enabled) {
        *c = (jl_cycle){0};
        return 0;
    }
    if (mission) return 0;
    if (!c->active) {
        c->active = 1;
        c->rng = seed ? seed : 1;
        c->remaining = jl_interval(c);
    } else {
        while (elapsed >= c->remaining) {
            elapsed -= c->remaining;
            c->index = (c->index + 1) % JL_WEATHER_COUNT;
            c->remaining = jl_interval(c);
        }
        c->remaining -= elapsed;
    }
    return c->index + 1;
}
#endif
