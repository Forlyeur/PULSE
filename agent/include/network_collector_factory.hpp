#pragma once

#include "network_collector.hpp"

#include <memory>

std::unique_ptr<NetworkCollector> create_network_collector();