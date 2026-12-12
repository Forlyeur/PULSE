
#include "metric_snapshot_collector.hpp"
#include "json_serializer.hpp"
#include "http_client.hpp"

#include <chrono>
#include <iostream>
#include <thread>

int main()
{
    MetricSnapshotCollector collector;
    HttpClient http_client;

    const std::string backend_url =
        "http://127.0.0.1:8000/api/v1/metrics";

    while (true)
    {
        const MetricSnapshot snapshot = collector.collect();

        const nlohmann::json json =
            JsonSerializer::serialize(snapshot);

        std::cout << json.dump(4) << "\n\n";

        http_client.post_json(backend_url, json);

        std::this_thread::sleep_for(
            std::chrono::seconds(1)
        );
    }

    return 0;
}
