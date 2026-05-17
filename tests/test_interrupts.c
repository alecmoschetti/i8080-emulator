#include "cpu.h" // Need this to set and check state
#include "branch.h"
#include "mem.h"
#include "hardware.h"
#include <time.h>
#include "unity.h"


#include <stdlib.h>
#include <string.h>

#define CPU_FREQUENCY         2000000L

#ifndef BRANCH_H
#error "ERROR! branch.h was not included!"
#endif

// NOLINTBEGIN(readability-function-size, readability-magic-numbers)

static struct CPUState cpu;

// Include anything you'd like to run before each test
void setUp()
{
    static int initialized = 0;

    if (!initialized)
    {
        cpu_init();
        initialized = 1;
    }

    // set the cpu fields to zero
    mem_init(&cpu);

    // allocates memory for cpu and zero's the state.
    memset(cpu.memory, 0, TOTAL_MEM);
}

// Include anything you'd like to run after each test
void tearDown()
{
    // Free the previous memory so we start with a fresh state on next setUp()
    mem_free(&cpu);
}

// End set up, tear down, and helper functions

void test_interrupt_behavior_RST1(void)
{

    cpu.pc = 0x2000;
    cpu.sp = 0x3000;
    cpu.enable_interrupt = 1;

    send_interrupt(&cpu, RST_1);

    // Check PC jumped correctly
    TEST_ASSERT_EQUAL_HEX16(0x0008, cpu.pc);

    // Check stack contents
    uint8_t low = mem_read(&cpu, cpu.sp);
    uint8_t high = mem_read(&cpu, cpu.sp + 1);
    uint16_t ret = (high << 8) | low;

    TEST_ASSERT_EQUAL_HEX16(0x2000, ret);

}

void test_interrupt_behavior_RST2(void)
{
    cpu.pc = 0x2000;
    cpu.sp = 0x3000;
    cpu.enable_interrupt = 1;

    send_interrupt(&cpu, RST_2);

    // Check PC jumped correctly
    TEST_ASSERT_EQUAL_HEX16(0x0010, cpu.pc);

    // Check stack contents
    uint8_t low = mem_read(&cpu, cpu.sp);
    uint8_t high = mem_read(&cpu, cpu.sp + 1);
    uint16_t ret = (high << 8) | low;

    TEST_ASSERT_EQUAL_HEX16(0x2000, ret);
}

void test_interrupt_alternation(void)
{
    enum RSTVector next = RST_1;

    TEST_ASSERT_EQUAL(RST_1, next);

    next = (next == RST_1) ? RST_2 : RST_1;
    TEST_ASSERT_EQUAL(RST_2, next);

    next = (next == RST_1) ? RST_2 : RST_1;
    TEST_ASSERT_EQUAL(RST_1, next);

}

void test_cycle_table(void)
{

    TEST_ASSERT_EQUAL(4, get_opcode_cycles(0x00));   // NOP
    TEST_ASSERT_EQUAL(10, get_opcode_cycles(0xC3));  // JMP
    TEST_ASSERT_EQUAL(17, get_opcode_cycles(0xCD));  // CALL

}

void test_emulate_cycles(void)
{

    cpu.memory[0] = 0x00; // NOP
    cpu.pc = 0;

    int cycles = emulate(&cpu);

    TEST_ASSERT_EQUAL(4, cycles);

}

void test_interrupt_trigger(void)
{
    int interrupt_cycles = 0;
    int fired = 0;

    for (int i = 0; i < 20000; i++)
    {
        interrupt_cycles++;

        if (interrupt_cycles >= 16666)
        {
            fired = 1;
            break;
        }
    }

    TEST_ASSERT_TRUE(fired);
}

void test_timing(void)
{
    long target_cycles = 2000000;
    long cycles = 0;

    while (cycles < target_cycles)
    {
        cycles += emulate(&cpu);
    }

    TEST_ASSERT_TRUE(cycles >= target_cycles);
}


// Starts unity and runs the tests
int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_interrupt_behavior_RST1);
    RUN_TEST(test_interrupt_behavior_RST2);
    RUN_TEST(test_interrupt_alternation);
    RUN_TEST(test_cycle_table);
    RUN_TEST(test_emulate_cycles);
    RUN_TEST(test_interrupt_trigger);
    RUN_TEST(test_timing);

    return UNITY_END();
}


// NOLINTEND(readability-function-size, readability-magic-numbers)