#include "windows_disk_collector.hpp"

#include <windows.h>

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

std::optional<std::vector<DiskMetrics>> WindowsDiskCollector::collect()
{
    const DWORD drives = GetLogicalDrives();

    if (drives == 0)
    {
        return std::nullopt;
    }

    std::vector<DiskMetrics> metrics;

    for (wchar_t drive = L'A'; drive <= L'Z'; ++drive)
    {
        const DWORD drive_index = drive - L'A';

        if ((drives & (1UL << drive_index)) == 0)
        {
            continue;
        }

        const std::wstring root_path = {
            drive, L':', L'\\', L'\0'
        };

        ULARGE_INTEGER total_bytes{};
        ULARGE_INTEGER total_free_bytes{};

        if (!GetDiskFreeSpaceExW(
                root_path.c_str(),
                nullptr,
                &total_bytes,
                &total_free_bytes))
        {
            continue;
        }

        const std::uint64_t total = total_bytes.QuadPart;
        const std::uint64_t available = total_free_bytes.QuadPart;

        if (total == 0 || available > total)
        {
            continue;
        }

        const std::uint64_t used = total - available;

        const double usage_percent =
            100.0 * static_cast<double>(used) /
            static_cast<double>(total);

        metrics.push_back({
            std::string(1, static_cast<char>(drive)) + ":\\",
            usage_percent,
            total,
            available,
            used
        });
    }

    return metrics;
}