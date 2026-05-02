#ifndef TRANS_H
#define TRANS_H

#include "types.h"

// OPCODE constants for data transfer group instructions
#define STAXB 0x02
#define STAXD 0x12

#define STA   0x32

#define MVIB  0x06
#define MVIC  0x0E
#define MVID  0x16
#define MVIE  0x1E
#define MVIH  0x26
#define MVIL  0x2E
#define MVIM  0x36
#define MVIA  0x3E

#define LDAXB 0x0A
#define LDAXD 0x1A

#define LDA   0x3A

#define MOVBB 0x40 // Effective NOP
#define MOVBC 0x41
#define MOVBD 0x42
#define MOVBE 0x43
#define MOVBH 0x44
#define MOVBL 0x45
#define MOVBM 0x46
#define MOVBA 0x47

#define MOVCB 0x48
#define MOVCC 0x49 // Effective NOP
#define MOVCD 0x4A
#define MOVCE 0x4B
#define MOVCH 0x4C
#define MOVCL 0x4D
#define MOVCM 0x4E
#define MOVCA 0x4F

#define MOVDB 0x50
#define MOVDC 0x51
#define MOVDD 0x52 // Effective NOP
#define MOVDE 0x53
#define MOVDH 0x54
#define MOVDL 0x55
#define MOVDM 0x56
#define MOVDA 0x57

#define MOVEB 0x58
#define MOVEC 0x59
#define MOVED 0x5A
#define MOVEE 0x5B // Effective NOP
#define MOVEH 0x5C
#define MOVEL 0x5D
#define MOVEM 0x5E
#define MOVEA 0x5F

#define MOVHB 0x60
#define MOVHC 0x61
#define MOVHD 0x62
#define MOVHE 0x63
#define MOVHH 0x64 // Effective NOP
#define MOVHL 0x65
#define MOVHM 0x66
#define MOVHA 0x67

#define MOVLB 0x68
#define MOVLC 0x69
#define MOVLD 0x6A
#define MOVLE 0x6B
#define MOVLH 0x6C
#define MOVLL 0x6D // Effective NOP
#define MOVLM 0x6E
#define MOVLA 0x6F

#define MOVMB 0x70
#define MOVMC 0x71
#define MOVMD 0x72
#define MOVME 0x73
#define MOVMH 0x74
#define MOVML 0x75
// NO MOVMM
#define MOVMA 0x77

#define MOVAB 0x78
#define MOVAC 0x79
#define MOVAD 0x7A
#define MOVAE 0x7B
#define MOVAH 0x7C
#define MOVAL 0x7D
#define MOVAM 0x7E
#define MOVAA 0x7F // Effective NOP

#define LXIB  0x01
#define LXID  0x11
#define LXIH  0x21
#define LXISP 0x31

#define SHLD  0x22

#define LHLD  0x2A

#define XCHG  0xEB

// OPCODE handler functions
void op_stax(struct CPUState *state);
void op_sta(struct CPUState *state);
void op_mvi(struct CPUState *state);
void op_ldax(struct CPUState *state);
void op_lda(struct CPUState *state);
void op_mov(struct CPUState *state);
void op_lxi(struct CPUState *state);
void op_shld(struct CPUState *state);
void op_lhld(struct CPUState *state);
void op_xchg(struct CPUState *state);

#endif
