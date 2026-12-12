
#pragma once

#include "metric_snapshot.hpp"

#include "cpu_collector_factory.hpp"
#include "memory_collector_factory.hpp"
#include "disk_collector_factory.hpp"
#include "network_collector_factory.hpp"
#include "process_collector_factory.hpp"

#include <memory>

class MetricSnapshotCollector
{
public:
    MetricSnapshotCollector();

    MetricSnapshot collect();

private:
    std::unique_ptr<CpuCollector> cpu_collector_;
    std::unique_ptr<MemoryCollector> memory_collector_;
    std::unique_ptr<DiskCollector> disk_collector_;
    std::unique_ptr<NetworkCollector> network_collector_;
    std::unique_ptr<ProcessCollector> process_collector_;
};
