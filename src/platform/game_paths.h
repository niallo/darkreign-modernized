#pragma once
#include <filesystem>
#include <functional>
#include <string>

std::string defaultUserRoot();
std::string resolveValidGameDataDir(const std::filesystem::path &candidate);
std::string detectedGameDir();
std::string loadSavedDataDir(const std::string &userDir);
bool saveDataDir(const std::string &userDir, const std::string &dataDir);
bool isInsideGameData(const std::filesystem::path &candidate);

// Pass a validated writable destination. The callback must close its file
// and report any write or close errors before replacement is attempted.
bool replaceFileAtomically(const std::filesystem::path &destination,
                           const std::function<bool(const std::filesystem::path &)> &write);
