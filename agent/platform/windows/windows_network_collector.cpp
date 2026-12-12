
#include "windows_network_collector.hpp"
#include "metric_calculations.hpp"

#include <windows.h>
#include <iphlpapi.h>

#include <chrono>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#pragma comment(lib, "iphlpapi.lib")

namespace
{
    std::string wide_to_utf8(const wchar_t* text)
    {
        if (text == nullptr)
        {
            return {};
        }

        const int size = WideCharToMultiByte(
            CP_UTF8, 0, text, -1, nullptr, 0, nullptr, nullptr
        );

        if (size <= 1)
        {
            return {};
        }

        std::string result(size - 1, '\0');

        WideCharToMultiByte(
            CP_UTF8, 0, text, -1,
            result.data(), size, nullptr, nullptr
        );

        return result;
    }
}

std::optional<std::vector<NetworkMetrics>>
WindowsNetworkCollector::collect()
{
    ULONG buffer_size = 0;

    DWORD result = GetIfTable(
        nullptr,
        &buffer_size,
        FALSE
    );

    if (result != ERROR_INSUFFICIENT_BUFFER)
    {
        return std::nullopt;
    }

    std::vector<unsigned char> buffer(buffer_size);

    auto* table = reinterpret_cast<PMIB_IFTABLE>(
        buffer.data()
    );

    result = GetIfTable(
        table,
        &buffer_size,
        FALSE
    );

    if (result != NO_ERROR)
    {
        return std::nullopt;
    }

    const auto current_time = std::chrono::steady_clock::now();

    std::vector<NetworkMetrics> metrics;

    for (DWORD i = 0; i < table->dwNumEntries; ++i)
    {
        const MIB_IFROW& adapter = table->table[i];

        if (adapter.dwType == MIB_IF_TYPE_LOOPBACK)
        {
            continue;
        }

        const std::string name = wide_to_utf8(adapter.wszName);

        const std::uint64_t received = adapter.dwInOctets;
        const std::uint64_t sent = adapter.dwOutOctets;

        double download_mbps = 0.0;
        double upload_mbps = 0.0;

        const auto previous = previous_samples_.find(name);

        if (previous != previous_samples_.end())
        {
            const double elapsed_seconds =
                std::chrono::duration<double>(
                    current_time - previous->second.timestamp
                ).count();

            const auto speed = calculate_network_speed(
                previous->second.bytes_received,
                received,
                previous->second.bytes_sent,
                sent,
                elapsed_seconds
            );

            if (speed.has_value())
            {
                download_mbps = speed->download_mbps;
                upload_mbps = speed->upload_mbps;
            }
        }

        previous_samples_[name] = {
            received,
            sent,
            current_time
        };

        metrics.push_back({
            name,
            received,
            sent,
            download_mbps,
            upload_mbps
        });
    }

    return metrics;
}
