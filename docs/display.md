# Game Options

Choose **Game Options** above **Single Player** on the main menu. During a match, open **Menu** at the top right and click **Game Options** beside **Options**. You can use this panel while paused. Opening the panel leaves the simulation running, so press **Pause/Break** first if you want to stop a single-player match.

Click a setting to cycle through its values. The first number pair above the controls gives the output size in physical pixels. The second gives the game resolution. The remaining text shows the effective scale and mode. Select **OK** to keep your changes, **Cancel** to undo the preview, or **Defaults** to preview the initial settings. Enter accepts and Escape cancels.

## Pathfinding

Choose **Enhanced** (default) to speed up responses to direct movement, scatter and attack orders in single player. Choose **Classic** for the original timing. Click **OK** to apply the change to new orders. Orders already in progress keep their timing. Multiplayer and the `--classic-pathfinding` launch flag lock the control to Classic without changing your saved preference.

## Tactical zoom

Point at a unit or patch of ground. Roll down or pinch inward to see more of the map. Roll up or spread two fingers to zoom back in. Six wheel steps halve or double the magnification. The point under the cursor stays in place until the camera reaches a map boundary. At an edge or corner, the camera remembers that point across gestures so zooming back in retraces the same path. Pan or move the pointer more than three logical pixels to choose a new focus. Gestures over the sidebar, minimap and menus leave the camera alone.

The range runs from 100% to 33⅓%, or until the shorter map dimension fits. At 50% you can see four times the original area. At 33⅓% you can see nine times as much. The minimap rectangle follows the view. At distant scales, selected groups use compact markers and health bars. Hover over a unit to inspect it.

Choose **Zoom** in Game Options to switch between **Smooth** (default), **Instant** and **Off**. Off returns to the original view. This preference stays local. A saved game records the camera location in the original coordinates and carries no zoom setting. Native Mac pinch requires a build with SDL 3.4 or later. Wheel and keyboard work with earlier supported SDL3 versions.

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
| Ctrl+Shift+Minus | Zoom out around the center of the battlefield |
| Ctrl+Shift+Equals | Zoom in around the center |
| Ctrl+Shift+0 | Return to 100% around the center |
| Ctrl+Shift+F7 | Cycle Auto, Classic, Integer and Sharp Bilinear |
| Ctrl+Shift+F8 | Cycle Off, Subtle, Classic and Strong |
| Ctrl+Shift+F9 | Save the next presented frame to `display.png` in the profile, replacing the previous capture |
| Alt+Enter or Cmd+Enter on macOS | Toggle fullscreen |

On keyboards that use function keys for media controls, hold Fn as well. Scaling and CRT shortcuts outside the dialog save the change immediately. Inside the dialog they participate in the preview. VSync controls synchronization with the display. Normal play targets 60 frames per second.

## Profile

The game saves `modernized.ini` in the [platform profile folder](setup.md). Use `--user-dir` to select a separate profile. A launch with `--fullscreen` can override a saved windowed preference without permanently changing it.

```ini
[Game]
Pathfinding=enhanced

[Display]
BattleZoom=Smooth
ScalingMode=auto
Fullscreen=0
VSync=1
CRTMode=off
CRTScanlineIntensity=0.25
CRTCurvature=0
CRTBloom=0.1
```

Use `auto`, `classic`, `integer` or `sharp` for scaling and `off`, `subtle`, `classic` or `strong` for CRT. Scanline intensity and curvature range from 0 to 1. Bloom ranges from 0 to 0.25. Values outside these ranges are ignored. The settings belong to the local profile and do not travel with saved games or multiplayer orders.

## How the battlefield is drawn

The interface stays at 640 × 480. The battlefield occupies a 448 × 448 square starting at (0, 32). The camera in `include/battle_camera.h` and `src/platform/battle_camera.cpp` expresses the visible width in original world pixels, from 448 to 1344. Each tile is still 24 pixels wide. Picking, dragging and drawing share pixel-center conversions. Input changes the target span, then the next display update advances the camera once using elapsed time. Turbo tests use a fixed interval. Camera changes do not advance the game clock or add orders to the multiplayer stream.

At 100% the original bitmap remains the draw target. At wider views the engine temporarily redirects the world clip and bitmap to a reusable indexed buffer with an even row stride. The interface dirty grid stays separate. A 60 × 60 terrain ring accommodates up to 57 intersected tiles per side, including partial tiles. Animation retains the original 20 × 20 sequence so exposing more water does not consume extra random numbers. World rendering and fog finish before the interface draws.

The engine samples a logical copy for legacy reads and screenshots. SDL presents the full world layer directly at the drawable scale, with a 2 × 2 averaging pass during palette conversion when reduction exceeds 2:1. This preserves detail on Retina displays and reduces shimmer in dithered fog on small displays. The interface and pointer retain their own scale. CRT processing applies to the combined image.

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
./build/release/test_sdl_ux --zoom-presentation
./build/release/test_sdl_ux --benchmark
python3 scripts/test_zoom_orders.py build/release/darkreign "$game" --output build
python3 scripts/test_zoom.py build/release/darkreign "$game" --output build --multiplayer --profile
```

The zoom scripts use English expansion data and SDL 3.4+ for pinch coverage. Add `--baseline /path/to/previous/darkreign` to the last command to compare both 100% captures and a save byte for byte. In scripted input, use `tick:20:move:224,256;tick:30:wheel:-6;tick:130:pinch:0.8;tick:230:zoomreset` to exercise both gestures and reset. Set `DR_PROFILE_FRAMES=1` to log frame intervals in microseconds with the current tick and span. Exclude screenshot and save operations when measuring steady play.

The display script creates fresh profiles and compares logical frames, scaling modes, CRT presets, movie frames and menu actions. Keep the output private because it contains game artwork. The presentation test exercises window resizing, fullscreen and pointer mapping. The optional `--display` test also needs an unlocked desktop and keyboard focus. The benchmark times batches of 120 frames at 1080p, including texture uploads and a final readback, without waiting for display refresh.
