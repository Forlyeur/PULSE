
#pragma once

#include "memory_collector.hpp"

#include <memory>

std::unique_ptr<MemoryCollector> create_memory_collector();
