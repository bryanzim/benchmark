#include "../src/commandlineflags.h"
#include "../src/internal_macros.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstdlib>

namespace benchmark
{
    namespace
    {

#if defined(BENCHMARK_OS_WINDOWS)
        [[nodiscard]] int setenv(const char* const name, const char* const value,
                                 const int overwrite)
        {
            if (!overwrite)
            {
                // NOTE: getenv_s is far superior but not available under mingw.
                char* const env_value{ std::getenv(name) };
                if (env_value == nullptr)
                {
                    return -1;
                }
            }
            return ::_putenv_s(name, value);
        }

        [[nodiscard]] int unsetenv(const char* const name) { return ::_putenv_s(name, ""); }

#endif // BENCHMARK_OS_WINDOWS

        TEST(BoolFromEnv, Default)
        {
            ASSERT_EQ(unsetenv("NOT_IN_ENV"), 0);
            EXPECT_EQ(BoolFromEnv("not_in_env", true), true);
        }

        TEST(BoolFromEnv, False)
        {
            ASSERT_EQ(setenv("IN_ENV", "0", 1), 0);
            EXPECT_EQ(BoolFromEnv("in_env", true), false);
            ASSERT_EQ(unsetenv("IN_ENV"), 0);

            ASSERT_EQ(setenv("IN_ENV", "N", 1), 0);
            EXPECT_EQ(BoolFromEnv("in_env", true), false);
            ASSERT_EQ(unsetenv("IN_ENV"), 0);

            ASSERT_EQ(setenv("IN_ENV", "n", 1), 0);
            EXPECT_EQ(BoolFromEnv("in_env", true), false);
            ASSERT_EQ(unsetenv("IN_ENV"), 0);

            ASSERT_EQ(setenv("IN_ENV", "NO", 1), 0);
            EXPECT_EQ(BoolFromEnv("in_env", true), false);
            ASSERT_EQ(unsetenv("IN_ENV"), 0);

            ASSERT_EQ(setenv("IN_ENV", "No", 1), 0);
            EXPECT_EQ(BoolFromEnv("in_env", true), false);
            ASSERT_EQ(unsetenv("IN_ENV"), 0);

            ASSERT_EQ(setenv("IN_ENV", "no", 1), 0);
            EXPECT_EQ(BoolFromEnv("in_env", true), false);
            ASSERT_EQ(unsetenv("IN_ENV"), 0);

            ASSERT_EQ(setenv("IN_ENV", "F", 1), 0);
            EXPECT_EQ(BoolFromEnv("in_env", true), false);
            ASSERT_EQ(unsetenv("IN_ENV"), 0);

            ASSERT_EQ(setenv("IN_ENV", "f", 1), 0);
            EXPECT_EQ(BoolFromEnv("in_env", true), false);
            ASSERT_EQ(unsetenv("IN_ENV"), 0);

            ASSERT_EQ(setenv("IN_ENV", "FALSE", 1), 0);
            EXPECT_EQ(BoolFromEnv("in_env", true), false);
            ASSERT_EQ(unsetenv("IN_ENV"), 0);

            ASSERT_EQ(setenv("IN_ENV", "False", 1), 0);
            EXPECT_EQ(BoolFromEnv("in_env", true), false);
            ASSERT_EQ(unsetenv("IN_ENV"), 0);

            ASSERT_EQ(setenv("IN_ENV", "false", 1), 0);
            EXPECT_EQ(BoolFromEnv("in_env", true), false);
            ASSERT_EQ(unsetenv("IN_ENV"), 0);

            ASSERT_EQ(setenv("IN_ENV", "OFF", 1), 0);
            EXPECT_EQ(BoolFromEnv("in_env", true), false);
            ASSERT_EQ(unsetenv("IN_ENV"), 0);

            ASSERT_EQ(setenv("IN_ENV", "Off", 1), 0);
            EXPECT_EQ(BoolFromEnv("in_env", true), false);
            ASSERT_EQ(unsetenv("IN_ENV"), 0);

            ASSERT_EQ(setenv("IN_ENV", "off", 1), 0);
            EXPECT_EQ(BoolFromEnv("in_env", true), false);
            ASSERT_EQ(unsetenv("IN_ENV"), 0);
        }

        TEST(BoolFromEnv, True)
        {
            ASSERT_EQ(setenv("IN_ENV", "1", 1), 0);
            EXPECT_EQ(BoolFromEnv("in_env", false), true);
            ASSERT_EQ(unsetenv("IN_ENV"), 0);

            ASSERT_EQ(setenv("IN_ENV", "Y", 1), 0);
            EXPECT_EQ(BoolFromEnv("in_env", false), true);
            ASSERT_EQ(unsetenv("IN_ENV"), 0);

            ASSERT_EQ(setenv("IN_ENV", "y", 1), 0);
            EXPECT_EQ(BoolFromEnv("in_env", false), true);
            ASSERT_EQ(unsetenv("IN_ENV"), 0);

            ASSERT_EQ(setenv("IN_ENV", "YES", 1), 0);
            EXPECT_EQ(BoolFromEnv("in_env", false), true);
            ASSERT_EQ(unsetenv("IN_ENV"), 0);

            ASSERT_EQ(setenv("IN_ENV", "Yes", 1), 0);
            EXPECT_EQ(BoolFromEnv("in_env", false), true);
            ASSERT_EQ(unsetenv("IN_ENV"), 0);

            ASSERT_EQ(setenv("IN_ENV", "yes", 1), 0);
            EXPECT_EQ(BoolFromEnv("in_env", false), true);
            ASSERT_EQ(unsetenv("IN_ENV"), 0);

            ASSERT_EQ(setenv("IN_ENV", "T", 1), 0);
            EXPECT_EQ(BoolFromEnv("in_env", false), true);
            ASSERT_EQ(unsetenv("IN_ENV"), 0);

            ASSERT_EQ(setenv("IN_ENV", "t", 1), 0);
            EXPECT_EQ(BoolFromEnv("in_env", false), true);
            ASSERT_EQ(unsetenv("IN_ENV"), 0);

            ASSERT_EQ(setenv("IN_ENV", "TRUE", 1), 0);
            EXPECT_EQ(BoolFromEnv("in_env", false), true);
            ASSERT_EQ(unsetenv("IN_ENV"), 0);

            ASSERT_EQ(setenv("IN_ENV", "True", 1), 0);
            EXPECT_EQ(BoolFromEnv("in_env", false), true);
            ASSERT_EQ(unsetenv("IN_ENV"), 0);

            ASSERT_EQ(setenv("IN_ENV", "true", 1), 0);
            EXPECT_EQ(BoolFromEnv("in_env", false), true);
            ASSERT_EQ(unsetenv("IN_ENV"), 0);

            ASSERT_EQ(setenv("IN_ENV", "ON", 1), 0);
            EXPECT_EQ(BoolFromEnv("in_env", false), true);
            ASSERT_EQ(unsetenv("IN_ENV"), 0);

            ASSERT_EQ(setenv("IN_ENV", "On", 1), 0);
            EXPECT_EQ(BoolFromEnv("in_env", false), true);
            ASSERT_EQ(unsetenv("IN_ENV"), 0);

            ASSERT_EQ(setenv("IN_ENV", "on", 1), 0);
            EXPECT_EQ(BoolFromEnv("in_env", false), true);
            ASSERT_EQ(unsetenv("IN_ENV"), 0);

#ifndef BENCHMARK_OS_WINDOWS
            ASSERT_EQ(setenv("IN_ENV", "", 1), 0);
            EXPECT_EQ(BoolFromEnv("in_env", false), true);
            ASSERT_EQ(unsetenv("IN_ENV"), 0);
#endif
        }

        TEST(Int32FromEnv, NotInEnv)
        {
            ASSERT_EQ(unsetenv("NOT_IN_ENV"), 0);
            EXPECT_EQ(Int32FromEnv("not_in_env", 42), 42);
        }

        TEST(Int32FromEnv, InvalidInteger)
        {
            ASSERT_EQ(setenv("IN_ENV", "foo", 1), 0);
            EXPECT_EQ(Int32FromEnv("in_env", 42), 42);
            ASSERT_EQ(unsetenv("IN_ENV"), 0);
        }

        TEST(Int32FromEnv, ValidInteger)
        {
            ASSERT_EQ(setenv("IN_ENV", "42", 1), 0);
            EXPECT_EQ(Int32FromEnv("in_env", 64), 42);
            ASSERT_EQ(unsetenv("IN_ENV"), 0);
        }

        TEST(DoubleFromEnv, NotInEnv)
        {
            ASSERT_EQ(unsetenv("NOT_IN_ENV"), 0);
            EXPECT_EQ(DoubleFromEnv("not_in_env", 0.51), 0.51);
        }

        TEST(DoubleFromEnv, InvalidReal)
        {
            ASSERT_EQ(setenv("IN_ENV", "foo", 1), 0);
            EXPECT_EQ(DoubleFromEnv("in_env", 0.51), 0.51);
            ASSERT_EQ(unsetenv("IN_ENV"), 0);
        }

        TEST(DoubleFromEnv, ValidReal)
        {
            ASSERT_EQ(setenv("IN_ENV", "0.51", 1), 0);
            EXPECT_EQ(DoubleFromEnv("in_env", 0.71), 0.51);
            ASSERT_EQ(unsetenv("IN_ENV"), 0);
        }

        TEST(StringFromEnv, Default)
        {
            ASSERT_EQ(unsetenv("NOT_IN_ENV"), 0);
            EXPECT_STREQ(StringFromEnv("not_in_env", "foo"), "foo");
        }

        TEST(StringFromEnv, Valid)
        {
            ASSERT_EQ(setenv("IN_ENV", "foo", 1), 0);
            EXPECT_STREQ(StringFromEnv("in_env", "bar"), "foo");
            ASSERT_EQ(unsetenv("IN_ENV"), 0);
        }

        TEST(KvPairsFromEnv, Default)
        {
            ASSERT_EQ(unsetenv("NOT_IN_ENV"), 0);
            EXPECT_THAT(KvPairsFromEnv("not_in_env", {
                                                         { "foo", "bar" }
            }),
                        testing::ElementsAre(testing::Pair("foo", "bar")));
        }

        TEST(KvPairsFromEnv, MalformedReturnsDefault)
        {
            ASSERT_EQ(setenv("IN_ENV", "foo", 1), 0);
            EXPECT_THAT(KvPairsFromEnv("in_env", {
                                                     { "foo", "bar" }
            }),
                        testing::ElementsAre(testing::Pair("foo", "bar")));
            ASSERT_EQ(unsetenv("IN_ENV"), 0);
        }

        TEST(KvPairsFromEnv, Single)
        {
            ASSERT_EQ(setenv("IN_ENV", "foo=bar", 1), 0);
            EXPECT_THAT(KvPairsFromEnv("in_env", {}),
                        testing::ElementsAre(testing::Pair("foo", "bar")));
            ASSERT_EQ(unsetenv("IN_ENV"), 0);
        }

        TEST(KvPairsFromEnv, Multiple)
        {
            ASSERT_EQ(setenv("IN_ENV", "foo=bar,baz=qux", 1), 0);
            EXPECT_THAT(KvPairsFromEnv("in_env", {}),
                        testing::UnorderedElementsAre(testing::Pair("foo", "bar"),
                                                      testing::Pair("baz", "qux")));
            ASSERT_EQ(unsetenv("IN_ENV"), 0);
        }

    } // namespace
} // namespace benchmark
