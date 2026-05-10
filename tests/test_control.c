#include "types.h"
#include "cpu.h"
#include "mem.h"
#include "control.h"
#include "unity.h"

#include <stdlib.h>
#include <string.h>

#ifndef CTRL_H
#error "ERROR! control.h was not included!"
#endif

#define OP_NOP   0x00
#define OP_HLT   0x76
#define OP_PUSHD 0xD5

static struct CPUState cpu;

// Set up, tear down, and helper functions for staging ////////////////////////
// NOLINTBEGIN(readability-magic-numbers)

void setUp()
{
    // set the cpu fields to zero
    memset(&cpu, 0, sizeof(cpu));
    cpu.memory = (uint8_t *)malloc(TOTAL_MEM);
    // allocates memory for cpu and zero's the state.
    memset(cpu.memory, 0, TOTAL_MEM);
}

void tearDown()
{
    // Free the previous memory so we start with a fresh state on next setUp()
    free(cpu.memory);
}

// End set up, tear down, and helper functions ////////////////////////////////

// Unit test functions below here /////////////////////////////////////////////

void test_nop(void)
{
    // Adding a power of 2 to RAM_START just to play with other addresses
    uint16_t initial_pc = RAM_START + (1U << 6);
    uint8_t initial_a = 0xAA;
    uint8_t initial_b = 0xBB;
    uint8_t initial_c = 0xCC;
    uint8_t initial_d = 0xDD;
    uint8_t initial_e = 0xEE;
    uint8_t initial_h = 0xFF;
    uint8_t initial_l = 0x88;
    uint8_t expected_stack[] = {0xCA, 0xFE, 0xD0, 0x0D};
    uint8_t num_tests = sizeof(expected_stack) / sizeof(expected_stack[0]);

    cpu.pc = initial_pc;
    cpu.a = initial_a;
    cpu.b = initial_b;
    cpu.c = initial_c;
    cpu.d = initial_d;
    cpu.e = initial_e;
    cpu.h = initial_h;
    cpu.l = initial_l;
    cpu.flags.s = 1;
    cpu.flags.z = 1;
    cpu.flags.ac = 1;
    cpu.flags.p = 1;
    cpu.flags.c = 1;

    mem_write(&cpu, initial_pc, OP_NOP);
    for (uint8_t i = 0; i < num_tests; i++)
    {
        mem_write(&cpu, initial_pc + i + 1, expected_stack[i]);
    }

    emulate(&cpu);

    TEST_ASSERT_EQUAL_HEX16(initial_pc + 1, cpu.pc); // OP_NOP advanced PC by 1
    // NO OTHER CPU STATE CHANGES!!!!(๑•̀ᗝ•́)૭
    TEST_ASSERT_EQUAL_HEX8(initial_a, cpu.a);
    TEST_ASSERT_EQUAL_HEX8(initial_b, cpu.b);
    TEST_ASSERT_EQUAL_HEX8(initial_c, cpu.c);
    TEST_ASSERT_EQUAL_HEX8(initial_d, cpu.d);
    TEST_ASSERT_EQUAL_HEX8(initial_e, cpu.e);
    TEST_ASSERT_EQUAL_HEX8(initial_h, cpu.h);
    TEST_ASSERT_EQUAL_HEX8(initial_l, cpu.l);
    TEST_ASSERT_EQUAL(1, cpu.flags.s);
    TEST_ASSERT_EQUAL(1, cpu.flags.z);
    TEST_ASSERT_EQUAL(1, cpu.flags.ac);
    TEST_ASSERT_EQUAL(1, cpu.flags.p);
    TEST_ASSERT_EQUAL(1, cpu.flags.c);

    for (uint8_t i = 0; i < num_tests; i++)
    {
        TEST_ASSERT_EQUAL_HEX8(expected_stack[i], mem_read(&cpu, cpu.pc + i));
    }

    TEST_ASSERT_FALSE(cpu.halted);
}

void test_hlt(void)
{
    uint16_t initial_pc = RAM_START + (1U << 8);
    uint16_t initial_sp = cpu.sp;
    uint8_t initial_d = 0xDD;
    uint8_t initial_e = 0xEE;

    cpu.pc = initial_pc;
    cpu.d = initial_d;
    cpu.e = initial_e;

    mem_write(&cpu, cpu.pc, OP_HLT);
    // An opcode that we don't want run
    mem_write(&cpu, cpu.pc + 1, OP_PUSHD);

    while (!cpu.halted)
    {
        emulate(&cpu);
    }

    TEST_ASSERT_EQUAL(1, cpu.halted); // Self-evident since we made it here
    // The push operation did not run
    TEST_ASSERT_EQUAL_HEX16(initial_pc + 1, cpu.pc);
    TEST_ASSERT_EQUAL_HEX16(initial_sp, cpu.sp); // SP is same since no PUSH
}

// NOLINTEND(readability-magic-numbers)
// End unit test functions ////////////////////////////////////////////////////

int main(void)
{
    UNITY_BEGIN();

    // NOP TESTS //////////////////////////////////////////////////////////////
    RUN_TEST(test_nop);

    // HLT TESTS //////////////////////////////////////////////////////////////
    RUN_TEST(test_hlt);

    return UNITY_END();
}
