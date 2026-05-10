#include "types.h"
#include "mem.h"
#include "logic.h"
#include "unity.h"

// needed to allow the build to work on Windows.
#ifdef noreturn
#undef noreturn
#endif

#include <stdlib.h>
#include <string.h>

#ifndef LOGIC_H
#error "ERROR! logic.h was not included!"
#endif

// limited visibility struct
static struct CPUState cpu;

// this is shamelessly copied from Alec's code :)
// NOLINTBEGIN(readability-magic-numbers)
void setUp()
{
    // set the cpu fields to zero
    memset(&cpu, 0, sizeof(cpu));
    cpu.memory = (uint8_t *)malloc(TOTAL_MEM);
    // allocates memory for cpu and zero's the state.
    memset(cpu.memory, 0, TOTAL_MEM);
}

// also shamelessly copied from Alec
void tearDown()
{
    // Free the previous memory so we start with a fresh state on next setUp()
    free(cpu.memory);
}

/*------------------------------------------------------------*/
// STC sets the carry flag regardless of what it was already.
/*------------------------------------------------------------*/

// Test 1: carry flag is 0, it should become 1
void test_stc(void)
{

    cpu.flags.c = 0;
    op_stc(&cpu);
    TEST_ASSERT_EQUAL(1, cpu.flags.c);
}

/*------------------------------------------------------------*/
// CMC flips the carry bit
/*------------------------------------------------------------*/

// Test 1: Carry flag is 0, it should become 1
void test_cmc_carry0(void)
{
    cpu.flags.c = 0;
    op_cmc(&cpu);
    TEST_ASSERT_EQUAL(1, cpu.flags.c);
}

// Test 2: Carry flag is 1, it should become 0
void test_cmc_carry1(void)
{
    cpu.flags.c = 1;
    op_cmc(&cpu);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
}

/*------------------------------------------------------------*/
// CMA replaces A with one's complement of itself
/*------------------------------------------------------------*/

// Test 1: A is 0x00 (0000 0000b). Complement is 0xFF (1111 1111b)
void test_cma_00(void)
{
    cpu.a = 0x00;
    op_cma(&cpu);
    TEST_ASSERT_EQUAL_HEX8(0xFF, cpu.a);
}

// Test 2: A is 0xFF (1111 1111b). Complement is 0x00 (0000 0000b)
void test_cma_FF(void)
{
    cpu.a = 0xFF;
    op_cma(&cpu);
    TEST_ASSERT_EQUAL_HEX8(0x00, cpu.a);
}

// Test 2: A is 0x51 (0101 0001b). Complement is 0xAE (1010 1110b)
void test_cma_51(void)
{
    cpu.a = 0x51;
    op_cma(&cpu);
    TEST_ASSERT_EQUAL_HEX8(0xAE, cpu.a);
}

/*------------------------------------------------------------*/
// RLC rotates accumulator 1 bit to the left (wraparound)
//      Original A7 becomes the carry bit.
/*------------------------------------------------------------*/

// Test 1: A is 0xF2 (1111 0010b). After RLC, carry bit should be set, and A
// should be 0xE5 (1110 0101b)
void test_rlc_F2(void)
{
    cpu.flags.c = 0;
    cpu.a = 0xF2;
    op_rlc(&cpu);
    TEST_ASSERT_EQUAL(1, cpu.flags.c);
    TEST_ASSERT_EQUAL_HEX8(0xE5, cpu.a);
}

// Test 2: A is 0x6B (0110 1011b). After RLC, carry bit should be cleared, and A
// should be 0xD6 (1101 0110b)
void test_rlc_6B(void)
{
    cpu.flags.c = 1;
    cpu.a = 0x6B;
    op_rlc(&cpu);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL_HEX8(0xD6, cpu.a);
}

/*------------------------------------------------------------*/
// RRC rotates accumulator 1 bit to the right (wraparound)
//      Original A0 becomes the carry bit.
/*------------------------------------------------------------*/

// Test 1: A is 0xF2 (1111 0010b). After RRC, carry bit should be cleared, and A
// should be 0x79 (0111 1001b)
void test_rrc_F2(void)
{
    cpu.flags.c = 1;
    cpu.a = 0xF2;
    op_rrc(&cpu);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL_HEX8(0x79, cpu.a);
}

// Test 2: A is 0x6B (0110 1011b). After RRC, carry bit should be set, and A
// should be 0xB5 (1011 0101b)
void test_rrc_6B(void)
{
    cpu.flags.c = 0;
    cpu.a = 0x6B;
    op_rrc(&cpu);
    TEST_ASSERT_EQUAL(1, cpu.flags.c);
    TEST_ASSERT_EQUAL_HEX8(0xB5, cpu.a);
}

/*------------------------------------------------------------*/
// RAL rotates accumulator 1 bit to the left through carry (wraparound)
//      A7 becomes CY; CY becomes A0.
/*------------------------------------------------------------*/

// Test 1: A is 0xB5 (1011 0101b) and carry is cleared. After RAL, carry bit
// should be set, and A should be 0x6A (0110 1010b)
void test_ral_B5(void)
{
    cpu.flags.c = 0;
    cpu.a = 0xB5;
    op_ral(&cpu);
    TEST_ASSERT_EQUAL(1, cpu.flags.c);
    TEST_ASSERT_EQUAL_HEX8(0x6A, cpu.a);
}

// Test 2: A is 0x6A (0110 1010b) and carry is set. After RAL, carry bit should
// be cleared, and A should be 0xD5 (1101 0101b)
void test_ral_6A(void)
{
    cpu.flags.c = 1;
    cpu.a = 0x6A;
    op_ral(&cpu);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL_HEX8(0xD5, cpu.a);
}

/*------------------------------------------------------------*/
// RAR rotates accumulator 1 bit to the right through carry (wraparound)
//      A0 becomes CY; CY becomes A7.
/*------------------------------------------------------------*/

// Test 1: A is 0x6A (0110 1010b) and carry is set. After RAR, carry bit should
// be cleared, and A should be 0xB5 (1011 0101b)
void test_rar_6A(void)
{
    cpu.flags.c = 1;
    cpu.a = 0x6A;
    op_rar(&cpu);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL_HEX8(0xB5, cpu.a);
}

// Test 2: A is 0xD5 (1101 0101b) and carry is cleared. After RAR, carry bit
// should be set, and A should be 0x6A (0110 1010b)
void test_rar_D5(void)
{
    cpu.flags.c = 0;
    cpu.a = 0xD5;
    op_rar(&cpu);
    TEST_ASSERT_EQUAL(1, cpu.flags.c);
    TEST_ASSERT_EQUAL_HEX8(0x6A, cpu.a);
}

/*------------------------------------------------------------*/
// ANA logically ANDs operand with Accumulator, replaces Accumulator
//      with result. CY cleared. AC calculated by ORing bit 3 of
//      the accumulator and other operand.
/*------------------------------------------------------------*/

// Test 1: Operand is also accumulator. Any Register ANDed with
//  itself will be unchanged. CY will be cleared. Value in Accumulator
//  is 0x6A (0110 1010b); A3 is 1, so AC should be 1 after the instruction
//  is run. CY should be cleared.
//      Tests: Path of A vs itself; CY behavior; AC cleared to set.
void test_ana_acc_1(void)
{
    cpu.pc = 1;
    cpu.flags.c = 1;
    cpu.flags.ac = 0;
    cpu.a = 0x6A;
    cpu.memory[0] = 0xA7; // opcode for ANA A
    op_ana(&cpu);
    TEST_ASSERT_EQUAL(1, cpu.flags.ac);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL(0x6A, cpu.a);
}

// Test 2: Operand is also accumulator. Any Register ANDed with
//  itself will be unchanged. CY will be cleared. Value in Accumulator
//  is 0xD5 (1101 0101b); A3 is 0, so AC should be 0 after the instruction
//  is run. CY should be cleared.
//      Tests: Path of A vs itself; CY behavior; AC set to cleared.
void test_ana_acc_0(void)
{
    cpu.pc = 1;
    cpu.flags.c = 1;
    cpu.flags.ac = 1;
    cpu.a = 0xD5;
    cpu.memory[0] = 0xA7; // opcode for ANA A
    op_ana(&cpu);
    TEST_ASSERT_EQUAL(0, cpu.flags.ac);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL(0xD5, cpu.a);
}

// Test 3: Operand is B. CY will be cleared. A=0xF0, B=0x0F, result
//  (new A) should be 0x00. Z (zero) flag and P (parity) flag should
//  be set. AC should be set. S (sign) should be cleared.
//      Tests: Register operand; CY, AC behavior; P and Z setting
//          behavior; S clearing behavior.
void test_ana_b_zero_result(void)
{
    cpu.pc = 1;
    cpu.flags.c = 1;
    cpu.flags.ac = 0;
    cpu.flags.z = 0;
    cpu.flags.p = 0;
    cpu.flags.s = 1;
    cpu.a = 0xF0;
    cpu.b = 0x0F;
    cpu.memory[0] = 0xA0; // opcode for ANA B
    op_ana(&cpu);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL(1, cpu.flags.ac);
    TEST_ASSERT_EQUAL(1, cpu.flags.z);
    TEST_ASSERT_EQUAL(1, cpu.flags.p);
    TEST_ASSERT_EQUAL(0, cpu.flags.s);
    TEST_ASSERT_EQUAL_HEX8(0x00, cpu.a);
}

// Test 4: Operand is C. CY will be cleared. A=0xFC (1111 1100b),
//      C=0x8F (1000 1111b). Result (new A) should be 0x8C
//      (1000 1100b). Z cleared, P cleared, AC set, S set.
//          Tests: P and CY clearing behavior; Reg operand;
//              S setting behavior.
void test_ana_c_nonzero_result(void)
{
    cpu.pc = 1;
    cpu.flags.c = 1;
    cpu.flags.ac = 0;
    cpu.flags.z = 1;
    cpu.flags.p = 1;
    cpu.flags.s = 0;
    cpu.a = 0xFC;
    cpu.c = 0x8F;
    cpu.memory[0] = 0xA1; // opcode for ANA C
    op_ana(&cpu);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL(1, cpu.flags.ac);
    TEST_ASSERT_EQUAL(0, cpu.flags.z);
    TEST_ASSERT_EQUAL(0, cpu.flags.p);
    TEST_ASSERT_EQUAL(1, cpu.flags.s);
    TEST_ASSERT_EQUAL_HEX8(0x8C, cpu.a);
}

// Test 5: Operand is M. CY will be cleared. A=0x85 (1000 0101b),
//   C=0x43 (0100 0011b). AC will start cleared and shouldn't change.
//       Tests: AC isn't setting indescriminately; memory register,
//        PC unchanged.
void test_ana_m_ac_cleared(void)
{
    cpu.pc = 1;
    cpu.flags.c = 1;
    cpu.flags.ac = 0;
    cpu.a = 0x85;
    cpu.h = 0x20;
    cpu.l = 0x00;
    cpu.memory[0x2000] = 0x43;
    cpu.memory[0] = 0xA6; // opcode for ANA M
    op_ana(&cpu);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL(0, cpu.flags.ac);
    TEST_ASSERT_EQUAL_HEX8(0x01, cpu.a);
    TEST_ASSERT_EQUAL(1, cpu.pc);
}

/*------------------------------------------------------------*/
// XRA Exclusively ORs operand with accumulator, storing result
//  in accumulator. CY and AC always cleared. S, P, Z determined
//  by result.
/*------------------------------------------------------------*/

// Test 1: Operand is also A. Result should be 0. Z and P should be
//  set. S, CY and AC should be cleared.
//      Tests: A XOR A = 0; PC unchanged; Setting of Z/P, clearing of
//        CY, AC, S.
void test_xra_acc(void)
{
    cpu.pc = 1;
    cpu.flags.c = 1;
    cpu.flags.ac = 1;
    cpu.flags.s = 1;
    cpu.flags.z = 0;
    cpu.flags.p = 0;
    cpu.a = 0xFC;
    cpu.memory[0] = 0xAF; // opcode for XRA A
    op_xra(&cpu);
    TEST_ASSERT_EQUAL(1, cpu.pc);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL(0, cpu.flags.ac);
    TEST_ASSERT_EQUAL(0, cpu.flags.s);
    TEST_ASSERT_EQUAL(1, cpu.flags.z);
    TEST_ASSERT_EQUAL(1, cpu.flags.p);
    TEST_ASSERT_EQUAL_HEX8(0x00, cpu.a);
}

// Test 2: Operand is B. B = 0; A should be unchanged. A = 0x6A (0110 1010b).
//  P should be set. S, AC, CY, Z should be cleared.
//      Tests: A XOR 0 = A; P going from incorrect to correct; clearing of
//      C, AC, Z, S; register operand.
void test_xra_b0(void)
{
    cpu.pc = 1;
    cpu.flags.c = 1;
    cpu.flags.ac = 1;
    cpu.flags.s = 1;
    cpu.flags.z = 1;
    cpu.flags.p = 1;
    cpu.a = 0x6A;
    cpu.b = 0x00;
    cpu.memory[0] = 0xA8; // opcode for XRA B
    op_xra(&cpu);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL(0, cpu.flags.ac);
    TEST_ASSERT_EQUAL(0, cpu.flags.s);
    TEST_ASSERT_EQUAL(0, cpu.flags.z);
    TEST_ASSERT_EQUAL(1, cpu.flags.p);
    TEST_ASSERT_EQUAL_HEX8(0x6A, cpu.a);
}

// Test 3: Operand is C. C=A=0xAA (1010 1010b). Result should be 0x00.
//  Z and P should be set; S, CY, AC should be cleared.
//      Tests: nontrivial 0 result; register operand; z/p setting,
//        S, CY, AC clearing.
void test_xra_c_zero_result(void)
{
    cpu.pc = 1;
    cpu.flags.c = 1;
    cpu.flags.ac = 1;
    cpu.flags.s = 1;
    cpu.flags.z = 0;
    cpu.flags.p = 0;
    cpu.a = 0xAA;
    cpu.c = 0xAA;
    cpu.memory[0] = 0xA9; // opcode for XRA C
    op_xra(&cpu);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL(0, cpu.flags.ac);
    TEST_ASSERT_EQUAL(0, cpu.flags.s);
    TEST_ASSERT_EQUAL(1, cpu.flags.z);
    TEST_ASSERT_EQUAL(1, cpu.flags.p);
    TEST_ASSERT_EQUAL_HEX8(0x00, cpu.a);
}

// Test 4: Operand is D. D = 0x0F (0000 1111b). A = 0x3C (0011 1100b).
//  Result should be 0x33 (0011 0011b). P should be set; S, CY, AC, Z cleared.
//      Tests: Register operand; p setting; S, CY, AC, Z clearing; non-zero
//        result with MSB = 0.
void test_xra_d_msb0(void)
{
    cpu.pc = 1;
    cpu.flags.c = 1;
    cpu.flags.ac = 1;
    cpu.flags.s = 1;
    cpu.flags.z = 1;
    cpu.flags.p = 0;
    cpu.a = 0x3C;
    cpu.d = 0x0F;
    cpu.memory[0] = 0xAA; // opcode for XRA D
    op_xra(&cpu);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL(0, cpu.flags.ac);
    TEST_ASSERT_EQUAL(0, cpu.flags.s);
    TEST_ASSERT_EQUAL(0, cpu.flags.z);
    TEST_ASSERT_EQUAL(1, cpu.flags.p);
    TEST_ASSERT_EQUAL_HEX8(0x33, cpu.a);
}

// Test 5: Operand is M. A = 0x80 (1000 0000b). Memory is 0x60
//  (0110 0000b). Result should be 0xE0 (1110 0000b). S set,
//  CY, AC, P, Z cleared.
//      Tests: Memory operand; non-zero result with MSB = 1;
//        P, CY, AC, Z clearing; S setting.
void test_xra_m_msb1(void)
{
    cpu.pc = 1;
    cpu.flags.c = 1;
    cpu.flags.ac = 1;
    cpu.flags.s = 0;
    cpu.flags.z = 1;
    cpu.flags.p = 1;
    cpu.a = 0x80;
    cpu.h = 0x20;
    cpu.l = 0x00;
    cpu.memory[0x2000] = 0x60;
    cpu.memory[0] = 0xAE; // opcode for XRA M
    op_xra(&cpu);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL(0, cpu.flags.ac);
    TEST_ASSERT_EQUAL(1, cpu.flags.s);
    TEST_ASSERT_EQUAL(0, cpu.flags.z);
    TEST_ASSERT_EQUAL(0, cpu.flags.p);
    TEST_ASSERT_EQUAL_HEX8(0xE0, cpu.a);
}

/*------------------------------------------------------------*/
//  ORA Inclusively ORs operand with accumulator, stores result
//      in accumulator. AC and CY always cleared. Other flags
//      computed based on result.
/*------------------------------------------------------------*/

// Test 1: Operand is also accumulator. A should be unchanged.
//   Tests: CY and AC clearing; A OR A = A; PC unchanged.
void test_ora_acc(void)
{
    cpu.pc = 1;
    cpu.flags.c = 1;
    cpu.flags.ac = 1;
    cpu.a = 0x6A;
    cpu.memory[0] = 0xB7; // opcode for ORA A
    op_ora(&cpu);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL(0, cpu.flags.ac);
    TEST_ASSERT_EQUAL(1, cpu.pc);
    TEST_ASSERT_EQUAL_HEX8(0x6A, cpu.a);
}

// Test 2: Operand is B. B = 0; A = 0x6A (0110 1010b). Result should
//  be unchanged. Flag computation tested (Z, CY, AC, S cleared; P set).
//      Tests: Register operand; A OR 0 = A; setting (recomputation) of P;
//        clearing of Z, CY, AC, S.
void test_ora_b0(void)
{
    cpu.pc = 1;
    cpu.flags.c = 1;
    cpu.flags.ac = 1;
    cpu.flags.s = 1;
    cpu.flags.z = 1;
    cpu.flags.p = 0;
    cpu.a = 0x6A;
    cpu.b = 0x00;
    cpu.memory[0] = 0xB0; // opcode for ORA B
    op_ora(&cpu);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL(0, cpu.flags.ac);
    TEST_ASSERT_EQUAL(0, cpu.flags.s);
    TEST_ASSERT_EQUAL(0, cpu.flags.z);
    TEST_ASSERT_EQUAL(1, cpu.flags.p);
    TEST_ASSERT_EQUAL_HEX8(0x6A, cpu.a);
}

// Test 3: Zero result. Operand is C. C=A=0x00. Result is 0x00.
//  CY, AC, S cleared; P, Z set (all will be initialized to the opposite
//  to force computation).
//      Tests: Setting (computation) of P, Z; clearing of CY, AC, S;
//        zero result; register operand.
void test_ora_c_zeroresult(void)
{
    cpu.pc = 1;
    cpu.flags.c = 1;
    cpu.flags.ac = 1;
    cpu.flags.s = 1;
    cpu.flags.z = 0;
    cpu.flags.p = 0;
    cpu.a = 0x00;
    cpu.c = 0x00;
    cpu.memory[0] = 0xB1; // opcode for ORA C
    op_ora(&cpu);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL(0, cpu.flags.ac);
    TEST_ASSERT_EQUAL(0, cpu.flags.s);
    TEST_ASSERT_EQUAL(1, cpu.flags.z);
    TEST_ASSERT_EQUAL(1, cpu.flags.p);
    TEST_ASSERT_EQUAL_HEX8(0x00, cpu.a);
}

// Test 4: Operand is H.  A=0x50 (0101 0000b). H=0x0A (0000 1010b).
//  Result should be 0x5A (0101 1010b). P will start 1 and still be
//  1 when recomputed. S and Z will be 0 and still be 0 when recomputed.
//      Tests: non-overlapping bits (bit growth); register operand;
//        flags not arbitrarily changing; CY and AC unchanging.
void test_ora_h_nonoverlapping(void)
{
    cpu.pc = 1;
    cpu.flags.c = 0;
    cpu.flags.ac = 0;
    cpu.flags.s = 0;
    cpu.flags.z = 0;
    cpu.flags.p = 1;
    cpu.a = 0x50;
    cpu.h = 0x0A;
    cpu.memory[0] = 0xB4; // opcode for ORA H
    op_ora(&cpu);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL(0, cpu.flags.ac);
    TEST_ASSERT_EQUAL(0, cpu.flags.s);
    TEST_ASSERT_EQUAL(0, cpu.flags.z);
    TEST_ASSERT_EQUAL(1, cpu.flags.p);
    TEST_ASSERT_EQUAL_HEX8(0x5A, cpu.a);
}

// Test 5: Operand is M. A=0x01 (0000 0001b). Memory = 0x80 (1000 0000b).
//  Result should be 0x81 (1000 0001b).  S and P should start cleared
//  and become set. Z should start 0 and not be set by recomputing.
//  AC and CY should be cleared.
//      Tests: Memory operand; MSB becoming 1 as result of ORing; setting
//        of P and S. Unchanging of Z. Clearing of CY and AC.
void test_ora_m_msb1(void)
{
    cpu.pc = 1;
    cpu.flags.c = 1;
    cpu.flags.ac = 1;
    cpu.flags.s = 0;
    cpu.flags.z = 0;
    cpu.flags.p = 0;
    cpu.a = 0x01;
    cpu.h = 0x20;
    cpu.l = 0x00;
    cpu.memory[0x2000] = 0x80;
    cpu.memory[0] = 0xB6; // opcode for ORA M
    op_ora(&cpu);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL(0, cpu.flags.ac);
    TEST_ASSERT_EQUAL(1, cpu.flags.s);
    TEST_ASSERT_EQUAL(0, cpu.flags.z);
    TEST_ASSERT_EQUAL(1, cpu.flags.p);
    TEST_ASSERT_EQUAL_HEX8(0x81, cpu.a);
}

/*------------------------------------------------------------*/
//  CMP Operand contents are subtracted from accumulator. Accumulator
//    remains unchanged. Flags are set based on the result of the
//    subtraction.
/*------------------------------------------------------------*/

// Test 1: Operand is B. A=0x55 (0101 0101b). B=0x11 (0001 0001b).
//  Result (unstored) is 0x44 (0100 0100b). A and B should remain
//  unchanged. CY and AC will start set but should end up cleared
//  (no borrow). P should start set and remain set. Z and S should
//  start cleared and stay cleared.
//      Tests: Registers not affected; PC unchanged; CY and AC clearing;
//        P, Z, S not arbitrarily changed.
void test_cmp_b(void)
{
    cpu.pc = 1;
    cpu.flags.c = 1;
    cpu.flags.ac = 1;
    cpu.flags.s = 0;
    cpu.flags.z = 0;
    cpu.flags.p = 1;
    cpu.a = 0x55;
    cpu.b = 0x11;
    cpu.memory[0] = 0xB8; // opcode for CMP B
    op_cmp(&cpu);
    TEST_ASSERT_EQUAL(1, cpu.pc);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL(0, cpu.flags.ac);
    TEST_ASSERT_EQUAL(1, cpu.flags.p);
    TEST_ASSERT_EQUAL(0, cpu.flags.s);
    TEST_ASSERT_EQUAL(0, cpu.flags.z);
    TEST_ASSERT_EQUAL_HEX8(0x55, cpu.a);
    TEST_ASSERT_EQUAL_HEX8(0x11, cpu.b);
}

// Test 2: Operand is A. Result should be 0 (A - A). A = 0x80.
//  S starts set and is cleared. Z starts cleared and is set. P starts
//  set and remains set. AC and CY will start cleared, should remain
//  cleared (no borrow).
//      Tests: CMP A with self; zero result; P, S clearing; Z setting.
void test_cmp_a(void)
{
    cpu.pc = 1;
    cpu.flags.c = 0;
    cpu.flags.ac = 0;
    cpu.flags.s = 1;
    cpu.flags.z = 0;
    cpu.flags.p = 1;
    cpu.a = 0x80;
    cpu.memory[0] = 0xBF; // opcode for CMP A
    op_cmp(&cpu);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL(0, cpu.flags.ac);
    TEST_ASSERT_EQUAL(0, cpu.flags.s);
    TEST_ASSERT_EQUAL(1, cpu.flags.z);
    TEST_ASSERT_EQUAL(1, cpu.flags.p);
}

// Test 3: Operand is E. A=0x51 (0101 0001b). E=0x11 (0001 0001b).
//  A is larger than operand. Result (unstored) = 0x40 (0100 0000b).
//  Z, S, P start cleared and should stay cleared. AC and CY will start
//  set and should be cleared (no borrow).
//      Tests: P setting; Z/S not arbitrarily changed; clearing AC/CY;
//        A larger than operand (no nibble or byte borrow); register operand
void test_cmp_e_noborrow(void)
{
    cpu.pc = 1;
    cpu.flags.c = 1;
    cpu.flags.ac = 1;
    cpu.flags.s = 0;
    cpu.flags.z = 0;
    cpu.flags.p = 0;
    cpu.a = 0x51;
    cpu.e = 0x11;
    cpu.memory[0] = 0xBB; // opcode for CMP E
    op_cmp(&cpu);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL(0, cpu.flags.ac);
    TEST_ASSERT_EQUAL(0, cpu.flags.s);
    TEST_ASSERT_EQUAL(0, cpu.flags.z);
    TEST_ASSERT_EQUAL(0, cpu.flags.p);
}

// Test 4: Operand is H. A=0x18 (0001 1000b). H=0x09 (0000 1001b).
//  Result (unstored) shoudl be 0x0F (000 1111b) AC borrow without
//  full borrow. CY and AC will start cleared; computation should
//  leave CY cleared but set AC. S, Z should start cleared,
//  remain cleared. P should start set, remain set.
//      Tests: AC borrow without full borrow; Unpairing of AC and CY.
void test_cmp_h_ac_not_cy(void)
{
    cpu.pc = 1;
    cpu.flags.c = 0;
    cpu.flags.ac = 0;
    cpu.flags.s = 0;
    cpu.flags.z = 0;
    cpu.flags.p = 1;
    cpu.a = 0x18;
    cpu.h = 0x09;
    cpu.memory[0] = 0xBC; // opcode for CMP H
    op_cmp(&cpu);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL(1, cpu.flags.ac);
    TEST_ASSERT_EQUAL(0, cpu.flags.s);
    TEST_ASSERT_EQUAL(0, cpu.flags.z);
    TEST_ASSERT_EQUAL(1, cpu.flags.p);
}

// Test 5: Operand is L. A=0x20 (0010 0000b). L=0x30 (0011 0000b).
//  Result (unstored) is 0xF0 (1111 0000b). CY, S, P start cleared and
//  become set. AC, Z start cleared and stay cleared.
//      Tests: Full borrow but no AC borrow; A < operand; setting
//          CY and S; unpairing of AC and CY.
void test_cmp_l_cy_not_ac(void)
{
    cpu.pc = 1;
    cpu.flags.c = 0;
    cpu.flags.ac = 0;
    cpu.flags.s = 0;
    cpu.flags.z = 0;
    cpu.flags.p = 0;
    cpu.a = 0x20;
    cpu.l = 0x30;
    cpu.memory[0] = 0xBD; // opcode for CMP L
    op_cmp(&cpu);
    TEST_ASSERT_EQUAL(1, cpu.flags.c);
    TEST_ASSERT_EQUAL(0, cpu.flags.ac);
    TEST_ASSERT_EQUAL(1, cpu.flags.s);
    TEST_ASSERT_EQUAL(0, cpu.flags.z);
    TEST_ASSERT_EQUAL(1, cpu.flags.p);
}

// Test 6: Operand is M. A=0x00 (0000 0000b). Memory = 0x01 (0000 0000b).
//  Result (unstored) is 0xFF (1111 1111b). S, C, AC start cleared, become set.
//  P starts set, stays set. Z starts set, becomes cleared.
//      Tests: Clearing of Z; both full and AC borrow; A < operand;
//          setting of S.
void test_cmp_m_cy_and_ac(void)
{
    cpu.pc = 1;
    cpu.flags.c = 0;
    cpu.flags.ac = 0;
    cpu.flags.s = 0;
    cpu.flags.z = 1;
    cpu.flags.p = 1;
    cpu.a = 0x00;
    cpu.h = 0x20;
    cpu.l = 0x00;
    cpu.memory[0x2000] = 0x01;
    cpu.memory[0] = 0xBE; // opcode for CMP M
    op_cmp(&cpu);
    TEST_ASSERT_EQUAL(1, cpu.flags.c);
    TEST_ASSERT_EQUAL(1, cpu.flags.ac);
    TEST_ASSERT_EQUAL(1, cpu.flags.s);
    TEST_ASSERT_EQUAL(0, cpu.flags.z);
    TEST_ASSERT_EQUAL(1, cpu.flags.p);
}

/*------------------------------------------------------------*/
//  ANI 8-bit immediate (second byte of instruction) is logically
//    ANDed with the contents of A. Result placed in A. Z, S, P
//    calculated from result. CY cleared. AC calculated by ORing
//    bit 3 of the accumulator and other operand.
/*------------------------------------------------------------*/

// Test 1: Imm is 0xFF. A=0x6A (0110 1010b). Result is 0x6A (A
//  unchanged). To test flag computation, flags will be initialized
//  opposite to their result value. CY, S, Z will start set and should be
//  cleared. P, AC will start cleared and should be set.
//      Tests: Identity behavior; PC behavior; computing all flags;
//        setting AC
void test_ani_identity(void)
{
    cpu.pc = 1;
    cpu.flags.c = 1;
    cpu.flags.ac = 0;
    cpu.flags.s = 1;
    cpu.flags.z = 1;
    cpu.flags.p = 0;
    cpu.a = 0x6A;
    cpu.memory[1] = 0xFF;
    op_ani(&cpu);
    TEST_ASSERT_EQUAL(2, cpu.pc);
    TEST_ASSERT_EQUAL_HEX8(0x6A, cpu.a);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL(1, cpu.flags.ac);
    TEST_ASSERT_EQUAL(0, cpu.flags.s);
    TEST_ASSERT_EQUAL(0, cpu.flags.z);
    TEST_ASSERT_EQUAL(1, cpu.flags.p);
}

// Test 2: Imm is 0x00. A=0x62 (0100 0010b). Result is 0x00.
//  Z starts cleared and becomes set. P starts set and stays set.
//  AC will start set and should be cleared. CY and S will start cleared
//  and should stay cleared.
//      Tests: Zero result; flags not being changed arbitrarily;
//        setting Z; clearing AC.
void test_ani_0(void)
{
    cpu.pc = 1;
    cpu.flags.c = 0;
    cpu.flags.ac = 1;
    cpu.flags.s = 0;
    cpu.flags.z = 0;
    cpu.flags.p = 1;
    cpu.a = 0x62;
    cpu.memory[1] = 0x00;
    op_ani(&cpu);
    TEST_ASSERT_EQUAL_HEX8(0x00, cpu.a);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL(0, cpu.flags.ac);
    TEST_ASSERT_EQUAL(0, cpu.flags.s);
    TEST_ASSERT_EQUAL(1, cpu.flags.z);
    TEST_ASSERT_EQUAL(1, cpu.flags.p);
}

// Test 3: Imm is 0x80 (0100 0000b). A=0xF0 (1111 0000b).
//  Result is 0x80 (0100 000b). P starts set and should be cleared.
//  S starts cleared and should be set. AC and Z should start and
//  stay cleared. CY will start set and should be cleared.
//    Tests: clearing P, setting S.
void test_ani_80(void)
{
    cpu.pc = 1;
    cpu.flags.c = 1;
    cpu.flags.ac = 0;
    cpu.flags.s = 0;
    cpu.flags.z = 0;
    cpu.flags.p = 1;
    cpu.a = 0xF0;
    cpu.memory[1] = 0x80;
    op_ani(&cpu);
    TEST_ASSERT_EQUAL_HEX8(0x80, cpu.a);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL(0, cpu.flags.ac);
    TEST_ASSERT_EQUAL(1, cpu.flags.s);
    TEST_ASSERT_EQUAL(0, cpu.flags.z);
    TEST_ASSERT_EQUAL(0, cpu.flags.p);
}

/*------------------------------------------------------------*/
//  ORI 8-bit immediate (second byte of instruction) is logically
//    ORed with the contents of A. Result placed in A. Z, S, P
//    calculated from result. AC and CY cleared.
/*------------------------------------------------------------*/

// Test 1: Imm is 0x00. A=0x6A (0110 1010b) and should not change.
//  To test flag computation, flags will be initialized opposite to
//  their result value. C, AC, S, Z will start set and should be cleared.
//  P will start cleared and should be set.
//    Tests: Identity behavior; PC behavior; computing all flags
void test_ori_imm0(void)
{
    cpu.pc = 1;
    cpu.flags.c = 1;
    cpu.flags.ac = 1;
    cpu.flags.s = 1;
    cpu.flags.z = 1;
    cpu.flags.p = 0;
    cpu.a = 0x6A;
    cpu.memory[1] = 0x00;
    op_ori(&cpu);
    TEST_ASSERT_EQUAL(2, cpu.pc);
    TEST_ASSERT_EQUAL_HEX8(0x6A, cpu.a);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL(0, cpu.flags.ac);
    TEST_ASSERT_EQUAL(0, cpu.flags.s);
    TEST_ASSERT_EQUAL(0, cpu.flags.z);
    TEST_ASSERT_EQUAL(1, cpu.flags.p);
}

// Test 2: Imm is 0xFF. A=0x6A (0110 1010b). Result should be 0xFF.
//  P and S start cleared, should be set. Z, CY and AC will start cleared
//  and should remain cleared.
//      Tests: Setting of P and S, edge case, no arbitrary flag changing.
void test_ori_immFF(void)
{
    cpu.pc = 1;
    cpu.flags.c = 0;
    cpu.flags.ac = 0;
    cpu.flags.s = 0;
    cpu.flags.z = 0;
    cpu.flags.p = 0;
    cpu.a = 0x6A;
    cpu.memory[1] = 0xFF;
    op_ori(&cpu);
    TEST_ASSERT_EQUAL_HEX8(0xFF, cpu.a);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL(0, cpu.flags.ac);
    TEST_ASSERT_EQUAL(1, cpu.flags.s);
    TEST_ASSERT_EQUAL(0, cpu.flags.z);
    TEST_ASSERT_EQUAL(1, cpu.flags.p);
}

// Test 3: Imm=A=0x00. Forced 0x00 result. Z will start cleared
//  and be set. P will start set and stay set. S, AC, CY will start
//  cleared and stay cleared.
//    Tests: setting Z, zero result
void test_ori_zeroresult(void)
{
    cpu.pc = 1;
    cpu.flags.c = 0;
    cpu.flags.ac = 0;
    cpu.flags.s = 0;
    cpu.flags.z = 0;
    cpu.flags.p = 1;
    cpu.a = 0x00;
    cpu.memory[1] = 0x00;
    op_ori(&cpu);
    TEST_ASSERT_EQUAL_HEX8(0x00, cpu.a);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL(0, cpu.flags.ac);
    TEST_ASSERT_EQUAL(0, cpu.flags.s);
    TEST_ASSERT_EQUAL(1, cpu.flags.z);
    TEST_ASSERT_EQUAL(1, cpu.flags.p);
}

// Test 4: Imm=0x0A (0000 1010b). A=0x50 (0101 0000b).
//  Result = 0x5A (0101 1010b). C, AC, S, Z start cleared and
//  stay cleared. P starts set and stays set.
//      Tests: bit growth
void test_ori_bitgrowth(void)
{
    cpu.pc = 1;
    cpu.flags.c = 0;
    cpu.flags.ac = 0;
    cpu.flags.s = 0;
    cpu.flags.z = 0;
    cpu.flags.p = 1;
    cpu.a = 0x50;
    cpu.memory[1] = 0x0A;
    op_ori(&cpu);
    TEST_ASSERT_EQUAL_HEX8(0x5A, cpu.a);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL(0, cpu.flags.ac);
    TEST_ASSERT_EQUAL(0, cpu.flags.s);
    TEST_ASSERT_EQUAL(0, cpu.flags.z);
    TEST_ASSERT_EQUAL(1, cpu.flags.p);
}

/*------------------------------------------------------------*/
//  XRI 8-bit immediate (second byte of instruction) is exclusively
//    ORed with the contents of A. Result placed in A. Z, S, P
//    calculated from result. CY and AC cleared.
/*------------------------------------------------------------*/

// Test 1: Imm is 0x00. A=0x6A (0110 1010b). Result is 0x6A
//  (A unchanged). To test flag computation, flags will be initialized opposite
//  to their result value.  AC, CY, Z, S will start set, be cleared. P will
//  start cleared, be set.
//      Tests: PC behavior, Identity behavior, Flag computation.
void test_xri_identity(void)
{
    cpu.pc = 1;
    cpu.flags.c = 1;
    cpu.flags.ac = 1;
    cpu.flags.s = 1;
    cpu.flags.z = 1;
    cpu.flags.p = 0;
    cpu.a = 0x6A;
    cpu.memory[1] = 0x00;
    op_xri(&cpu);
    TEST_ASSERT_EQUAL(2, cpu.pc);
    TEST_ASSERT_EQUAL_HEX8(0x6A, cpu.a);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL(0, cpu.flags.ac);
    TEST_ASSERT_EQUAL(0, cpu.flags.s);
    TEST_ASSERT_EQUAL(0, cpu.flags.z);
    TEST_ASSERT_EQUAL(1, cpu.flags.p);
}

// Test 2: Imm is 0xFF (1111 1111b). A=0x6A (0110 1010b). Result is
//  0x95 (1001, 0101b). S starts cleared, becomes set. CY, AC, Z start cleared,
//  stay cleared. P starts set, stays set.
//      Tests: A XOR 0xFF = ~A; Setting S
void test_xri_complement_acc(void)
{
    cpu.pc = 1;
    cpu.flags.c = 0;
    cpu.flags.ac = 0;
    cpu.flags.s = 0;
    cpu.flags.z = 0;
    cpu.flags.p = 1;
    cpu.a = 0x6A;
    cpu.memory[1] = 0xFF;
    op_xri(&cpu);
    TEST_ASSERT_EQUAL_HEX8(0x95, cpu.a);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL(0, cpu.flags.ac);
    TEST_ASSERT_EQUAL(1, cpu.flags.s);
    TEST_ASSERT_EQUAL(0, cpu.flags.z);
    TEST_ASSERT_EQUAL(1, cpu.flags.p);
}

// Test 3: Imm = A = 0xAA (1010 1010b). Result is 0x00.
//  Z starts cleared, becomes set. S starts set, becomes
//  cleared. AC, CY start cleared, stay cleared. P starts
//  set, stays set.
//      Tests: zero result; setting
//        Z, clearing S.
void test_xri_zeroresult(void)
{
    cpu.pc = 1;
    cpu.flags.c = 0;
    cpu.flags.ac = 0;
    cpu.flags.s = 1;
    cpu.flags.z = 0;
    cpu.flags.p = 1;
    cpu.a = 0xAA;
    cpu.memory[1] = 0xAA;
    op_xri(&cpu);
    TEST_ASSERT_EQUAL_HEX8(0x00, cpu.a);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL(0, cpu.flags.ac);
    TEST_ASSERT_EQUAL(0, cpu.flags.s);
    TEST_ASSERT_EQUAL(1, cpu.flags.z);
    TEST_ASSERT_EQUAL(1, cpu.flags.p);
}

// Test 4: Imm = 0x0F (0000 1111b). A = 0x3C (0011 1100b).
//  Result is 0x33 (0011 0011b). P starts set, stays set.
//  AC, CY, S, Z start cleared, stay cleared.
//      Tests: Arbitrary non-zero XOR
void test_xri_nonzero(void)
{
    cpu.pc = 1;
    cpu.flags.c = 0;
    cpu.flags.ac = 0;
    cpu.flags.s = 0;
    cpu.flags.z = 0;
    cpu.flags.p = 1;
    cpu.a = 0x3C;
    cpu.memory[1] = 0x0F;
    op_xri(&cpu);
    TEST_ASSERT_EQUAL_HEX8(0x33, cpu.a);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL(0, cpu.flags.ac);
    TEST_ASSERT_EQUAL(0, cpu.flags.s);
    TEST_ASSERT_EQUAL(0, cpu.flags.z);
    TEST_ASSERT_EQUAL(1, cpu.flags.p);
}

/*------------------------------------------------------------*/
//  CPI 8-bit immediate is subtracted from accumulator. Accumulator
//    remains unchanged. Flags are set based on the result of the
//    subtraction.
/*------------------------------------------------------------*/

// Test 1: Imm = A = 0x42 (0100 0010b). Result (unstored) is 0x00.
//  Z starts cleared, becomes set. AC, CY will start set and become cleared
//  (no borrow). S starts cleared, stays cleared. P starts set, stays set.
//      Tests: Zero result; no borrow; setting Z; clearing CY and AC (no borrow)
//          PC behavior; no change to A.
void test_cpi_zeroresult(void)
{
    cpu.pc = 1;
    cpu.flags.c = 1;
    cpu.flags.ac = 1;
    cpu.flags.s = 0;
    cpu.flags.z = 0;
    cpu.flags.p = 1;
    cpu.a = 0x42;
    cpu.memory[1] = 0x42;
    op_cpi(&cpu);
    TEST_ASSERT_EQUAL(2, cpu.pc);
    TEST_ASSERT_EQUAL_HEX8(0x42, cpu.a);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL(0, cpu.flags.ac);
    TEST_ASSERT_EQUAL(0, cpu.flags.s);
    TEST_ASSERT_EQUAL(1, cpu.flags.z);
    TEST_ASSERT_EQUAL(1, cpu.flags.p);
}

// Test 2: Imm=0x09 (0000 1000b). A=0x18 (0001 1001b). Result (unstored) is 0x0F
// (0000 1111b).
//  CY, S, Z start cleared, stay cleared. AC starts cleared, becomes set (borrow
//  in low nibble). P will also start cleared, become set.
//      Tests: AC borrow without full borrow; setting P
void test_cpi_ac_no_cy(void)
{
    cpu.pc = 1;
    cpu.flags.c = 0;
    cpu.flags.ac = 0;
    cpu.flags.s = 0;
    cpu.flags.z = 0;
    cpu.flags.p = 0;
    cpu.a = 0x18;
    cpu.memory[1] = 0x09;
    op_cpi(&cpu);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL(1, cpu.flags.ac);
    TEST_ASSERT_EQUAL(0, cpu.flags.s);
    TEST_ASSERT_EQUAL(0, cpu.flags.z);
    TEST_ASSERT_EQUAL(1, cpu.flags.p);
}

// Test 3: Imm=0x30 (0011 0010b). A=0x20 (0010 0000). Result (unstored) is 0xF0
// (1111 0000b).
//  AC, Z start cleared, stay cleared. P, CY and S start cleared, become set
//  (full borrow).
//      Tests: Full borrow without AC borrow; setting S; no arbitrary flag
//      changes, setting P
//          and CY.
void test_cpi_cy_no_ac(void)
{
    cpu.pc = 1;
    cpu.flags.c = 0;
    cpu.flags.ac = 0;
    cpu.flags.s = 0;
    cpu.flags.z = 0;
    cpu.flags.p = 0;
    cpu.a = 0x20;
    cpu.memory[1] = 0x30;
    op_cpi(&cpu);
    TEST_ASSERT_EQUAL(1, cpu.flags.c);
    TEST_ASSERT_EQUAL(0, cpu.flags.ac);
    TEST_ASSERT_EQUAL(1, cpu.flags.s);
    TEST_ASSERT_EQUAL(0, cpu.flags.z);
    TEST_ASSERT_EQUAL(1, cpu.flags.p);
}

// Test 4: Imm=0x01 (0000 0001b). A=0x00 (0000 0000b). Z starts set, becomes
// cleared.
//  S, CY, AC start cleared, become set. P starts set, stays set.
//      Tests: clearing Z, setting S, CY, AC; full borrow and AC borrow both.
void test_cpi_cy_and_ac(void)
{
    cpu.pc = 1;
    cpu.flags.c = 0;
    cpu.flags.ac = 0;
    cpu.flags.s = 0;
    cpu.flags.z = 1;
    cpu.flags.p = 1;
    cpu.a = 0x00;
    cpu.memory[1] = 0x01;
    op_cpi(&cpu);
    TEST_ASSERT_EQUAL(1, cpu.flags.c);
    TEST_ASSERT_EQUAL(1, cpu.flags.ac);
    TEST_ASSERT_EQUAL(1, cpu.flags.s);
    TEST_ASSERT_EQUAL(0, cpu.flags.z);
    TEST_ASSERT_EQUAL(1, cpu.flags.p);
}

// Test 5: Imm=0x10 (0001 0000b). A=0x50 (0101 0000b). Result (unstored) is
//  0x40 (0100 0000b). CY, AC, S start cleared, stay cleared. Z starts cleared,
//  stays cleared. P starts set, becomes cleared.
//      Tests: clearing P; no borrow with nonzero result
void test_cpi_nonzero(void)
{
    cpu.pc = 1;
    cpu.flags.c = 0;
    cpu.flags.ac = 0;
    cpu.flags.s = 0;
    cpu.flags.z = 0;
    cpu.flags.p = 1;
    cpu.a = 0x50;
    cpu.memory[1] = 0x10;
    op_cpi(&cpu);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL(0, cpu.flags.ac);
    TEST_ASSERT_EQUAL(0, cpu.flags.s);
    TEST_ASSERT_EQUAL(0, cpu.flags.z);
    TEST_ASSERT_EQUAL(0, cpu.flags.p);
}

/*------------------------------------------------------------*/
// DAA
// The eight-bit number in the accumulator is adjusted
// to form two four-bit binary-coded-decimal digits via
// two-step process
// 1. if least significant 4 bits > 9 or AC flag is set, add 6 to
//  lower 4 bits of accumulator
// 2. if most significant 4 bits > 9 or if C flag is set,
//  add 6 to higher 4 bits of accumulator
// All flags affected.
/*------------------------------------------------------------*/

// Test 1: The example in the Programmer's Manual (p. 16). AC, CY cleared.
//  A = 0x9B (1001 1011b).  Result should be 0x01 (0000 0001b), with
//  AC and CY both set.  S should start set and become cleared. Z, P should
//  start and stay cleared. Will also use this test to show PC is not changing
//  as a result of this opcode.
//      Tests: Full adjustment (both AC and CY); PC unchanging; clearing S.
void test_daa_full_adjustment(void)
{
    cpu.pc = 1;
    cpu.flags.c = 0;
    cpu.flags.ac = 0;
    cpu.flags.s = 1;
    cpu.flags.z = 0;
    cpu.flags.p = 0;
    cpu.a = 0x9B;
    op_daa(&cpu);
    TEST_ASSERT_EQUAL(1, cpu.pc);
    TEST_ASSERT_EQUAL_HEX8(0x01, cpu.a);
    TEST_ASSERT_EQUAL(1, cpu.flags.c);
    TEST_ASSERT_EQUAL(1, cpu.flags.ac);
    TEST_ASSERT_EQUAL(0, cpu.flags.s);
    TEST_ASSERT_EQUAL(0, cpu.flags.z);
    TEST_ASSERT_EQUAL(0, cpu.flags.p);
}

// Test 2: No adjustment case. A=0x45 (0100 0101b). Result is 0x45 (no change to
// A).
//  AC, CY, S, P, Z start and stay cleared.
//      Tests: no adjustment
void test_daa_no_adjustment(void)
{
    cpu.flags.c = 0;
    cpu.flags.ac = 0;
    cpu.flags.s = 0;
    cpu.flags.z = 0;
    cpu.flags.p = 0;
    cpu.a = 0x45;
    op_daa(&cpu);
    TEST_ASSERT_EQUAL_HEX8(0x45, cpu.a);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL(0, cpu.flags.ac);
    TEST_ASSERT_EQUAL(0, cpu.flags.s);
    TEST_ASSERT_EQUAL(0, cpu.flags.z);
    TEST_ASSERT_EQUAL(0, cpu.flags.p);
}

// Test 3: Low nibble adjust only. Initial operation modeled: 0x09 + 0x09 =
// 0x12.
//  A=0x12 (0001 0010b). Result is 0x18 (0001 1000b) ("Decimal" representation
//  of 9+9). AC starts set (from addition) and stays becomes cleared (no borrow
//  or carry). CY, Z, S start cleared, stay cleared. P starts set, stays set.
void test_daa_low_adjustment(void)
{
    cpu.flags.c = 0;
    cpu.flags.ac = 1;
    cpu.flags.s = 0;
    cpu.flags.z = 0;
    cpu.flags.p = 1;
    cpu.a = 0x12;
    op_daa(&cpu);
    TEST_ASSERT_EQUAL_HEX8(0x18, cpu.a);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL(0, cpu.flags.ac);
    TEST_ASSERT_EQUAL(0, cpu.flags.s);
    TEST_ASSERT_EQUAL(0, cpu.flags.z);
    TEST_ASSERT_EQUAL(1, cpu.flags.p);
}

// Test 4: Low nibble <= 9, but AC=1. A=0x10 (0001 0000b). Result is 0x16 (0001
// 0110b).
//  AC starts  set, becomes cleared. CY starts and stays cleared. Not going to
//  test the other flags as their behavior mirrors other tests.
//      Tests: Adjustment based only on original AC state
void test_daa_ac_adjust(void)
{
    cpu.flags.c = 0;
    cpu.flags.ac = 1;
    cpu.a = 0x10;
    op_daa(&cpu);
    TEST_ASSERT_EQUAL_HEX8(0x16, cpu.a);
    TEST_ASSERT_EQUAL(0, cpu.flags.c);
    TEST_ASSERT_EQUAL(0, cpu.flags.ac);
}

// Test 5: High nibble adjust only. A=0xA0 (1010 0000b). AC and CY start
// cleared.
//  Result = 0x00 (0000 0000b). CY becomes set. AC stays cleared. Z starts
//  cleared and becomes set (zero result). S starts set and becomes cleared. P
//  will not be tested.
//      Tests: High nibble adjustment only; Setting CY; Zero result; Setting Z;
//      Clearing S.
void test_daa_high_adjustment(void)
{
    cpu.flags.c = 0;
    cpu.flags.ac = 0;
    cpu.flags.s = 1;
    cpu.flags.z = 0;
    cpu.a = 0xA0;
    op_daa(&cpu);
    TEST_ASSERT_EQUAL_HEX8(0x00, cpu.a);
    TEST_ASSERT_EQUAL(1, cpu.flags.c);
    TEST_ASSERT_EQUAL(0, cpu.flags.ac);
    TEST_ASSERT_EQUAL(0, cpu.flags.s);
    TEST_ASSERT_EQUAL(1, cpu.flags.z);
}

// Test 6: Carry-driven high adjust. A=0x32 (0011 0010b). AC cleared, CY set.
//  Result should be 0x92. CY still set after, AC still cleared after.  No other
//  flags will be tested.
//      Tests: Adjustment driven only by CY.
void test_daa_cy_high_adjust(void)
{
    cpu.flags.c = 1;
    cpu.flags.ac = 0;
    cpu.a = 0x32;
    op_daa(&cpu);
    TEST_ASSERT_EQUAL_HEX8(0x92, cpu.a);
    TEST_ASSERT_EQUAL(1, cpu.flags.c);
    TEST_ASSERT_EQUAL(0, cpu.flags.ac);
}

// NOLINTEND(readability-magic-numbers)
/*------------------------------------------------------------*/
// MAIN
/*------------------------------------------------------------*/

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_stc);

    RUN_TEST(test_cmc_carry0);
    RUN_TEST(test_cmc_carry1);

    RUN_TEST(test_cma_00);
    RUN_TEST(test_cma_FF);
    RUN_TEST(test_cma_51);

    RUN_TEST(test_rlc_F2);
    RUN_TEST(test_rlc_6B);

    RUN_TEST(test_rrc_F2);
    RUN_TEST(test_rlc_6B);

    RUN_TEST(test_ral_B5);
    RUN_TEST(test_ral_6A);

    RUN_TEST(test_rar_6A);
    RUN_TEST(test_rar_D5);

    RUN_TEST(test_ana_acc_1);
    RUN_TEST(test_ana_acc_1);
    RUN_TEST(test_ana_b_zero_result);
    RUN_TEST(test_ana_c_nonzero_result);
    RUN_TEST(test_ana_m_ac_cleared);

    RUN_TEST(test_xra_acc);
    RUN_TEST(test_xra_b0);
    RUN_TEST(test_xra_c_zero_result);
    RUN_TEST(test_xra_d_msb0);
    RUN_TEST(test_xra_m_msb1);

    RUN_TEST(test_ora_acc);
    RUN_TEST(test_ora_b0);
    RUN_TEST(test_ora_c_zeroresult);
    RUN_TEST(test_ora_h_nonoverlapping);
    RUN_TEST(test_ora_m_msb1);

    RUN_TEST(test_cmp_b);
    RUN_TEST(test_cmp_a);
    RUN_TEST(test_cmp_e_noborrow);
    RUN_TEST(test_cmp_h_ac_not_cy);
    RUN_TEST(test_cmp_l_cy_not_ac);
    RUN_TEST(test_cmp_m_cy_and_ac);

    RUN_TEST(test_ani_identity);
    RUN_TEST(test_ani_0);
    RUN_TEST(test_ani_80);

    RUN_TEST(test_ori_imm0);
    RUN_TEST(test_ori_immFF);
    RUN_TEST(test_ori_zeroresult);
    RUN_TEST(test_ori_bitgrowth);

    RUN_TEST(test_xri_identity);
    RUN_TEST(test_xri_complement_acc);
    RUN_TEST(test_xri_zeroresult);
    RUN_TEST(test_xri_nonzero);

    RUN_TEST(test_cpi_zeroresult);
    RUN_TEST(test_cpi_ac_no_cy);
    RUN_TEST(test_cpi_cy_no_ac);
    RUN_TEST(test_cpi_cy_and_ac);
    RUN_TEST(test_cpi_nonzero);

    RUN_TEST(test_daa_full_adjustment);
    RUN_TEST(test_daa_no_adjustment);
    RUN_TEST(test_daa_low_adjustment);
    RUN_TEST(test_daa_ac_adjust);
    RUN_TEST(test_daa_high_adjustment);
    RUN_TEST(test_daa_cy_high_adjust);

    return UNITY_END();
}
