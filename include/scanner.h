#ifndef SCANNER_H
#define SCANNER_H

#include <vector>
#include <string>
#include "types.h"

std::vector<PortResult> scan(
    const std::string& ip,
    const std::vector<int>& ports
);

std::string state_to_string(PortState state);

#endif  