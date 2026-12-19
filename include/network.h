#ifndef NETWORKUTILS_H
#define NETWORKUTILS_H

#include <WinSock2.h>

#include <string>
#include "types.h"

class Winsock{
    public:
        Winsock();
        ~Winsock();
};

class Socket{
    private:
        SOCKET handle;  
    public:
        Socket();
        ~Socket();

        SOCKET get_handle() const;
};

PortState get_port_state(
    const std::string& ip,
    int port,
    int timeout_ms
);

bool is_ip_valid(const std::string& ip);

#endif