#include "camera_timing.h"

float camera_delta_seconds(CameraClock *clock, uint64_t now_ns, bool focused)
{
    const uint64_t previous_ns = clock->previous_ns;
    const bool can_advance = focused && clock->has_baseline;

    // Always consume the full interval, even when movement is capped.
    clock->previous_ns = now_ns;
    clock->has_baseline = focused;
    if (!can_advance || now_ns <= previous_ns) {
        return 0.0f;
    }

    const uint64_t max_step_ns = 100000000; // 100 ms
    const uint64_t elapsed_ns = now_ns - previous_ns;
    return (elapsed_ns < max_step_ns ? elapsed_ns : max_step_ns) / 1e9f;
}
