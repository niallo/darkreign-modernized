#include "display.h"
#include "game_paths.h"
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <locale>

namespace display {
void Settings::preset(CRT value) {
    crt = value;
    if (crt == CRT::Off) return;
    scan = crt == CRT::Subtle ? .14f : crt == CRT::Classic ? .25f : .4f;
    bloom = crt == CRT::Subtle ? .05f : crt == CRT::Classic ? .1f : .16f;
}

static constexpr const char *scaleKeys[] = {"auto", "classic", "integer", "sharp"};
static constexpr const char *crtKeys[] = {"off", "subtle", "classic", "strong"};

static std::string trim(const std::string &s) {
    auto start = s.find_first_not_of(" \t\r");
    return start == s.npos ? "" : s.substr(start, s.find_last_not_of(" \t\r") - start + 1);
}

Settings read(const std::string &path) {
    Settings result;
    std::ifstream in{std::filesystem::path(path)};
    std::string section;
    float scan = -1, bloom = -1;
    for (std::string line; std::getline(in, line);) {
        line = trim(line);
        if (line.empty() || line.front() == ';' || line.front() == '#') continue;
        if (line.front() == '[') {
            section = line;
            continue;
        }
        auto eq = line.find('=');
        if (eq == line.npos) continue;
        auto key = trim(line.substr(0, eq)), value = trim(line.substr(eq + 1));
        if (section == "[Game]" && key == "Pathfinding" && (value == "classic" || value == "enhanced"))
            result.enhancedPaths = value == "enhanced";
        if (section != "[Display]") continue;
        for (int i = 0; i < 3; ++i)
            if (key == "BattleZoom" && value == zoomNames[i]) result.zoom = Zoom(i);
        for (int i = 0; i < 4; ++i) {
            if (key == "ScalingMode" && value == scaleKeys[i]) result.scale = Scale(i);
            if (key == "CRTMode" && value == crtKeys[i]) result.preset(CRT(i));
        }
        if (value == "0" || value == "1") {
            if (key == "Fullscreen") result.fullscreen = value == "1";
            if (key == "VSync") result.vsync = value == "1";
        }
        std::istringstream number(value);
        number.imbue(std::locale::classic());
        float f;
        if (!(number >> f) || !number.eof() || !std::isfinite(f) || f < 0 || f > 1) continue;
        if (key == "CRTScanlineIntensity") scan = f;
        if (key == "CRTCurvature") result.curve = f;
        if (key == "CRTBloom" && f <= .25f) bloom = f;
    }
    if (scan >= 0) result.scan = scan;
    if (bloom >= 0) result.bloom = bloom;
    return result;
}

bool write(const std::string &path, const Settings &s) {
    return replaceFileAtomically(path, [&](const std::filesystem::path &temp) {
        std::ofstream out(temp);
        out.imbue(std::locale::classic());
        // Keep unrelated sections if another feature shares this profile.
        std::ifstream old{std::filesystem::path(path)};
        bool skip = false, game = false, wroteGame = false;
        for (std::string line; std::getline(old, line);) {
            auto t = trim(line);
            if (!t.empty() && t.front() == '[') {
                skip = t == "[Display]";
                game = t == "[Game]";
            }
            if (skip || (game && trim(t.substr(0, t.find('='))) == "Pathfinding")) continue;
            out << line << '\n';
            if (t == "[Game]") {
                out << "Pathfinding=" << (s.enhancedPaths ? "enhanced" : "classic") << '\n';
                wroteGame = true;
            }
        }
        old.close();
        if (!wroteGame) out << "[Game]\nPathfinding=" << (s.enhancedPaths ? "enhanced" : "classic") << '\n';
        out << "[Display]\nScalingMode=" << scaleKeys[int(s.scale)] << "\nFullscreen=" << s.fullscreen
            << "\nBattleZoom=" << zoomNames[int(s.zoom)] << "\nVSync=" << s.vsync << "\nCRTMode=" << crtKeys[int(s.crt)]
            << "\nCRTScanlineIntensity=" << s.scan << "\nCRTCurvature=" << s.curve << "\nCRTBloom=" << s.bloom
            << '\n';
        out.close();
        return bool(out);
    });
}

Scale resolve(Scale mode, int w, int h, int ow, int oh) {
    double fit = std::min(double(ow) / w, double(oh) / h);
    if (fit < 1) return Scale::Classic;
    if (mode != Scale::Auto) return mode;
    return std::floor(fit) >= .95 * fit ? Scale::Integer : Scale::Sharp;
}

// Normalized source to screen. Bow the edges inward without cropping corners.
void warp(float &u, float &v, float curve) {
    float x = 2 * u - 1, y = 2 * v - 1;
    u = .5f + .5f * x * (1 - .08f * curve * y * y);
    v = .5f + .5f * y * (1 - .08f * curve * x * x);
}
void unwarp(float &u, float &v, float curve) {
    if (!curve) return;
    float x = 2 * u - 1, y = 2 * v - 1, a = x, b = y;
    for (int i = 0; i < 6; ++i) {
        a = x / (1 - .08f * curve * b * b);
        b = y / (1 - .08f * curve * a * a);
    }
    u = (a + 1) * .5f;
    v = (b + 1) * .5f;
}
} // namespace display
