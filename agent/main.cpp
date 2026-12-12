
#include "metric_snapshot_collector.hpp"
#include "json_serializer.hpp"

#include <chrono>
#include <iostream>
#include <thread>

int main()
{
    MetricSnapshotCollector collector;

    while (true)
    {
        // Collect all system metrics into one snapshot.
        const MetricSnapshot snapshot = collector.collect();

        // Convert the snapshot into JSON.
        const nlohmann::json json =
            JsonSerializer::serialize(snapshot);

        // Display the JSON output.
        std::cout << json.dump(4) << "\n\n";

        // Collect metrics every second.
        std::this_thread::sleep_for(
            std::chrono::seconds(1)
        );
    }

    return 0;
}
