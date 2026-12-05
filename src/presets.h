/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef MONOMI_PRESETS_H
#define MONOMI_PRESETS_H
#include "engine.h"
#define FP_COUNT 8
extern const char*const fp_names[FP_COUNT];
void fp_load(fe_engine*,unsigned);
#endif
