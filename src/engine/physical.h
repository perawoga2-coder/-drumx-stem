/*
 * physical.h — Engine 4: PHYSICAL modeling percussion
 * MPL-2.0
 */

#ifndef ENGINE_PHYSICAL_H
#define ENGINE_PHYSICAL_H

#include "engine.h"

/* Voice types */
#define DX_PHYS_WOOD       0
#define DX_PHYS_COWBELL    1
#define DX_PHYS_TABLA      2
#define DX_PHYS_DJEMBE     3
#define DX_PHYS_METALPERC  4
#define DX_PHYS_BELL       5
#define DX_PHYS_NUM_TYPES  6

extern const engine_t engine_physical;

#endif /* ENGINE_PHYSICAL_H */
