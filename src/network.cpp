#include <string>
#include <WinSock2.h>
#include <WS2tcpip.h>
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

    //s'il n'est pas invalide le mettre en mode non-bloquant
    u_long mode = 1;
    int result = ioctlsocket(handle, FIONBIO, &mode);
    if (result == SOCKET_ERROR) {
        int error = WSAGetLastError();
        closesocket(handle);
        throw std::runtime_error("ioctlsocket failed with error: " + std::to_string(error));
    }
}

Socket::~Socket(){
    closesocket(handle);
}

SOCKET Socket::get_handle() const {
    return handle;
}

PortState interpret_connect_result(int connect_result) {
    if (connect_result == 0) {
        return PortState::OPEN;
    }

    int error_code = WSAGetLastError();

    if (error_code == WSAEWOULDBLOCK) {
        // connexion tjr en cours: a remplacer plus tard par un select pour attendre la fin de la connexion
        return PortState::FILTERED;
    }

    if (error_code == WSAECONNREFUSED) {
        return PortState::CLOSED;
    }

    if (error_code == WSAETIMEDOUT) {
        return PortState::FILTERED;
    }

    return PortState::FILTERED;
}

PortState get_port_state(Socket& socket, const std::string& ip, int port) {
    sockaddr_in server_address{};

    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(port);

    int ip_result = inet_pton(AF_INET, ip.c_str(), &server_address.sin_addr);

    if (ip_result != 1) {
        return PortState::FILTERED;
    }

    int connect_result = connect(
        socket.get_handle(),
        reinterpret_cast<const sockaddr*>(&server_address),
        sizeof(server_address)
    );

    return interpret_connect_result(connect_result);
}

bool is_ip_valid(const std::string& ip){
    in_addr address{};

    int is_valid = inet_pton(AF_INET, ip.c_str(), &address);
    return is_valid == 1;
}