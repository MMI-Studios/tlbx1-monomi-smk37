/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef MONOMI_PRESETS_H
#define MONOMI_PRESETS_H
#include "engine.h"
#define FP_COUNT 64
extern const char*const fp_names[FP_COUNT];
void fp_load(fe_engine*,unsigned);
/* Genre banks carry complete 128-step phrases; Bank1 preserves the sequence. */
const uint8_t *fp_sequence(unsigned);
unsigned fp_tempo(unsigned);
#endif
