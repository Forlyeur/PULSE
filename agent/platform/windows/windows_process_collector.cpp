
#include "windows_process_collector.hpp"

#define NOMINMAX

#include <windows.h>
#include <tlhelp32.h>
#include <psapi.h>

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace
{
    std::uint64_t filetime_to_uint64(const FILETIME& time)
    {
        return (static_cast<std::uint64_t>(time.dwHighDateTime) << 32)
             | time.dwLowDateTime;
    }

    std::string wide_to_utf8(const wchar_t* text)
    {
        const int size = WideCharToMultiByte(
            CP_UTF8,
            0,
            text,
            -1,
            nullptr,
            0,
            nullptr,
            nullptr
        );

        if (size <= 1)
        {
            return {};
        }

        std::string result(size, '\0');

        WideCharToMultiByte(
            CP_UTF8,
            0,
            text,
            -1,
            result.data(),
            size,
            nullptr,
            nullptr
        );

        result.resize(size - 1);

        return result;
    }
}

std::optional<std::vector<ProcessMetrics>>
WindowsProcessCollector::collect()
{
    HANDLE snapshot = CreateToolhelp32Snapshot(
        TH32CS_SNAPPROCESS,
        0
    );

    if (snapshot == INVALID_HANDLE_VALUE)
    {
        return std::nullopt;
    }

    const auto current_time = std::chrono::steady_clock::now();

    SYSTEM_INFO system_info{};
    GetSystemInfo(&system_info);

    const double processor_count =
    static_cast<double>(
        std::max<DWORD>(1, system_info.dwNumberOfProcessors)
    );

    PROCESSENTRY32W entry{};
    entry.dwSize = sizeof(entry);

    std::vector<ProcessMetrics> processes;

    if (Process32FirstW(snapshot, &entry))
    {
        do
        {
            const std::uint32_t process_id = entry.th32ProcessID;

            HANDLE process = OpenProcess(
                PROCESS_QUERY_LIMITED_INFORMATION |
                PROCESS_VM_READ,
                FALSE,
                process_id
            );

            std::uint64_t memory_bytes = 0;
            double cpu_usage_percent = 0.0;

            if (process != nullptr)
            {
                PROCESS_MEMORY_COUNTERS_EX memory{};

                if (GetProcessMemoryInfo(
                        process,
                        reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&memory),
                        sizeof(memory)))
                {
                    memory_bytes = memory.WorkingSetSize;
                }

                FILETIME creation_time{};
                FILETIME exit_time{};
                FILETIME kernel_time{};
                FILETIME user_time{};

                if (GetProcessTimes(
                        process,
                        &creation_time,
                        &exit_time,
                        &kernel_time,
                        &user_time))
                {
                    const std::uint64_t current_creation_time =
    filetime_to_uint64(creation_time);

const std::uint64_t current_cpu_time =
    filetime_to_uint64(kernel_time) +
    filetime_to_uint64(user_time);

const auto previous =
    previous_samples_.find(process_id);

if (previous != previous_samples_.end() &&
    previous->second.creation_time == current_creation_time)
{
    const double elapsed_seconds =
        std::chrono::duration<double>(
            current_time - previous->second.timestamp
        ).count();

    if (current_cpu_time >= previous->second.cpu_time &&
        elapsed_seconds > 0.0)
    {
        const std::uint64_t cpu_delta =
            current_cpu_time - previous->second.cpu_time;

        cpu_usage_percent =
            (static_cast<double>(cpu_delta) /
             10'000'000.0 /
             elapsed_seconds /
             processor_count) * 100.0;

        cpu_usage_percent =
            std::clamp(cpu_usage_percent, 0.0, 100.0);
    }
}

previous_samples_[process_id] = {
    current_creation_time,
    current_cpu_time,
    current_time
};
                }

                CloseHandle(process);
            }

            processes.push_back({
                process_id,
                wide_to_utf8(entry.szExeFile),
                memory_bytes,
                cpu_usage_percent
            });

        } while (Process32NextW(snapshot, &entry));
    }

    CloseHandle(snapshot);

    return processes;
}
