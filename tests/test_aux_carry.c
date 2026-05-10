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
// Testing values that should cause an auxiliary carry when added
// Expecting aux_carry_add to return True
void test_aux_carry_add(void)
{
    // Test data
    uint8_t first_operands[] = {0x8F, 0x07, 0x08};
    uint8_t second_operands[] = {0x01, 0x0C, 0x08};
    int array_len = sizeof(first_operands) / sizeof(first_operands[0]);
    for (int i = 0; i < array_len; i++)
    {
        bool result = aux_carry_add(first_operands[i], second_operands[i]);
        TEST_ASSERT_TRUE(result);
    }
}

// Testing values that should not cause an auxiliary carry when added
// Expecting aux_carry_add to return False
void test_no_aux_carry_add(void)
{
    // Test data
    uint8_t first_operands[] = {0x01, 0x05, 0x01};
    uint8_t second_operands[] = {0x06, 0x0A, 0x03};
    int array_len = sizeof(first_operands) / sizeof(first_operands[0]);
    for (int i = 0; i < array_len; i++)
    {
        bool result = aux_carry_add(first_operands[i], second_operands[i]);
        TEST_ASSERT_FALSE(result);
    }
}

// Testing values that should cause an auxiliary carry when added, including the
// current carry flag value
// Expecting aux_carry_adc to return True
void test_aux_carry_adc(void)
{
    // Test data
    uint8_t first_operands[] = {0x0F, 0x07, 0x05};
    uint8_t second_operands[] = {0x01, 0x0C, 0x0A};
    uint8_t carry_bit[] = {1, 0, 1};
    int array_len = sizeof(first_operands) / sizeof(first_operands[0]);
    for (int i = 0; i < array_len; i++)
    {
        bool result =
            aux_carry_adc(first_operands[i], second_operands[i], carry_bit[i]);
        TEST_ASSERT_TRUE(result);
    }
}

// Testing values that should not cause an auxiliary carry when added,
// including the current carry flag value
// Expecting aux_carry_adc to return False
void test_no_aux_carry_adc(void)
{
    // Test data
    uint8_t first_operands[] = {0x08, 0x05, 0x00};
    uint8_t second_operands[] = {0x04, 0x0A, 0x00};
    uint8_t carry_bit[] = {1, 0, 1};
    int array_len = sizeof(first_operands) / sizeof(first_operands[0]);
    for (int i = 0; i < array_len; i++)
    {
        bool result =
            aux_carry_adc(first_operands[i], second_operands[i], carry_bit[i]);
        TEST_ASSERT_FALSE(result);
    }
}
// NOLINTEND(readability-magic-numbers)

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_aux_carry_add);
    RUN_TEST(test_no_aux_carry_add);
    RUN_TEST(test_aux_carry_adc);
    RUN_TEST(test_no_aux_carry_adc);

    return UNITY_END();
}
