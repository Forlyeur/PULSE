#include "disk_collector_factory.hpp"

#ifdef _WIN32
#include "windows_disk_collector.hpp"
#endif

#include <memory>

std::unique_ptr<DiskCollector> create_disk_collector()
{
#ifdef _WIN32
    return std::make_unique<WindowsDiskCollector>();
#else
#error "No disk collector implementation available for this platform."
#endif
}