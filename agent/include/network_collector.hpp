
#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

struct NetworkMetrics
{
    std::string interface_name;
    std::uint64_t bytes_received;
    std::uint64_t bytes_sent;

    double download_mbps = 0.0;
    double upload_mbps = 0.0;
};

class NetworkCollector
{
public:
    virtual ~NetworkCollector() = default;

    virtual std::optional<std::vector<NetworkMetrics>> collect() = 0;
};
