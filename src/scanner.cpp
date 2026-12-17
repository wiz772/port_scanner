#include <vector>
#include <string>

#include "network.h"

struct PortResult{
    int port; 
    PortState state;
};

std::vector<PortResult> scan(const std::string& ip, const std::vector<int>& ports){
    std::vector<PortResult> result {};
    for (const auto& port: ports){
        PortState port_state = get_port_state(ip, port, 30);

        PortResult current_port_result {
            port,
            port_state
        };
        
        result.push_back(current_port_result);
    }

    return result;
}

void handle_scan_results(std::vector<PortResult> results){



    for ( const auto& [port, state] : results ){

    }

}