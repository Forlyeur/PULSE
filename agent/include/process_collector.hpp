
#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

struct ProcessMetrics
{
    std::uint32_t process_id;
    std::string process_name;

    std::uint64_t memory_bytes;

    double cpu_usage_percent = 0.0;
};

class ProcessCollector
{
public:
    virtual ~ProcessCollector() = default;

    virtual std::optional<std::vector<ProcessMetrics>> collect() = 0;
};
