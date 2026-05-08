#include "types.h"
#include "cpu.h"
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
    TEST_ASSERT_EQUAL(0x6A, cpu.a);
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
    TEST_ASSERT_EQUAL(0x00, cpu.a);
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
    TEST_ASSERT_EQUAL(0x5A, cpu.a);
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
    TEST_ASSERT_EQUAL(0x81, cpu.a);
}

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

    return UNITY_END();
}