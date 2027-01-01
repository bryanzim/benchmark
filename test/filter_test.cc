#include "benchmark/benchmark_api.h"
#include "benchmark/registration.h"
#include "benchmark/reporter.h"
#include "benchmark/state.h"

#include <cassert>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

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
            ++count_;
            max_family_index_ = std::max(max_family_index_, report[0U].family_index);
            ConsoleReporter::ReportRuns(report);
        };

        explicit TestReporter() : count_(0), max_family_index_(0) {}

        ~TestReporter() override {}

        [[nodiscard]] int GetCount() const noexcept { return count_; }

        [[nodiscard]] std::int64_t GetMaxFamilyIndex() const noexcept { return max_family_index_; }

    private:
        mutable int count_;
        mutable std::int64_t max_family_index_;
    };

    void NoPrefix(benchmark::State& state)
    {
        for ([[maybe_unused]] const auto _ : state)
        {
        }
    }
    BENCHMARK(NoPrefix);

    void BM_Foo(benchmark::State& state)
    {
        for ([[maybe_unused]] const auto _ : state)
        {
        }
    }
    BENCHMARK(BM_Foo);

    void BM_Bar(benchmark::State& state)
    {
        for ([[maybe_unused]] const auto _ : state)
        {
        }
    }
    BENCHMARK(BM_Bar);

    void BM_FooBar(benchmark::State& state)
    {
        for ([[maybe_unused]] const auto _ : state)
        {
        }
    }
    BENCHMARK(BM_FooBar);

    void BM_FooBa(benchmark::State& state)
    {
        for ([[maybe_unused]] const auto _ : state)
        {
        }
    }
    BENCHMARK(BM_FooBa);
} // end namespace

int main(int argc, char** argv)
{
    benchmark::MaybeReenterWithoutASLR(argc, argv);

    bool list_only{ false };
    for (int i{ 0 }; i < argc; ++i)
    {
        list_only |= std::string(argv[i]).find("--benchmark_list_tests") !=
                     std::string::npos;
    }

    benchmark::Initialize(&argc, argv);

    TestReporter test_reporter;
    const std::int64_t returned_count{
        static_cast<std::int64_t>(benchmark::RunSpecifiedBenchmarks(&test_reporter))
    };

    if (argc == 2)
    {
        // Make sure we ran all of the tests
        std::stringstream ss(argv[1]);
        std::int64_t expected_return{ 0 };
        ss >> expected_return;

        if (returned_count != expected_return)
        {
            std::cerr << "ERROR: Expected " << expected_return
                      << " tests to match the filter but returned_count = "
                      << returned_count << '\n';
            return -1;
        }

        const std::int64_t expected_reports{ list_only ? 0 : expected_return };
        const std::int64_t reports_count{ test_reporter.GetCount() };
        if (reports_count != expected_reports)
        {
            std::cerr << "ERROR: Expected " << expected_reports
                      << " tests to be run but reported_count = " << reports_count
                      << '\n';
            return -1;
        }

        const std::int64_t max_family_index{ test_reporter.GetMaxFamilyIndex() };
        const std::int64_t num_families{ reports_count == 0 ? 0 : 1 + max_family_index };
        if (num_families != expected_reports)
        {
            std::cerr << "ERROR: Expected " << expected_reports
                      << " test families to be run but num_families = "
                      << num_families << '\n';
            return -1;
        }
    }

    return 0;
}
