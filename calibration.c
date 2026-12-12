#include <stdlib.h>
#include "calibration.h"

void cal_init(cal_state_t *s)
{
    s->active = (cal_t){ .version = 0, .offset_mm = 0, .scale_permille = 1000 };
    s->previous = s->active;
}

int32_t cal_apply(const cal_t *c, int32_t raw_mm)
{
    /* Integer math; +500 rounds to nearest (raw_mm is never negative). */
    return (raw_mm * c->scale_permille + 500) / 1000 + c->offset_mm;
}

cal_result_t cal_update(cal_state_t *s, cal_t next,
                        int32_t raw_mm, int32_t reference_mm)
{
    if (next.offset_mm < -OFFSET_LIMIT_MM || next.offset_mm > OFFSET_LIMIT_MM ||
        next.scale_permille < SCALE_MIN_PERMILLE ||
        next.scale_permille > SCALE_MAX_PERMILLE) {
        return CAL_ERR_RANGE;
    }
    if (next.version <= s->active.version) {
        return CAL_ERR_VERSION;
    }
    /* Verify before committing, so a bad value never becomes active.
     * 64-bit so a huge reference cannot overflow. */
    if (llabs((long long)cal_apply(&next, raw_mm) - reference_mm) > TOLERANCE_MM) {
        return CAL_ERR_VERIFY;
    }
    s->previous = s->active;
    s->active = next;
    return CAL_OK;
}

void cal_rollback(cal_state_t *s)
{
    s->active = s->previous;
}

const char *cal_result_name(cal_result_t r)
{
    switch (r) {
    case CAL_OK:          return "OK";
    case CAL_ERR_RANGE:   return "ERR_RANGE";
    case CAL_ERR_VERSION: return "ERR_VERSION";
    case CAL_ERR_VERIFY:  return "ERR_VERIFY";
    }
    return "ERR_UNKNOWN";
}
