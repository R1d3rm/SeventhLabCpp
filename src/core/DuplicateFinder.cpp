#include "../header/core/DuplicateFinder.h"
#include <algorithm>

DuplicateFinder::DuplicateFinder(std::shared_ptr<HashAlgorithm> algo, size_t blkSize)
    : hashAlgorithm(algo), blockSize(blkSize) {}

void DuplicateFinder::setFiles(const std::vector<std::string>& fileList) {
    files = fileList;
    // Sort files for consistent processing
    std::sort(files.begin(), files.end());
}

void DuplicateFinder::findDuplicates() {
    // Group files by their hash sequences
    std::map<std::vector<std::string>, std::vector<std::string>> hashGroups;

    for (const auto& file : files) {
        auto fileHash = computeFileHash(file);
        hashGroups[fileHash].push_back(file);
    }

    // Keep only duplicates (more than 1 file with same hash)
    for (const auto& [hashes, filePaths] : hashGroups) {
        if (filePaths.size() > 1) {
            duplicates[hashes] = filePaths;
        }
    }
}

const std::map<std::vector<std::string>, std::vector<std::string>>& DuplicateFinder::getDuplicates() const {
    return duplicates;
}

std::vector<std::string> DuplicateFinder::computeFileHash(const std::string& filepath) const {
    std::vector<std::string> blockHashes;

    try {
        FileBlockReader reader(filepath, blockSize);
        size_t blockCount = reader.getBlockCount();

        for (size_t i = 0; i < blockCount; ++i) {
            const auto& block = reader.getBlock(i);
            std::vector<char> blockData(block.begin(), block.end());
            
            // Pad block to blockSize if necessary
            if (blockData.size() < blockSize) {
                blockData.resize(blockSize, '\0');
            }

            std::string hash = hashAlgorithm->hash(blockData);
            blockHashes.push_back(hash);
        }
    } catch (const std::exception&) {
        // Return empty hash on error
        blockHashes.clear();
    }

    return blockHashes;
}

bool DuplicateFinder::compareFiles(const std::string& file1, const std::string& file2) const {
    try {
        FileBlockReader reader1(file1, blockSize);
        FileBlockReader reader2(file2, blockSize);

        size_t blocks1 = reader1.getBlockCount();
        size_t blocks2 = reader2.getBlockCount();

        if (blocks1 != blocks2) {
            return false;
        }

        for (size_t i = 0; i < blocks1; ++i) {
            const auto& block1 = reader1.getBlock(i);
            const auto& block2 = reader2.getBlock(i);

            std::vector<char> padded1(block1.begin(), block1.end());
            std::vector<char> padded2(block2.begin(), block2.end());

            if (padded1.size() < blockSize) {
                padded1.resize(blockSize, '\0');
            }
            if (padded2.size() < blockSize) {
                padded2.resize(blockSize, '\0');
            }

            std::string hash1 = hashAlgorithm->hash(padded1);
            std::string hash2 = hashAlgorithm->hash(padded2);

            if (hash1 != hash2) {
                return false;
            }
        }

        return true;
    } catch (const std::exception&) {
        return false;
    }
}
