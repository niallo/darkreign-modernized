#include "display.h"
#include "game_paths.h"
#include <algorithm>
#include <cctype>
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

struct HotkeyEntry {
    int dik;
    const char *name;
};
static constexpr HotkeyEntry kHotkeyTable[] = {
    {0x02, "1"}, {0x03, "2"}, {0x04, "3"}, {0x05, "4"}, {0x06, "5"},
    {0x07, "6"}, {0x08, "7"}, {0x09, "8"}, {0x0a, "9"}, {0x0b, "0"},
    {0x0c, "minus"}, {0x0d, "equals"}, {0x0f, "tab"},
    {0x10, "q"}, {0x11, "w"}, {0x12, "e"}, {0x13, "r"}, {0x14, "t"},
    {0x15, "y"}, {0x16, "u"}, {0x17, "i"}, {0x18, "o"}, {0x19, "p"},
    {0x1a, "bracketleft"}, {0x1b, "bracketright"},
    {0x1e, "a"}, {0x1f, "s"}, {0x20, "d"}, {0x21, "f"}, {0x22, "g"},
    {0x23, "h"}, {0x24, "j"}, {0x25, "k"}, {0x26, "l"},
    {0x27, "semicolon"}, {0x28, "apostrophe"}, {0x29, "grave"}, {0x2b, "backslash"},
    {0x2c, "z"}, {0x2d, "x"}, {0x2e, "c"}, {0x2f, "v"}, {0x30, "b"},
    {0x31, "n"}, {0x32, "m"}, {0x33, "comma"}, {0x34, "period"}, {0x35, "slash"},
    {0x39, "space"},
    {0x3b, "f1"}, {0x3c, "f2"}, {0x3d, "f3"}, {0x3e, "f4"},
    {0x3f, "f5"}, {0x40, "f6"}, {0x41, "f7"}, {0x42, "f8"},
    {0x43, "f9"}, {0x44, "f10"}, {0x57, "f11"}, {0x58, "f12"},
    {0xc8, "up"}, {0xcb, "left"}, {0xcd, "right"}, {0xd0, "down"},
};

int parseHotkey(const std::string &raw) {
    std::string lower;
    lower.reserve(raw.size());
    for (unsigned char c : raw) lower.push_back(char(std::tolower(c)));
    for (const auto &e : kHotkeyTable)
        if (lower == e.name) return e.dik;
    return 0;
}

const char *hotkeyName(int dik) {
    for (const auto &e : kHotkeyTable)
        if (e.dik == dik) return e.name;
    return "";
}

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
        if (section == "[Game]") {
            if (key == "Pathfinding" && (value == "classic" || value == "enhanced"))
                result.enhancedPaths = value == "enhanced";
            for (int i = 0; i < 2; ++i)
                if (key == "CameraKeys" && value == cameraKeyNames[i]) result.cameraKeys = CameraKeys(i);
            continue;
        }
        if (section == "[Hotkeys]") {
            if (int dik = parseHotkey(value)) {
                if (key == "PanUp") result.hotkeys.panUp = dik;
                else if (key == "PanLeft") result.hotkeys.panLeft = dik;
                else if (key == "PanDown") result.hotkeys.panDown = dik;
                else if (key == "PanRight") result.hotkeys.panRight = dik;
                else if (key == "CommandStop") result.hotkeys.cmdStop = dik;
                else if (key == "CommandAttack") result.hotkeys.cmdAttack = dik;
                else if (key == "CommandHold") result.hotkeys.cmdHold = dik;
                else if (key == "CommandDeploy") result.hotkeys.cmdDeploy = dik;
                else if (key == "AlertJump") result.hotkeys.alertJump = dik;
                else if (key == "Bookmark1") result.hotkeys.bookmark[0] = dik;
                else if (key == "Bookmark2") result.hotkeys.bookmark[1] = dik;
                else if (key == "Bookmark3") result.hotkeys.bookmark[2] = dik;
                else if (key == "Bookmark4") result.hotkeys.bookmark[3] = dik;
            }
            continue;
        }
        if (section != "[Display]") continue;
        for (int i = 0; i < 3; ++i)
            if (key == "StrategicIcons" && value == iconNames[i]) result.icons = Icons(i);
        if (key == "IconZoom") {
            std::istringstream input(value);
            int percent;
            if ((input >> percent) && input.eof() && percent >= 33 && percent <= 99)
                result.iconZoom = percent;
        }
        for (int i = 0; i < 4; ++i)
            if (key == "Battlefield" && value == aspectNames[i]) result.aspect = BattleAspect(i);
        for (int i = 0; i < 3; ++i)
            if (key == "RangeOverlay" && value == rangeNames[i]) result.range = Range(i);
        for (int i = 0; i < 3; ++i)
            if (key == "BattleZoom" && value == zoomNames[i]) result.zoom = Zoom(i);
        for (int i = 0; i < 3; ++i)
            if (key == "ScrollMode" && value == scrollNames[i]) result.scroll = Scroll(i);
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
                skip = t == "[Display]" || t == "[Hotkeys]";
                game = t == "[Game]";
            }
            auto k = trim(t.substr(0, t.find('=')));
            if (skip || (game && (k == "Pathfinding" || k == "CameraKeys"))) continue;
            out << line << '\n';
            if (t == "[Game]") {
                out << "Pathfinding=" << (s.enhancedPaths ? "enhanced" : "classic") << '\n'
                    << "CameraKeys=" << cameraKeyNames[int(s.cameraKeys)] << '\n';
                wroteGame = true;
            }
        }
        old.close();
        if (!wroteGame) {
            out << "[Game]\nPathfinding=" << (s.enhancedPaths ? "enhanced" : "classic")
                << "\nCameraKeys=" << cameraKeyNames[int(s.cameraKeys)] << '\n';
        }
        out << "[Display]\nScalingMode=" << scaleKeys[int(s.scale)] << "\nFullscreen=" << s.fullscreen
            << "\nBattlefield=" << aspectNames[int(s.aspect)]
            << "\nStrategicIcons=" << iconNames[int(s.icons)]
            << "\nIconZoom=" << s.iconZoom
            << "\nRangeOverlay=" << rangeNames[int(s.range)]
            << "\nBattleZoom=" << zoomNames[int(s.zoom)]
            << "\nScrollMode=" << scrollNames[int(s.scroll)] << "\nVSync=" << s.vsync << "\nCRTMode=" << crtKeys[int(s.crt)]
            << "\nCRTScanlineIntensity=" << s.scan << "\nCRTCurvature=" << s.curve << "\nCRTBloom=" << s.bloom
            << '\n';
        if (!(s.hotkeys == Hotkeys{})) {
            out << "[Hotkeys]\nPanUp=" << hotkeyName(s.hotkeys.panUp)
                << "\nPanLeft=" << hotkeyName(s.hotkeys.panLeft)
                << "\nPanDown=" << hotkeyName(s.hotkeys.panDown)
                << "\nPanRight=" << hotkeyName(s.hotkeys.panRight)
                << "\nCommandStop=" << hotkeyName(s.hotkeys.cmdStop)
                << "\nCommandAttack=" << hotkeyName(s.hotkeys.cmdAttack)
                << "\nCommandHold=" << hotkeyName(s.hotkeys.cmdHold)
                << "\nCommandDeploy=" << hotkeyName(s.hotkeys.cmdDeploy)
                << "\nAlertJump=" << hotkeyName(s.hotkeys.alertJump)
                << "\nBookmark1=" << hotkeyName(s.hotkeys.bookmark[0])
                << "\nBookmark2=" << hotkeyName(s.hotkeys.bookmark[1])
                << "\nBookmark3=" << hotkeyName(s.hotkeys.bookmark[2])
                << "\nBookmark4=" << hotkeyName(s.hotkeys.bookmark[3]) << '\n';
        }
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
