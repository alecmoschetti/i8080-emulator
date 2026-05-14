#include "types.h"
#include "cpu.h"
#include "mem.h"
#include "hardware.h"
#include "unity.h"

#include <stdlib.h>
#include <string.h>

#ifndef HARDWARE_H
#error "ERROR! hardware.h was not included!"
#endif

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

void test_interrupt(void)
{
}


// NOLINTEND(readability-magic-numbers)
// End unit test functions ////////////////////////////////////////////////////

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_interrupt);

    return UNITY_END();
}
