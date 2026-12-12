/* Two slots written alternately: if power fails during a write,
 * the other slot still holds a valid record. */
#include <stdio.h>
#include <stddef.h>
#include <string.h>
#include "storage.h"

typedef struct {
    uint32_t    sequence;
    cal_state_t state;
    uint32_t    checksum;
} record_t;

static const char *SLOT[2] = { "cal_slot_a.bin", "cal_slot_b.bin" };

static uint32_t checksum(const record_t *r)   /* FNV-1a */
{
    const uint8_t *p = (const uint8_t *)r;
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < offsetof(record_t, checksum); i++) {
        h = (h ^ p[i]) * 16777619u;
    }
    return h;
}

static bool read_slot(int i, record_t *r)
{
    FILE *f = fopen(SLOT[i], "rb");
    if (!f) return false;
    bool ok = fread(r, sizeof *r, 1, f) == 1 && r->checksum == checksum(r);
    fclose(f);
    return ok;
}

/* Returns the newest valid slot, or -1. */
static int newest(record_t *out)
{
    record_t r;
    int best = -1;
    for (int i = 0; i < 2; i++) {
        if (read_slot(i, &r) && (best < 0 || r.sequence > out->sequence)) {
            *out = r;
            best = i;
        }
    }
    return best;
}

bool storage_load(cal_state_t *s)
{
    record_t r;
    if (newest(&r) < 0) return false;
    *s = r.state;
    return true;
}

bool storage_save(const cal_state_t *s)
{
    record_t last, r;
    int cur = newest(&last);
    memset(&r, 0, sizeof r);
    r.sequence = cur < 0 ? 1 : last.sequence + 1;
    r.state = *s;
    r.checksum = checksum(&r);

    FILE *f = fopen(SLOT[cur == 0 ? 1 : 0], "wb");
    if (!f) return false;
    bool ok = fwrite(&r, sizeof r, 1, f) == 1;
    return fclose(f) == 0 && ok;
}
