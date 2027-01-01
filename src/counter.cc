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

#include "counter.h"

namespace benchmark
{
    namespace internal
    {

        namespace
        {

            [[nodiscard]] double Finish(const Counter& c, const IterationCount iterations,
                                        const double cpu_time, const double num_threads)
            {
                double v{ c.value };
                if ((c.flags & Counter::kIsRate) != 0)
                {
                    v /= cpu_time;
                }
                if ((c.flags & Counter::kAvgThreads) != 0)
                {
                    v /= num_threads;
                }
                if ((c.flags & Counter::kIsIterationInvariant) != 0)
                {
                    v *= static_cast<double>(iterations);
                }
                if ((c.flags & Counter::kAvgIterations) != 0)
                {
                    v /= static_cast<double>(iterations);
                }

                if ((c.flags & Counter::kInvert) != 0)
                { // Invert is *always* last.
                    v = 1.0 / v;
                }
                return v;
            }

        } // namespace

        void Finish(UserCounters* const l, const IterationCount iterations,
                    const double cpu_time, const double num_threads)
        {
            for (auto& c : *l)
            {
                c.second.value = Finish(c.second, iterations, cpu_time, num_threads);
            }
        }

        void Increment(UserCounters* const l, const UserCounters& r)
        {
            // add counters present in both or just in *l
            for (auto& c : *l)
            {
                const auto it{ r.find(c.first) };
                if (it != r.end())
                {
                    c.second.value = c.second + it->second;
                }
            }
            // add counters present in r, but not in *l
            for (const auto& tc : r)
            {
                const auto it{ l->find(tc.first) };
                if (it == l->end())
                {
                    (*l)[tc.first] = tc.second;
                }
            }
        }

        [[nodiscard]] bool SameNames(const UserCounters& l, const UserCounters& r)
        {
            if (&l == &r)
            {
                return true;
            }
            if (l.size() != r.size())
            {
                return false;
            }
            for (const auto& c : l)
            {
                if (r.find(c.first) == r.end())
                {
                    return false;
                }
            }
            return true;
        }

    } // end namespace internal
} // end namespace benchmark
