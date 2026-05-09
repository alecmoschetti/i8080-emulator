#include "types.h"
#include "mem.h"
#include "control.h"
#include "unity.h"

#include <stdlib.h>
#include <string.h>

#ifndef CTRL_H
#error "ERROR! control.h was not included!"
#endif

#define OP_NOP 0x00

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
    cpu.memory[0] = OP_NOP;
    cpu.pc = 0;
}

// NOLINTEND(readability-magic-numbers)
// End unit test functions ////////////////////////////////////////////////////

int main(void)
{
    UNITY_BEGIN();

    // NOP TESTS //////////////////////////////////////////////////////////////
    RUN_TEST(test_nop);

    // HLT TESTS //////////////////////////////////////////////////////////////

    return UNITY_END();
}
