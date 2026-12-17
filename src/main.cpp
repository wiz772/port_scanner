#include <iostream>
#include <string>
#include <vector>

#include "scanner.h"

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

bool is_ipv4_valid(const std::string& ip){
    return true;
}

std::string get_valid_ip(){
    // tant que vrai
        // demander une entrée
        // is valid ip 
            // si oui return l'ip
            // sinon envoyer un message d'erreur

    std::string current_ip;

    while (true){
        
        std::cout << "Enter a valid IPV4 address: ";
        std::cin >> current_ip;

        if ( is_ipv4_valid(current_ip) ){
            return current_ip;
        } else {
            std::cout << "Invalid IPV4 address! \n";
        }
    }
}

void handle_results(std::vector<SCANNER_H::PortResult> scan_results){
    
}

int main(){

    std::string ip {get_valid_ip()};

    std::vector<SCANNER_H::PortResult> scan_results {SCANNER_H::scan(ip, most_common_ports)};

    handle_results(scan_results);

    // Récupérer une ip valide
    // Lancer le scan
    // Afficher les résultats

    return 0;
}