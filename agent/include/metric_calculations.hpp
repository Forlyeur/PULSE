
#pragma once

#include <algorithm>
#include <cstdint>
#include <optional>

inline std::optional<double> calculate_cpu_usage(
    std::uint64_t idle_delta,
    std::uint64_t kernel_delta,
    std::uint64_t user_delta)
{
    const std::uint64_t total_delta = kernel_delta + user_delta;

    if (total_delta == 0 || idle_delta > total_delta)
    {
        return std::nullopt;
    }

    const double usage =
        100.0 * (1.0 - static_cast<double>(idle_delta) /
                         static_cast<double>(total_delta));

    return std::clamp(usage, 0.0, 100.0);
}
