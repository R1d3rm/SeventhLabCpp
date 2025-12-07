#pragma once

#include "HashAlgorithm.h"
#include <array>

class CRC32 : public HashAlgorithm {
private:
    static std::array<uint32_t, 256> crc32_table;
    static void initTable();
    static bool tableInitialized;

public:
    CRC32();
    std::string hash(const std::vector<char>& data) const override;
    std::string name() const override { return "crc32"; }
};