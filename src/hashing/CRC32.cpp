#include "../header/hashing/CRC32.h"
#include <iomanip>
#include <sstream>

std::array<uint32_t, 256> CRC32::crc32_table = {};
bool CRC32::tableInitialized = false;

CRC32::CRC32() {
    if (!tableInitialized) {
        initTable();
        tableInitialized = true;
    }
}

void CRC32::initTable() {
    uint32_t poly = 0xedb88320;
    for (int i = 0; i < 256; ++i) {
        uint32_t crc = i;
        for (int j = 8; j > 0; --j) {
            if (crc & 1) {
                crc = (crc >> 1) ^ poly;
            } else {
                crc >>= 1;
            }
        }
        crc32_table[i] = crc;
    }
}

std::string CRC32::hash(const std::vector<char>& data) const {
    uint32_t crc = 0xffffffff;
    for (char byte : data) {
        crc = crc32_table[(crc ^ static_cast<uint8_t>(byte)) & 0xff] ^ (crc >> 8);
    }
    crc ^= 0xffffffff;

    std::ostringstream oss;
    oss << std::hex << std::setfill('0') << std::setw(8) << crc;
    return oss.str();
}
