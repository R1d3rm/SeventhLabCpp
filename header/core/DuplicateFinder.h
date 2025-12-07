#pragma once

#include <string>
#include <vector>
#include <map>
#include <memory>
#include "../hashing/HashAlgorithm.h"
#include "../filesystem/FileBlockReader.h"

class DuplicateFinder {
private:
    std::shared_ptr<HashAlgorithm> hashAlgorithm;
    size_t blockSize;
    std::vector<std::string> files;
    std::map<std::vector<std::string>, std::vector<std::string>> duplicates;

public:
    DuplicateFinder(std::shared_ptr<HashAlgorithm> algo, size_t blkSize);

    void setFiles(const std::vector<std::string>& fileList);
    void findDuplicates();
    const std::map<std::vector<std::string>, std::vector<std::string>>& getDuplicates() const;

private:
    bool compareFiles(const std::string& file1, const std::string& file2) const;
    std::vector<std::string> computeFileHash(const std::string& filepath) const;
};
