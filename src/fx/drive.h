/*
 * drive.h — Per-track drive/distortion
 * MPL-2.0
 */

#ifndef FX_DRIVE_H
#define FX_DRIVE_H

#include "../drumx.h"

#define DX_DRIVE_OFF    0
#define DX_DRIVE_SOFT   1
#define DX_DRIVE_HARD   2
#define DX_DRIVE_DESTROY 3

void drive_process(sample_t *buf, int len, uint8_t type, param_t amount);

#endif /* FX_DRIVE_H */
