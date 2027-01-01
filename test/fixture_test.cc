#include "benchmark/benchmark_api.h"
#include "benchmark/registration.h"
#include "benchmark/state.h"

#include <cassert>

#include <memory>

#define FIXTURE_BECHMARK_NAME MyFixture

class FIXTURE_BECHMARK_NAME : public ::benchmark::Fixture
{
public:
    explicit FIXTURE_BECHMARK_NAME() = default;

    using Fixture::SetUp;
    using Fixture::TearDown;

    void SetUp(const ::benchmark::State& state) override
    {
        if (state.thread_index() == 0)
        {
            assert(data.get() == nullptr);
            data.reset(new int{ 42 });
        }
    }

    void TearDown(const ::benchmark::State& state) override
    {
        if (state.thread_index() == 0)
        {
            assert(data.get() != nullptr);
            data.reset();
        }
    }

    ~FIXTURE_BECHMARK_NAME() override { assert(data == nullptr); }

    std::unique_ptr<int> data;
};

BENCHMARK_F(FIXTURE_BECHMARK_NAME, Foo)(benchmark::State& st)
{
    assert(data.get() != nullptr);
    assert(*data == 42);
    for ([[maybe_unused]] const auto _ : st)
    {
    }
}

BENCHMARK_DEFINE_F(FIXTURE_BECHMARK_NAME, Bar)(benchmark::State& st)
{
    if (st.thread_index() == 0)
    {
        assert(data.get() != nullptr);
        assert(*data == 42);
    }
    for ([[maybe_unused]] const auto _ : st)
    {
        assert(data.get() != nullptr);
        assert(*data == 42);
    }
    st.SetItemsProcessed(st.range(0U));
}
BENCHMARK_REGISTER_F(FIXTURE_BECHMARK_NAME, Bar)->Arg(42);
BENCHMARK_REGISTER_F(FIXTURE_BECHMARK_NAME, Bar)->Arg(42)->ThreadPerCpu();

BENCHMARK_MAIN();
