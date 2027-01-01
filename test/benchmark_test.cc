#include "benchmark/registration.h"
#include "benchmark/state.h"
#include "benchmark/utils.h"

#include <cassert>

#include <array>
#include <chrono>
#include <cmath>
#include <complex>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <list>
#include <mutex>
#include <optional>
#include <set>
#include <sstream>
#include <string>
#include <thread>
#include <type_traits>
#include <utility>
#include <vector>

#if defined(__GNUC__)
#define BENCHMARK_NOINLINE __attribute__((noinline))
#else
#define BENCHMARK_NOINLINE
#endif

namespace
{

    [[nodiscard]] int BENCHMARK_NOINLINE Factorial(const int n) noexcept
    {
        return (n == 1) ? 1 : n * Factorial(n - 1);
    }

    [[nodiscard]] double CalculatePi(const int depth) noexcept
    {
        double pi{ 0.0 };
        for (int i{ 0 }; i < depth; ++i)
        {
            const double numerator{ static_cast<double>(((i % 2) * 2) - 1) };
            const double denominator{ static_cast<double>((2 * i) - 1) };
            pi += numerator / denominator;
        }
        return (pi - 1.0) * 4;
    }

    [[nodiscard]] std::set<std::int64_t> ConstructRandomSet(const std::int64_t size)
    {
        std::set<std::int64_t> s;
        for (std::int64_t i{ 0 }; i < size; ++i)
        {
            s.insert(s.end(), i);
        }
        return s;
    }

    // NOLINTBEGIN(cppcoreguidelines-avoid-non-const-global-variables)
    std::mutex test_vector_mu;
    std::optional<std::vector<int>> test_vector;
    // NOLINTEND(cppcoreguidelines-avoid-non-const-global-variables)

    void BM_Factorial(benchmark::State& state)
    {
        int fac_42{ 0 };
        for ([[maybe_unused]] const auto _ : state)
        {
            fac_42 = Factorial(8);
        }
        // Prevent compiler optimizations
        std::stringstream ss;
        ss << fac_42;
        state.SetLabel(ss.str());
    }
    BENCHMARK(BM_Factorial);
    BENCHMARK(BM_Factorial)->UseRealTime();

    void BM_CalculatePiRange(benchmark::State& state)
    {
        double pi{ 0.0 };
        for ([[maybe_unused]] const auto _ : state)
        {
            pi = CalculatePi(static_cast<int>(state.range(0U)));
        }
        std::stringstream ss;
        ss << pi;
        state.SetLabel(ss.str());
    }
    BENCHMARK_RANGE(BM_CalculatePiRange, 1, 1024 * 1024);

    void BM_CalculatePi(benchmark::State& state)
    {
        static constexpr int depth{ 1024 };
        for ([[maybe_unused]] const auto _ : state)
        {
            double pi{ CalculatePi(depth) };
            benchmark::DoNotOptimize(pi);
        }
    }
    BENCHMARK(BM_CalculatePi)->Threads(8);
    BENCHMARK(BM_CalculatePi)->ThreadRange(1, 32);
    BENCHMARK(BM_CalculatePi)->ThreadPerCpu();

    void BM_SetInsert(benchmark::State& state)
    {
        std::set<std::int64_t> data;
        for ([[maybe_unused]] const auto _ : state)
        {
            state.PauseTiming();
            data = ConstructRandomSet(state.range(0U));
            state.ResumeTiming();
            for (std::int64_t j{ 0 }; j < state.range(1U); ++j)
            {
                data.insert(std::rand());
            }
        }
        state.SetItemsProcessed(state.iterations() * state.range(1U));
        state.SetBytesProcessed(state.iterations() * state.range(1U) *
                                static_cast<std::int64_t>(sizeof(int)));
    }

    // Test many inserts at once to reduce the total iterations needed. Otherwise,
    // the slower, non-timed part of each iteration will make the benchmark take
    // forever.
    BENCHMARK(BM_SetInsert)->Ranges({
        { 1 << 10, 8 << 10 },
        {     128,     512 }
    });

    template <typename Container,
              typename ValueType = typename Container::value_type>
    void BM_Sequential(benchmark::State& state)
    {
        const ValueType v{ 42 };
        for ([[maybe_unused]] const auto _ : state)
        {
            Container c;
            for (std::int64_t i{ state.range(0U) }; --i;)
            {
                c.push_back(v);
            }
        }
        const std::int64_t items_processed{ state.iterations() * state.range(0U) };
        state.SetItemsProcessed(items_processed);
        state.SetBytesProcessed(items_processed * static_cast<std::int64_t>(sizeof(v)));
    }
    BENCHMARK_TEMPLATE2(BM_Sequential, std::vector<int>, int)
        ->Range(1 << 0, 1 << 10);
    BENCHMARK_TEMPLATE(BM_Sequential, std::list<int>)->Range(1 << 0, 1 << 10);
    // Test the variadic version of BENCHMARK_TEMPLATE in C++11 and beyond.
    BENCHMARK_TEMPLATE(BM_Sequential, std::vector<int>, int)->Arg(512);

    void BM_StringCompare(benchmark::State& state)
    {
        const std::size_t len{ static_cast<std::size_t>(state.range(0U)) };
        const std::string s1(len, '-');
        const std::string s2(len, '-');
        for ([[maybe_unused]] const auto _ : state)
        {
            auto comp{ s1.compare(s2) };
            benchmark::DoNotOptimize(comp);
        }
    }
    BENCHMARK(BM_StringCompare)->Range(1, 1 << 20);

    void BM_SetupTeardown(benchmark::State& state)
    {
        if (state.thread_index() == 0)
        {
            // No need to lock test_vector_mu here as this is running single-threaded.
            test_vector = std::vector<int>();
        }
        int i{ 0 };
        for ([[maybe_unused]] const auto _ : state)
        {
            const std::lock_guard<std::mutex> l(test_vector_mu);
            if (i % 2 == 0)
            {
                test_vector->push_back(i);
            }
            else
            {
                test_vector->pop_back();
            }
            ++i;
        }
        if (state.thread_index() == 0)
        {
            test_vector.reset();
        }
    }
    BENCHMARK(BM_SetupTeardown)->ThreadPerCpu();

    void BM_LongTest(benchmark::State& state)
    {
        double tracker{ 0.0 };
        for ([[maybe_unused]] const auto _ : state)
        {
            for (std::int64_t i{ 0 }; i < state.range(0U); ++i)
            {
                benchmark::DoNotOptimize(tracker += static_cast<double>(i));
            }
        }
    }
    BENCHMARK(BM_LongTest)->Range(1 << 16, 1 << 28);

    void BM_ParallelMemset(benchmark::State& state)
    {
        const std::int64_t size{ state.range(0U) / static_cast<std::int64_t>(sizeof(int)) };
        const int thread_size{ static_cast<int>(size) / state.threads() };
        const int from{ thread_size * state.thread_index() };
        const int to{ from + thread_size };

        if (state.thread_index() == 0)
        {
            test_vector = std::vector<int>(static_cast<std::size_t>(size));
        }

        for ([[maybe_unused]] const auto _ : state)
        {
            for (int i{ from }; i < to; ++i)
            {
                // No need to lock test_vector_mu as ranges
                // do not overlap between threads.
                benchmark::DoNotOptimize(test_vector->at(static_cast<std::size_t>(i)) = 1);
            }
        }

        if (state.thread_index() == 0)
        {
            test_vector.reset();
        }
    }
    BENCHMARK(BM_ParallelMemset)->Arg(10 << 20)->ThreadRange(1, 4);

    void BM_ManualTiming(benchmark::State& state)
    {
        std::int64_t slept_for{ 0 };
        const std::int64_t microseconds{ state.range(0U) };
        const std::chrono::duration<double, std::micro> sleep_duration{
            static_cast<double>(microseconds)
        };

        for ([[maybe_unused]] const auto _ : state)
        {
            const auto start{ std::chrono::high_resolution_clock::now() };
            // Simulate some useful workload with a sleep
            std::this_thread::sleep_for(
                std::chrono::duration_cast<std::chrono::nanoseconds>(sleep_duration));
            const auto end{ std::chrono::high_resolution_clock::now() };

            const auto elapsed{
                std::chrono::duration_cast<std::chrono::duration<double>>(end - start)
            };

            state.SetIterationTime(elapsed.count());
            slept_for += microseconds;
        }
        state.SetItemsProcessed(slept_for);
    }
    BENCHMARK(BM_ManualTiming)->Range(1, 1 << 14)->UseRealTime();
    BENCHMARK(BM_ManualTiming)->Range(1, 1 << 14)->UseManualTime();

    template <class... Args>
    void BM_with_args(benchmark::State& state, [[maybe_unused]] Args&&... args)
    {
        for ([[maybe_unused]] const auto _ : state)
        {
        }
    }
    BENCHMARK_CAPTURE(BM_with_args, int_test, 42, 43, 44);
    BENCHMARK_CAPTURE(BM_with_args, string_and_pair_test, std::string("abc"),
                      std::pair<int, double>(42, 3.8));

    void BM_non_template_args(benchmark::State& state,
                              [[maybe_unused]] const int unused_int,
                              [[maybe_unused]] const double unused_double)
    {
        while (state.KeepRunning())
        {
        }
    }
    BENCHMARK_CAPTURE(BM_non_template_args, basic_test, 0, 0);

    template <class T, class U, class... ExtraArgs>
    void BM_template2_capture(benchmark::State& state,
                              [[maybe_unused]] ExtraArgs&&... extra_args)
    {
        static_assert(std::is_same<T, void>::value, "");
        static_assert(std::is_same<U, char*>::value, "");
        static_assert(std::is_same<ExtraArgs..., unsigned int>::value, "");
        const std::array<unsigned int, sizeof...(ExtraArgs)> dummy{ extra_args... };
        assert(dummy[0U] == 42U);
        for ([[maybe_unused]] const auto _ : state)
        {
        }
    }
    BENCHMARK_TEMPLATE2_CAPTURE(BM_template2_capture, void, char*, foo, 42U);
    BENCHMARK_CAPTURE((BM_template2_capture<void, char*>), foo, 42U);

    template <class T, class... ExtraArgs>
    void BM_template1_capture(benchmark::State& state,
                              [[maybe_unused]] ExtraArgs&&... extra_args)
    {
        static_assert(std::is_same<T, void>::value, "");
        static_assert(std::is_same<ExtraArgs..., unsigned long>::value, "");
        const std::array<unsigned long, sizeof...(ExtraArgs)> dummy{ extra_args... };
        assert(dummy[0U] == 24UL);
        for ([[maybe_unused]] const auto _ : state)
        {
        }
    }
    BENCHMARK_TEMPLATE1_CAPTURE(BM_template1_capture, void, foo, 24UL);
    BENCHMARK_CAPTURE(BM_template1_capture<void>, foo, 24UL);

    void BM_ThreadRanges(benchmark::State& st)
    {
        switch (st.range(0U))
        {
        case 1:
            assert((st.threads() == 1) || (st.threads() == 2) || (st.threads() == 4) ||
                   (st.threads() == 8));
            break;
        case 2:
            assert((st.threads() == 1) || (st.threads() == 4) || (st.threads() == 16));
            break;
        case 3:
            assert((st.threads() == 2) || (st.threads() == 4) || (st.threads() == 16) ||
                   (st.threads() == 32));
            break;
        default:
            assert(false && "Invalid test case number");
        }
        while (st.KeepRunning())
        {
        }
    }
    BENCHMARK(BM_ThreadRanges)->Arg(1)->ThreadRange(1, 8);
    BENCHMARK(BM_ThreadRanges)->Arg(2)->ThreadRange(1, 16, 4);
    BENCHMARK(BM_ThreadRanges)->Arg(3)->ThreadRange(2, 32, 4);

    void BM_DenseThreadRanges(benchmark::State& st)
    {
        switch (st.range(0U))
        {
        case 1:
            assert((st.threads() == 1) || (st.threads() == 2) || (st.threads() == 3));
            break;
        case 2:
            assert((st.threads() == 1) || (st.threads() == 3) || (st.threads() == 4));
            break;
        case 3:
            assert((st.threads() == 5) || (st.threads() == 8) || (st.threads() == 11) ||
                   (st.threads() == 14));
            break;
        default:
            assert(false && "Invalid test case number");
        }
        while (st.KeepRunning())
        {
        }
    }
    BENCHMARK(BM_DenseThreadRanges)->Arg(1)->DenseThreadRange(1, 3);
    BENCHMARK(BM_DenseThreadRanges)->Arg(2)->DenseThreadRange(1, 4, 2);
    BENCHMARK(BM_DenseThreadRanges)->Arg(3)->DenseThreadRange(5, 14, 3);

    void BM_BenchmarkName(benchmark::State& state)
    {
        for ([[maybe_unused]] const auto _ : state)
        {
        }

        // Check that the benchmark name is passed correctly to `state`.
        assert("BM_BenchmarkName" == state.name());
    }
    BENCHMARK(BM_BenchmarkName);

    // regression test for #1446
    template <typename type>
    void BM_templated_test(benchmark::State& state)
    {
        for ([[maybe_unused]] const auto _ : state)
        {
            type created_string;
            benchmark::DoNotOptimize(created_string);
        }
    }

    const auto BM_templated_test_double = BM_templated_test<std::complex<double>>;
    BENCHMARK(BM_templated_test_double);
} // end namespace

BENCHMARK_MAIN();
