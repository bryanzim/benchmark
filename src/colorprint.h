#ifndef BENCHMARK_COLORPRINT_H_
#define BENCHMARK_COLORPRINT_H_

#include "internal_macros.h"

#include <cstdarg>
#include <iostream>
#include <string>

namespace benchmark
{
    enum LogColor
    {
        COLOR_DEFAULT,
        COLOR_RED,
        COLOR_GREEN,
        COLOR_YELLOW,
        COLOR_BLUE,
        COLOR_MAGENTA,
        COLOR_CYAN,
        COLOR_WHITE
    };

    [[nodiscard]] std::string FormatString(const char* const msg, va_list args)
        PRINTF_FORMAT_STRING_FUNC(1, 0);
    [[nodiscard]] std::string FormatString(const char* const msg, ...)
        PRINTF_FORMAT_STRING_FUNC(1, 2);

    void ColorPrintf(std::ostream& out, const LogColor color, const char* const fmt,
                     va_list args) PRINTF_FORMAT_STRING_FUNC(3, 0);
    void ColorPrintf(std::ostream& out, const LogColor color, const char* const fmt, ...)
        PRINTF_FORMAT_STRING_FUNC(3, 4);

    // Returns true if stdout appears to be a terminal that supports colored
    // output, false otherwise.
    [[nodiscard]] bool IsColorTerminal();

} // end namespace benchmark

#endif // BENCHMARK_COLORPRINT_H_
