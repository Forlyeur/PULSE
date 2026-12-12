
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

    std::cout << "\nResults: "
              << passed << " passed, "
              << failed << " failed.\n";

    return failed == 0 ? 0 : 1;
}
