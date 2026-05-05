#ifndef LOGIC_H
#define LOGIC_H

#include "cpu.h"

void op_rlc(struct CPUState *state);
void op_ral(struct CPUState *state);
void op_rrc(struct CPUState *state);
void op_rar(struct CPUState *state);

void op_daa(struct CPUState *state);
void op_stc(struct CPUState *state);
void op_cma(struct CPUState *state);
void op_cmc(struct CPUState *state);

void op_ana(struct CPUState *state);
void op_xra(struct CPUState *state);
void op_ora(struct CPUState *state);
void op_cmp(struct CPUState *state);

void op_ani(struct CPUState *state);
void op_ori(struct CPUState *state);
void op_xri(struct CPUState *state);
void op_cpi(struct CPUState *state);

#endif