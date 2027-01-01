#include <chrono>

int main()
{
    using Clock = std::chrono::steady_clock;
    [[maybe_unused]] const Clock::time_point tp{ Clock::now() };
    return 0;
}
