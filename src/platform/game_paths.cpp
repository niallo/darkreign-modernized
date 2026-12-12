#include "game_paths.h"
#include <algorithm>
#include <cctype>
#include <fstream>

namespace fs = std::filesystem;

static bool containsFile(const fs::path &dir, const char *name) {
    std::error_code ec;
    if (fs::is_regular_file(dir / name, ec)) return true;
    for (fs::directory_iterator it(dir, ec), end; !ec && it != end; it.increment(ec)) {
        std::string leaf = it->path().filename().string();
        for (char &c : leaf) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        if (leaf == name && it->is_regular_file(ec)) return true;
    }
    return false;
}

static bool isGameRoot(const fs::path &root) {
    return containsFile(root, "tactics.cfg") && containsFile(root / "dark", "packman.cfg");
}

// Check ancestors before creating the profile or writing the remembered path.
// A profile can contain a managed data/ folder, but cannot live under retail data.
bool isInsideGameData(const fs::path &candidate) {
    std::error_code ec;
    auto path = fs::absolute(candidate, ec);
    if (ec) return true;
    path = fs::weakly_canonical(path, ec);
    if (ec || path.empty()) return true;
    for (;;) {
        if (isGameRoot(path)) return true;
        auto parent = path.parent_path();
        if (parent == path) return false;
        path = parent;
    }
}

std::string resolveValidGameDataDir(const fs::path &candidate) {
    if (candidate.empty()) return {};
    std::error_code ec;
    for (const auto &root : {candidate, candidate / "app"}) {
        if (isGameRoot(root)) {
            auto path = fs::canonical(root, ec);
            if (!ec) return path.string();
        }
    }
    return {};
}

std::string loadSavedDataDir(const std::string &userDir) {
    if (userDir.empty()) return {};
    std::ifstream in(std::filesystem::path(userDir) / "data_dir.txt");
    std::string line;
    if (!in || !std::getline(in, line)) return {};
    while (!line.empty() && (line.back() == '\r' || line.back() == '\n' || line.back() == ' ')) {
        line.pop_back();
    }
    return resolveValidGameDataDir(line);
}

bool saveDataDir(const std::string &userDir, const std::string &dataDir) {
    if (userDir.empty() || dataDir.empty()) return false;
    std::error_code ec;
    std::filesystem::create_directories(userDir, ec);
    std::ofstream out(std::filesystem::path(userDir) / "data_dir.txt", std::ios::trunc);
    return static_cast<bool>(out << dataDir << "\n" << std::flush);
}
