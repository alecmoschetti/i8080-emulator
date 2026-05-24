#ifndef HARDWARE_H
#define HARDWARE_H

#include "types.h"

#define BYTE_MASK          0xFF
#define BYTE_SHIFT         0x08

// IN port 0 is unused but bits 1, 2, and 3 are always set
#define P0_VALUE           0x0E

#define P1_CREDIT          (1 << 0)
#define P1_2P_START        (1 << 1)
#define P1_1P_START        (1 << 2)
#define P1_BIT3            (1 << 3) // always set
#define P1_1P_SHOOT        (1 << 4)
#define P1_1P_LEFT         (1 << 5)
#define P1_1P_RIGHT        (1 << 6)
// IN port 1 bit 7 is not used, so skip this mask

// IN port 2 first two bits are used together to set ship count
// 00 = 3 ships, 01 = 4 ships, 10 = 5 ships, 11 = 6 ships
#define P2_DIP3            (1 << 0)
#define P2_DIP5            (1 << 1)
#define P2_TILT            (1 << 2)
#define P2_DIP6            (1 << 3) // Extra ship at a location based on set/clear
#define P2_SHOOT           (1 << 4)
#define P2_LEFT            (1 << 5)
#define P2_RIGHT           (1 << 6)
#define P2_COIN            (1 << 7) // Clear bit displays coin info on demo screen

// OUT ports are initialized to 0
#define OUT_INIT           0

// OUT port 3 - discrete sounds
#define OUT_P3_UFO         (1 << 0)
#define OUT_P3_SHOT        (1 << 1)
#define OUT_P3_PLAYER_DIE  (1 << 2)
#define OUT_P3_ALIEN_DIE   (1 << 3)
#define OUT_P3_EXT_PLAY    (1 << 4) // Extended play
#define OUT_P3_AMP         (1 << 5) // AMP enable
#define OUT_P3_NC1         (1 << 6) // Not wired
#define OUT_P3_NC2         (1 << 7) // Not wired

// OUT port 5
#define OUT_P5_FLEET_MVMT1 (1 << 0)
#define OUT_P5_FLEET_MVMT2 (1 << 1)
#define OUT_P5_FLEET_MVMT3 (1 << 2)
#define OUT_P5_FLEET_MVMT4 (1 << 3)
#define OUT_P5_UFO_HIT     (1 << 4) // Not wired
#define OUT_P5_NC1         (1 << 5) // Not wired
#define OUT_P5_NC2         (1 << 6) // Not wired
#define OUT_P5_NC3         (1 << 7) // Not wired

// RST VECTORS
enum RSTVector
{
    RST_1 = 0x0008,
    RST_2 = 0x0010,
};

void send_interrupt(struct CPUState *cpu, enum RSTVector rst);
void wire_cabinet(struct Cabinet *cab);
uint8_t input_test(struct Hardware *hardware);
void output_test(struct Hardware *hardware, uint8_t val);
uint8_t inp0_read(struct Hardware *hardware);
uint8_t inp1_read(struct Hardware *hardware);
uint8_t inp2_read(struct Hardware *hardware);
uint8_t shift_read(struct Hardware *hardware);
void shift_set_offset(struct Hardware *hardware, uint8_t val);
void shift_write(struct Hardware *hardware, uint8_t val);
void out3_write(struct Hardware *hardware, uint8_t val);
void out5_write(struct Hardware *hardware, uint8_t val);
#endif
