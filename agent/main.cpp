
#include "cpu_collector_factory.hpp"
#include "memory_collector_factory.hpp"

#include <chrono>
#include <iomanip>
#include <iostream>
#include <thread>

int main()
{
    auto cpu_collector = create_cpu_collector();
    auto memory_collector = create_memory_collector();

    std::cout << "============================\n";
    std::cout << "     PULSE MONITORING AGENT\n";
    std::cout << "============================\n";

    std::cout << "Monitoring system resources...\n\n";

    while (true)
    {
        const auto cpu_usage = cpu_collector->collect_usage();
        const auto memory_metrics = memory_collector->collect();

        std::cout << "\033[2J\033[H";

        std::cout << "============================\n";
        std::cout << "     PULSE MONITORING AGENT\n";
        std::cout << "============================\n\n";

        if (cpu_usage.has_value())
        {
            std::cout << std::fixed << std::setprecision(2)
                      << "CPU Usage: "
                      << *cpu_usage << "%\n";
        }
        else
        {
            std::cout << "CPU Usage: Collecting baseline...\n";
        }

        if (memory_metrics.has_value())
        {
            const auto& memory = *memory_metrics;

            const double total_gb =
                static_cast<double>(memory.total_bytes) /
                (1024.0 * 1024.0 * 1024.0);

            const double used_gb =
                static_cast<double>(memory.used_bytes) /
                (1024.0 * 1024.0 * 1024.0);

            std::cout << "RAM Usage: "
                      << memory.usage_percent << "%\n";

            std::cout << "RAM Used: "
                      << used_gb << " GB / "
                      << total_gb << " GB\n";
        }
        else
        {
            std::cout << "RAM Usage: Unavailable\n";
        }

        std::cout << "\nRefreshing every second...\n";
        
        std::this_thread::sleep_for(
            std::chrono::seconds(1)
        );
    }

    return 0;
}
