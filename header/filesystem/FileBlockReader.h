#pragma once

#include <string>
#include <vector>
#include <memory>
#include <fstream>

class FileBlockReader {
private:
    std::string filepath;
    mutable std::ifstream file;
    size_t blockSize;
    mutable std::vector<std::vector<char>> blockCache;
    mutable std::vector<bool> blockRead;
    mutable size_t totalBlocks;
    mutable bool initialized;

    void initializeFile() const;
    size_t getTotalBlocks() const;

public:
    FileBlockReader(const std::string& path, size_t blockSize);
    ~FileBlockReader() = default;

    const std::vector<char>& getBlock(size_t blockIndex) const;
    size_t getBlockCount() const;
    bool isBlockRead(size_t blockIndex) const;
    std::string getPath() const { return filepath; }
};