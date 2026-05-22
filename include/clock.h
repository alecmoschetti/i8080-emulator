#ifndef CLOCK_H
#define CLOCK_H

#include <time.h>
#ifdef _WIN32
#include <windows.h>
#endif

#define CPU_FREQUENCY         2000000L // 2 MHz speed of original 8080 processor
#define FRAMES_PER_SECOND     60L
#define INTERRUPTS_PER_SECOND 120L // 60 Hz screen rate and 2 interrupts per
#define NS_PER_SEC            1000000000L
#define CYCLES_PER_INTERRUPT  (CPU_FREQUENCY / INTERRUPTS_PER_SECOND)
#define CYCLES_PER_FRAME      (CPU_FREQUENCY / FRAMES_PER_SECOND)

double get_time();
void sleep_8080(double total_cycles, double start_time);

#endif
