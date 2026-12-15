#pragma once

#include <string>

enum class PortState;

PortState is_port_open(
    const std::string& ip, 
    const int& port, 
    int timeout_ms
);