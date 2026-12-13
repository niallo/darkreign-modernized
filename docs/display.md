# Game Options

Choose **Game Options** above **Single Player** on the main menu. During a match, open **Menu** at the top right and click **Game Options** beside **Options**. You can use this panel while paused. Opening the panel leaves the simulation running, so press **Pause/Break** first if you want to stop a single-player match.

Click a setting to cycle through its values. The first number pair above the controls gives the output size in physical pixels. The second gives the game resolution. The remaining text shows the effective scale and mode. Select **OK** to keep your changes, **Cancel** to undo the preview, or **Defaults** to preview the initial settings. Enter accepts and Escape cancels.

## Pathfinding

Choose **Enhanced** (default) to speed up responses to direct movement, scatter and attack orders in single player. Choose **Classic** for the original timing. Click **OK** to apply the change to new orders. Orders already in progress keep their timing. Multiplayer and the `--classic-pathfinding` launch flag lock the control to Classic without changing your saved preference.

## Scaling

| Mode | What you see |
| --- | --- |
| Auto | Chooses Integer if it fills at least 95% of the height that fits the game's aspect ratio. Otherwise it chooses Sharp Bilinear. |
| Classic | The original nearest-neighbor presentation. At fractional scales, adjacent pixels can have different widths. |
| Integer | Every source pixel occupies an equal square. Extra space appears as black borders. |
| Sharp Bilinear | A nearest-neighbor pass enlarges the game by a whole number. A linear pass fits the result to the viewport, softening the uneven edges that can appear while scrolling. |

At 640 × 480, Auto uses Sharp Bilinear at 1920 × 1080 (2.25×) and Integer at 2560 × 1440 (3×). A 3024 × 1964 output fits 4× with only 44 unused vertical pixels. The calculation uses the actual drawable area, which can differ from your monitor's advertised resolution. If even 1× cannot fit, the game scales down to preserve the full view.

## CRT

Start with **Subtle** for a light texture or **Classic** for visible scanlines. **Strong** emphasizes scanlines and the vertical phosphor pattern. **Off** is the default. Change the CRT preset independently of scaling. Selecting an active preset resets its scanline and bloom levels. Curvature stays at your chosen setting and starts flat.

The effect uses a cached scanline mask, an RGB aperture grille, brightness compensation and a low-resolution glow. At low pixel densities the mask fades to avoid interference patterns. Curvature bends the edges inward and the mouse follows the same surface. If a renderer lacks a required texture or blending feature, the game can omit the effect or use flat nearest-neighbor rendering.

## Shortcuts

| Keys | Action |
| --- | --- |
| Ctrl+Shift+F7 | Cycle Auto, Classic, Integer and Sharp Bilinear |
| Ctrl+Shift+F8 | Cycle Off, Subtle, Classic and Strong |
| Ctrl+Shift+F9 | Save the next presented frame to `display.png` in the profile, replacing the previous capture |
| Alt+Enter or Cmd+Enter on macOS | Toggle fullscreen |

On keyboards that use function keys for media controls, hold Fn as well. Shortcuts outside the dialog save the change immediately. Inside the dialog they participate in the preview. The VSync toggle controls synchronization with the display. The engine keeps its existing frame pacing.

## Profile

The game saves `modernized.ini` in the [platform profile folder](setup.md). Use `--user-dir` to select a separate profile. A launch with `--fullscreen` can override a saved windowed preference without permanently changing it.

```ini
[Game]
Pathfinding=enhanced

[Display]
ScalingMode=auto
Fullscreen=0
VSync=1
CRTMode=off
CRTScanlineIntensity=0.25
CRTCurvature=0
CRTBloom=0.1
```

Use `auto`, `classic`, `integer` or `sharp` for scaling and `off`, `subtle`, `classic` or `strong` for CRT. Scanline intensity and curvature range from 0 to 1. Bloom ranges from 0 to 0.25. Values outside these ranges are ignored. The settings belong to the local profile and do not travel with saved games or multiplayer orders.

## Rendering checks

The same SDL3 renderer code runs on macOS, Windows and Linux. CI exercises software rendering and coordinate mapping. Linux desktop presentation still needs hardware testing. The original `--screenshot-out` and scripted `shot` commands capture the logical framebuffer before scaling and CRT effects. Use `present` for visual checks of the next output frame, including bars. Give it a PNG filename without a directory.

For example, from the repository root on macOS with English GOG data, run the following commands. Replace the executable and data paths on other platforms.

```sh
game="$HOME/Library/Application Support/DarkReign/data"
DR_CAPTURE_SIZE=1920x1080 ./build/release/darkreign --headless --turbo \
  --data-dir "$game" --user-dir "$PWD/build/preview" \
  --script-input "flip:950:present:menu.png;flip:980:quit"
python3 scripts/test_display.py build/release/darkreign "$game" --output build
./build/release/test_sdl_ux --presentation
./build/release/test_sdl_ux --benchmark
```

The display script creates fresh profiles and compares logical frames, scaling modes, CRT presets, movie frames and menu actions. Keep the output private because it contains game artwork. The presentation test exercises window resizing, fullscreen and pointer mapping. The optional `--display` test also needs an unlocked desktop and keyboard focus. The benchmark times batches of 120 frames at 1080p, including texture uploads and a final readback, without waiting for display refresh.
