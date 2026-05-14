#include "types.h"
#include "cpu.h"
#include "mem.h"
#include "unity.h"

#include <stdlib.h>
#include <string.h>

static struct CPUState cpu;

// Set up, tear down, and helper functions for staging ////////////////////////
// NOLINTBEGIN(readability-magic-numbers)

long mem_load_test_bin(struct CPUState *cpu)
{
    // CPUDIAG_BIN_PATH is a compile time constant defined
    // in the CMakeLists.txt via the target_compile_definitions() function
    FILE *fp = fopen(CPUDIAG_BIN_PATH, "rb");
    if (!fp)
    {
        printf("ERROR: COULD NOT OPEN CPUDIAG BIN\n");
        return -1;
    }

    fseek(fp, 0L, SEEK_END);
    long file_size = ftell(fp);

    if (file_size < 0)
    {
        perror("ftell");
        fclose(fp);
        return -1;
    }

    if (file_size > ((long)(TOTAL_MEM - 0x0100)))
    {
        printf("ERROR: CPUDIAG BIN TOO BIG\n");
        fclose(fp);
        return -1;
    }

    fseek(fp, 0L, SEEK_SET);

    if ((fread(cpu->memory + 0x0100, file_size, 1, fp)) != 1)
    {
        perror("fread");
        fclose(fp);
        return -1;
    }

    fclose(fp);
    return file_size;
}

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

void test_cpudiag(void)
{
    long rc = mem_load_test_bin(&cpu);
    if (rc < 0)
    {
        TEST_FAIL_MESSAGE("Failed to load the cpudiag test binary!!!");
    }

    cpu.pc = 0x0100;
    while (cpu.pc != 0x0000)
    {
        emulate(&cpu);
    }

    TEST_ASSERT_TRUE(get_is_cpudiag_passed());
}

// NOLINTEND(readability-magic-numbers)
// End unit test functions ////////////////////////////////////////////////////

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_cpudiag);

    return UNITY_END();
}
