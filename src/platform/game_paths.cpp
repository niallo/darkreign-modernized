#include "game_paths.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <random>

namespace fs = std::filesystem;

static fs::path findChild(const fs::path &dir, const char *name) {
    std::error_code ec;
    if (fs::exists(dir / name, ec)) return dir / name;
    for (fs::directory_iterator it(dir, ec), end; !ec && it != end; it.increment(ec)) {
        std::string leaf = it->path().filename().string();
        for (char &c : leaf) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        if (leaf == name) return it->path();
    }
    return {};
}

static bool isGameRoot(const fs::path &root) {
    std::error_code ec;
    if (!fs::is_regular_file(findChild(root, "tactics.cfg"), ec)) return false;
    const auto dark = findChild(root, "dark");
    return !dark.empty() && fs::is_regular_file(findChild(dark, "packman.cfg"), ec);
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
    const auto root = isGameRoot(candidate) ? candidate : findChild(candidate, "app");
    if (root.empty() || (root != candidate && !isGameRoot(root))) return {};
    auto path = fs::canonical(root, ec);
    return ec ? std::string{} : path.string();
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
    if (userDir.empty() || isInsideGameData(userDir)) return false;
    const auto resolved = resolveValidGameDataDir(dataDir);
    if (resolved.empty() || resolved.find_first_of("\r\n") != std::string::npos) return false;

    return replaceFileAtomically(fs::path(userDir) / "data_dir.txt", [&](const fs::path &temp) {
        std::ofstream out(temp);
        out << resolved << "\n";
        out.close();
        return out.good();
    });
}

bool replaceFileAtomically(const fs::path &destination,
                           const std::function<bool(const fs::path &)> &write) {
    // A private sibling directory keeps even an interrupted .sav out of
    // the game's file list and ensures rename stays on one filesystem.
    if (destination.empty() || !destination.has_filename()) return false;
    const auto parent = destination.parent_path();
    std::error_code ec;
    fs::create_directories(parent, ec);
    if (ec) return false;
    const auto staging = parent / (".staging-" + std::to_string(std::random_device{}()));
    if (!fs::create_directory(staging, ec)) return false;
    const auto temp = staging / "new";
    const bool written = write(temp);
    if (written) fs::rename(temp, destination, ec);
    const bool saved = written && !ec;
    if (!saved) fs::remove(temp, ec);
    fs::remove(staging, ec);
    return saved;
}
