#pragma once

#include <string>
#include <vector>
#include <set>
#include <boost/filesystem.hpp>

class DirectoryScanner {
private:
    std::vector<std::string> scanDirs;
    std::vector<std::string> excludeDirs;
    int scanLevel;
    uint64_t minFileSize;
    std::vector<std::string> fileMasks;

public:
    DirectoryScanner(const std::vector<std::string>& dirs,
                     const std::vector<std::string>& exclude,
                     int level,
                     uint64_t minSize,
                     const std::vector<std::string>& masks);

    std::vector<std::string> scan() const;

private:
    bool shouldScanDir(const boost::filesystem::path& dir) const;
    bool isExcluded(const boost::filesystem::path& dir) const;
    bool matchesMask(const std::string& filename) const;
    void scanDirectory(const boost::filesystem::path& dir,
                      int currentLevel,
                      std::vector<std::string>& files) const;
};
