
#pragma once

#include "process_collector.hpp"

#include <chrono>
#include <cstdint>
#include <optional>
#include <unordered_map>

class WindowsProcessCollector : public ProcessCollector
{
public:
    std::optional<std::vector<ProcessMetrics>> collect() override;

private:
    struct PreviousSample
    {
        std::uint64_t creation_time;
        std::uint64_t cpu_time;
        std::chrono::steady_clock::time_point timestamp;
    };

    std::unordered_map<std::uint32_t, PreviousSample> previous_samples_;
};
