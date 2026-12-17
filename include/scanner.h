#ifndef SCANNER_H
#define SCANNER_H

#include <vector>
#include <string>

struct PortResult;

std::vector<PortResult> scan(
    const std::string& ip, 
    const std::vector<int>& ports);

#endif