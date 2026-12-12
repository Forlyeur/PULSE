
#pragma once

#include <optional>

struct MemoryMetrics
{
    double usage_percent;
    unsigned long long total_bytes;
    unsigned long long available_bytes;
    unsigned long long used_bytes;
};

class MemoryCollector
{
public:
    virtual ~MemoryCollector() = default;

    virtual std::optional<MemoryMetrics> collect() = 0;
};
