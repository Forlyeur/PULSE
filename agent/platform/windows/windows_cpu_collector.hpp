
#pragma once

#include "cpu_collector.hpp"

#include <cstdint>

class WindowsCpuCollector : public CpuCollector
{
public:
    std::optional<double> collect_usage() override;

private:
    bool has_previous_sample_ = false;

    std::uint64_t previous_idle_time_ = 0;
    std::uint64_t previous_kernel_time_ = 0;
    std::uint64_t previous_user_time_ = 0;
};
