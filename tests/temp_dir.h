#pragma once

#include <filesystem>
#include <random>
#include <stdexcept>

class TempDir {
    std::filesystem::path root;
public:
    TempDir() {
        std::random_device random;
        for (int i = 0; i < 10; ++i) {
            root = std::filesystem::temp_directory_path() / ("dr test " + std::to_string(random()));
            if (std::filesystem::create_directory(root)) return;
        }
        throw std::runtime_error("Cannot create temporary fixture");
    }
    TempDir(const TempDir &) = delete;
    TempDir &operator=(const TempDir &) = delete;
    ~TempDir() {
        std::error_code ec;
        std::filesystem::remove_all(root, ec);
    }
    std::string path() const { return root.generic_string(); }
};
