
#pragma once

#include "cpu_collector.hpp"

#include <memory>

std::unique_ptr<CpuCollector> create_cpu_collector();
