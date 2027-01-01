#include "benchmark/benchmark_api.h"
#include "benchmark/registration.h"
#include "benchmark/state.h"

#include <cassert>

template <typename T>
class MyFixture : public ::benchmark::Fixture
{
public:
    explicit MyFixture() : data{ 0 } {}

    T data;

    using type = T;
};

BENCHMARK_TEMPLATE_METHOD_F(MyFixture, Foo)(benchmark::State& st)
{
    for ([[maybe_unused]] auto _ : st)
    {
        this->data += static_cast<typename Base::type>(1);
    }
}

BENCHMARK_TEMPLATE_INSTANTIATE_F(MyFixture, Foo, int);
BENCHMARK_TEMPLATE_INSTANTIATE_F(MyFixture, Foo, double);

BENCHMARK_MAIN();
