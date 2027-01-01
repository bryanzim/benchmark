#include "../src/benchmark_runner.h"

#include <gtest/gtest.h>

#include <array>
#include <limits>

namespace
{

    TEST(ParseMinTimeTest, IterationCounts)
    {
        struct Case
        {
            const char* input;
            benchmark::IterationCount expected;
        };
        const std::array<Case, 7U> cases{
            Case{                   "1x",1                                         },
            Case{                   "4x",                            4 },
            Case{          "2147483647x",                   2147483647 },
            Case{          "2147483648x",                 2147483648LL },
            Case{          "4294967296x",                 4294967296LL },
            Case{       "1000000000000x",              1000000000000LL },
            Case{ "9223372036854775807x",
                 std::numeric_limits<benchmark::IterationCount>::max() },
        };

        for (const auto& test : cases)
        {
            SCOPED_TRACE(test.input);
            const auto parsed{ benchmark::internal::ParseBenchMinTime(test.input) };
            ASSERT_EQ(parsed.tag, benchmark::internal::BenchTimeType::ITERS);
            EXPECT_EQ(parsed.iters, test.expected);
        }
    }

    TEST(ParseMinTimeTest, IterationCountOverflow)
    {
#if GTEST_HAS_DEATH_TEST
#ifndef NDEBUG
#ifndef TEST_BENCHMARK_LIBRARY_HAS_NO_ASSERTIONS
        ASSERT_DEATH_IF_SUPPORTED(
            {
                [[maybe_unused]] const auto parsed{
                    benchmark::internal::ParseBenchMinTime("9223372036854775808x")
                };
            },
            "Malformed iters value passed to --benchmark_min_time");
#endif
#endif
#endif
    }

    TEST(ParseMinTimeTest, InvalidInput)
    {
#if GTEST_HAS_DEATH_TEST
        // Tests only runnable in debug mode (when BM_CHECK is enabled).
#ifndef NDEBUG
#ifndef TEST_BENCHMARK_LIBRARY_HAS_NO_ASSERTIONS
        ASSERT_DEATH_IF_SUPPORTED(
            {
                [[maybe_unused]] const auto parsed{
                    benchmark::internal::ParseBenchMinTime("abc")
                };
            },
            "Malformed seconds value passed to --benchmark_min_time: `abc`");

        ASSERT_DEATH_IF_SUPPORTED(
            {
                [[maybe_unused]] const auto parsed{
                    benchmark::internal::ParseBenchMinTime("123ms")
                };
            },
            "Malformed seconds value passed to --benchmark_min_time: `123ms`");

        ASSERT_DEATH_IF_SUPPORTED(
            {
                [[maybe_unused]] const auto parsed{
                    benchmark::internal::ParseBenchMinTime("1z")
                };
            },
            "Malformed seconds value passed to --benchmark_min_time: `1z`");

        ASSERT_DEATH_IF_SUPPORTED(
            {
                [[maybe_unused]] const auto parsed{
                    benchmark::internal::ParseBenchMinTime("1hs")
                };
            },
            "Malformed seconds value passed to --benchmark_min_time: `1hs`");
#endif
#endif
#endif
    }
} // namespace
