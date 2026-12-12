#include "network_collector_factory.hpp"

#ifdef _WIN32
#include "windows_network_collector.hpp"
#endif

#include <memory>

std::unique_ptr<NetworkCollector> create_network_collector()
{
#ifdef _WIN32
    return std::make_unique<WindowsNetworkCollector>();
#else
#error "No network collector implementation available for this platform."
#endif
}