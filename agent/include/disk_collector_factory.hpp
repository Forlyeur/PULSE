#pragma once

#include "disk_collector.hpp"

#include <memory>

std::unique_ptr<DiskCollector> create_disk_collector();