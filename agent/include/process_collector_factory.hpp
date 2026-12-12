#pragma once

#include "process_collector.hpp"

#include <memory>

std::unique_ptr<ProcessCollector> create_process_collector();