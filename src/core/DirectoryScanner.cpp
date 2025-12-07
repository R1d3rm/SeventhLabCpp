#include "../header/core/DirectoryScanner.h"
#include <algorithm>
#include <cctype>

namespace fs = boost::filesystem;

DirectoryScanner::DirectoryScanner(const std::vector<std::string>& dirs,
                                   const std::vector<std::string>& exclude,
                                   int level,
                                   uint64_t minSize,
                                   const std::vector<std::string>& masks)
    : scanDirs(dirs), excludeDirs(exclude), scanLevel(level), minFileSize(minSize), fileMasks(masks) {}

std::vector<std::string> DirectoryScanner::scan() const {
    std::vector<std::string> files;

    for (const auto& dir : scanDirs) {
        fs::path dirPath(dir);
        if (fs::exists(dirPath) && fs::is_directory(dirPath)) {
            scanDirectory(dirPath, 0, files);
        }
    }

    return files;
}

bool DirectoryScanner::isExcluded(const fs::path& dir) const {
    for (const auto& excluded : excludeDirs) {
        fs::path excludedPath(excluded);
        if (fs::equivalent(dir, excludedPath)) {
            return true;
        }
    }
    return false;
}

bool DirectoryScanner::shouldScanDir(const fs::path& dir) const {
    if (isExcluded(dir)) return false;

    if (scanLevel >= 0) {
        for (const auto& scanDir : scanDirs) {
            fs::path scanPath(scanDir);
            std::string scanStr = scanPath.string();
            std::string dirStr = dir.string();

            if (dirStr == scanStr) return true;

            // Count depth
            int depth = 0;
            fs::path current = dir;
            while (current != current.parent_path() && current.string() != scanStr) {
                current = current.parent_path();
                depth++;
            }
            if (current.string() == scanStr && depth <= scanLevel) {
                return true;
            }
        }
        return false;
    }
    return true;
}

bool DirectoryScanner::matchesMask(const std::string& filename) const {
    if (fileMasks.empty()) return true;

    std::string lowerFilename = filename;
    std::transform(lowerFilename.begin(), lowerFilename.end(), lowerFilename.begin(),
                   [](unsigned char c) { return std::tolower(c); });

    for (const auto& mask : fileMasks) {
        std::string lowerMask = mask;
        std::transform(lowerMask.begin(), lowerMask.end(), lowerMask.begin(),
                       [](unsigned char c) { return std::tolower(c); });

        if (lowerFilename.find(lowerMask) != std::string::npos) {
            return true;
        }
    }
    return false;
}

void DirectoryScanner::scanDirectory(const fs::path& dir, int currentLevel, std::vector<std::string>& files) const {
    try {
        for (const auto& entry : fs::directory_iterator(dir)) {
            if (fs::is_regular_file(entry)) {
                uint64_t fileSize = fs::file_size(entry);
                if (fileSize >= minFileSize && matchesMask(entry.path().filename().string())) {
                    files.push_back(fs::absolute(entry.path()).string());
                }
            } else if (fs::is_directory(entry)) {
                if (shouldScanDir(entry.path())) {
                    if (scanLevel < 0 || currentLevel < scanLevel) {
                        scanDirectory(entry.path(), currentLevel + 1, files);
                    }
                }
            }
        }
    } catch (const std::exception&) {
        // Silently skip inaccessible directories
    }
}
