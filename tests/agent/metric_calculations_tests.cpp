
#include "metric_calculations.hpp"

#include <cmath>
#include <iostream>
#include <optional>

bool test_cpu_usage_75_percent()
{
    const auto result = calculate_cpu_usage(50, 150, 50);

    return result.has_value() &&
           std::abs(*result - 75.0) < 0.001;
}

bool test_cpu_usage_zero_percent()
{
    const auto result = calculate_cpu_usage(100, 100, 0);

    return result.has_value() &&
           std::abs(*result - 0.0) < 0.001;
}

bool test_cpu_usage_100_percent()
{
    const auto result = calculate_cpu_usage(0, 100, 0);

    return result.has_value() &&
           std::abs(*result - 100.0) < 0.001;
}

bool test_zero_total_delta()
{
    const auto result = calculate_cpu_usage(0, 0, 0);

    return !result.has_value();
}

bool test_invalid_idle_delta()
{
    const auto result = calculate_cpu_usage(150, 100, 0);

    return !result.has_value();
}

bool test_network_speed()
{
    const auto result = calculate_network_speed(
        1000000, 2000000,
        500000, 1000000,
        1.0
    );

    return result.has_value() &&
           std::abs(result->download_mbps - 8.0) < 0.001 &&
           std::abs(result->upload_mbps - 4.0) < 0.001;
}

bool test_network_speed_zero_elapsed()
{
    const auto result = calculate_network_speed(
        1000, 2000,
        1000, 2000,
        0.0
    );

    return !result.has_value();
}

bool test_network_counter_reset()
{
    const auto result = calculate_network_speed(
        2000, 1000,
        1000, 2000,
        1.0
    );

    return !result.has_value();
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

    run_test("CPU usage is 75%", test_cpu_usage_75_percent());
    run_test("CPU usage is 0%", test_cpu_usage_zero_percent());
    run_test("CPU usage is 100%", test_cpu_usage_100_percent());
    run_test("Zero total delta", test_zero_total_delta());
    run_test("Invalid idle delta", test_invalid_idle_delta());

    run_test("Network speed calculation", test_network_speed());
    run_test("Network speed zero elapsed", test_network_speed_zero_elapsed());
    run_test("Network counter reset", test_network_counter_reset());

    std::cout << "\nResults: "
              << passed << " passed, "
              << failed << " failed.\n";

    return failed == 0 ? 0 : 1;
}
