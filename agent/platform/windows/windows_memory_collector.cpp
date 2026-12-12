
#include "windows_memory_collector.hpp"

#include <windows.h>

#include <optional>

std::optional<MemoryMetrics> WindowsMemoryCollector::collect()
{
    MEMORYSTATUSEX memory_status{};

    memory_status.dwLength = sizeof(memory_status);

    if (!GlobalMemoryStatusEx(&memory_status))
    {
        return std::nullopt;
    }

    const unsigned long long total_bytes =
        memory_status.ullTotalPhys;

    const unsigned long long available_bytes =
        memory_status.ullAvailPhys;

    const unsigned long long used_bytes =
        total_bytes - available_bytes;

    const double usage_percent =
        memory_status.dwMemoryLoad;

    return MemoryMetrics{
        usage_percent,
        total_bytes,
        available_bytes,
        used_bytes
    };
}
