#pragma once
#include <string>
#include "battle_layout.h"

namespace display {
enum class Icons { Automatic, Always, Off };
inline constexpr const char *iconNames[] = {"Automatic", "Always", "Off"};
enum class Range { Smart, Always, Off };
inline constexpr const char *rangeNames[] = {"Smart", "Always", "Off"};
enum class Zoom { Smooth, Instant, Off };
inline constexpr const char *zoomNames[] = {"Smooth", "Instant", "Off"};
enum class Scroll { Auto, Zoom, Pan };
inline constexpr const char *scrollNames[] = {"Auto", "Zoom", "Pan"};
enum class CameraKeys { Classic, WASD };
inline constexpr const char *cameraKeyNames[] = {"Classic", "WASD"};
enum class Scale { Auto, Classic, Integer, Sharp };
enum class CRT { Off, Subtle, Classic, Strong };
inline constexpr const char *scaleNames[] = {"Auto", "Classic", "Integer", "Sharp Bilinear"};
inline constexpr const char *crtNames[] = {"Off", "Subtle", "Classic", "Strong"};

// DIK scancode bindings (see sdlScancodeToDik in sdl_input.cpp).
struct Hotkeys {
    int panUp = 0x11;        // W
    int panLeft = 0x1e;      // A
    int panDown = 0x1f;      // S
    int panRight = 0x20;     // D
    int cmdStop = 0x2c;      // Z (displaced W)
    int cmdAttack = 0x2f;    // V (displaced A)
    int cmdHold = 0x25;      // K (displaced S)
    int cmdDeploy = 0x15;    // Y (displaced D)
    int alertJump = 0x39;    // Space
    int bookmark[4] = {0x3f, 0x40, 0x41, 0x42}; // F5..F8
    bool operator==(const Hotkeys &) const = default;
};
int parseHotkey(const std::string &name);
const char *hotkeyName(int dik);

inline constexpr const char *aspectNames[] = {"Auto", "4:3", "16:10", "16:9"};
struct Settings {
    BattleAspect aspect = BattleAspect::Auto;
    Icons icons = Icons::Automatic;
    int iconZoom = 55;
    Range range = Range::Smart;
    Zoom zoom = Zoom::Smooth;
    Scroll scroll = Scroll::Auto;
    CameraKeys cameraKeys = CameraKeys::Classic;
    Hotkeys hotkeys = {};
    Scale scale = Scale::Auto;
    CRT crt = CRT::Off;
    bool fullscreen = false, vsync = true;
    bool enhancedPaths = true;
    float scan = .25f, curve = 0, bloom = .10f;
    void preset(CRT value);
    bool operator==(const Settings &) const = default;
};
Settings read(const std::string &path);
bool write(const std::string &path, const Settings &value);
Scale resolve(Scale mode, int width, int height, int outputW, int outputH);
void warp(float &u, float &v, float curve);
void unwarp(float &u, float &v, float curve);

const Settings &current();
void init(const std::string &profile, bool forceFullscreen);
void apply(Settings value);
void commit();
void shortcut(bool crt);
void capture(const std::string &path);
void describe(char *text, int size);
void correctMouse(float &x, float &y);
void beginPreview();
void endPreview(bool accept);
} // namespace display
