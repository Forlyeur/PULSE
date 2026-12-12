
#pragma once

#include "network_collector.hpp"

#include <chrono>
#include <cstdint>
#include <optional>
#include <string>
#include <unordered_map>

class WindowsNetworkCollector : public NetworkCollector
{
public:
    std::optional<std::vector<NetworkMetrics>> collect() override;

private:
    struct PreviousSample
    {
        std::uint64_t bytes_received;
        std::uint64_t bytes_sent;
        std::chrono::steady_clock::time_point timestamp;
    };

    std::unordered_map<std::string, PreviousSample> previous_samples_;
};
