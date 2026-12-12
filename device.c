/* Simulated shower device: reads text commands on stdin, replies on stdout. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "calibration.h"
#include "storage.h"

#define DEVICE_ID    "shower-sim-001"
#define TRUE_MM      500   /* real distance in the simulated setup */
#define SAMPLES      5

/* Simulated ultrasonic sensor: reads short, with a little noise. */
static int32_t sensor_sample(void)
{
    static const int noise[SAMPLES] = { 0, 1, -1, 2, -2 };
    static unsigned n;
    return TRUE_MM * 95 / 100 - 10 + noise[n++ % SAMPLES];
}

static int compare(const void *a, const void *b)
{
    int32_t x = *(const int32_t *)a, y = *(const int32_t *)b;
    return (x > y) - (x < y);
}

/* Median filter rejects single bad echoes. */
static int32_t sensor_read_raw(void)
{
    int32_t v[SAMPLES];
    for (int i = 0; i < SAMPLES; i++) v[i] = sensor_sample();
    qsort(v, SAMPLES, sizeof v[0], compare);
    return v[SAMPLES / 2];
}

static void report(const char *result, const cal_state_t *s)
{
    int32_t raw = sensor_read_raw();
    printf("id=%s result=%s version=%u offset=%d scale=%d raw=%d mm=%d\n",
           DEVICE_ID, result, (unsigned)s->active.version,
           (int)s->active.offset_mm, (int)s->active.scale_permille,
           (int)raw, (int)cal_apply(&s->active, raw));
    fflush(stdout);
}

int main(void)
{
    cal_state_t state;
    if (!storage_load(&state)) cal_init(&state);

    char line[128];
    while (fgets(line, sizeof line, stdin)) {
        unsigned version;
        int offset, scale, reference;
        cal_state_t next = state;
        const char *result = "OK";

        if (sscanf(line, "CAL %u %d %d %d",
                   &version, &offset, &scale, &reference) == 4) {
            cal_t c = { version, offset, scale };
            result = cal_result_name(
                cal_update(&next, c, sensor_read_raw(), reference));
        } else if (strncmp(line, "ROLLBACK", 8) == 0) {
            cal_rollback(&next);
        } else if (strncmp(line, "STATUS", 6) != 0) {
            result = "ERR_COMMAND";
        }

        /* Change the running values only after they are safely saved. */
        if (memcmp(&next, &state, sizeof state) != 0) {
            if (storage_save(&next)) state = next;
            else result = "ERR_STORAGE";
        }
        report(result, &state);
    }
    return 0;
}
