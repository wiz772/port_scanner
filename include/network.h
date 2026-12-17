#ifndef NETWORKUTILS_H
#define NETWORKUTILS_H
#include <string>

enum class PortState;

PortState get_port_state(
    const std::string& ip, 
    const int& port, 
    int timeout_ms
);

#endif