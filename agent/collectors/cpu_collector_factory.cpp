
#include "cpu_collector_factory.hpp"

#ifdef _WIN32
#include "windows_cpu_collector.hpp"
#endif

#include <memory>

std::unique_ptr<CpuCollector> create_cpu_collector()
{
#ifdef _WIN32
    return std::make_unique<WindowsCpuCollector>();
#else
#error "No CPU collector implementation available for this platform."
#endif
}
