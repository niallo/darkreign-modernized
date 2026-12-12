#pragma once
#include <filesystem>
#include <string>

std::string defaultUserRoot();
std::string resolveValidGameDataDir(const std::filesystem::path &candidate);
std::string detectedGameDir();
std::string loadSavedDataDir(const std::string &userDir);
bool saveDataDir(const std::string &userDir, const std::string &dataDir);
bool isInsideGameData(const std::filesystem::path &candidate);
