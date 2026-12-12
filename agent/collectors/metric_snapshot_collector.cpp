
#include "metric_snapshot_collector.hpp"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <chrono>

MetricSnapshotCollector::MetricSnapshotCollector()
    : cpu_collector_(create_cpu_collector()),
      memory_collector_(create_memory_collector()),
      disk_collector_(create_disk_collector()),
      network_collector_(create_network_collector()),
      process_collector_(create_process_collector())
{
}

MetricSnapshot MetricSnapshotCollector::collect()
{
    MetricSnapshot snapshot{};

    // Get machine hostname
    char hostname[MAX_COMPUTERNAME_LENGTH + 1]{};
    DWORD hostname_size = sizeof(hostname);

    if (GetComputerNameA(hostname, &hostname_size))
    {
        snapshot.hostname = hostname;
    }
    else
    {
        snapshot.hostname = "unknown";
    }

    // Record collection timestamp
    snapshot.timestamp = std::chrono::system_clock::now();

    // Collect metrics using persistent collectors
    snapshot.cpu_usage = cpu_collector_->collect_usage();
    snapshot.memory = memory_collector_->collect();
    snapshot.disks = disk_collector_->collect();
    snapshot.networks = network_collector_->collect();
    snapshot.processes = process_collector_->collect();

    return snapshot;
}
