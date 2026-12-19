#include <iostream>
#include <string>
#include <vector>

#include "scanner.h"
#include "network.h"

const std::vector<int> most_common_ports {
    80, 23, 443, 21, 22, 25, 3389, 110, 445, 139,
    143, 53, 135, 3306, 8080, 1723, 111, 995, 993, 5900,
    1025, 587, 8888, 199, 1720, 465, 548, 113, 81, 6001,
    10000, 514, 5060, 179, 1026, 2000, 8443, 8000, 32768, 554,
    26, 1433, 49152, 2001, 515, 8008, 49154, 1027, 5666, 646,
    5000, 5631, 631, 49153, 8081, 2049, 88, 79, 5800, 106,
    2121, 1110, 49155, 6000, 513, 990, 5357, 427, 49156, 543,
    544, 5101, 144, 7, 389, 8009, 3128, 444, 9999, 5009,
    7070, 5190, 3000, 5432, 1900, 3986, 13, 1029, 9, 5051,
    6646, 49157, 1028, 873, 1755, 2717, 4899, 9100, 119
};

std::string get_valid_ip() {
    std::string current_ip;

    while (true) {
        std::cout << "Enter a valid IPv4 address: ";
        std::cin >> current_ip;

        if (is_ip_valid(current_ip)) {
            return current_ip;
        }

        std::cout << "Invalid IP address!\n";
    }
}

void handle_results(const std::vector<PortResult>& scan_results) {

    for (const auto& result : scan_results) {
        std::cout << "Port " << result.port << ": [" << state_to_string(result.state) << "]\n";
    }
}

void run(const std::string& ip){
    std::cout << "Starting scan...\n";

    try {
        Winsock winsock; 
        const std::vector<PortResult> scan_results = scan(ip, most_common_ports);
        handle_results(scan_results);
    }
    catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << '\n';
    }

    std::cout << "Scan completed.\n";
}

int main() {
    const std::string ip = get_valid_ip();
    run(ip);
    return 0;
}