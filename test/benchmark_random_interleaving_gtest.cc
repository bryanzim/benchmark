#include "../src/commandlineflags.h"
#include "../src/string_util.h"
#include "benchmark/benchmark_api.h"
#include "benchmark/registration.h"
#include "benchmark/reporter.h"
#include "benchmark/state.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstdint>
#include <map>
#include <memory>
#include <queue>
#include <string>
#include <vector>

namespace benchmark
{

    BM_DECLARE_bool(benchmark_enable_random_interleaving);
    BM_DECLARE_string(benchmark_filter);
    BM_DECLARE_int32(benchmark_repetitions);

    namespace internal
    {
        namespace
        {

            class EventQueue : public std::queue<std::string>
            {
            public:
                explicit EventQueue() = default;

                void Put(const std::string& event) { push(event); }

                void Clear()
                {
                    while (!empty())
                    {
                        pop();
                    }
                }

                [[nodiscard]] std::string Get()
                {
                    const std::string event{ front() };
                    pop();
                    return event;
                }
            };

            // NOLINTNEXTLINE(cppcoreguidelines-avoid-non-const-global-variables)
            EventQueue* const queue{ new EventQueue() };

            class NullReporter : public BenchmarkReporter
            {
            public:
                explicit NullReporter() = default;

                [[nodiscard]] bool ReportContext(
                    [[maybe_unused]] const Context& context) override
                {
                    return true;
                }
                void ReportRuns([[maybe_unused]] const std::vector<Run>& report) override {}
            };

            class BenchmarkTest : public testing::Test
            {
            public:
                explicit BenchmarkTest() = default;

                static void SetupHook([[maybe_unused]] const int num_threads)
                {
                    queue->push("Setup");
                }

                static void TeardownHook([[maybe_unused]] const int num_threads)
                {
                    queue->push("Teardown");
                }

                static void Execute(const std::string& pattern)
                {
                    queue->Clear();

                    const std::unique_ptr<BenchmarkReporter> reporter{ new NullReporter() };
                    FLAGS_benchmark_filter = pattern;
                    RunSpecifiedBenchmarks(reporter.get());

                    queue->Put("DONE"); // End marker
                }
            };

            void BM_Match1(benchmark::State& state)
            {
                const std::int64_t arg{ state.range(0U) };

                for ([[maybe_unused]] const auto _ : state)
                {
                }
                queue->Put(StrFormat("BM_Match1/%d", static_cast<int>(arg)));
            }
            BENCHMARK(BM_Match1)
                ->Iterations(100)
                ->Arg(1)
                ->Arg(2)
                ->Arg(3)
                ->Range(10, 80)
                ->Args({ 90 })
                ->Args({ 100 });

            TEST_F(BenchmarkTest, Match1)
            {
                Execute("BM_Match1");
                ASSERT_EQ("BM_Match1/1", queue->Get());
                ASSERT_EQ("BM_Match1/2", queue->Get());
                ASSERT_EQ("BM_Match1/3", queue->Get());
                ASSERT_EQ("BM_Match1/10", queue->Get());
                ASSERT_EQ("BM_Match1/64", queue->Get());
                ASSERT_EQ("BM_Match1/80", queue->Get());
                ASSERT_EQ("BM_Match1/90", queue->Get());
                ASSERT_EQ("BM_Match1/100", queue->Get());
                ASSERT_EQ("DONE", queue->Get());
            }

            TEST_F(BenchmarkTest, Match1WithRepetition)
            {
                FLAGS_benchmark_repetitions = 2;

                Execute("BM_Match1/(64|80)");
                ASSERT_EQ("BM_Match1/64", queue->Get());
                ASSERT_EQ("BM_Match1/64", queue->Get());
                ASSERT_EQ("BM_Match1/80", queue->Get());
                ASSERT_EQ("BM_Match1/80", queue->Get());
                ASSERT_EQ("DONE", queue->Get());
            }

            TEST_F(BenchmarkTest, Match1WithRandomInterleaving)
            {
                FLAGS_benchmark_enable_random_interleaving = true;
                FLAGS_benchmark_repetitions = 100;

                std::map<std::string, int> element_count;
                std::map<std::string, int> interleaving_count;
                Execute("BM_Match1/(64|80)");
                for (int i{ 0 }; i < 100; ++i)
                {
                    std::vector<std::string> interleaving;
                    interleaving.push_back(queue->Get());
                    interleaving.push_back(queue->Get());
                    ++element_count[interleaving[0U]];
                    ++element_count[interleaving[1U]];
                    ++interleaving_count[StrFormat("%s,%s", interleaving[0U].c_str(),
                                                   interleaving[1U].c_str())];
                }
                EXPECT_EQ(element_count["BM_Match1/64"], 100) << "Unexpected repetitions.";
                EXPECT_EQ(element_count["BM_Match1/80"], 100) << "Unexpected repetitions.";
                EXPECT_GE(interleaving_count.size(), 2U) << "Interleaving was not randomized.";
                ASSERT_EQ("DONE", queue->Get());
            }

        } // namespace
    } // namespace internal
} // namespace benchmark
