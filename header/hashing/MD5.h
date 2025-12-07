#pragma once

#include "HashAlgorithm.h"

class MD5 : public HashAlgorithm {
private:
    static constexpr uint32_t S11 = 7, S12 = 12, S13 = 17, S14 = 22;
    static constexpr uint32_t S21 = 5, S22 = 9, S23 = 14, S24 = 20;
    static constexpr uint32_t S31 = 4, S32 = 11, S33 = 16, S34 = 23;
    static constexpr uint32_t S41 = 6, S42 = 10, S43 = 15, S44 = 21;

    struct MD5Context {
        uint32_t state[4];
        uint32_t count[2];
        uint8_t buffer[64];
    };

    void init(MD5Context& context) const;
    void update(MD5Context& context, const uint8_t* input, uint32_t length) const;
    void final(uint8_t digest[16], MD5Context& context) const;
    void transform(uint32_t state[4], const uint8_t block[64]) const;

public:
    std::string hash(const std::vector<char>& data) const override;
    std::string name() const override { return "md5"; }
};