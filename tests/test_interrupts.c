#include "cpu.h" // Need this to set and check state
#include "branch.h"
#include "mem.h"
#include "hardware.h"
#include "timing.h"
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

    double start = get_time();
    long cycles = 0;

    double loop_start = get_time();

    while (cycles < target_cycles)
    {
        int step_cycles = emulate(&cpu);
        cycles += step_cycles;

        // Simulate throttle (same as main loop)
        double expected_time = (double)cycles / CPU_FREQUENCY;
        double actual_time = get_time() - loop_start;

        if (expected_time > actual_time)
        {
            double sleep_time = expected_time - actual_time;

            struct timespec ts;
            ts.tv_sec = (time_t)sleep_time;
            ts.tv_nsec = (long)((sleep_time - (double)ts.tv_sec) * 1e9);

            nanosleep(&ts, NULL);
        }
    }

    double elapsed = get_time() - start;

    TEST_ASSERT_TRUE(elapsed > 0.9 && elapsed < 1.1);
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