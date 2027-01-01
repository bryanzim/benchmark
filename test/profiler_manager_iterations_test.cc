#include "benchmark/benchmark_api.h"
#include "benchmark/managers.h"
#include "benchmark/registration.h"
#include "benchmark/reporter.h"
#include "benchmark/state.h"

#include <cassert>
#include <cstddef>
#include <cstdlib>
#include <memory>
#include <vector>

// Tests that we can specify the number of profiler iterations with
// --benchmark_min_time=<NUM>x.
namespace
{

    int iteration_count{ 0 };
    int end_profiler_iteration_count{ 0 };

    class TestProfilerManager : public benchmark::ProfilerManager
    {
        void AfterSetupStart() override { iteration_count = 0; }
        void BeforeTeardownStop() override
        {
            end_profiler_iteration_count = iteration_count;
        }
    };

    class NullReporter : public benchmark::BenchmarkReporter
    {
    public:
        bool ReportContext(
            [[maybe_unused]] const Context& context) override
        {
            return true;
        }
        void ReportRuns(
            [[maybe_unused]] const std::vector<Run>& report) override
        {
        }
    };

    void BM_MyBench(benchmark::State& state)
    {
        for ([[maybe_unused]] auto s : state)
        {
            ++iteration_count;
        }
    }
    BENCHMARK(BM_MyBench);
} // end namespace

int main(int argc, char** argv)
{
    benchmark::MaybeReenterWithoutASLR(argc, argv);
    // Make a fake argv and append the new --benchmark_profiler_iterations=<foo>
    // to it.
    const int fake_argc_init{ argc + 1 };
    int fake_argc{ fake_argc_init };
    std::vector<const char*> fake_argv(
        static_cast<std::size_t>(fake_argc));
    for (std::size_t i{ 0U }; i < static_cast<std::size_t>(argc); ++i)
    {
        fake_argv[i] = argv[i];
    }
    fake_argv[static_cast<std::size_t>(argc)] = "--benchmark_min_time=4x";

    const std::unique_ptr<benchmark::ProfilerManager> pm{
        new TestProfilerManager()
    };
    benchmark::RegisterProfilerManager(pm.get());

    benchmark::Initialize(&fake_argc, const_cast<char**>(fake_argv.data()));

    NullReporter null_reporter;
    const std::size_t returned_count{
        benchmark::RunSpecifiedBenchmarks(&null_reporter, "BM_MyBench")
    };
    assert(returned_count == 1U);

    // Check the executed iters.
    assert(end_profiler_iteration_count == 4);

    benchmark::RegisterProfilerManager(nullptr);
    return 0;
}
