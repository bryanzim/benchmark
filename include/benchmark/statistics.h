// Copyright 2015 Google Inc. All rights reserved.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#ifndef BENCHMARK_STATISTICS_H_
#define BENCHMARK_STATISTICS_H_

#include "benchmark/types.h"

#include <cassert>
#include <cstdint>
#include <string>
#include <vector>

namespace benchmark
{

    enum BigO
    {
        oNone,
        o1,
        oN,
        oNSquared,
        oNCubed,
        oLogN,
        oNLogN,
        oAuto,
        oLambda
    };

    using ComplexityN = std::int64_t;

    class OptionalComplexityN
    {
    public:
        static constexpr bool is_valid_value(const std::int64_t v) noexcept
        {
            return v >= 0;
        }

        explicit constexpr OptionalComplexityN() noexcept : n_{ -1 } {}

        explicit OptionalComplexityN(const std::int64_t n) : n_{ n }
        {
            assert(is_valid_value(n) && "Complexity N must be non-negative");
        }

        constexpr bool has_value() const noexcept { return is_valid_value(n_); }

        ComplexityN value() const noexcept
        {
            assert(has_value() && "Did you forget to call SetComplexityN?");
            return n_;
        }

    private:
        ComplexityN n_;
    };

    enum StatisticUnit
    {
        kTime,
        kPercentage
    };

    using BigOFunc = double(ComplexityN);

    using StatisticsFunc = double(const std::vector<double>&);

    namespace internal
    {
        struct Statistics
        {
            std::string name_;
            StatisticsFunc* compute_;
            StatisticUnit unit_;

            Statistics(const std::string& name, StatisticsFunc* const compute,
                       const StatisticUnit unit = kTime)
                : name_{ name }, compute_{ compute }, unit_{ unit } {}
        };

        enum AggregationReportMode : unsigned
        {
            ARM_Unspecified = 0U,
            ARM_Default = 1U << 0U,
            ARM_FileReportAggregatesOnly = 1U << 1U,
            ARM_DisplayReportAggregatesOnly = 1U << 2U,
            ARM_ReportAggregatesOnly =
                ARM_FileReportAggregatesOnly | ARM_DisplayReportAggregatesOnly
        };

        enum Skipped : unsigned
        {
            NotSkipped = 0U,
            SkippedWithMessage,
            SkippedWithError
        };

    } // namespace internal

} // namespace benchmark

#endif // BENCHMARK_STATISTICS_H_
