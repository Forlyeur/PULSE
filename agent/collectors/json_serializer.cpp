
#include "json_serializer.hpp"

#include <chrono>
#include <cstdint>

nlohmann::json JsonSerializer::serialize(
    const MetricSnapshot& snapshot)
{
    nlohmann::json json;

    // Machine information
    json["hostname"] = snapshot.hostname;

    const auto timestamp_ms =
        std::chrono::duration_cast<std::chrono::milliseconds>(
            snapshot.timestamp.time_since_epoch()
        ).count();

    json["timestamp"] = timestamp_ms;

    // CPU
    json["cpu_usage"] = snapshot.cpu_usage.has_value()
        ? nlohmann::json(*snapshot.cpu_usage)
        : nlohmann::json(nullptr);

    // Memory
    if (snapshot.memory.has_value())
    {
        const auto& memory = *snapshot.memory;

        json["memory"] = {
            {"usage_percent", memory.usage_percent},
            {"total_bytes", memory.total_bytes},
            {"available_bytes", memory.available_bytes},
            {"used_bytes", memory.used_bytes}
        };
    }
    else
    {
        json["memory"] = nullptr;
    }

    // Disks
    json["disks"] = nlohmann::json::array();

    if (snapshot.disks.has_value())
    {
        for (const auto& disk : *snapshot.disks)
        {
            json["disks"].push_back({
                {"drive_name", disk.drive_name},
                {"usage_percent", disk.usage_percent},
                {"total_bytes", disk.total_bytes},
                {"available_bytes", disk.available_bytes},
                {"used_bytes", disk.used_bytes}
            });
        }
    }
    else
    {
        json["disks"] = nullptr;
    }

    // Networks
    json["networks"] = nlohmann::json::array();

    if (snapshot.networks.has_value())
    {
        for (const auto& network : *snapshot.networks)
        {
            json["networks"].push_back({
                {"interface_name", network.interface_name},
                {"bytes_received", network.bytes_received},
                {"bytes_sent", network.bytes_sent},
                {"download_mbps", network.download_mbps},
                {"upload_mbps", network.upload_mbps}
            });
        }
    }
    else
    {
        json["networks"] = nullptr;
    }

    // Processes
    json["processes"] = nlohmann::json::array();

    if (snapshot.processes.has_value())
    {
        for (const auto& process : *snapshot.processes)
        {
            json["processes"].push_back({
                {"process_id", process.process_id},
                {"process_name", process.process_name},
                {"memory_bytes", process.memory_bytes},
                {"cpu_usage_percent", process.cpu_usage_percent}
            });
        }
    }
    else
    {
        json["processes"] = nullptr;
    }

    return json;
}
