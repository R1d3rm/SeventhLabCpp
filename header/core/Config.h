#pragma once

#include <string>
#include <vector>

struct Config {
    std::vector<std::string> scanDirs;
    std::vector<std::string> excludeDirs;
    int scanLevel = -1;  // -1 means unlimited
    uint64_t minFileSize = 1;
    std::vector<std::string> fileMasks;
    size_t blockSize = 4096;
    std::string hashAlgorithm = "md5";
};
