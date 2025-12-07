#pragma once

#include <string>
#include <cstdint>
#include <vector>

class HashAlgorithm {
public:
    virtual ~HashAlgorithm() = default;
    virtual std::string hash(const std::vector<char>& data) const = 0;
    virtual std::string name() const = 0;
};