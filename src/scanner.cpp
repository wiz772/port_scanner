#include <vector>
#include <string>
#include <iostream>

#include "network.h"

std::vector<PortResult> scan(const std::string& ip, const std::vector<int>& ports){
    std::vector<PortResult> result {};
    for (const auto& port: ports){
        Socket socket {};
        PortState port_state = get_port_state(socket, ip, port);
        
        PortResult current_port_result {
            port,
            port_state
        };
        
        result.push_back(current_port_result);
    }

    return result;
}

std::string state_to_string(PortState state){
    switch (state) {
        case PortState::OPEN:
            return "OPEN";
        case PortState::CLOSED:
            return "CLOSED";
        case PortState::FILTERED:
            return "FILTERED";
        default:
            return "UNKNOWN";
    }
}
