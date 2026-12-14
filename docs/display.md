# Game Options

Choose **Game Options** above **Single Player** on the main menu. During a match, open **Menu** at the top right and click **Game Options** beside **Options**. You can use this panel while paused. Opening the panel leaves the simulation running, so press **Pause/Break** first if you want to stop a single-player match.

Click a setting to cycle through its values. The first number pair above the controls gives the output size in physical pixels. The second gives the game resolution. The remaining text shows the effective scale and mode. Select **OK** to keep your changes, **Cancel** to undo the preview, or **Defaults** to preview the initial settings. Enter accepts and Escape cancels.

## Pathfinding

Choose **Enhanced** (default) to speed up responses to direct movement, scatter and attack orders in single player. Choose **Classic** for the original timing. Click **OK** to apply the change to new orders. Orders already in progress keep their timing. Multiplayer and the `--classic-pathfinding` launch flag lock the control to Classic without changing your saved preference.

## Battlefield aspect

Open **Game Options → Battlefield**. **Auto** follows the window or fullscreen drawable during play. It uses the available width between 4:3 and 16:9, including intermediate shapes such as a MacBook display. Choose a fixed ratio to keep the same field of view when resizing. You can preview changes during a match and use **Cancel** to restore the previous layout. The main menu, briefings and movies retain their original framing.

| Setting | Logical canvas | Playfield at 100% | Playfield at 50% |
| --- | --- | --- | --- |
| 4:3 (classic) | 640 × 480 | 448 × 448 | 896 × 896 |
| 16:10 | 768 × 480 | 576 × 448 | 1152 × 896 |
| 16:9 | 854 × 480 | 662 × 448 | 1324 × 896 |

Sizes in the last two columns are world pixels. At the same zoom, 16:9 shows about 48% more terrain than 4:3. The top bar stays 32 logical pixels high and the sidebar stays 192 pixels wide. At map boundaries the view stops scrolling. Tiny custom maps can have black space beyond their edges.

Scaling is independent of aspect. A fixed ratio that differs from your display, a window outside the supported range, or Integer scaling can leave borders. Auto rounds the logical width to an even pixel count, so a narrow border can remain on an exact 16:9 display. For example, 854 × 480 at 3× needs 2562 pixels of width. On a 2560 × 1440 display Auto scaling uses Sharp Bilinear for this layout.

Set `Battlefield` under `[Display]` in `modernized.ini` to `Auto`, `4:3`, `16:10` or `16:9`. A missing or invalid setting selects Auto. Aspect and zoom are local preferences. Other players can choose a different layout, and existing saves keep their original coordinate format.

## Tactical zoom

Point at a unit or patch of ground. Roll down or pinch inward to see more of the map. Roll up or spread two fingers to zoom back in. Six wheel steps halve or double the magnification. The point under the cursor stays in place until the camera reaches a map boundary. At an edge or corner, the camera remembers that point across gestures so zooming back in retraces the same path. Pan or move the pointer more than three logical pixels to choose a new focus. Gestures over the sidebar, minimap and menus leave the camera alone.

The range runs from 100% to 33⅓%, or until either map dimension fits. At 50% you can see four times the original area. At 33⅓% you can see nine times the area at 100% in the same layout. The minimap rectangle follows the view. At distant scales, selected groups use compact markers and health bars. Hover over a unit to inspect it.

Choose **Zoom** in Game Options to switch between **Smooth** (default), **Instant** and **Off**. Off returns to 100% in the current layout. This preference stays local. A saved game records the camera location in the original coordinates and carries no zoom setting. Native Mac pinch requires a build with SDL 3.4 or later. Wheel and keyboard work with earlier supported SDL3 versions.

## Strategic icons

Choose **Game Options → Icons**. **Automatic** adds team-colored symbols at 55% zoom and below. **Always** shows them even at 100%. **Off** keeps the original sprites and selection indicators at every zoom level. To change the automatic threshold, set `IconZoom` under `[Display]` in `modernized.ini` to a whole percentage from 33 through 99. The game rounds zoom to the nearest percent, so 33 includes the 33⅓% view.

| Symbol | Class | Symbol | Class |
| --- | --- | --- | --- |
| X | Infantry | Ring | Vehicle |
| Plane | Aircraft | Diamond with a dot | Scout |
| Cross | Construction rig | Drop | Freighter |
| Tower | Defense | Factory | Production |
| Lightning bolt | Power producer | House | Other building |

Hover to inspect a unit. Click its marker or drag a box around a formation, then issue orders as usual. A white outline marks selected units. Selected and damaged units have a health bar. Small numbers show the selection's control groups, with a plus for multiple groups. Nearby members of the same group share a label.

Unit markers normally occupy 11 × 11 logical pixels. In tight formations they shrink to as little as 7 × 7 without moving the unit's center. If units overlap, the nearest icon center wins. Buildings retain their normal footprint for picking. Icons use the viewing player's visibility and team colors. A camouflaged enemy has no marker, and disguised units use their visible appearance. Unrecognized disguises keep their sprite alone.

![Widescreen battlefield at minimum zoom with compact infantry formations and defensive structures](images/strategic-far.png)

## Camera panning

Hold the **middle mouse button** over the battlefield and drag to grab-pan the map 1:1 at any tactical zoom level. Edge-scrolling pauses while you drag, and clicking without moving past a small threshold (3 logical pixels) still performs the original Dark Reign middle-click action (such as setting a primary factory or triggering a unit special). Dragging releases cleanly if the window loses focus, toggles fullscreen, or opens a menu.

On a trackpad, swipe with **two fingers** to pan smoothly in any direction. Pan distance scales with the active tactical zoom level, respects the OS scroll direction, and eases gently to a stop without double-applying native macOS momentum. Clicking, zooming, or reaching a map edge stops residual inertia immediately.

Choose **Scroll** in Game Options (`ScrollMode` in `modernized.ini`) to control how wheel and trackpad scroll events are routed:

- **Auto** (default) — Two-finger trackpad / 2D / smooth scroll pans the battlefield, while discrete vertical mouse-wheel notches control tactical zoom.
- **Zoom** — All scroll wheel events control tactical zoom (middle-mouse drag still pans).
- **Pan** — All scroll wheel events pan the battlefield (pinch and `Ctrl+Shift+-/=/0` still zoom).

## Camera keys, bookmarks and alert jump

Choose **Camera** in Game Options (`CameraKeys` under `[Game]` in `modernized.ini`) to switch between **Classic** (default) and **WASD**:

- In **WASD** mode, `W`, `A`, `S` and `D` pan the battlefield alongside the arrow keys using the same zoom-scaled speed, and suppress panning automatically while typing in chat, save/load edit boxes, modals, or while holding modifier keys.
- To keep every unit command accessible in WASD mode, the displaced `W`/`A`/`S`/`D` unit commands remap by default to `Z` (Stop), `V` (Attack), `K` (Hold/Guard), and `Y` (Deploy / `Shift+Y` self-destruct). All bindings can be customized in the `[Hotkeys]` section of `modernized.ini`.
- **Jump to last alert (`Space`):** Press **Space** to center the camera on the most recent combat, construction, or radar alert at the current tactical zoom level. Press repeatedly within 2.5 seconds to cycle through up to 8 recent distinct alerts.
- **Camera bookmarks (4 slots):** Save the current battlefield center with **Option+Shift+1–4** on macOS (**Alt+Shift+1–4** on Windows/Linux) and jump back with **Option+1–4** (**Alt+1–4**). Desktop keyboards can also use **Shift+F5–F8** (save) and **F5–F8** (jump). Bookmarks center accurately at any tactical zoom level and clear automatically when a match ends.

## Range and line of sight

Move a guard tower preview from the foot of a ridge to the top. Watch the cyan sight boundary and the red patches inside the weapon perimeter. The placement mask still tells you where you can build. Coverage over an invalid site is hypothetical.

Choose **Range + LOS (G)** in Game Options. **Smart (Build + G)** shows placement coverage automatically. Hold **G** to inspect your selection and release it to clear the overlay. **Always Selected** keeps the selection visible and switches to the proposed building during placement. **Off** hides both. The same controls work throughout tactical zoom.

In Smart mode, your first eligible selection briefly shows **Hold G to show ranges**. The hint lasts up to four seconds and disappears when you use the shortcut.

The legend appears with coverage in the lower left of the battlefield. It moves up to make room for the pointer or building preview and stays the same size as you zoom. A group shares one legend with each relevant sample shown once. **Blocked** appears for direct fire even on flat ground. Only red shading on the map marks an actual obstruction, so the legend gives no clues about hidden terrain.

| Mark | Meaning |
| --- | --- |
| Attack range · solid green | Outer ground weapon range |
| Anti-air · blue dashes | Anti-air range. Alternating blue and green means the edges coincide. |
| Min range · amber dashes | Inner limit. Artillery cannot engage targets inside this gap. |
| Sight · cyan dots | Boundary of confirmed ground-level sight, including gaps behind terrain |
| Clear · sparse green or blue dots | Potentially clear ground or air coverage. Ground takes priority where both overlap. |
| Blocked · dense red stippling | Terrain obstructs direct fire for the displayed layer. |
| No fill | Outside coverage, inside a dead zone, or insufficient terrain information |

A scout without weapons shows only sight. Two to five selected units keep individual outer outlines. Six or more share a perimeter. The fill combines coverage at every group size. One clear shot overrides another unit’s obstruction or minimum range for the same target class.

The preview assumes a spotted target, a ground unit one height step above the terrain or an aircraft at height 16. It uses the listed maximum range with zero adjustment. Indirect weapons can reach spotted targets beyond a ridge. Sight and firing arcs can differ. Actual attacks also depend on target eligibility, spotting, power, ammunition and orders. Placement assumes a completed building with its defined turrets. A selected structure uses its current vision range and live attachments, including reduced sight during construction or a power outage.

Only geometry independent of terrain can extend through unexplored territory. Even a previously explored tile may have changed while out of sight. The overlay uses current team visibility, including shared sight, and withholds predictions that need unavailable samples. A cyan boundary at the fog edge is the limit of confirmed information.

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
| Hold G | Inspect selected units and buildings in Smart mode |
| Space | Jump to the latest combat/build/radar alert (press repeatedly to cycle recent alerts) |
| Option+Shift+1–4 / Alt+Shift+1–4 (or Shift+F5–F8) | Save camera bookmark slot 1–4 |
| Option+1–4 / Alt+1–4 (or F5–F8) | Jump to camera bookmark slot 1–4 |
| Ctrl+Shift+Minus or Cmd+Minus (macOS) | Zoom out around the center of the battlefield |
| Ctrl+Shift+Equals or Cmd+Equals (macOS) | Zoom in around the center |
| Ctrl+Shift+0 or Cmd+0 (macOS) | Return to 100% around the center |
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
CameraKeys=Classic

[Display]
Battlefield=Auto
BattleZoom=Smooth
StrategicIcons=Automatic
IconZoom=55
ScrollMode=Auto
RangeOverlay=Smart
ScalingMode=auto
Fullscreen=0
VSync=1
CRTMode=off
CRTScanlineIntensity=0.25
CRTCurvature=0
CRTBloom=0.1

[Hotkeys]
PanUp=w
PanLeft=a
PanDown=s
PanRight=d
CommandStop=z
CommandAttack=v
CommandHold=k
CommandDeploy=y
AlertJump=space
Bookmark1=f5
Bookmark2=f6
Bookmark3=f7
Bookmark4=f8
```

Use `Classic` or `WASD` for `CameraKeys`, `Smart`, `Always` or `Off` for `RangeOverlay`, and `Auto`, `Zoom` or `Pan` for `ScrollMode`. The `[Hotkeys]` section is optional; any omitted or unrecognized key falls back to its default. Missing or invalid values select the default. Use `auto`, `classic`, `integer` or `sharp` for scaling and `off`, `subtle`, `classic` or `strong` for CRT. Scanline intensity and curvature range from 0 to 1. Bloom ranges from 0 to 0.25. Values outside these ranges are ignored. The settings belong to the local profile and do not travel with saved games or multiplayer orders.

## How the battlefield is drawn

The legacy widgets still draw into a 640 × 480 bitmap. `include/battle_layout.h` resolves the physical output into a logical canvas. The camera adopts a new layout at a frame boundary and preserves the center where the map allows. SDL places the original sidebar at the right edge, repeats a short section of the top-bar background and composites the cursor over the result. Hit testing maps sidebar events back to the original widget coordinates. The additional columns below the top bar belong to the battlefield.

The camera uses one magnification and a vertical span of 448 to 1344 world pixels. Picking and drawing use the same rounded horizontal span and pixel-center conversions. Each map tile remains 24 pixels wide. The display advances smooth zoom once per frame using elapsed time, with a fixed interval for turbo tests. Camera changes do not advance the game clock or add multiplayer orders.

At 100% in 4:3 the original bitmap remains the draw target. Wider layouts and zoomed views redirect the world clip and bitmap to a reusable indexed buffer with even stride. A 100 × 100 terrain ring covers the maximum 1986 × 1344 view, including up to 84 columns and 57 rows of partial or full tiles. The original 20 × 20 animation sequence keeps the random draw count stable. Terrain, sprites and fog finish before logical overlays, and the legacy interface dirty grid stays separate.

The engine samples a logical copy for legacy reads and screenshots. SDL presents the full world layer directly at the drawable scale, with a 2 × 2 averaging pass during palette conversion when reduction exceeds 2:1. This preserves detail on Retina displays and reduces shimmer in dithered fog on small displays. The interface and pointer retain their own scale. CRT processing applies to the combined image.

### Overlay implementation

- `range_overlay.cpp` copies numeric inputs from live parts or the placement type. It follows `igievnt_select_building.cpp` and `build_c47a0.cpp` to resolve a selected turret back to its building. A destination alone is insufficient. The building must also list that unit and ID. The ghost uses the placement origin from `igidisp_2e7c0.cpp` and projects the footprint deltas and corner leveling from `ovl_apply_overlay_effect.cpp`.
- `range_overlay_visibility.cpp` uses the lower five bits of map word 6, the viewing team's low visibility plane and the observer heights from `unit_fog_terrain_modifier.cpp` and `fog_add_unit_coverage.cpp`. The vision sweep uses the same altitude and shadow tables as `Fog_AddCoverage` and `Fog_AddBuildingCoverageAt`. The independent direct-fire traversal follows `line.cpp` at 0x6c430, including asymmetric ties. The half-tile thresholds come from `weapon_check_shot.cpp`. Equal endpoint heights add half a tile to the minimum.
- `range_overlay_legend.cpp` combines source capabilities without tracing additional rays. The legend and map share indexed colors and patterns from `range_legend.h`.
- Coverage caches hold values only. Each draw compares the local height and visibility samples and source definitions before reusing a mask. Changing view team or starting a session clears the cache. `range_overlay_draw.cpp` merges visible portions of world masks, projects tile edges after `BattleEndDraw()` and clips indexed pixels before selection indicators and the pointer. Camera changes alone do not trigger new rays.

## Rendering checks

The same SDL3 renderer code runs on macOS, Windows and Linux. CI exercises software rendering and coordinate mapping. Linux desktop presentation still needs hardware testing. The original `--screenshot-out` and scripted `shot` commands capture the logical framebuffer before scaling and CRT effects. Use `present` for visual checks of the next output frame, including bars. Give it a PNG filename without a directory.

For example, from the repository root on macOS with English GOG data, run the following commands. Replace the executable and data paths on other platforms.

```sh
game="$HOME/Library/Application Support/DarkReign/data"
DR_CAPTURE_SIZE=1920x1080 ./build/release/darkreign --headless --turbo \
  --data-dir "$game" --user-dir "$PWD/build/preview" \
  --script-input "flip:950:present:menu.png;flip:980:quit"
python3 scripts/test_widescreen.py build/release/darkreign "$game" --output build --multiplayer --profile
python3 scripts/test_display.py build/release/darkreign "$game" --output build
./build/release/test_sdl_ux --presentation
./build/release/test_sdl_ux --zoom-presentation
./build/release/test_sdl_ux --benchmark
python3 scripts/test_range_overlay.py build/release/darkreign "$game" --output build --multiplayer
python3 scripts/test_zoom_orders.py build/release/darkreign "$game" --output build
python3 scripts/test_zoom.py build/release/darkreign "$game" --output build --multiplayer --profile
python3 scripts/test_pan.py build/release/darkreign "$game" --output build
python3 scripts/test_hotkeys.py build/release/darkreign "$game" --output build
```

The widescreen script checks eight output sizes, both sides of the sidebar boundary, zoom, minimap navigation, selection, move orders and save restoration. It compares simulation records across layouts. In the printed output folder, compare `full.png` and `half.png` under `classic`, `wide10` and `wide9` for presented frames with range overlays. The size-specific folders also contain minimum zoom captures. Compare the three `build-*` folders to see the same construction order on an unfogged map. The display suite checks mission restart and return to the shell. The order suite checks a 24-unit attack in the added columns. Add `--multiplayer` for a zoomed 16:9 host and a 4:3 client, or `--profile` to measure frame intervals at minimum zoom. The older zoom and input scripts explicitly select 4:3 for their original coordinate fixtures.

The overlay script uses a private Burn fixture and the SH1 mission. Compare `control/low.png`, `placement/low.png`, `placement/high.png` and `placement/built.png` under the printed output folder. The script also compares simulation records excluding the two camera coordinates, checks G press and release against Off and Always captures, and reports overlay timings. Inspect `scouts/hint.png`, `scouts/vision.png` and `Smart/group.png` for the hint and both ends of the legend size range. Pass `--baseline <previous-range-output-folder>` to the range script to compare saved simulation records across builds. Set `DR_PROFILE_RANGE=1` to log changed source counts, camera span, the legend entry mask (`keys`) and times in microseconds for evaluation, legend drawing (`legend`) and the entire overlay.

The zoom suite compares automatic and disabled icons at multiple spans and checks that both produce the same simulation records. Its multiplayer run pairs an Always host with an Off client. The zoom scripts use English expansion data and SDL 3.4+ for pinch coverage. Add `--baseline /path/to/previous/darkreign` to the last command to compare both 100% captures and a save byte for byte. In scripted input, use `tick:20:move:224,256;tick:30:wheel:-6;tick:130:pinch:0.8;tick:230:zoomreset` to exercise both gestures and reset. Set `DR_PROFILE_FRAMES=1` to log frame intervals in microseconds with the current tick and span. Exclude screenshot and save operations when measuring steady play.

The display script creates fresh profiles and compares logical frames, scaling modes, CRT presets, movie frames and menu actions. Keep the output private because it contains game artwork. The presentation test exercises window resizing, fullscreen and pointer mapping. The optional `--display` test also needs an unlocked desktop and keyboard focus. The benchmark times batches of 120 frames at 1080p, including texture uploads and a final readback, without waiting for display refresh.

## Selection and groups

Double-click a friendly unit to select that type in view. F9 selects your mobile combat units across the map. In a mixed selection, click a portrait to select one unit, Ctrl-click to keep its type or Shift-click to remove it. Use the arrow to cycle through additional portraits.

Ctrl+1 through Ctrl+0 assign control groups. Click a group at the bottom right or press its number to recall it. Double-tap the number or double-click the group within 350 ms to center on its lead unit. The group shows its number, count and combined health. Shift+number still centers immediately.

## Order previews

Hold Shift to see selected units' movement destinations and pending moves, or the selected factory's rally point. Diamonds mark destinations. Lines connect ordered points and do not predict terrain detours. A brief green or red pulse marks a move or attack click.

For a multi-stop route, open **Paths** with P. Drag waypoints to adjust them or use the delete controls before executing. Back on the battlefield, hold Shift to show the lead route with numbered stops and each unit's current leg. Looping patrols also show the closing leg.

## Economy and idle units

Press F10 for income from launches in the last game minute, current power demand/supply and spare power. Comma cycles through idle rigs, period through idle freighters. Click a count to jump to the next match. After five game seconds, nonempty alerts and low power also appear with the panel closed.

**Empty wells** counts visible empty water sources. Water regenerates, so the alert clears when supply returns. **Check route** flags freighters on routes with no tile or water cargo change for 15 game seconds. A freighter waiting for a load can trigger this reminder. The panel never redirects it automatically.

## Unit behavior

Select your units and open Orders (O). The panel highlights the matching
preset and shows current activity, including mixed orders and settings.
Custom opens the original Advanced controls. Values run from 0 (least)
to 2 (most), with higher retreat values seeking repairs earlier.

| Preset | Pursuit | Autonomy | Retreat |
| --- | --- | --- | --- |
| Hold position | 0 | 0 | 0 |
| Defensive | 1 | 1 | 1 |
| Aggressive | 2 | 2 | 0 |
| Cautious | 0 | 1 | 2 |
| Independent | 2 | 2 | 1 |

These issue the game's behavior orders. Changing behavior can clear a
queued secondary order or interrupt an automatic order. Hold position
sets behavior and does not issue a Stop command.

## Production

Open Build and click **Production** at the top left. The count shows waiting
units. The panel lists five at a time, followed by active factories. Click
a factory row to center the camera. Progress bars appear above working
factories. Estimated seconds use recent progress in game time, so power and
funding changes can affect them. An ellipsis means there is no recent rate.

- Shift-click a unit in Build to request five, subject to queue limits.
  Clicking a paused entry can resume it first.
- Right-click a Build icon to cancel one waiting unit, or the active build
  if none are waiting. Select a factory first to limit the cancellation to
  that producer. Shift-right-click removes all waiting units of that type.
  Ctrl-right-click retains the pause controls when automatic production is enabled.
- Drag a waiting row onto another to reorder it, or onto the arrow to
  move it to the next page. Right-click a row to remove that exact entry.
  Factories take the first eligible job, so different producers can work in parallel.
- **Repeat** applies to all waiting entries of that unit type. Each time a
  factory takes one, a replacement joins the end with the same assignment.
  Toggle it off to finish the remaining queue. The setting lasts for the
  match and is restored with single-player saves.

Run the installed-data checks with English expansion data.

```sh
python3 scripts/test_battle_hud.py build/release/darkreign "$game"
python3 scripts/test_gameplay.py build/release/darkreign "$game" --output build
```
