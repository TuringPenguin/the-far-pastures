#ifndef CAMERA_TIMING_H
#define CAMERA_TIMING_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint64_t previous_ns;
    bool has_baseline;
} CameraClock;

float camera_delta_seconds(CameraClock *clock, uint64_t now_ns, bool focused);

#endif
