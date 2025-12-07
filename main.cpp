#include <iostream>
#include <boost/program_options.hpp>
#include <boost/filesystem.hpp>
#include <memory>
#include "header/core/Config.h"
#include "header/core/DirectoryScanner.h"
#include "header/core/DuplicateFinder.h"
#include "header/hashing/MD5.h"
#include "header/hashing/CRC32.h"

namespace po = boost::program_options;
namespace fs = boost::filesystem;

int main(int argc, char* argv[]) {
    try {
        Config config;

        po::options_description desc("Allowed options");
        desc.add_options()
            ("help,h", "produce help message")
            ("scan-dir,s", po::value<std::vector<std::string>>()->multitoken(),
             "directories to scan")
            ("exclude-dir,e", po::value<std::vector<std::string>>()->multitoken(),
             "directories to exclude")
            ("scan-level,l", po::value<int>()->default_value(-1),
             "scan level (0 = no recursion, -1 = unlimited)")
            ("min-size,m", po::value<uint64_t>()->default_value(1),
             "minimum file size in bytes")
            ("file-mask,f", po::value<std::vector<std::string>>()->multitoken(),
             "file name masks (patterns)")
            ("block-size,b", po::value<size_t>()->default_value(4096),
             "block size for reading files")
            ("hash,a", po::value<std::string>()->default_value("md5"),
             "hash algorithm (md5 or crc32)");

        po::variables_map vm;
        po::store(po::parse_command_line(argc, argv, desc), vm);
        po::notify(vm);

        if (vm.count("help")) {
            std::cout << desc << "\n";
            return 0;
        }

        if (vm.count("scan-dir")) {
            config.scanDirs = vm["scan-dir"].as<std::vector<std::string>>();
        } else {
            std::cerr << "Error: at least one scan directory must be specified\n";
            return 1;
        }

        if (vm.count("exclude-dir")) {
            config.excludeDirs = vm["exclude-dir"].as<std::vector<std::string>>();
        }

        config.scanLevel = vm["scan-level"].as<int>();
        config.minFileSize = vm["min-size"].as<uint64_t>();
        config.blockSize = vm["block-size"].as<size_t>();
        config.hashAlgorithm = vm["hash"].as<std::string>();

        if (vm.count("file-mask")) {
            config.fileMasks = vm["file-mask"].as<std::vector<std::string>>();
        }

        // Create hash algorithm
        std::shared_ptr<HashAlgorithm> hashAlgo;
        if (config.hashAlgorithm == "crc32") {
            hashAlgo = std::make_shared<CRC32>();
        } else if (config.hashAlgorithm == "md5") {
            hashAlgo = std::make_shared<MD5>();
        } else {
            std::cerr << "Error: unknown hash algorithm: " << config.hashAlgorithm << "\n";
            return 1;
        }

        // Scan directories
        DirectoryScanner scanner(config.scanDirs, config.excludeDirs,
                                config.scanLevel, config.minFileSize, config.fileMasks);
        std::vector<std::string> files = scanner.scan();

        if (files.empty()) {
            return 0;
        }

        // Find duplicates
        DuplicateFinder finder(hashAlgo, config.blockSize);
        finder.setFiles(files);
        finder.findDuplicates();

        // Output results
        const auto& duplicates = finder.getDuplicates();
        bool first = true;
        for (const auto& [hashes, filePaths] : duplicates) {
            if (filePaths.size() > 1) {  // Only output actual duplicates
                if (!first) std::cout << "\n";
                for (const auto& path : filePaths) {
                    std::cout << path << "\n";
                }
                first = false;
            }
        }

        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}
