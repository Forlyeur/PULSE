
#pragma once

#include "memory_collector.hpp"

class WindowsMemoryCollector : public MemoryCollector
{
public:
    std::optional<MemoryMetrics> collect() override;
};
