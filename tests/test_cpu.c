// Include project specific header files to make sure they are self-contained
#include "cpu.h"

// Include third party or own project libraries
#include "unity.h"

// Include standard library
#include <stdio.h>

// Compile time check
#ifndef CPU_H
#error "ERROR! cpu.h was not included!"
#endif

// Include anything you'd like to run before each test
void setUp()
{
}

// Include anything you'd like to run after each test
void tearDown()
{
}

// TODO: Add hello_world test here

// Starts unity and runs the tests
int main(void)
{
    UNITY_BEGIN();
    // Add RUN_TEST() call here for each test
    return UNITY_END();
}
