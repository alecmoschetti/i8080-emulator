#include "cpu.h"
#include "unity.h"

// needed to allow the build to work on windows.
#ifdef noreturn
#undef noreturn
#endif


#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

void setUp()
{
}

void tearDown()
{
}

// NOLINTBEGIN(readability-magic-numbers)
void test_parity_even(void)
{
    // Declare an array of even parity numbers for testing
    // Note that these are decimal numbers, but their number of 1 bits is even
    // Note that 0 is considered to be even parity
    uint16_t even_parity_nums[] = {0, 3, 15, 150};
    int array_len = sizeof(even_parity_nums) / sizeof(even_parity_nums[0]);
    for (int i = 0; i < array_len; i++)
    {
        TEST_ASSERT_TRUE(parity(even_parity_nums[i]));
    }
}

void test_parity_odd(void)
{
    // Declare an array of decimal numbers that have an odd number of 1 bits
    // in binary
    uint16_t odd_parity_nums[] = {1, 11, 31, 127};
    int array_len = sizeof(odd_parity_nums) / sizeof(odd_parity_nums[0]);
    for (int i = 0; i < array_len; i++)
    {
        TEST_ASSERT_FALSE(parity(odd_parity_nums[i]));
    }
}
// NOLINTEND(readability-magic-numbers)

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_parity_even);
    RUN_TEST(test_parity_odd);

    return UNITY_END();
}
