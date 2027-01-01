#ifndef BENCHMARK_COMMANDLINEFLAGS_H_
#define BENCHMARK_COMMANDLINEFLAGS_H_

#include "benchmark/export.h"

#include <cstdint>
#include <map>
#include <string>

// Macro for referencing flags.
#define FLAG(name) FLAGS_##name

// Macros for declaring flags.
// NOLINTBEGIN(cppcoreguidelines-avoid-non-const-global-variables)
#define BM_DECLARE_bool(name) BENCHMARK_EXPORT extern bool FLAG(name)
#define BM_DECLARE_int32(name) BENCHMARK_EXPORT extern std::int32_t FLAG(name)
#define BM_DECLARE_double(name) BENCHMARK_EXPORT extern double FLAG(name)
#define BM_DECLARE_string(name) BENCHMARK_EXPORT extern std::string FLAG(name)
#define BM_DECLARE_kvpairs(name) \
    BENCHMARK_EXPORT extern std::map<std::string, std::string> FLAG(name)
// NOLINTEND(cppcoreguidelines-avoid-non-const-global-variables)

// Macros for defining flags.
// NOLINTBEGIN(cppcoreguidelines-avoid-non-const-global-variables)
#define BM_DEFINE_bool(name, default_val) \
    BENCHMARK_EXPORT bool FLAG(name) = benchmark::BoolFromEnv(#name, default_val)
#define BM_DEFINE_int32(name, default_val)     \
    BENCHMARK_EXPORT std::int32_t FLAG(name) = \
        benchmark::Int32FromEnv(#name, default_val)
#define BM_DEFINE_double(name, default_val) \
    BENCHMARK_EXPORT double FLAG(name) =    \
        benchmark::DoubleFromEnv(#name, default_val)
#define BM_DEFINE_string(name, default_val)   \
    BENCHMARK_EXPORT std::string FLAG(name) = \
        benchmark::StringFromEnv(#name, default_val)
#define BM_DEFINE_kvpairs(name, default_val)                         \
    BENCHMARK_EXPORT std::map<std::string, std::string> FLAG(name) = \
        benchmark::KvPairsFromEnv(#name, default_val)
// NOLINTEND(cppcoreguidelines-avoid-non-const-global-variables)

namespace benchmark
{

    // Parses a bool from the environment variable corresponding to the given flag.
    //
    // If the variable exists, returns IsTruthyFlagValue() value;  if not,
    // returns the given default value.
    BENCHMARK_EXPORT
    [[nodiscard]] bool BoolFromEnv(const char* const flag, const bool default_val);

    // Parses an Int32 from the environment variable corresponding to the given
    // flag.
    //
    // If the variable exists, returns ParseInt32() value;  if not, returns
    // the given default value.
    BENCHMARK_EXPORT
    [[nodiscard]] std::int32_t Int32FromEnv(const char* const flag, const std::int32_t default_val);

    // Parses an Double from the environment variable corresponding to the given
    // flag.
    //
    // If the variable exists, returns ParseDouble();  if not, returns
    // the given default value.
    BENCHMARK_EXPORT
    [[nodiscard]] double DoubleFromEnv(const char* const flag, const double default_val);

    // Parses a string from the environment variable corresponding to the given
    // flag.
    //
    // If variable exists, returns its value;  if not, returns
    // the given default value.
    BENCHMARK_EXPORT
    [[nodiscard]] const char* StringFromEnv(const char* const flag, const char* const default_val);

    // Parses a set of kvpairs from the environment variable corresponding to the
    // given flag.
    //
    // If variable exists, returns its value;  if not, returns
    // the given default value.
    BENCHMARK_EXPORT
    [[nodiscard]] std::map<std::string, std::string> KvPairsFromEnv(
        const char* const flag, const std::map<std::string, std::string> default_val);

    // Parses a string for a bool flag, in the form of either
    // "--flag=value" or "--flag".
    //
    // In the former case, the value is taken as true if it passes IsTruthyValue().
    //
    // In the latter case, the value is taken as true.
    //
    // On success, stores the value of the flag in *value, and returns
    // true.  On failure, returns false without changing *value.
    BENCHMARK_EXPORT
    [[nodiscard]] bool ParseBoolFlag(const char* const str, const char* const flag, bool* const value);

    // Parses a string for an Int32 flag, in the form of "--flag=value".
    //
    // On success, stores the value of the flag in *value, and returns
    // true.  On failure, returns false without changing *value.
    BENCHMARK_EXPORT
    [[nodiscard]] bool ParseInt32Flag(const char* const str, const char* const flag, std::int32_t* const value);

    // Parses a string for a Double flag, in the form of "--flag=value".
    //
    // On success, stores the value of the flag in *value, and returns
    // true.  On failure, returns false without changing *value.
    BENCHMARK_EXPORT
    [[nodiscard]] bool ParseDoubleFlag(const char* const str, const char* const flag, double* const value);

    // Parses a string for a string flag, in the form of "--flag=value".
    //
    // On success, stores the value of the flag in *value, and returns
    // true.  On failure, returns false without changing *value.
    BENCHMARK_EXPORT
    [[nodiscard]] bool ParseStringFlag(const char* const str, const char* const flag, std::string* const value);

    // Parses a string for a kvpairs flag in the form "--flag=key=value,key=value"
    //
    // On success, stores the value of the flag in *value and returns true. On
    // failure returns false, though *value may have been mutated.
    BENCHMARK_EXPORT
    [[nodiscard]] bool ParseKeyValueFlag(const char* const str, const char* const flag,
                                         std::map<std::string, std::string>* const value);

    // Returns true if the string matches the flag.
    BENCHMARK_EXPORT
    [[nodiscard]] bool IsFlag(const char* const str, const char* const flag);

    // Returns true unless value starts with one of: '0', 'f', 'F', 'n' or 'N', or
    // some non-alphanumeric character. Also returns false if the value matches
    // one of 'no', 'false', 'off' (case-insensitive). As a special case, also
    // returns true if value is the empty string.
    BENCHMARK_EXPORT
    [[nodiscard]] bool IsTruthyFlagValue(const std::string& value);

} // end namespace benchmark

#endif // BENCHMARK_COMMANDLINEFLAGS_H_
