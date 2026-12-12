#include "game_paths.h"
#include <cstdlib>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shlobj.h>

static std::string registryGameDir(const wchar_t *key, const wchar_t *value) {
    wchar_t path[32768];
    DWORD bytes = sizeof(path);
    if (RegGetValueW(HKEY_LOCAL_MACHINE, key, value, RRF_SUBKEY_WOW6432KEY | RRF_RT_REG_SZ,
                     nullptr, path, &bytes) != ERROR_SUCCESS) return {};
    return resolveValidGameDataDir(path);
}
#endif

std::string detectedGameDir() {
#ifdef _WIN32
    auto game = registryGameDir(L"SOFTWARE\\GOG.com\\Games\\1207658904", L"path");
    if (!game.empty()) return game;
    return registryGameDir(L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\1207658904_is1",
                           L"InstallLocation");
#else
    return {};
#endif
}

std::string defaultUserRoot() {
#ifdef _WIN32
    PWSTR local = nullptr;
    if (FAILED(SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, nullptr, &local))) return {};
    std::filesystem::path root(local);
    CoTaskMemFree(local);
    return (root / "DarkReignModernized").string();
#else
    const char *home = std::getenv("HOME");
#ifdef __APPLE__
    if (home && *home) return std::string(home) + "/Library/Application Support/DarkReign";
#else
    const char *xdg = std::getenv("XDG_DATA_HOME");
    if (xdg && *xdg == '/') return std::string(xdg) + "/darkreign";
    if (home && *home) return std::string(home) + "/.local/share/darkreign";
#endif
    return {};
#endif
}
