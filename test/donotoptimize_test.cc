#include "benchmark/benchmark_api.h"
#include "benchmark/utils.h"

#include <array>
#include <cstdint>

namespace
{
#if defined(__GNUC__)
    std::int64_t double_up(const std::int64_t x) __attribute__((const));
#endif
    [[nodiscard]] std::int64_t double_up(const std::int64_t x) { return x * 2; }
} // namespace

// Using DoNotOptimize on types like BitRef seem to cause a lot of problems
// with the inline assembly on both GCC and Clang.
struct BitRef
{
    int index;
    unsigned char& byte;

public:
    [[nodiscard]] static BitRef Make()
    {
        static std::array<unsigned char, 2U> arr{};
        const BitRef b(1, arr[0U]);
        return b;
    }

private:
    BitRef(const int i, unsigned char& b) : index{ i }, byte{ b } {}
};

// A type with a const data member cannot be an asm output operand; passing one
// to DoNotOptimize used to fail to compile. See issue #1997.
struct ConstMember
{
    explicit ConstMember() : value() {}
    const int value;
};

// Same, but too large to be passed in a register.
struct BigConstMember
{
    explicit BigConstMember() : value(), padding() {}
    const int value;
    std::array<int, 16U> padding{};
};

// DoNotOptimize is typically reached through a deduced non-const reference,
// which is how the types above escape the deprecated const-ref overload.
template <class Tp>
void PassByReference(Tp& value)
{
    benchmark::DoNotOptimize(value);
}

int main(int argc, char* argv[])
{
    benchmark::MaybeReenterWithoutASLR(argc, argv);

    // this test verifies compilation of DoNotOptimize() for some types

    std::array<char, 1U> buffer1{};
    benchmark::DoNotOptimize(buffer1);

    std::array<char, 2U> buffer2{};
    benchmark::DoNotOptimize(buffer2);

    std::array<char, 3U> buffer3{};
    benchmark::DoNotOptimize(buffer3);

    std::array<char, 8U> buffer8{};
    benchmark::DoNotOptimize(buffer8);

    std::array<char, 20U> buffer20{};
    benchmark::DoNotOptimize(buffer20);

    std::array<char, 1024U> buffer1024{};
    benchmark::DoNotOptimize(buffer1024);
    char* bptr{ buffer1024.data() };
    benchmark::DoNotOptimize(bptr);

    int x{ 123 };
    benchmark::DoNotOptimize(x);
    int* xp{ &x };
    benchmark::DoNotOptimize(xp);
    benchmark::DoNotOptimize(x += 42);

    std::int64_t y{ double_up(x) };
    benchmark::DoNotOptimize(y);

    // These tests are to e
    BitRef lval{ BitRef::Make() };
    benchmark::DoNotOptimize(lval);

    // Check that accept rvalue.
    benchmark::DoNotOptimize(BitRef::Make());

    ConstMember cm;
    benchmark::DoNotOptimize(cm);
    PassByReference(cm);
    benchmark::DoNotOptimize(ConstMember());

    BigConstMember bcm;
    benchmark::DoNotOptimize(bcm);
    PassByReference(bcm);
    benchmark::DoNotOptimize(BigConstMember());
}
