#ifndef BENCHMARK_API_INTERNAL_H
#define BENCHMARK_API_INTERNAL_H

#include "benchmark/benchmark_api.h"
#include "benchmark/managers.h"
#include "benchmark/reporter.h"
#include "benchmark/sysinfo.h"
#include "commandlineflags.h"

#include <cmath>
#include <cstdint>
#include <iosfwd>
#include <limits>
#include <memory>
#include <string>
#include <vector>

namespace benchmark
{
    namespace internal
    {

        // Information kept per benchmark we may want to run
        class BenchmarkInstance
        {
        public:
            BenchmarkInstance(benchmark::Benchmark* const benchmark, const int family_idx,
                              const int per_family_instance_idx,
                              const std::vector<std::int64_t>& args, const int thread_count);

            [[nodiscard]] constexpr const BenchmarkName& name() const noexcept { return name_; }
            [[nodiscard]] constexpr int family_index() const noexcept { return family_index_; }
            [[nodiscard]] constexpr int per_family_instance_index() const noexcept
            {
                return per_family_instance_index_;
            }
            [[nodiscard]] constexpr AggregationReportMode aggregation_report_mode() const noexcept
            {
                return aggregation_report_mode_;
            }
            [[nodiscard]] constexpr TimeUnit time_unit() const noexcept { return time_unit_; }
            [[nodiscard]] constexpr bool measure_process_cpu_time() const noexcept
            {
                return measure_process_cpu_time_;
            }
            [[nodiscard]] constexpr bool use_real_time() const noexcept { return use_real_time_; }
            [[nodiscard]] constexpr bool use_manual_time() const noexcept { return use_manual_time_; }
            [[nodiscard]] constexpr BigO complexity() const noexcept { return complexity_; }
            [[nodiscard]] constexpr BigOFunc* complexity_lambda() const noexcept
            {
                return complexity_lambda_;
            }
            [[nodiscard]] constexpr const std::vector<Statistics>& statistics() const noexcept
            {
                return statistics_;
            }
            [[nodiscard]] constexpr int repetitions() const noexcept { return repetitions_; }
            [[nodiscard]] constexpr double min_time() const noexcept { return min_time_; }
            [[nodiscard]] constexpr double min_warmup_time() const noexcept
            {
                return min_warmup_time_;
            }
            [[nodiscard]] constexpr IterationCount iterations() const noexcept
            {
                return iterations_;
            }
            [[nodiscard]] constexpr int threads() const noexcept { return threads_; }
            void Setup() const;
            void Teardown() const;
            [[nodiscard]] constexpr const auto& GetUserThreadRunnerFactory() const noexcept
            {
                return benchmark_.threadrunner_;
            }

            [[nodiscard]] State Run(const IterationCount iters, const int thread_id, internal::ThreadTimer* const timer,
                                    internal::ThreadManager* const manager,
                                    internal::PerfCountersMeasurement* const perf_counters_measurement,
                                    ProfilerManager* const profiler_manager,
                                    MemoryManager* const memory_manager = nullptr) const;

        private:
            BenchmarkName name_;
            benchmark::Benchmark& benchmark_;
            const int family_index_;
            const int per_family_instance_index_;
            AggregationReportMode aggregation_report_mode_;
            const std::vector<std::int64_t>& args_;
            TimeUnit time_unit_;
            bool measure_process_cpu_time_;
            bool use_real_time_;
            bool use_manual_time_;
            BigO complexity_;
            BigOFunc* complexity_lambda_;
            UserCounters counters_;
            const std::vector<Statistics>& statistics_;
            int repetitions_;
            double min_time_;
            double min_warmup_time_;
            IterationCount iterations_;
            int threads_; // Number of concurrent threads to us

            callback_function setup_;
            callback_function teardown_;
        };

        BENCHMARK_EXPORT
        [[nodiscard]] bool FindBenchmarksInternal(const std::string& re,
                                                  std::vector<BenchmarkInstance>* const benchmarks,
                                                  std::ostream* const Err);

        [[nodiscard]] bool IsZero(const double n);

        BENCHMARK_EXPORT
        [[nodiscard]] ConsoleReporter::OutputOptions GetOutputOptions(const bool force_no_color = false);

    } // end namespace internal
} // end namespace benchmark

#endif // BENCHMARK_API_INTERNAL_H
