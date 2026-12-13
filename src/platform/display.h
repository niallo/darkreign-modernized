#pragma once
#include <string>

namespace display {
enum class Zoom { Smooth, Instant, Off };
inline constexpr const char *zoomNames[] = {"Smooth", "Instant", "Off"};
enum class Scale { Auto, Classic, Integer, Sharp };
enum class CRT { Off, Subtle, Classic, Strong };
inline constexpr const char *scaleNames[] = {"Auto", "Classic", "Integer", "Sharp Bilinear"};
inline constexpr const char *crtNames[] = {"Off", "Subtle", "Classic", "Strong"};

struct Settings {
    Zoom zoom = Zoom::Smooth;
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
