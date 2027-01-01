#include "benchmark/benchmark_api.h"
#include "benchmark/registration.h"
#include "benchmark/reporter.h"
#include "benchmark/state.h"

#include <cassert>

#include <climits>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

// Tests that we can specify the min time with
// --benchmark_min_time=<NUM> (no suffix needed) OR
// --benchmark_min_time=<NUM>s
namespace
{

    // This is from benchmark.h
    using IterationCount = std::int64_t;

    class TestReporter : public benchmark::ConsoleReporter
    {
    public:
        [[nodiscard]] bool ReportContext(const Context& context) override
        {
            return ConsoleReporter::ReportContext(context);
        };

        void ReportRuns(const std::vector<Run>& report) override
        {
            assert(report.size() == 1U);
            ConsoleReporter::ReportRuns(report);
        };

        void ReportRunsConfig(const double min_time,
                              [[maybe_unused]] const bool has_explicit_iters,
                              [[maybe_unused]] const IterationCount iters) override
        {
            min_times_.push_back(min_time);
        }

        explicit TestReporter() {}

        ~TestReporter() override {}

        [[nodiscard]] const std::vector<double>& GetMinTimes() const noexcept { return min_times_; }

    private:
        std::vector<double> min_times_;
    };

    [[nodiscard]] bool AlmostEqual(const double a, const double b) noexcept
    {
        return std::fabs(a - b) < std::numeric_limits<double>::epsilon();
    }

    void DoTestHelper(int* const argc, const char** const argv, const double expected)
    {
        benchmark::Initialize(argc, const_cast<char**>(argv));

        TestReporter test_reporter;
        const std::size_t returned_count{
            benchmark::RunSpecifiedBenchmarks(&test_reporter, "BM_MyBench")
        };
        assert(returned_count == 1U);

        // Check the min_time
        const std::vector<double>& min_times{ test_reporter.GetMinTimes() };
        assert((!min_times.empty()) && (AlmostEqual(min_times[0U], expected)));
    }

    void BM_MyBench(benchmark::State& state)
    {
        for ([[maybe_unused]] const auto s : state)
        {
        }
    }
    BENCHMARK(BM_MyBench);

} // end namespace

int main(int argc, char** argv)
{
    benchmark::MaybeReenterWithoutASLR(argc, argv);

    // Make a fake argv and append the new --benchmark_min_time=<foo> to it.
    int fake_argc{ argc + 1 };
    std::vector<const char*> fake_argv(static_cast<std::size_t>(fake_argc));

    for (std::size_t i{ 0U }; i < static_cast<std::size_t>(argc); ++i)
    {
        fake_argv[i] = argv[i];
    }

    const char* const no_suffix{ "--benchmark_min_time=4" };
    const char* const with_suffix{ "--benchmark_min_time=4.0s" };
    constexpr double expected{ 4.0 };

    fake_argv[static_cast<std::size_t>(argc)] = no_suffix;
    DoTestHelper(&fake_argc, fake_argv.data(), expected);

    fake_argv[static_cast<std::size_t>(argc)] = with_suffix;
    DoTestHelper(&fake_argc, fake_argv.data(), expected);

    return 0;
}
