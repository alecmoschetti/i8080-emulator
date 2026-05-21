#include "clock.h"

double get_time()
{
#ifdef _WIN32
    LARGE_INTEGER freq, counter;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&counter);
    return (double)counter.QuadPart / freq.QuadPart;
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + ((double)ts.tv_nsec / (double)NS_PER_SEC);
#endif
}

void sleep_8080(double total_cycles, double start_time)
{
    // Timing throttle
    double expected_time = total_cycles / CPU_FREQUENCY;
    double actual_time = get_time() - start_time;

    if (expected_time > actual_time)
    {
        double sleep_time = expected_time - actual_time;
        struct timespec ts;

        ts.tv_sec = (time_t)sleep_time;
        ts.tv_nsec = (long)((sleep_time - (double)ts.tv_sec) * NS_PER_SEC);

#ifdef _WIN32
        Sleep(ts.tv_sec * 1000 + ts.tv_nsec / 1000000);
#else
        nanosleep(&ts, NULL);
#endif
    }
}
