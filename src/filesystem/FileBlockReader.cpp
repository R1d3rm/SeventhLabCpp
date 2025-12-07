#include "../header/filesystem/FileBlockReader.h"
#include <algorithm>
#include <cstring>

FileBlockReader::FileBlockReader(const std::string& path, size_t blockSize)
    : filepath(path), blockSize(blockSize), totalBlocks(0), initialized(false) {}

void FileBlockReader::initializeFile() const {
    if (initialized) return;

    file.open(filepath, std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + filepath);
    }

    file.seekg(0, std::ios::end);
    std::streamsize fileSize = file.tellg();
    file.seekg(0, std::ios::beg);

    totalBlocks = (fileSize + blockSize - 1) / blockSize;
    blockCache.resize(totalBlocks);
    blockRead.resize(totalBlocks, false);
    initialized = true;
}

size_t FileBlockReader::getTotalBlocks() const {
    if (!initialized) initializeFile();
    return totalBlocks;
}

const std::vector<char>& FileBlockReader::getBlock(size_t blockIndex) const {
    if (!initialized) initializeFile();

    if (blockIndex >= totalBlocks) {
        throw std::out_of_range("Block index out of range");
    }

    if (!blockRead[blockIndex]) {
        blockCache[blockIndex].resize(blockSize, '\0');
        file.seekg(blockIndex * blockSize);
        file.read(blockCache[blockIndex].data(), blockSize);
        std::streamsize bytesRead = file.gcount();
        if (bytesRead < static_cast<std::streamsize>(blockSize)) {
            blockCache[blockIndex].resize(bytesRead);
        }
        blockRead[blockIndex] = true;
    }

    return blockCache[blockIndex];
}

size_t FileBlockReader::getBlockCount() const {
    return getTotalBlocks();
}

bool FileBlockReader::isBlockRead(size_t blockIndex) const {
    if (!initialized) return false;
    if (blockIndex >= totalBlocks) return false;
    return blockRead[blockIndex];
}
