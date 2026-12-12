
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

struct NetworkSpeed
{
    double download_mbps;
    double upload_mbps;
};

inline std::optional<NetworkSpeed> calculate_network_speed(
    std::uint64_t previous_received,
    std::uint64_t current_received,
    std::uint64_t previous_sent,
    std::uint64_t current_sent,
    double elapsed_seconds)
{
    if (elapsed_seconds <= 0.0 ||
        current_received < previous_received ||
        current_sent < previous_sent)
    {
        return std::nullopt;
    }

    const double download_mbps =
        (static_cast<double>(current_received - previous_received) * 8.0)
        / (elapsed_seconds * 1'000'000.0);

    const double upload_mbps =
        (static_cast<double>(current_sent - previous_sent) * 8.0)
        / (elapsed_seconds * 1'000'000.0);

    return NetworkSpeed{
        download_mbps,
        upload_mbps
    };
}
