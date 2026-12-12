#include <assert.h>
#include <stdio.h>
#include "calibration.h"

int main(void)
{
    cal_state_t s;
    cal_init(&s);
    assert(cal_apply(&s.active, 465) == 465);

    cal_t good = { 1, 35, 1000 };
    assert(cal_update(&s, good, 465, 500) == CAL_OK);
    assert(cal_apply(&s.active, 465) == 500);

    assert(cal_update(&s, good, 465, 500) == CAL_ERR_VERSION);

    cal_t too_big = { 2, 101, 1000 };
    assert(cal_update(&s, too_big, 465, 566) == CAL_ERR_RANGE);

    cal_t wrong = { 2, -35, 1000 };
    assert(cal_update(&s, wrong, 465, 500) == CAL_ERR_VERIFY);
    assert(s.active.version == 1);

    cal_rollback(&s);
    assert(s.active.version == 0 && s.active.offset_mm == 0);

    puts("All tests passed");
    return 0;
}
