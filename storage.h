/* Persistent storage. This version uses files; on ESP32 it would use NVS. */
#ifndef STORAGE_H
#define STORAGE_H
#include "calibration.h"

bool storage_load(cal_state_t *s);        /* false if nothing valid is saved */
bool storage_save(const cal_state_t *s);
#endif
