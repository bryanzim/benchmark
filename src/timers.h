#ifndef BENCHMARK_TIMERS_H
#define BENCHMARK_TIMERS_H

#include "internal_macros.h"

#include <chrono>
#include <cstdint>
#include <string>

namespace benchmark
{

    // Return the CPU usage of the current process
    [[nodiscard]] double ProcessCPUUsage();

    // Return the CPU usage of the children of the current process
    [[nodiscard]] double ChildrenCPUUsage();

    // Return the CPU usage of the current thread
    [[nodiscard]] double ThreadCPUUsage();

#if defined(BENCHMARK_OS_QURT)

    // std::chrono::now() can return 0 on some Hexagon devices;
    // this reads the value of a 56-bit, 19.2MHz hardware counter
    // and converts it to seconds. Unlike std::chrono, this doesn't
    // return an absolute time, but since ChronoClockNow() is only used
    // to compute elapsed time, this shouldn't matter.
    struct QuRTClock
    {
        using rep = std::uint64_t;
        using period = std::ratio<1, 19200000>;
        using duration = std::chrono::duration<rep, period>;
        using time_point = std::chrono::time_point<QuRTClock>;
        static const bool is_steady{ false };

        [[nodiscard]] static time_point now()
        {
            unsigned long long count;
            asm volatile(" %0 = c31:30 " : "=r"(count));
            return time_point(static_cast<duration>(count));
        }
    };

#else

#if defined(HAVE_STEADY_CLOCK)
    template <bool HighResIsSteady = std::chrono::high_resolution_clock::is_steady>
    struct ChooseSteadyClock
    {
        using type = std::chrono::high_resolution_clock;
    };

    template <>
    struct ChooseSteadyClock<false>
    {
        using type = std::chrono::steady_clock;
    };
#endif // HAVE_STEADY_CLOCK

#endif

    struct ChooseClockType
    {
#if defined(BENCHMARK_OS_QURT)
        using type = QuRTClock;
#elif defined(HAVE_STEADY_CLOCK)
        using type = ChooseSteadyClock<>::type;
#else
        using type = std::chrono::high_resolution_clock;
#endif
    };

    [[nodiscard]] inline double ChronoClockNow()
    {
        using ClockType = ChooseClockType::type;
        using FpSeconds = std::chrono::duration<double, std::chrono::seconds::period>;
        return FpSeconds(ClockType::now().time_since_epoch()).count();
    }

    [[nodiscard]] std::string LocalDateTimeString();

} // end namespace benchmark

#endif // BENCHMARK_TIMERS_H
