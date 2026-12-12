/* Portable calibration logic: no hardware or OS calls in here. */
#ifndef CALIBRATION_H
#define CALIBRATION_H
#include <stdbool.h>
#include <stdint.h>

#define OFFSET_LIMIT_MM     100
#define SCALE_MIN_PERMILLE  900    /* 0.900 */
#define SCALE_MAX_PERMILLE  1100   /* 1.100 */
#define TOLERANCE_MM        5

typedef struct {
    uint32_t version;
    int32_t  offset_mm;
    int32_t  scale_permille;
} cal_t;

typedef struct {
    cal_t active;
    cal_t previous;   /* last good values, used for rollback */
} cal_state_t;

typedef enum {
    CAL_OK,
    CAL_ERR_RANGE,     /* values outside safe limits */
    CAL_ERR_VERSION,   /* old or repeated command */
    CAL_ERR_VERIFY     /* reading still wrong after applying */
} cal_result_t;

void    cal_init(cal_state_t *s);
int32_t cal_apply(const cal_t *c, int32_t raw_mm);
cal_result_t cal_update(cal_state_t *s, cal_t next,
                        int32_t raw_mm, int32_t reference_mm);
void    cal_rollback(cal_state_t *s);
const char *cal_result_name(cal_result_t r);
#endif
