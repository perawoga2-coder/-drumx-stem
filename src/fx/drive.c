/*
 * drive.c — Distortion / saturation
 * MPL-2.0
 */

#include "drive.h"

void drive_process(sample_t *buf, int len, uint8_t type, param_t amount)
{
    if (type == DX_DRIVE_OFF || amount == 0) return;

    int32_t gain = 4096 + (amount * 8); /* 1x to 33x gain */

    for (int i = 0; i < len; i++) {
        int32_t x = (int32_t)buf[i] * gain >> 12;

        switch (type) {
            case DX_DRIVE_SOFT: {
                /* Cubic soft clip: 1.5x - 0.5x^3 */
                if (x > 32767) x = 32767;
                if (x < -32767) x = -32767;
                int32_t x3 = (x * x >> 15) * x >> 15;
                x = (3 * x - x3) >> 1;
                break;
            }
            case DX_DRIVE_HARD: {
                /* Hard clip with asymmetric knee */
                int32_t thresh = 24000;
                if (x > thresh) x = thresh + ((x - thresh) >> 2);
                if (x < -thresh) x = -thresh + ((x + thresh) >> 2);
                if (x > 32000) x = 32000;
                if (x < -32000) x = -32000;
                break;
            }
            case DX_DRIVE_DESTROY: {
                /* Bitcrusher + foldback */
                x = x >> 3 << 3; /* reduce bits */
                /* Foldback distortion */
                while (x > 24000 || x < -24000) {
                    if (x > 24000) x = 48000 - x;
                    if (x < -24000) x = -48000 - x;
                }
                break;
            }
        }

        if (x > 32767) x = 32767;
        if (x < -32767) x = -32767;
        buf[i] = (sample_t)x;
    }
}
