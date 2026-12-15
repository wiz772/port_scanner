#include <string>

enum class PortState{
    OPEN,
    CLOSED,
    FILTERED
};

PortState get_port_state(const std::string& ip, const int& port, int timeout_ms){
    return PortState::CLOSED;
}

