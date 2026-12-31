# BioShock 2 Remastered Reborn

BioShock 2 Remastered (GOG) on modern PCs: Vulkan through DXVK, 4K, 8K and ultrawide, any frame rate, a FOV slider up to 120, render scale, a new TAA, SMAA, sharper and softer shadows, ambient occlusion, one switch for every effect, three looks to choose from (Reborn, the remaster's own and the one of 2010), ten new pages inside the game's own Options menu, support for almost every controller with button prompts to match and gyro aiming, backups of the last five saves, an update check that asks first, and fixes for crashes and stutter.

> [!WARNING]
> Claude was used to do a lot of this work.
>
> I just provide files and give it the vision.

The mod is `d3d11.dll`, which sits next to the game, plus the `BioShock2Reborn` folder (DXVK for Vulkan, the missing and fixed textures, and the controller layouts). None of the game's files is changed, and the game's own settings files keep what they held before the mod.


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
- **Resolution and view:** any resolution up to 8K, ultrawide and super ultrawide without stretching, health, ammo and messages at the screen's sides, aspect ratios from 4:3 to 32:9 on any screen. Fullscreen, borderless or windowed at any refresh rate. Field of view from 60 to 120 (the game's own: 100) with a separate one for the weapon, and a lock that keeps scenes as they were made. The rim of the diving helmet around the picture has a switch.
- **Render scale** from 50 to 200%. Only the world is drawn larger or smaller. Text, menus and the HUD always have the screen's own resolution. Nothing uses FSR.
- **Anti-aliasing:** TAA (the default), SMAA or the game's FXAA. TAA follows the camera, people, moving things and the weapon, never touches the HUD, and takes SMAA for what it has not seen before. Sharpness can be set.
- **Shadows:** one map of up to 8192 points for all shadows (the game's own: 1024), and each shadow gets as many more in it. Far and small ones have at least 256 points across where the game gives them 32. Soft edges with 16 samples, or edges that get softer the further a shadow is from what casts it.
- **Lighting:** ambient occlusion and screen space reflections as an addition, reflections at full size, sixteen bits for each color so that dark rooms and fog have no bands.
- **Reflective water** as an option: pools and puddles mirror the room in front of you. Most of the game's water shows a fixed picture of some other place. It is off as it comes, the page Image Quality turns it on.
- **Three looks to choose from,** with the option Textures at the top of the page Image Quality:
    - **Reborn** (the default): the Remaster with every wrong texture put right and all the textures of this mod.
    - **Remaster:** the Remaster's own textures. Things that wear the wrong one, or none, are only pointed to the right one in the game's own files. The mossy columns, arches and broken counters of Dionysus Park stay as they are, because the game has only clean, bright ones that fit. None of this mod's textures are used.
    - **Original 2010:** the world as in the old game, with its textures, materials, models, characters, weapons, lamps, stored light and effects, Minerva's Den included. It is read out of your own copy of BioShock 2 (2010), so that game has to be on the same PC. With another choice everything is as before, and your saved games go with all three. See [Good to know](#good-to-know).
- **Missing and fixed textures** (Reborn): some textures of 2010 are missing in the Remaster, and others no longer fit its shapes. The mod brings 36 textures for them, made from the Remaster's own and faithful to the originals in material, color and wear. It also takes away the hard line across the arm of one of the splicers, which both games have. See [below](#missing-and-fixed-textures).
- **Distance:** people and things keep their best models, small things, lights and effects are drawn further away, textures are loaded long before you see them, 16x texture filter.
- **One switch each:** bloom, depth of field, fog, indoor fog, atmospheric effects, light shafts, sun rays, sun glare, heat haze, eye adaptation, color tint, radial blur, gaussian blur, blood and water on the screen, soft particles, steady glass and steam, motion blur, god rays, halo glow, lens flare, lens dirt, vignette, chromatic aberration, film grain, lens distortion, color grading (brightness, contrast, gamma, saturation, vibrance, temperature), head bob, weapon sway, camera shake, recoil, idle animations. Whatever you do not want can be switched off by itself, and Restore Defaults on each page brings the mod's own values back.
- **Any frame rate:** the game's speed, jumps and walking are the same from 30 to 224 fps (measured). The game moves its camera animations 30 times a second, whatever the frame rate; now they move with every picture.
- **Controllers:** Xbox, PlayStation, Switch and most others through SDL 3, with their own button pictures in the game's style. Every button can be another one, and the pictures follow. Look speeds, response curves, dead zones, vibration strength, inverted look, A and B swapped, look centering slow, normal or off. The mouse keeps working next to a controller.
- **Gyro aiming** with DualSense, DualShock 4, Switch and every other controller SDL reads a gyro from: always, or only while aiming (left trigger held, or zoomed in). Player space, world space, local yaw or local roll. At 1.00 you turn exactly as far as the controller. It calibrates itself, or with Calibrate Now.
- **Startup:** an option skips the startup movies. The game no longer waits up to ten seconds for its launcher.
- **Backups of the last five saves,** in the folder `Save Backups` next to the game's saves.
- **Updates:** a few seconds after the start the mod looks at this page's releases. When there is a newer one, the main menu asks: Yes loads and installs it and starts the game again, No asks again next time, Never Show Again turns the check off. Nothing is ever loaded without a Yes.


The three choices of the option Textures at the same spots in Dionysus Park, Pauper's Drop and Outer Persephone's Protector Trials map, from left to right: Remaster, Original 2010, Reborn. All of them are the Remaster with this mod, and nothing but the option was changed:

![Three places with the three choices. With Original 2010 the Gene Bank in Dionysus Park hangs on a yellow wall and the sand has ripples, the ceiling in Pauper's Drop is green and its rubble darker, and the paint of the wall in the Protector Trials map peels off in large flakes](images/looks.jpg)


A railing at 3840x2160, enlarged four times: on the left the game alone with its own anti-aliasing (FXAA) on, on the right the mod.

![A railing: rough steps on the edges in the game alone, smooth with the mod](images/edges.png)


The same pool with the game's fixed picture on the left and with Reflective Water on the right:

![A pool at some stairs: white and green spots on the water in the game, the mirrored stairs and railing with the mod](images/water.jpg)


A counter in Dionysus Park, the frame of a sign in Inner Persephone and a door frame in Dionysus Park: on the left as the game has them, on the right with the mod (Textures: Reborn, as it comes):

![The counter is striped patches of moss and wood in the game and cracked, mossy stone with the mod; the sign has a dark, uneven frame with stray lines in the game and an even metal one with the mod; the door frame is patches of white and brown wood in the game and worn, rusty metal with grooves in the right places with the mod](images/textures2.jpg)


The ride into Pauper's Drop, two moments, made a little brighter here. On the left as the game draws it, with a pane of the railing and the steam on top of the train's window, on the right with Steady Glass and Steam:

![Two views out of a train's window: in the game a railing's pane in the lower left corner and clouds of steam shine brightly in front of the window, with the mod both are behind the dirty glass](images/train.jpg)


A stool in Pauper's Drop and two cabinets in Inner Persephone, the game on the left and the mod on the right:

![The stool is patches of wood and gray in the game and has a teal cushion on an orange frame with the mod; the cabinets are blue and gray patches in the game, and with the mod they have a green lid and drawers with peeling paint in the right places](images/textures.jpg)

The ticket machine and a broken shelf in Ryan Amusements, the same way (the shelf a little brighter than in the game):

![The slot of the ticket machine lies on pieces of a television's knobs and front in the game and on a round frame with the mod; the shelf has black bars across its boards in the game and plain wood with the mod](images/textures3.jpg)

Round windows in Outer Persephone and Fontaine Futuristics, pipes in Siren Alley and a glass ceiling in the Atlantic Express (Protector Trials), the same way, some of them a little brighter than in the game:

![The first two windows have frames of glass and panes of rock or gray in the game, and dark frames with clear panes with the mod; the pipes are half turquoise and half yellow in the game and yellow with the mod; the ceiling's glass has torn stripes for bars in the game and dark arches with the mod](images/textures4.jpg)


Missing and fixed textures
-------

The Remaster has new, larger textures, but some of the old ones are missing, and the things that wore them show something else: bookshelves have a floor's boards, broken walls a striped concrete, a smashed vending machine looks new. In Dionysus Park, which lay under water for years, many things look clean, because their mossy textures are still laid out for the shapes of 2010.

The mod brings 36 textures for these things: 25 that are missing, and 11 that the Remaster still has but that no longer fit. They are made to look like those of 2010, out of **the Remaster's own textures**: its wood, rust, moss, dirt, metal and cloth, laid onto the new shapes, with fresh grain and wear where the Remaster has nothing that fits, and brought to the colors things had then. They are in `BioShock2Reborn\textures` (68 MB), ready to use. Nothing is worked out on your PC any more, as it was until version 1.04. You do not need the game of 2010, and none of its pictures are in this download: from the old game the mod only knows where on a thing which material goes, and three average color values for each texture. The game's files are not changed.

What it is for:

- 44 bookshelves in Ryan Amusements, Dionysus Park, Inner Persephone and Minerva's Den, and 61 wooden shelves in Pauper's Drop, Ryan Amusements and Minerva's Den
- 108 trims and planks of worn wood, most of them in Ryan Amusements, and the wooden floors that wear the same texture, for example in Inner Persephone
- some 160 pieces of rubble and broken walls in Siren Alley, Pauper's Drop and the Atlantic Express
- moss and dirt on the columns, arches, counters, fence posts, door frames, wall lamps and wall machines of Dionysus Park
- the broken El Ammo Bandito in Dionysus Park, and the bloody stretchers of Outer Persephone (the Remaster still has the picture for the stretchers, but they do not wear it)
- the sign in Pauper's Drop that says "Downtown" again and not "T. Square", which is no place there, and the banner "Give yourself unto Her" there and in Fontaine Futuristics. No other words are changed, and none are invented
- a door in Inner Persephone, four suitcases, the feet of seven pillars, the painted stairs in Siren Alley's Protector Trials map, seven steel pillars in Fontaine Futuristics
- the colors of the cabinets, office shelves, sign frames and stools, for which the choice Remaster uses the picture of their shine

What is dull stays dull: the mossy columns and counters and the rubble shine about as little as in the Remaster, and a wall lamp that is broken stays dark.

One thing was wrong in 2010 already: the splicer in the evening dress has a hard line across her left arm, just above the elbow. Two pieces of her texture meet there, and above the line the edge of the arm lights up while below it stays dark. The mod blends the two into each other on all four of her dresses, and the burn on her arm no longer ends in a straight line. The file `repairs.fix` holds only these spots. They are laid over the game's own texture while it is read, and only if it is the one they were made for. The choices Remaster and Original 2010 show her arm as those games do.

They are faithful to the originals. What a thing is made of, its colors and its state are those of 2010: what was mossy, rusty, burnt or bloody then is so again, and the signs say what they said. 35 of the 36 were held next to the game of 2010 from the same spot, and from a few steps away most can't be told apart (see [TESTS.md](TESTS.md)).

They are not copies, though. Moss, rust and dirt of Dionysus Park are the Remaster's own and now lie where they belong. The cracks, the grain of the wood and the painted letters are the mod's, and lie elsewhere when you hold the two games side by side. The coral in front of Fontaine Futuristics and some rocks in Adonis and Minerva's Den look different from 2010 too, and keep the Remaster's textures.

They belong to **Reborn**, the default of the option Textures (Reborn Options, Image Quality). **Remaster** leaves them out, and **Original 2010** shows the real ones out of your own copy of the old game.

The Remaster on the left, the mod on the right, the bookshelf and the office shelves a little brighter than in the game:

![A sign that says T. Square says Downtown; a banner that says We will be Reborn says Give yourself unto Her; a switch box without a front gets its metal door with its number and some barnacles back; a new vending machine gets a burnt poster and rust; a clean red stretcher becomes dark and bloody; a bookshelf made of dark floorboards becomes plain light wood; office shelves with black gaps become whole and gray](images/textures5.jpg)


Fixes
-------

- **Memory:** every menu picture the game loads was kept twice and never given back. After 13 levels in a row 1,610 MB of the game's 4 GB are still free, without the mod 371 MB.
- **Crashes in fights:** when a level's list of things grows (enemies, bodies, shots), the game moves it and gives the old piece of memory back, while the sound engine may still be reading it. That is the sudden crash many players have in combat. The old piece now stays until nobody reads it. No limit on processor cores and no hex edit is needed.
- **Other crashes:** places in the game's code that can end it are guarded: pictures that are used after a change of the resolution has removed them, memory that is given back twice, films without a place to draw to, a question to the graphics card that was never asked, and the question whether the window is in front while there is no window. When the engine wants to end the game over one of its own checks, the mod writes the reason into its log and the game goes on.
- **Spears pin bodies to walls again.** The game asks whether a spear has killed before it has worked out the damage, so nobody ever hung there in the Remaster. The question is now asked again when the damage is done. The bodies stay where they hang in a saved game, too.
- **Loot follows your needs again.** In 2010 the containers held a little more of what you were short of (first aid kits, EVE hypos, ammunition) and a little less of what you had plenty of. The Remaster still works out what you need, but then calls the wrong function and changes nothing. Now it does what the script of 2010 did, with the chances, amounts and waiting times that are still in the game. A switch turns it off (Loot Follows Your Needs, on the Game and Updates page).
- **Sounds that were missing:** which sound belongs to what is written in a long list, and from the Remaster's a piece of 26 entries is gone. Searching a dead splicer made no sound any more, nor did a splicer that freezes, thaws or shatters, a dropped can of coffee, the creaking train in Pauper's Drop, the butterflies in what a Little Sister sees and the lever of the airlock. The sounds are still in the game's files, and now they are heard again. Only the recording for the lever is gone, so it sounds like the game's other big levers (Lost Sounds, on the Game and Updates page).
- **Rewards that did nothing,** in 2010 already. Research on Big Daddies promises "50% increase to drill damage", research on Leadhead Splicers more damage at its first level, and neither gave any, because the bonus was written down under another name than the one the game asks for. The tonic Drill Lurker promises to quiet your footsteps and only did its other half. All three now do what they say, also in saved games that have them already (Rewards Keep Their Promise).
- **Fire has the right owner again.** When a burning enemy sets somebody else alight, that is his doing, as in 2010, and enemies know of a fire next to a place where they want to take cover. In the Remaster every fire counted as yours, because the part of the script that writes this down was never run any more (Fire Blames Who Burns).
- **Hacking with the mouse:** as in 2010, a click stops the needle and the right button gives up. The Remaster had only left F and Shift for that (Hack With The Mouse).
- **"PlasmidNameHere":** the makers' placeholder stood next to the plasmid's picture as long as you had no plasmid. It is gone, and so are seven others like it in the same film.
- **Loading screens** are round and unstretched at every shape of the screen, and what you saw last no longer stays beside a fade to black.
- **Recoil:** your own shots and blows did not move the view, because the animations for that are missing in the Remaster's files. Now each weapon has a kick of its own, from 0.4 degrees for the machine gun to 2.5 for the shotgun, with a slider for the strength.
- **Two wrong texts** in the English version: an audio diary in Dionysus Park had the title of another one and is called "The Voice of the Self" again, and the gene tonic Walking Inferno no longer calls itself a plasmid.
- **Things with the wrong texture:** the Remaster gave a number of things the picture of something else, whose parts do not fit their shape. With the mod they use the right one, and it always comes out of the game's own files:
    - Inner Persephone and Outer Persephone: the frames of the big signs and the shelves in the offices, and in Inner Persephone the metal cabinets you search.
    - Outer Persephone, Fontaine Futuristics and Minerva's Den: the round corners of the big windows, where the frame was glass and the glass was something else. The glass ceiling in the Atlantic Express map of the Protector Trials had the same mistake.
    - Dionysus Park: more than 700 columns, arches, windows and wall lamps, the ends of the counters, the glass of the stands in the theater, the door frames, the fence posts, the broken counters of the bars, and the switch boxes and pipes on the walls.
    - Siren Alley: the yellow pipes, which were half turquoise with black gaps, the pillows, and the open stairs in its Protector Trials map.
    - Pauper's Drop: the stools at the dressing tables.
    - Ryan Amusements: the slot of the ticket machine at the entrance, a broken wooden shelf, a blanket and pillows, and the foot of the open red fridges, which was bare gray.
    - Fontaine Futuristics: seven steel pillars. In several levels: loose boards that lie around.

    The cabinets, shelves, stools and sign frames use the picture the game has for their shine, which still shows them right, so the colors may not be exactly those of 2010. In Dionysus Park the windows, wall lamps, counter ends, door frames, fence posts and wall machines get the clean version of each thing, made as dull as the mossy one, because the mossy textures in the Remaster are still laid out for the shapes of 2010 and do not fit the new ones. The columns, arches and broken counters keep the mossy one all the same: a clean, bright column would stand out more than moss in the wrong place. The slot, the shelf, the pipes, pillows, blanket and boards were made for older textures that the Remaster does not have any more. They are laid onto the part of the newer one that shows the same. Which texture belongs where was looked up in the game of 2010, but nothing of that game is in the mod. (With Reborn most of these things get [a texture of their own](#missing-and-fixed-textures). What is said here about cabinets and clean versions goes for the choice Remaster.) These copies are left out of saved games. The windows, the glass ceiling and the open stairs are saved the way the mod put them right, with the game's own materials.
- **Brightness** changed the colors of the whole desktop and left them changed. Now only the game's own picture gets brighter or darker.
- **Blurred text:** every letter was one small picture, stretched to the size of the screen. Now each letter is drawn at the size it is shown at.
- **Stuttering camera:** steps, swings and blows moved the view 30 times a second at any frame rate. Now they move with every picture.
- **Ultrawide:** the weapon's hands were cut off at the wrists, menus and the interface stood in the wrong place after a change of the shape. The rim of the diving helmet now sits in the corners at every shape, as it does at 16:9. 16:10 and 4:3 screens lost the sides of the view. The combination lock dims the whole width of the screen, not only a 16:9 part in the middle.
- **Interface size:** at 150% the audio diaries, subtitles, goals and the picture of whoever is on the radio stay on the screen, at 50% they stay at its edge.
- **Glass seen from a train:** on the ride into Pauper's Drop the glass of the railings in the station jumped from dark to bright, one pane after the other. The game draws a train's windows as one piece and puts them in line with other glass by the middle of the train, which is behind you. Whatever came nearer than that was drawn over the windows. While you sit in a train, its windows are now drawn last. At the same moment the light on the steam in front of the railings went out at once, because the game gives each cloud only the lamps that reach its middle. That light now fades in and out. The rides in the other levels have the same trains and the same fix. The switch is Steady Glass and Steam on the page Effects.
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
| Image Quality | Textures (Reborn, Remaster or Original 2010), render scale, anti-aliasing, TAA sharpness, sharpening, texture filtering, draw distance, best models, keep textures loaded, reflections, water ripples, reflective water and its strength, deep color |
| Shadows and Lighting | Shadow resolution, edges, softness, detailed far shadows, ambient occlusion, screen space reflections |
| Effects | Bloom, depth of field, fog, indoor fog, atmosphere, light shafts, sun rays, sun glare, heat haze, eye adaptation, color tint, radial and gaussian blur, blood on the screen, soft particles, steady glass and steam, motion blur, god rays |
| Lens and Film | Halo glow, lens flare, lens dirt, vignette, chromatic aberration, film grain, lens distortion |
| Color | Color grading, brightness, contrast, gamma, saturation, vibrance, temperature |
| Camera and Interface | Field of view, weapon field of view, cutscene lock, look centering, idle animations, head bob, weapon sway, camera shake, recoil and its strength, diving helmet, interface at the sides and its size |
| Controller | Button prompts, button layout, swap A and B, look speeds, response curve, dead zones, vibration, aim assist, raw mouse |
| Gyro Aiming | When, sensitivity, space, slower with a narrow view, smoothing, calibrate now |
| Game and Updates | Startup movies, quick start, save backups, smooth camera animations, spears that pin bodies, loot that follows your needs, fire, rewards, lost sounds, hacking with the mouse, look for updates |

| | |
| --- | --- |
| ![The page Reborn Options](images/menu-main.jpg) | ![The page Display](images/menu-display.jpg) |
| ![The page Image Quality with Textures at the top](images/menu-image.jpg) | ![The question about the restart](images/menu-restart.jpg) |
| ![The page Shadows and Lighting](images/menu-light.jpg) | ![The page Effects](images/menu-effects.jpg) |
| ![The page Lens and Film](images/menu-lens.jpg) | ![The page Color](images/menu-color.jpg) |
| ![The page Camera and Interface](images/menu-camera.jpg) | ![The page Controller](images/menu-controller.jpg) |
| ![The page Gyro Aiming](images/menu-gyro.jpg) | ![The page Game and Updates](images/menu-game.jpg) |


Good to know
-------

- **Original 2010** needs the old BioShock 2 on the same PC. Who owns the Remaster on GOG or Steam usually has it too. The mod looks in the folders next to the Remaster and where GOG and Steam have it installed. If it is somewhere else, write its folder into `BioShock2Reborn\BioShock2Reborn.ini`, under `[Graphics]`: `originalGame=D:\Games\BioShock 2`. If it is not there, the menu says so and the game looks like Reborn. Nothing of that game is in the mod, none of its files is changed, and nothing of it is enlarged: its textures are as large as they were in 2010. Loading a level takes about two to three seconds longer than with Reborn.
- **A new choice under Textures needs a restart of the game.** When you leave the page Image Quality with another choice, the menu asks: Yes closes the game and starts it again with the new textures, No keeps the ones you had. Save first, because progress since your last save is lost.
- **What Original 2010 leaves as it is in the Remaster:** how the game plays (enemies, items, physics, controls), the menus and the interface, the films, the sounds and the room behind the main menu. A few dozen small things that only the old levels have are not brought back, most of them clouds of spray in Adonis. The mod's own picture options (shadows, anti-aliasing, reflections and the rest) keep working and still change the picture. Switch off what you do not want.
- The films of the story are files of 1920x1080 with 30 pictures a second, the short plasmid films 640 pixels wide. They keep their shape on every screen, but have no more detail than that.
- Eye adaptation, color grading, motion blur, god rays and the page Lens and Film are additions. They are off, or change nothing, as they come.
- Deep Color is the most expensive option in rooms full of light shafts, rain or smoke. On a weaker graphics card turn it off first, then ambient occlusion.
- Reflective Water can only mirror what is in the picture. Where the mirrored thing is behind you or outside the view, the game's own fixed picture is seen, half as bright.
- With Draw Distance at its highest you see mist and lights at the end of long rooms that the game leaves out until you are closer.
- Shadows come from the lamps the level makers chose. The engine has no others, and the mod does not add any.
- Shadows, textures and scripts of the levels themselves are as they were made. What is known and not fixed is in [TESTS.md](TESTS.md).


Performance
-------

Radeon RX 9070 XT, 3840x2160, no limit, frames per second, the average of three places in each level. "The game alone" is the game without the mod at its own highest settings, with its FXAA and the 16x texture filter:

| Level | The game alone | Mod, its additions off | Mod, its own settings | The same with DirectX 11 |
| --- | --- | --- | --- | --- |
| Siren Alley | 598 | 356 | 178 | 192 |
| Pauper's Drop | 596 | 380 | 187 | 200 |
| Dionysus Park | 675 | 396 | 237 | 249 |
| Ryan Amusements | 592 | 354 | 167 | 175 |
| Fontaine Futuristics | 612 | 378 | 188 | 200 |
| Minerva's Den | 478 | 348 | 182 | 191 |
| Free of the game's 4 GB | 1,181 to 834 MB | 1,923 to 1,779 MB | 1,922 to 1,755 MB | 1,784 to 1,522 MB |

The mod's own settings cost frames because they draw more: larger and softer shadows, ambient occlusion, TAA and SMAA, 16-bit color, full size reflections. Switching these off takes most of that back (TAA was still on for the second column). The free memory is there with any settings: running out of it is one of the things the game crashes from.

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

- Players' public lists of what the Remaster lost, first of all the [BioShock Wiki](https://bioshock.fandom.com/wiki/BioShock:_The_Collection), said where to look for the spears, the recoil and the wrong texts. The causes were found in the game's own scripts and code. The fixes are the mod's own, and no file of another mod is used.
- The people behind [PCGamingWiki's page](https://www.pcgamingwiki.com/wiki/BioShock_2_Remastered), [jdibenes' patch](https://github.com/jdibenes/BioShock2Remastered_Patch_110372E0) and [gir489's Crash Fix](https://www.nexusmods.com/bioshock2/mods/28) found out where the game crashes, and that pointed the way. The fixes here are written new, and none of their files is used.

BioShock 2 Remastered Reborn is released under the MIT licence. BioShock is © Take-Two Interactive Software and 2K.
