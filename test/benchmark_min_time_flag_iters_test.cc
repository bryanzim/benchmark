#include "benchmark/benchmark_api.h"
#include "benchmark/registration.h"
#include "benchmark/reporter.h"
#include "benchmark/state.h"

#include <cassert>

#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

// Tests that we can specify the number of iterations with
// --benchmark_min_time=<NUM>x.
namespace
{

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
            iter_nums_.push_back(report[0U].iterations);
            ConsoleReporter::ReportRuns(report);
        };

        explicit TestReporter() {}

        ~TestReporter() override {}

        [[nodiscard]] const std::vector<benchmark::IterationCount>& GetIters() const noexcept
        {
            return iter_nums_;
        }

    private:
        std::vector<benchmark::IterationCount> iter_nums_;
    };

    void BM_MyBench(benchmark::State& state)
    {
        for ([[maybe_unused]] const auto s : state)
        {
        }
    }
} // end namespace

BENCHMARK(BM_MyBench);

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
    fake_argv[static_cast<std::size_t>(argc)] = "--benchmark_min_time=4x";

    benchmark::Initialize(&fake_argc, const_cast<char**>(fake_argv.data()));

    TestReporter test_reporter;
    const std::size_t returned_count{
        benchmark::RunSpecifiedBenchmarks(&test_reporter, "BM_MyBench")
    };
    assert(returned_count == 1U);

    // Check the executed iters.
    const std::vector<benchmark::IterationCount> iters{ test_reporter.GetIters() };
    assert((!iters.empty()) && (iters[0U] == 4));

    return 0;
}
