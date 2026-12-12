
#include "cpu_collector_factory.hpp"
#include "memory_collector_factory.hpp"
#include "disk_collector_factory.hpp"
#include "network_collector_factory.hpp"

#include <chrono>
#include <iomanip>
#include <iostream>
#include <thread>

int main()
{
    auto cpu_collector = create_cpu_collector();
    auto memory_collector = create_memory_collector();
    auto disk_collector = create_disk_collector();
    auto network_collector = create_network_collector();

    while (true)
    {
        const auto cpu_usage = cpu_collector->collect_usage();
        const auto memory_metrics = memory_collector->collect();
        const auto disk_metrics = disk_collector->collect();
        const auto network_metrics = network_collector->collect();

        std::cout << "\033[2J\033[H";

        std::cout << "============================\n";
        std::cout << "     PULSE MONITORING AGENT\n";
        std::cout << "============================\n\n";

        // CPU
        if (cpu_usage.has_value())
        {
            std::cout << std::fixed << std::setprecision(2)
                      << "CPU Usage: " << *cpu_usage << "%\n";
        }
        else
        {
            std::cout << "CPU Usage: Collecting baseline...\n";
        }

        // Memory
        if (memory_metrics.has_value())
        {
            const auto& memory = *memory_metrics;

            const double total_gb =
                static_cast<double>(memory.total_bytes) /
                (1024.0 * 1024.0 * 1024.0);

            const double used_gb =
                static_cast<double>(memory.used_bytes) /
                (1024.0 * 1024.0 * 1024.0);

            std::cout << "RAM Usage: " << memory.usage_percent << "%\n";
            std::cout << "RAM Used: "
                      << used_gb << " GiB / "
                      << total_gb << " GiB\n";
        }
        else
        {
            std::cout << "RAM Usage: Unavailable\n";
        }

        // Disk
        std::cout << "\nDISK STORAGE\n";

        if (disk_metrics.has_value())
        {
            for (const auto& disk : *disk_metrics)
            {
                const double total_gb =
                    static_cast<double>(disk.total_bytes) /
                    (1024.0 * 1024.0 * 1024.0);

                const double used_gb =
                    static_cast<double>(disk.used_bytes) /
                    (1024.0 * 1024.0 * 1024.0);

                std::cout << disk.drive_name
                          << " Usage: " << disk.usage_percent << "%\n";

                std::cout << "  Used: "
                          << used_gb << " GiB / "
                          << total_gb << " GiB\n";
            }
        }
        else
        {
            std::cout << "Disk Usage: Unavailable\n";
        }

        // Network
        
        // Network
        std::cout << "\nNETWORK INTERFACES\n";

        if (network_metrics.has_value())
        {
            for (const auto& network : *network_metrics)
            {
                std::cout << network.interface_name << '\n';

                std::cout << "  Download: "
                          << std::fixed << std::setprecision(2)
                          << network.download_mbps << " Mbps\n";

                std::cout << "  Upload: "
                          << network.upload_mbps << " Mbps\n";

                std::cout << "  Received: "
                          << network.bytes_received << " bytes\n";

                std::cout << "  Sent: "
                          << network.bytes_sent << " bytes\n";
            }
        }
        else
        {
            std::cout << "Network: Unavailable\n";
        }

    }

    return 0;
}
