#pragma once

#include "disk_collector.hpp"

class WindowsDiskCollector : public DiskCollector
{
public:
    std::optional<std::vector<DiskMetrics>> collect() override;
};