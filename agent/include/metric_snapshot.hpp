
#pragma once

#include "cpu_collector.hpp"
#include "memory_collector.hpp"
#include "disk_collector.hpp"
#include "network_collector.hpp"
#include "process_collector.hpp"

#include <chrono>
#include <optional>
#include <string>
#include <vector>

struct MetricSnapshot
{
    std::string hostname;

    std::chrono::system_clock::time_point timestamp;

    std::optional<double> cpu_usage;

    std::optional<MemoryMetrics> memory;

    std::optional<std::vector<DiskMetrics>> disks;

    std::optional<std::vector<NetworkMetrics>> networks;

    std::optional<std::vector<ProcessMetrics>> processes;
};
