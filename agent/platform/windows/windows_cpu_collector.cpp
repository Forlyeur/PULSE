
#include "windows_cpu_collector.hpp"
#include "metric_calculations.hpp"

#include <windows.h>
#include <cstdint>
#include <optional>

namespace
{
    std::uint64_t filetime_to_uint64(const FILETIME& time)
    {
        return (static_cast<std::uint64_t>(time.dwHighDateTime) << 32)
             | time.dwLowDateTime;
    }
}

std::optional<double> WindowsCpuCollector::collect_usage()
{
    FILETIME idle_time;
    FILETIME kernel_time;
    FILETIME user_time;

    if (!GetSystemTimes(&idle_time, &kernel_time, &user_time))
    {
        return std::nullopt;
    }

    const std::uint64_t current_idle = filetime_to_uint64(idle_time);
    const std::uint64_t current_kernel = filetime_to_uint64(kernel_time);
    const std::uint64_t current_user = filetime_to_uint64(user_time);

    if (!has_previous_sample_)
    {
        previous_idle_time_ = current_idle;
        previous_kernel_time_ = current_kernel;
        previous_user_time_ = current_user;

        has_previous_sample_ = true;
        return std::nullopt;
    }

    if (current_idle < previous_idle_time_ ||
        current_kernel < previous_kernel_time_ ||
        current_user < previous_user_time_)
    {
        previous_idle_time_ = current_idle;
        previous_kernel_time_ = current_kernel;
        previous_user_time_ = current_user;

        return std::nullopt;
    }

    const std::uint64_t idle_delta =
        current_idle - previous_idle_time_;

    const std::uint64_t kernel_delta =
        current_kernel - previous_kernel_time_;

    const std::uint64_t user_delta =
        current_user - previous_user_time_;

    previous_idle_time_ = current_idle;
    previous_kernel_time_ = current_kernel;
    previous_user_time_ = current_user;

    return calculate_cpu_usage(
        idle_delta,
        kernel_delta,
        user_delta
    );
}
