#ifndef TYPES_H
#define TYPES_H

enum class PortState {
    OPEN,
    CLOSED,
    FILTERED
};

struct PortResult {
    int port;
    PortState state;
};

#endif