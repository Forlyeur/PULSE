
#pragma once

#include <optional>

class CpuCollector
{
public:
    virtual ~CpuCollector() = default;

    virtual std::optional<double> collect_usage() = 0;
};
