# BioShock 2 Remastered Reborn

BioShock 2 Remastered (GOG) on modern PCs: Vulkan through DXVK, 4K, 8K and ultrawide, any frame rate, a FOV slider up to 120, render scale, a new TAA, SMAA, sharper and softer shadows, ambient occlusion, one switch for every effect, ten new pages inside the game's own Options menu, support for almost every controller with button prompts to match and gyro aiming, backups of the last five saves, an update check that asks first, and fixes for crashes and stutter.

> [!WARNING]
> Claude was used to do a lot of this work.
>
> I just provide files and give it the vision.

The mod is `d3d11.dll`, which sits next to the game, plus the `BioShock2Reborn` folder (DXVK for Vulkan and the controller layouts). None of the game's files is changed, and the game's own settings files keep what they held before the mod.


Installation
-------

1. Download the zip from the latest release on the [Releases](../../releases).
2. Copy `d3d11.dll` and the `BioShock2Reborn` folder to `Build\Final` in the game's folder, next to `Bioshock2HD.exe`.
3. Start the game as ever.

To uninstall, delete `d3d11.dll` and the `BioShock2Reborn` folder.

### Linux and Steam Deck

The mod is a `d3d11.dll` next to the game. Wine and Proton have a `d3d11.dll` of their own and use that one unless they are told otherwise:

- **Heroic:** the game's Settings, Advanced, Environment Variables: `WINEDLLOVERRIDES` with the value `d3d11=n,b`
- **Lutris:** Configure, Runner options, DLL overrides: `d3d11` with the value `n,b`
- **Steam** (as a non-Steam game with Proton): launch options `WINEDLLOVERRIDES="d3d11=n,b" %command%`
- **Wine alone:** `WINEDLLOVERRIDES="d3d11=n,b" wine Bioshock2HD.exe`

The mod brings its own DXVK, so the graphics driver has to have Vulkan 1.3. It was not tested on Linux yet.


Features
-------

- **Vulkan (DXVK):** on by default, with a switch to the game's own DirectX 11, which is also used by itself when there is no Vulkan 1.3 driver.
- **Resolution and view:** any resolution up to 8K, ultrawide and super ultrawide without stretching, health, ammo and messages at the screen's sides, aspect ratios from 4:3 to 32:9 on any screen. Fullscreen, borderless or windowed at any refresh rate. Field of view from 60 to 120 (the game's own: 100) with a separate one for the weapon, and a lock that keeps scenes as they were made.
- **Render scale** from 50 to 200%. Only the world is drawn larger or smaller. Text, menus and the HUD always have the screen's own resolution. Nothing uses FSR.
- **Anti-aliasing:** TAA (the default), SMAA or the game's FXAA. TAA follows the camera, people, moving things and the weapon, never touches the HUD, and takes SMAA for what it has not seen before. Sharpness can be set.
- **Shadows:** one map of up to 8192 points for all shadows (the game's own: 1024), and each shadow gets as many more in it. Far and small ones have at least 256 points across where the game gives them 32. Soft edges with 16 samples, or edges that get softer the further a shadow is from what casts it.
- **Lighting:** ambient occlusion and screen space reflections as an addition, reflections at full size, sixteen bits for each color so that dark rooms and fog have no bands.
- **Distance:** people and things keep their best models, small things, lights and effects are drawn further away, textures are loaded long before you see them, 16x texture filter.
- **One switch each:** bloom, depth of field, fog, indoor fog, atmospheric effects, light shafts, sun rays, sun glare, heat haze, eye adaptation, color tint, radial blur, gaussian blur, blood and water on the screen, soft particles, motion blur, god rays, halo glow, lens flare, lens dirt, vignette, chromatic aberration, film grain, lens distortion, color grading (brightness, contrast, gamma, saturation, vibrance, temperature), head bob, weapon sway, camera shake, recoil, idle animations. One button brings the original look back.
- **Any frame rate:** the game's speed, jumps and walking are the same from 30 to 224 fps (measured). The game moves its camera animations 30 times a second, whatever the frame rate; now they move with every picture.
- **Controllers:** Xbox, PlayStation, Switch and most others through SDL 3, with their own button pictures in the game's style. Every button can be another one, and the pictures follow. Look speeds, response curves, dead zones, vibration strength, inverted look, A and B swapped, look centering slow, normal or off. The mouse keeps working next to a controller.
- **Gyro aiming** with DualSense, DualShock 4, Switch and every other controller SDL reads a gyro from: always, or only while aiming (left trigger held, or zoomed in). Player space, world space, local yaw or local roll. At 1.00 you turn exactly as far as the controller. It calibrates itself, or with Calibrate Now.
- **Startup:** an option skips the startup movies. The game no longer waits up to ten seconds for its launcher.
- **Backups of the last five saves,** in the folder `Save Backups` next to the game's saves.
- **Updates:** a few seconds after the start the mod looks at this page's releases. When there is a newer one, the main menu asks: Yes loads and installs it and starts the game again, No asks again next time, Never Show Again turns the check off. Nothing is ever loaded without a Yes.


A railing at 3840x2160, enlarged four times: on the left the game alone with its own anti-aliasing (FXAA) on, on the right the mod.

![A railing: rough steps on the edges in the game alone, smooth with the mod](images/edges.png)


Fixes
-------

- **Memory:** every menu picture the game loads was kept twice and never given back. After 13 levels in a row 1,610 MB of the game's 4 GB are still free, without the mod 371 MB.
- **Crashes:** places in the game's code that can end it are guarded: pictures that are used after a change of the resolution has removed them, memory that is given back twice, films without a place to draw to, and a question to the graphics card that was never asked.
- **Brightness** changed the colors of the whole desktop and left them changed. Now only the game's own picture gets brighter or darker.
- **Blurred text:** every letter was one small picture, stretched to the size of the screen. Now each letter is drawn at the size it is shown at.
- **Stuttering camera:** steps, swings and blows moved the view 30 times a second at any frame rate. Now they move with every picture.
- **Ultrawide:** the weapon's hands were cut off at the wrists, menus and the interface stood in the wrong place after a change of the shape. The rim of the diving helmet now sits in the corners at every shape, as it does at 16:9. 16:10 and 4:3 screens lost the sides of the view.
- **Vertical sync** also works with a graphics driver that is told not to wait for the screen: the mod then waits by itself.
- **Alt+Tab, minimizing and Alt+Enter** work in every display mode. Borderless is the default, so the desktop keeps its size and colors.
- **Alt+F4 and the X of the window** close the game. Without the mod they do nothing.
- **A connected controller** no longer turns the mouse off.
- **Searching again** (a gene tonic) could swap a thing the story needs for something else. Such a container is left alone until the thing is taken out.
- **The start** no longer waits up to ten seconds for the game's launcher.


Where the options are
-------

In the game: Options, then Reborn Options, in the main menu or the pause menu.

| Page | Options |
| --- | --- |
| Display | Display mode, resolution, refresh rate, aspect ratio, vertical sync, frame rate limit, renderer, performance display |
| Image Quality | Render scale, anti-aliasing, TAA sharpness, sharpening, texture filtering, draw distance, best models, keep textures loaded, reflections, water ripples, deep color |
| Shadows and Lighting | Shadow resolution, edges, softness, detailed far shadows, ambient occlusion, screen space reflections |
| Effects | Bloom, depth of field, fog, indoor fog, atmosphere, light shafts, sun rays, sun glare, heat haze, eye adaptation, color tint, radial and gaussian blur, blood on the screen, soft particles, motion blur, god rays |
| Lens and Film | Halo glow, lens flare, lens dirt, vignette, chromatic aberration, film grain, lens distortion |
| Color | Color grading, brightness, contrast, gamma, saturation, vibrance, temperature, restore the original look |
| Camera and Interface | Field of view, weapon field of view, cutscene lock, look centering, idle animations, head bob, weapon sway, camera shake, recoil, interface at the sides and its size |
| Controller | Button prompts, button layout, swap A and B, look speeds, response curve, dead zones, vibration, aim assist, raw mouse |
| Gyro Aiming | When, sensitivity, space, slower with a narrow view, smoothing, calibrate now |
| Game and Updates | Startup movies, quick start, save backups, smooth camera animations, look for updates |


Good to know
-------

- The films of the story are files of 1920x1080 with 30 pictures a second, the short plasmid films 640 pixels wide. They keep their shape on every screen, but have no more detail than that.
- Eye adaptation, color grading, motion blur, god rays and the page Lens and Film are additions. They are off, or change nothing, as they come.
- Deep Color is the most expensive option in rooms full of light shafts, rain or smoke. On a weaker graphics card turn it off first, then ambient occlusion.
- With Draw Distance at its highest you see mist and lights at the end of long rooms that the game leaves out until you are closer.
- Shadows come from the lamps the level makers chose. The engine has no others, and the mod does not add any.
- Shadows, textures and scripts of the levels themselves are as they were made. What is known and not fixed is in [TESTS.md](TESTS.md).


Performance
-------

Radeon RX 9070 XT, 3840x2160, no limit, frames per second, the average of three places in each level. "The game alone" is the game without the mod at its own highest settings, with its FXAA and the 16x texture filter:

| Level | The game alone | Mod, original look | Mod, its own settings | The same with DirectX 11 |
| --- | --- | --- | --- | --- |
| Siren Alley | 598 | 356 | 178 | 192 |
| Pauper's Drop | 596 | 380 | 187 | 200 |
| Dionysus Park | 675 | 396 | 237 | 249 |
| Ryan Amusements | 592 | 354 | 167 | 175 |
| Fontaine Futuristics | 612 | 378 | 188 | 200 |
| Minerva's Den | 478 | 348 | 182 | 191 |
| Free of the game's 4 GB | 1,181 to 834 MB | 1,923 to 1,779 MB | 1,922 to 1,755 MB | 1,784 to 1,522 MB |

The mod's own settings cost frames because they draw more: larger and softer shadows, ambient occlusion, TAA and SMAA, 16-bit color, full size reflections. "Original look" still has TAA on. Restore the Original Look on the page Color goes back to the game's own effects and FXAA. The free memory is there with any settings: running out of it is one of the things the game crashes from.

All tests and numbers: [TESTS.md](TESTS.md).


Building
-------

See [source/BUILDING.txt](source/BUILDING.txt). In short, with MinGW-w64 (`i686-w64-mingw32-g++`):

```
cd source
./get-deps.sh
./build.sh
```


Credits
-------

- [DXVK](https://github.com/doitsujin/dxvk) (zlib licence), [SDL 3](https://www.libsdl.org/) (zlib licence), [MinHook](https://github.com/TsudaKageyu/minhook) (BSD 2-clause), [SMAA](https://github.com/iryoku/smaa) (MIT), [GamepadMotionHelpers](https://github.com/JibbSmart/GamepadMotionHelpers) (MIT) and the controller layouts of [SDL_GameControllerDB](https://github.com/mdqinc/SDL_GameControllerDB) (zlib licence).

BioShock 2 Remastered Reborn is released under the MIT licence. BioShock is © Take-Two Interactive Software and 2K.
