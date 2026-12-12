#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

struct DiskMetrics
{
    std::string drive_name;
    double usage_percent;
    std::uint64_t total_bytes;
    std::uint64_t available_bytes;
    std::uint64_t used_bytes;
};

class DiskCollector
{
public:
    virtual ~DiskCollector() = default;

    virtual std::optional<std::vector<DiskMetrics>> collect() = 0;
};