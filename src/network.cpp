#include <string>
#include <WinSock2.h>
#include <stdexcept>

#include "network.h"

Winsock::Winsock() {
    WSAData wsa_data;
    int result = WSAStartup(MAKEWORD(2, 2), &wsa_data);

    if (result != 0) {
        throw std::runtime_error("WSAStartup failed with error: " + std::to_string(result));
    }
}

Winsock::~Winsock() {
    WSACleanup();
}

Socket::Socket(){
    // créer le handle du socket en IPV4 et TCP
    handle = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    // vérifier si le socket est invalide, s'il l'est throw une exception
    if (handle == INVALID_SOCKET) {
        throw std::runtime_error("Socket creation failed with error: " + std::to_string(WSAGetLastError()));
    }
}

Socket::~Socket(){
    closesocket(handle);
}


PortState get_port_state(const std::string& ip, int port, int timeout_ms){
    return PortState::CLOSED;
}

bool is_ip_valid(const std::string& ip){
    return true;
}