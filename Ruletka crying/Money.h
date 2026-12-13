#pragma once

#include <cstdint>
#include <string>
#include <algorithm>

using Money = std::int64_t;

// Formats money for display without changing its actual value.

inline std::string formatMoney(Money value)
{
    static const char* /*Pointer?*/ suffixes[] = {
        "", "K", "M", "B", "T", "Qa", "Qi"
    };

    bool negative = value < 0;
    std::uint64_t magnitude = negative
        ? static_cast<std::uint64_t>(-(value + 1)) + 1
        : static_cast<std::uint64_t>(value);

    long double scaled = static_cast<long double>(magnitude);
    int suffixIndex = 0;

    while (scaled >= 1000.0L && suffixIndex < 6) {
        scaled /= 1000.0L;
        ++suffixIndex;
    }

std::string result;

if (suffixIndex == 0) {
    result = std::to_string(magnitude);
}
else {
    
    long double rounded = static_cast<long double>(
        static_cast<std::uint64_t>(scaled * 10.0L + 0.5L)
        ) / 10.0L;

    if (rounded >= 1000.0L && suffixIndex < 6) {
        rounded /= 1000.0L;
        ++suffixIndex;
    }

    auto whole = static_cast<std::uint64_t>(rounded);
    auto decimal = static_cast<unsigned int>(
        (rounded - static_cast<long double>(whole)) * 10.0L + 0.5L
        );

    result = std::to_string(whole);
    if (decimal != 0) {
        result += "." + std::to_string(decimal);
    }
    result += suffixes[suffixIndex];
}

if (negative) result.insert(result.begin(), '-');
return result;
}

// Adds a positive or negative amount without overflowing Money.
inline Money safeMoneyAdd(Money current, Money change)
{
    constexpr Money maxMoney = INT64_MAX;
    constexpr Money minMoney = INT64_MIN;

    if (change > 0 && current > maxMoney - change) return maxMoney;
    if (change < 0 && current < minMoney - change) return minMoney;
    return current + change;
}