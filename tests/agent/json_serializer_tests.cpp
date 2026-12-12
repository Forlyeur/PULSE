
#include "json_serializer.hpp"

#include <chrono>
#include <cmath>
#include <iostream>

bool test_hostname_and_timestamp()
{
    MetricSnapshot snapshot{};

    snapshot.hostname = "PULSE-PC";
    snapshot.timestamp =
        std::chrono::system_clock::time_point(
            std::chrono::milliseconds(1000)
        );

    const auto json = JsonSerializer::serialize(snapshot);

    return json["hostname"] == "PULSE-PC" &&
           json["timestamp"] == 1000;
}

bool test_cpu_serialization()
{
    MetricSnapshot snapshot{};

    snapshot.cpu_usage = 75.5;

    const auto json = JsonSerializer::serialize(snapshot);

    return json["cpu_usage"].is_number() &&
           std::abs(json["cpu_usage"].get<double>() - 75.5) < 0.001;
}

bool test_memory_serialization()
{
    MetricSnapshot snapshot{};

    snapshot.memory = MemoryMetrics{
        65.0,
        16000,
        5600,
        10400
    };

    const auto json = JsonSerializer::serialize(snapshot);

    return json["memory"]["usage_percent"] == 65.0 &&
           json["memory"]["total_bytes"] == 16000 &&
           json["memory"]["available_bytes"] == 5600 &&
           json["memory"]["used_bytes"] == 10400;
}

bool test_disk_serialization()
{
    MetricSnapshot snapshot{};

    snapshot.disks = std::vector<DiskMetrics>{
        {
            "C:\\",
            50.0,
            1000,
            500,
            500
        }
    };

    const auto json = JsonSerializer::serialize(snapshot);

    return json["disks"].is_array() &&
           json["disks"].size() == 1 &&
           json["disks"][0]["drive_name"] == "C:\\";
}

bool test_network_serialization()
{
    MetricSnapshot snapshot{};

    snapshot.networks = std::vector<NetworkMetrics>{
        {
            "Ethernet",
            2000000,
            1000000,
            8.0,
            4.0
        }
    };

    const auto json = JsonSerializer::serialize(snapshot);

    return json["networks"].is_array() &&
           json["networks"].size() == 1 &&
           json["networks"][0]["interface_name"] == "Ethernet" &&
           json["networks"][0]["download_mbps"] == 8.0;
}

bool test_process_serialization()
{
    MetricSnapshot snapshot{};

    snapshot.processes = std::vector<ProcessMetrics>{
        {
            1234,
            "example.exe",
            1024000,
            12.5
        }
    };

    const auto json = JsonSerializer::serialize(snapshot);

    return json["processes"].is_array() &&
           json["processes"].size() == 1 &&
           json["processes"][0]["process_id"] == 1234 &&
           json["processes"][0]["process_name"] == "example.exe";
}

bool test_unavailable_metrics_are_null()
{
    MetricSnapshot snapshot{};

    const auto json = JsonSerializer::serialize(snapshot);

    return json["cpu_usage"].is_null() &&
           json["memory"].is_null() &&
           json["disks"].is_null() &&
           json["networks"].is_null() &&
           json["processes"].is_null();
}

int main()
{
    int passed = 0;
    int failed = 0;

    const auto run_test = [&](const char* name, bool result)
    {
        if (result)
        {
            std::cout << "[PASS] " << name << '\n';
            ++passed;
        }
        else
        {
            std::cout << "[FAIL] " << name << '\n';
            ++failed;
        }
    };

    run_test("Hostname and timestamp", test_hostname_and_timestamp());
    run_test("CPU serialization", test_cpu_serialization());
    run_test("Memory serialization", test_memory_serialization());
    run_test("Disk serialization", test_disk_serialization());
    run_test("Network serialization", test_network_serialization());
    run_test("Process serialization", test_process_serialization());
    run_test("Unavailable metrics are null",
             test_unavailable_metrics_are_null());

    std::cout << "\nResults: "
              << passed << " passed, "
              << failed << " failed.\n";

    return failed == 0 ? 0 : 1;
}
