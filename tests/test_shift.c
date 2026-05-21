#include "hardware.h"
#include "types.h"
#include "unity.h"

#include <string.h>

static struct Hardware hw;

void setUp()
{
    memset(&hw, 0, sizeof(hw));
}

void tearDown()
{
}

// ----------------------------------------
// Tests
// ----------------------------------------

// NOLINTBEGIN(readability-magic-numbers)
// Put a value in, take it back out with no offset - should be the same.
void test_shift_basic(void)
{
    shift_write(&hw, 0xAA);
    shift_set_offset(&hw, 0);

    uint8_t result = shift_read(&hw);

    TEST_ASSERT_EQUAL_HEX8(0xAA, result);
}

// Put a value in, put another value in, read with no offset - should be the
// second value.
void test_shift_two_writes(void)
{
    shift_write(&hw, 0xAA);
    shift_write(&hw, 0xBB);

    shift_set_offset(&hw, 0);

    uint8_t result = shift_read(&hw);

    TEST_ASSERT_EQUAL_HEX8(0xBB, result);
}

// Load two values, return result with offset = 4. Should shift halfway into the
// first value.
void test_shift_offset(void)
{
    shift_write(&hw, 0xAA);
    shift_write(&hw, 0xBB);

    shift_set_offset(&hw, 4);

    uint8_t result = shift_read(&hw);

    TEST_ASSERT_EQUAL_HEX8(0xBA, result);
}

// Load two values, return result with offset = 7 (max). Should keep 7 bits of
// first value, 1 bit of second.
void test_shift_offset_max(void)
{
    shift_write(&hw, 0xAA);
    shift_write(&hw, 0xBB);

    shift_set_offset(&hw, 7);

    uint8_t result = shift_read(&hw);

    TEST_ASSERT_EQUAL_HEX8(0xD5, result);
}

// Make sure masking is being performed correctly. 0xFF should become 0x07 after
// mask.
void test_shift_offset_masking(void)
{
    shift_set_offset(&hw, 0xFF);

    TEST_ASSERT_EQUAL(0x07, hw.shift.offset);
}

// Check that the combined 16 bit register is made up of the first byte written
// => low and second byte written => high
void test_shift_register_pipeline(void)
{
    shift_write(&hw, 0x11);
    shift_write(&hw, 0x22);

    uint16_t combined = (0x22 << 8) | 0x11;

    TEST_ASSERT_EQUAL_HEX16(combined, hw.shift.value);
}

// Make sure repeated writes continue to perform correctly. After three writes,
// the third should be the one that gets pulled with 0 offset.
void test_shift_multiple_writes(void)
{
    shift_write(&hw, 0x11);
    shift_write(&hw, 0x22);
    shift_write(&hw, 0x33);

    shift_set_offset(&hw, 0);

    uint8_t result = shift_read(&hw);

    TEST_ASSERT_EQUAL_HEX8(0x33, result);
}

// Test the initial state (should have been initialized to 0)
void test_shift_initial_state(void)
{
    uint8_t result = shift_read(&hw);

    TEST_ASSERT_EQUAL_HEX8(0x00, result);
}

// Tests the integration with the IO implementation
void test_shift_via_io(void)
{
    struct Cabinet cab = {0};

    build_io_tables(&cab.hardware);

    // OUT 4 → write data
    cab.hardware.output_table[4](&cab.hardware, 0xAA);

    // OUT 2 → set offset
    cab.hardware.output_table[2](&cab.hardware, 0);

    // IN 3 → read data
    uint8_t result = cab.hardware.input_table[3](&cab.hardware);

    TEST_ASSERT_EQUAL_HEX8(0xAA, result);
}
// NOLINTEND(readability-magic-numbers)

// ----------------------------------------
// Main
// ----------------------------------------

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_shift_basic);
    RUN_TEST(test_shift_two_writes);
    RUN_TEST(test_shift_offset);
    RUN_TEST(test_shift_offset_max);
    RUN_TEST(test_shift_offset_masking);
    RUN_TEST(test_shift_register_pipeline);
    RUN_TEST(test_shift_multiple_writes);
    RUN_TEST(test_shift_initial_state);
    RUN_TEST(test_shift_via_io);

    return UNITY_END();
}
