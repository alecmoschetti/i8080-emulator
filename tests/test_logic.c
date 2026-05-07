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

    return UNITY_END();
}