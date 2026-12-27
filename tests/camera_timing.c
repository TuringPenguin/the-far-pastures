#include "camera/camera_timing.h"
#include <stdio.h>

int main(void)
{
    const struct {
        const char *name;
        uint64_t elapsed_ns;
        bool focused;
        float expected_seconds;
    } frames[] = {
        {"first sample", 0, true, 0.0f},
        {"ordinary frame", 16666667, true, 0.016666667f},
        {"same timestamp", 0, true, 0.0f},
        {"below cap", 99000000, true, 0.099f},
        {"at cap", 100000000, true, 0.100f},
        {"above cap", 101000000, true, 0.100f},
        {"focused stall", 2000000000, true, 0.100f},
        {"no catch-up", 8000000, true, 0.008f},
        {"focus lost", 16000000, false, 0.0f},
        {"still paused", 2000000000, false, 0.0f},
        {"resume", 2000000000, true, 0.0f},
        {"after resume", 16000000, true, 0.016f},
    };

    CameraClock clock = {0};
    uint64_t now_ns = 86400000000000; // One day of uptime.
    for (size_t i = 0; i < sizeof frames / sizeof frames[0]; i++) {
        now_ns += frames[i].elapsed_ns;
        const float actual = camera_delta_seconds(&clock, now_ns, frames[i].focused);
        const float error = actual - frames[i].expected_seconds;
        if (!(error >= -1e-7f && error <= 1e-7f)) {
            fprintf(stderr, "%s: expected %.9f s, got %.9f s\n",
                    frames[i].name, frames[i].expected_seconds, actual);
            return 1;
        }
    }
    return 0;
}
