#ifndef HARDWARE_H
#define HARDWARE_H

#include "types.h"

#define BYTE_MASK  0xFF
#define BYTE_SHIFT 0x08

// RST VECTORS
enum RSTVector
{
    RST_1 = 0x0008,
    RST_2 = 0x0010,
};

void send_interrupt(struct CPUState *state, enum RSTVector rst);

#endif
