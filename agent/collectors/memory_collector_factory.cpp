
#include "memory_collector_factory.hpp"

#ifdef _WIN32
#include "windows_memory_collector.hpp"
#endif

#include <memory>

std::unique_ptr<MemoryCollector> create_memory_collector()
{
#ifdef _WIN32
    return std::make_unique<WindowsMemoryCollector>();
#else
#error "No memory collector implementation available for this platform."
#endif
}
