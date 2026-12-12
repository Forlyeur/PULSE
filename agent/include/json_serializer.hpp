
#pragma once

#include "metric_snapshot.hpp"

#include <nlohmann/json.hpp>

class JsonSerializer
{
public:
    static nlohmann::json serialize(const MetricSnapshot& snapshot);
};
