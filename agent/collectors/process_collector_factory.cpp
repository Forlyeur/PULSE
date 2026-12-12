#include "process_collector_factory.hpp"

#ifdef _WIN32
#include "windows_process_collector.hpp"
#endif

#include <memory>

std::unique_ptr<ProcessCollector> create_process_collector()
{
#ifdef _WIN32
    return std::make_unique<WindowsProcessCollector>();
#else
#error "No process collector implementation available for this platform."
#endif
}