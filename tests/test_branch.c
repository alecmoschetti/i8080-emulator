#include "cpu.h" // Need this to set and check state
#include "branch.h"
#include "unity.h"

#include <stdlib.h>
#include <string.h>

#ifndef BRANCH_H
#error "ERROR! branch.h was not included!"
#endif

#define TOTAL_MEM 0x10000

// NOLINTBEGIN(readability-function-size, readability-magic-numbers)

static struct CPUState cpu;

// Include anything you'd like to run before each test
void setUp()
{
    static int initialized = 0;

    if (!initialized)
    {
        build_opcode_table();
        initialized = 1;
    }
    
    // set the cpu fields to zero
    memset(&cpu, 0, sizeof(cpu));
    cpu.memory = (uint8_t *)malloc(TOTAL_MEM);
    // allocates memory for cpu and zero's the state.
    memset(cpu.memory, 0, TOTAL_MEM);
}

// Include anything you'd like to run after each test
void tearDown()
{
    // Free the previous memory so we start with a fresh state on next setUp()
    free(cpu.memory);
}

// End set up, tear down, and helper functions

void test_ret_unconditional(void)
{
    cpu.pc = 0x0100;
    cpu.sp = 0x2000;

    // Set RE opcode
    cpu.memory[cpu.pc] = 0xC9;

    // Return address on the stack
    cpu.memory[cpu.sp] = 0x34;
    cpu.memory[cpu.sp + 1] = 0x12;

    emulate(&cpu);

    TEST_ASSERT_EQUAL_HEX16(0x1234, cpu.pc);
    TEST_ASSERT_EQUAL_HEX16(0x2002, cpu.sp);
}

void test_rz_should_return_when_zero_set(void)
{
    cpu.pc = 0x0100;
    cpu.sp = 0x2000;

    // Set RZ opcode
    cpu.memory[cpu.pc] = 0xC8;

    // Set Flag
    cpu.flags.z = 1;

    // Return address on the stack
    cpu.memory[cpu.sp] = 0x78;
    cpu.memory[cpu.sp + 1] = 0x56;

    emulate(&cpu);

    TEST_ASSERT_EQUAL_HEX16(0x5678, cpu.pc);
    TEST_ASSERT_EQUAL_HEX16(0x2002, cpu.sp);
}

void test_rz_should_not_return_when_zero_clear(void)
{
    cpu.pc = 0x0100;
    cpu.sp = 0x2000;

    // Set RZ opcode
    cpu.memory[cpu.pc] = 0xC8;

    // Set Flag
    cpu.flags.z = 0;

    emulate(&cpu);

    TEST_ASSERT_EQUAL_HEX16(0x0101, cpu.pc);
    TEST_ASSERT_EQUAL_HEX16(0x2000, cpu.sp);
}

// Starts unity and runs the tests
int main(void)
{
    UNITY_BEGIN();
    
    RUN_TEST(test_ret_unconditional);
    RUN_TEST(test_rz_should_return_when_zero_set);
    RUN_TEST(test_rz_should_not_return_when_zero_clear);

    return UNITY_END();
}

// NOLINTEND(readability-function-size, readability-magic-numbers)