/*
 * analog.h — Engine 1: ANALOG drum synthesis (808/909 style)
 * MPL-2.0
 */

#ifndef ENGINE_ANALOG_H
#define ENGINE_ANALOG_H

#include "engine.h"

extern const engine_t engine_analog;

void analog_init(void);
void analog_trigger(voice_t *v, uint8_t voice_type,
                    uint8_t velocity, const engine_params_t *params);
void analog_render(voice_t *v, audio_block_t *out);
const char* analog_param_name(uint8_t voice_type, uint8_t param_idx);

#endif /* ENGINE_ANALOG_H */
