#include "benchmark/benchmark_api.h"
#include "benchmark/registration.h"
#include "benchmark/state.h"
#include "benchmark/utils.h"

#include <cassert>

#include <cstdint>
#include <iostream>
#include <set>
#include <vector>

namespace
{
    class MultipleRangesFixture : public ::benchmark::Fixture
    {
    public:
        explicit MultipleRangesFixture()
            : expectedValues({
                  { 1, 3,  5 },
                  { 1, 3,  8 },
                  { 1, 3, 15 },
                  { 2, 3,  5 },
                  { 2, 3,  8 },
                  { 2, 3, 15 },
                  { 1, 4,  5 },
                  { 1, 4,  8 },
                  { 1, 4, 15 },
                  { 2, 4,  5 },
                  { 2, 4,  8 },
                  { 2, 4, 15 },
                  { 1, 7,  5 },
                  { 1, 7,  8 },
                  { 1, 7, 15 },
                  { 2, 7,  5 },
                  { 2, 7,  8 },
                  { 2, 7, 15 },
                  { 7, 6,  3 }
        })
        {
        }

        using Fixture::SetUp;
        using Fixture::TearDown;

        void SetUp(const ::benchmark::State& state) override
        {
            const std::vector<std::int64_t> ranges{ state.range(0U), state.range(1U),
                                                    state.range(2U) };

            assert(expectedValues.find(ranges) != expectedValues.end());

            actualValues.insert(ranges);
        }

        // NOTE: This is not TearDown as we want to check after _all_ runs are
        // complete.
        ~MultipleRangesFixture() override
        {
            if (actualValues != expectedValues)
            {
                std::cout << "EXPECTED\n";
                for (const auto& v : expectedValues)
                {
                    std::cout << "{";
                    for (const std::int64_t iv : v)
                    {
                        std::cout << iv << ", ";
                    }
                    std::cout << "}\n";
                }
                std::cout << "ACTUAL\n";
                for (const auto& v : actualValues)
                {
                    std::cout << "{";
                    for (const std::int64_t iv : v)
                    {
                        std::cout << iv << ", ";
                    }
                    std::cout << "}\n";
                }
            }
        }

        std::set<std::vector<std::int64_t>> expectedValues;
        std::set<std::vector<std::int64_t>> actualValues;
    };

    BENCHMARK_DEFINE_F(MultipleRangesFixture, Empty)(benchmark::State& state)
    {
        for ([[maybe_unused]] const auto _ : state)
        {
            const std::int64_t product{ state.range(0U) * state.range(1U) * state.range(2U) };
            for (std::int64_t x{ 0 }; x < product; ++x)
            {
                benchmark::DoNotOptimize(x);
            }
        }
    }

    BENCHMARK_REGISTER_F(MultipleRangesFixture, Empty)
        ->RangeMultiplier(2)
        ->Ranges({
            { 1,  2 },
            { 3,  7 },
            { 5, 15 }
    })
        ->Args({ 7, 6, 3 });

    void BM_CheckDefaultArgument(benchmark::State& state)
    {
        // Test that the 'range()' without an argument is the same as 'range(0)'.
        assert(state.range() == state.range(0U));
        assert(state.range() != state.range(1U));
        for ([[maybe_unused]] const auto _ : state)
        {
        }
    }
    BENCHMARK(BM_CheckDefaultArgument)->Ranges({
        { 1,  5 },
        { 6, 10 }
    });

    void BM_MultipleRanges(benchmark::State& st)
    {
        for ([[maybe_unused]] const auto _ : st)
        {
        }
    }
    BENCHMARK(BM_MultipleRanges)->Ranges({
        { 5, 5 },
        { 6, 6 }
    });
} // end namespace

BENCHMARK_MAIN();
