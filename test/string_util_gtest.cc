//===---------------------------------------------------------------------===//
// string_util_test - Unit tests for src/string_util.cc
//===---------------------------------------------------------------------===//

#include "../src/internal_macros.h"
#include "../src/string_util.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <climits>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <tuple>
#include <vector>

namespace
{
    TEST(StringUtilTest, stoul)
    {
        {
            std::size_t pos{ 0U };
            EXPECT_EQ(0U, benchmark::stoul("0", &pos));
            EXPECT_EQ(1U, pos);
        }
        {
            std::size_t pos{ 0U };
            EXPECT_EQ(7U, benchmark::stoul("7", &pos));
            EXPECT_EQ(1U, pos);
        }
        {
            std::size_t pos{ 0U };
            EXPECT_EQ(135U, benchmark::stoul("135", &pos));
            EXPECT_EQ(3U, pos);
        }
#if ULONG_MAX == 0xFFFFFFFFU
        {
            std::size_t pos{ 0U };
            EXPECT_EQ(0xFFFFFFFFU, benchmark::stoul("4294967295", &pos));
            EXPECT_EQ(10U, pos);
        }
#elif ULONG_MAX == 0xFFFFFFFFFFFFFFFFULL
        {
            std::size_t pos{ 0U };
            EXPECT_EQ(0xFFFFFFFFFFFFFFFFULL,
                      benchmark::stoul("18446744073709551615", &pos));
            EXPECT_EQ(20U, pos);
        }
#endif
        {
            std::size_t pos{ 0U };
            EXPECT_EQ(10U, benchmark::stoul("1010", &pos, 2));
            EXPECT_EQ(4U, pos);
        }
        {
            std::size_t pos{ 0U };
            EXPECT_EQ(520U, benchmark::stoul("1010", &pos, 8));
            EXPECT_EQ(4U, pos);
        }
        {
            std::size_t pos{ 0U };
            EXPECT_EQ(1010U, benchmark::stoul("1010", &pos, 10));
            EXPECT_EQ(4U, pos);
        }
        {
            std::size_t pos{ 0U };
            EXPECT_EQ(4112U, benchmark::stoul("1010", &pos, 16));
            EXPECT_EQ(4U, pos);
        }
        {
            std::size_t pos{ 0U };
            EXPECT_EQ(0xBEEFU, benchmark::stoul("BEEF", &pos, 16));
            EXPECT_EQ(4U, pos);
        }
#ifndef BENCHMARK_HAS_NO_EXCEPTIONS
        {
            ASSERT_THROW(std::ignore = benchmark::stoul("this is a test"),
                         std::invalid_argument);
        }
#endif
    }

    TEST(StringUtilTest, stoi)
    {
        {
            std::size_t pos{ 0U };
            EXPECT_EQ(0, benchmark::stoi("0", &pos));
            EXPECT_EQ(1U, pos);
        } // namespace
        {
            std::size_t pos{ 0U };
            EXPECT_EQ(-17, benchmark::stoi("-17", &pos));
            EXPECT_EQ(3U, pos);
        }
        {
            std::size_t pos{ 0U };
            EXPECT_EQ(1357, benchmark::stoi("1357", &pos));
            EXPECT_EQ(4U, pos);
        }
        {
            std::size_t pos{ 0U };
            EXPECT_EQ(10, benchmark::stoi("1010", &pos, 2));
            EXPECT_EQ(4U, pos);
        }
        {
            std::size_t pos{ 0U };
            EXPECT_EQ(520, benchmark::stoi("1010", &pos, 8));
            EXPECT_EQ(4U, pos);
        }
        {
            std::size_t pos{ 0U };
            EXPECT_EQ(1010, benchmark::stoi("1010", &pos, 10));
            EXPECT_EQ(4U, pos);
        }
        {
            std::size_t pos{ 0U };
            EXPECT_EQ(4112, benchmark::stoi("1010", &pos, 16));
            EXPECT_EQ(4U, pos);
        }
        {
            std::size_t pos{ 0U };
            EXPECT_EQ(0xBEEF, benchmark::stoi("BEEF", &pos, 16));
            EXPECT_EQ(4U, pos);
        }
#ifndef BENCHMARK_HAS_NO_EXCEPTIONS
        {
            ASSERT_THROW(std::ignore = benchmark::stoi("this is a test"),
                         std::invalid_argument);
        }
#endif
    }

    TEST(StringUtilTest, stod)
    {
        {
            std::size_t pos{ 0U };
            EXPECT_EQ(0.0, benchmark::stod("0", &pos));
            EXPECT_EQ(1U, pos);
        }
        {
            std::size_t pos{ 0U };
            EXPECT_EQ(-84.0, benchmark::stod("-84", &pos));
            EXPECT_EQ(3U, pos);
        }
        {
            std::size_t pos{ 0U };
            EXPECT_EQ(1234.0, benchmark::stod("1234", &pos));
            EXPECT_EQ(4U, pos);
        }
        {
            std::size_t pos{ 0U };
            EXPECT_EQ(1.5, benchmark::stod("1.5", &pos));
            EXPECT_EQ(3U, pos);
        }
        {
            std::size_t pos{ 0U };
            /* Note: exactly representable as double */
            EXPECT_EQ(-1.25e+9, benchmark::stod("-1.25e+9", &pos));
            EXPECT_EQ(8U, pos);
        }
#ifndef BENCHMARK_HAS_NO_EXCEPTIONS
        {
            ASSERT_THROW(std::ignore = benchmark::stod("this is a test"),
                         std::invalid_argument);
        }
#endif
    }

    TEST(StringUtilTest, StrSplit)
    {
        EXPECT_EQ(benchmark::StrSplit("", ','), std::vector<std::string>{});
        EXPECT_EQ(benchmark::StrSplit("hello", ','),
                  std::vector<std::string>({ "hello" }));
        EXPECT_EQ(benchmark::StrSplit("hello,there,is,more", ','),
                  std::vector<std::string>({ "hello", "there", "is", "more" }));
    }

    using HumanReadableFixture = ::testing::TestWithParam<
        std::tuple<double, benchmark::Counter::OneK, std::string>>;

    INSTANTIATE_TEST_SUITE_P(
        HumanReadableTests, HumanReadableFixture,
        ::testing::Values(
            std::make_tuple(0.0, benchmark::Counter::kIs1024, "0"),
            std::make_tuple(999.0, benchmark::Counter::kIs1024, "999"),
            std::make_tuple(1000.0, benchmark::Counter::kIs1024, "1000"),
            std::make_tuple(1024.0, benchmark::Counter::kIs1024, "1Ki"),
            std::make_tuple(1000 * 1000.0, benchmark::Counter::kIs1024,
                            "976\\.56.Ki"),
            std::make_tuple(1024 * 1024.0, benchmark::Counter::kIs1024, "1Mi"),
            std::make_tuple(1000 * 1000 * 1000.0, benchmark::Counter::kIs1024,
                            "953\\.674Mi"),
            std::make_tuple(1024 * 1024 * 1024.0, benchmark::Counter::kIs1024,
                            "1Gi"),
            std::make_tuple(0.0, benchmark::Counter::kIs1000, "0"),
            std::make_tuple(999.0, benchmark::Counter::kIs1000, "999"),
            std::make_tuple(1000.0, benchmark::Counter::kIs1000, "1k"),
            std::make_tuple(1024.0, benchmark::Counter::kIs1000, "1.024k"),
            std::make_tuple(1000 * 1000.0, benchmark::Counter::kIs1000, "1M"),
            std::make_tuple(1024 * 1024.0, benchmark::Counter::kIs1000,
                            "1\\.04858M"),
            std::make_tuple(1000 * 1000 * 1000.0, benchmark::Counter::kIs1000,
                            "1G"),
            std::make_tuple(1024 * 1024 * 1024.0, benchmark::Counter::kIs1000,
                            "1\\.07374G")));

    TEST_P(HumanReadableFixture, HumanReadableNumber)
    {
        const std::string str{ benchmark::HumanReadableNumber(
            std::get<0>(GetParam()), std::get<1>(GetParam())) };
        ASSERT_THAT(str, ::testing::MatchesRegex(std::get<2>(GetParam())));
    }

    using HumanReadableStringifyExponentFixture = ::testing::TestWithParam<
        std::tuple<double, benchmark::Counter::OneK, std::string>>;

    INSTANTIATE_TEST_SUITE_P(
        HumanReadableStringifyExponentTests, HumanReadableStringifyExponentFixture,
        ::testing::Values(
            // Base 1024 positive powers
            std::make_tuple(0.0, benchmark::Counter::kIs1024, "0*2^0"),
            std::make_tuple(999.0, benchmark::Counter::kIs1024, "999*2^0"),
            std::make_tuple(1000.0, benchmark::Counter::kIs1024, "1000*2^0"),
            std::make_tuple(1024.0, benchmark::Counter::kIs1024, "1*2^10"),
            std::make_tuple(1000 * 1000.0, benchmark::Counter::kIs1024,
                            "976.562*2^10"),
            std::make_tuple(1024 * 1024.0, benchmark::Counter::kIs1024, "1*2^20"),
            std::make_tuple(1000 * 1000 * 1000.0, benchmark::Counter::kIs1024,
                            "953.674*2^20"),
            std::make_tuple(1024 * 1024 * 1024.0, benchmark::Counter::kIs1024,
                            "1*2^30"),
            // Base 1024 negative powers
            std::make_tuple(1.0 / 1024.0, benchmark::Counter::kIs1024, "1*2^-10"),
            std::make_tuple(1.0 / (1024.0 * 1024.0), benchmark::Counter::kIs1024,
                            "1*2^-20"),
            std::make_tuple(1.0 / (1024.0 * 1024.0 * 1024.0),
                            benchmark::Counter::kIs1024, "1*2^-30"),
            std::make_tuple(1.0 / 1000.0, benchmark::Counter::kIs1024,
                            "1.024*2^-10"),
            std::make_tuple(1.0 / (1000.0 * 1000.0), benchmark::Counter::kIs1024,
                            "1.04858*2^-20"),
            std::make_tuple(1.0 / (1000.0 * 1000.0 * 1000.0),
                            benchmark::Counter::kIs1024, "1.07374*2^-30"),
            // Base 1000 positive powers
            std::make_tuple(0.0, benchmark::Counter::kIs1000, "0e0"),
            std::make_tuple(999.0, benchmark::Counter::kIs1000, "999e0"),
            std::make_tuple(1000.0, benchmark::Counter::kIs1000, "1e3"),
            std::make_tuple(1024.0, benchmark::Counter::kIs1000, "1.024e3"),
            std::make_tuple(1000 * 1000.0, benchmark::Counter::kIs1000, "1e6"),
            std::make_tuple(1024 * 1024.0, benchmark::Counter::kIs1000,
                            "1.04858e6"),
            std::make_tuple(1000 * 1000 * 1000.0, benchmark::Counter::kIs1000,
                            "1e9"),
            std::make_tuple(1024 * 1024 * 1024.0, benchmark::Counter::kIs1000,
                            "1.07374e9"),
            // Base 1000 negative powers
            std::make_tuple(1e-3, benchmark::Counter::kIs1000, "1e-3"),
            std::make_tuple(1e-6, benchmark::Counter::kIs1000, "1e-6"),
            std::make_tuple(1e-9, benchmark::Counter::kIs1000, "1e-9"),
            std::make_tuple(1.0 / 1024.0, benchmark::Counter::kIs1000,
                            "976.562e-6"),
            std::make_tuple(1.0 / (1024.0 * 1024.0), benchmark::Counter::kIs1000,
                            "953.674e-9")));

    TEST_P(HumanReadableStringifyExponentFixture,
           HumanReadableNumberStringifyExponent)
    {
        const std::string str{ benchmark::HumanReadableNumber(
            std::get<0>(GetParam()), std::get<1>(GetParam()),
            /*stringify_exponent=*/true) };
        EXPECT_EQ(str, std::get<2>(GetParam()));
    }

} // end namespace
