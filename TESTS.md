# Tests, benchmarks and known issues

Version 1.06, tested from 27 to 30 December 2026 with the GOG version of BioShock 2 Remastered (1.0.122864) on one PC: Radeon RX 9070 XT, 3840x2160 at 120 Hz, Windows 11. What was not tested is listed at the end.

What is new in [1.06](#new-in-106), [1.05](#new-in-105), [1.04](#new-in-104), [1.03](#new-in-103), [1.02](#new-in-102) and [1.01](#new-in-101) has its own tests. Everything after these six sections was tested with 1.00 and was not run again, except where they say so.

The tests of 1.00 ran over one day, and what they found was fixed in between. After the last fixes (shadow map sizes, helmet, vertical sync, update question, the game's settings files) these were run again: the benchmarks, two stress runs, the controller test, the settings after a restart and an ordinary start. The save tests came last. The 14.7 minutes of watching for flicker, the 52 places next to the game alone, the comparison with DirectX 11 and the 470, 466 and 489 menu checks are from before them (one line has left the menu since, one has another name).

The tests were run in the game itself. The mod has commands for that (see [BUILDING.txt](source/BUILDING.txt)): they load levels, move the camera the same way twice, press keys, move a test controller, count and time every picture, and take pictures to compare.


New in 1.06
-------

The option Textures with its three choices: Reborn, Remaster and Original 2010. The tests with Original 2010 used the GOG version of BioShock 2 (2010) with Minerva's Den, which lies next to the Remaster on that PC. They ran on Vulkan at 3840x2160 where nothing else is said.

| Test | Result |
| --- | --- |
| Original 2010 next to the real BioShock 2 of 2010, the camera at the same spot: 36 places, two in each of the 18 levels, Minerva's Den included | Passed: the same walls, floors, things, lamps, colors, mist, water and neon signs. Measured over the whole picture, 21 places differ by less than 3 of 255 on average and 27 by less than 5. (The old game leaves its brightness setting out when it runs in a window, which was taken into account.) The other nine were looked at one by one: a blinking sign and sparks at another moment, a scene of the level that had gone on, the camera a little lower or to the side in five, and two where the old game drew a room in the wrong light or not at all, because a command had put the camera there |
| All 18 levels in Original 2010, 36 places, one level after the other | Passed by pictures: nothing black, nothing missing but what is listed below, no crash. The last fix (materials with a glowing rim) came after this; seven levels were looked at again with it |
| The three choices at the same eight places in seven levels, with a restart in between | Passed by pictures. With Reborn and Remaster not a single file of the 2010 game is opened |
| Weapons in the hand with Original 2010 | Passed by pictures: drill, rivet gun, machine gun, shotgun, launcher, spear gun, research camera and hack tool are the old game's. A splicer and a Brute were looked at close up, the other enemies only in passing |
| Changing the choice with the keyboard, in the main menu and in a level: No, going back, and Yes | Passed. The question comes up with No lit, and the warning about the last save stays in view whichever answer is lit. No and going back keep the old choice. Yes closes the game and starts it again with the new one, and the same quick save loads |
| Saved games: saved with each choice and loaded with each of the three, in Pauper's Drop, Siren Alley and Minerva's Den, 27 pairs with a restart in between | Passed: no crash, the right look each time (one of the 27 pictures was not looked at). The files were read too: what the 2010 game's levels have more is not in them, but for the names of two materials in Siren Alley, which do no harm |
| The same again after most of the fixes below, in Dionysus Park and Minerva's Den: saved in Original 2010 and loaded with all three, and games saved with Reborn and Remaster loaded in Original 2010 | Passed: no crash, the right look each time. In Minerva's Den a hint of the game covered most of the picture in four of them |
| Settings of 1.05: Remake Lost Textures off, Fix Wrong Textures off, both on | Passed: Remaster, Remaster, Reborn. The three old lines are gone from the file and all other settings are kept |
| Without the 2010 game (the mod was told that it isn't there) | Passed: the menu says that it was not found, and the picture is the one of Reborn |
| A 2010 game without Minerva's Den (told the same way) | Passed: Minerva's Den looks like Reborn, the other levels like 2010 |
| The mod's other fixes with Original 2010 and with Remaster: train windows, fading lamps on steam, loot rules, three of the lost sounds, hacking with the mouse, helmet, reflective water | Passed. The loot rules put the same into 237 containers with both |
| Spears that pin bodies to the wall, in Inner Persephone | Passed: of 8 splicers shot dead with the spear gun 5 hung on a wall with Reborn and 6 with Original 2010. The others had no wall behind them that was near enough |
| Render scale 50, 100 and 200%, 32:9, 21:9 and 4:3, and the four kinds of anti-aliasing with Original 2010 | Passed by pictures |
| Original 2010 with DirectX 11: six places in six levels, and twice 5 minutes as in play (together 90 places, 119 walks, 68 shots, 40 pauses, 11 levels, 19 quick saves) | Passed: the same picture as with Vulkan. No crash, no fatal error of the engine. Free memory at the end 1,413 and 1,302 MB |
| Every page and line of the mod's menu, by a program | Keyboard: 518 of 518 checks. Mouse: 539 of 539 |
| Stress as in play with Original 2010 and the last version, 12 minutes: 81 places, 101 walks, 40 shots, 45 pauses, 15 levels, 28 weapons, 24 quick saves, some of them loaded again | Passed. No crash, no fatal error of the engine. Free memory at the end 1,454 MB |
| Stress with random settings and Original 2010, before the last fixes, 10 minutes: 275 settings, 77 places, 93 walks, 34 shots, 44 pauses, 9 levels, 23 weapons, 9 quick saves | Passed. No crash, no fatal error of the engine. Free memory at the end 1,126 MB |
| Loading a level, six levels one after the other | Reborn: 11.5 seconds for the first, then 7.9 to 8.3. Original 2010: 17.1 seconds for the first, then 9.5 to 11.2 |
| Changing the choice eight times through the menu: from Reborn to Remaster, to Reborn, to Original 2010, to Remaster, to Original 2010, to Reborn, and from the main menu to Original 2010 and back to Reborn. After each restart Dionysus Park and Pauper's Drop were photographed at the same two places | Passed, 8 of 8, every one of the six ways. The same choice looks the same each time (0.1 to 2.7 of 255 apart on average), and different ones look different. The menu shows the right one, and with Reborn and Remaster not a single file of the 2010 game is opened |
| 51 splicers, Brutes, Alpha Series, Big Daddies, Big Sisters, Little Sisters and Crawlers in their different clothes, in eight levels, from four sides: the plain Remaster without the mod, Reborn and Original 2010 | Passed by pictures: Reborn has the colors and the shine of the plain Remaster, nobody is glossier. Some of the plain pictures were spoilt because the player was attacked. One splicer has a hard line across her arm in all three, see below |
| The seams of 20 characters outside the game: how far the picture jumps where two of its pieces meet on the body | Only one jump that shows, on the arm of the splicer in the evening dress. The others are at collars, belts and the edges of clothes |
| The plain Remaster next to Reborn at the same places in all 18 levels, five and more in each, 92 in all | Passed by pictures: the same rooms, colors, lamps and shine, after the fixes below. What differs is steam, water, sparks, blinking lamps and the arrow to the next goal, and the textures the mod changes on purpose. The game's first level was compared during its opening scene. At one place in Dionysus Park the camera stood a little apart |
| 62 things of the kinds whose texture the mod changes (pipes, columns, arches, lamps, counters, windows, wall machines, door frames, shelves, stretchers, rubble), from two sides: plain Remaster, Reborn, Remaster | Passed by pictures after the fixes below. Not every thing was in view in both pictures |
| The shine of the 40 materials the mod changes, worked out from the game's files: plain Remaster, mod, 2010 | 10 were far too strong and were corrected, see below. The others are close to the plain Remaster or weaker than in 2010 |
| The last version: saved in Dionysus Park with Reborn, loaded and saved again with Reborn, loaded and saved with Remaster, loaded with Reborn | Passed: no crash, no fatal error of the engine, the five pictures show the right look each time |
| The last version with Reborn on DirectX 11: columns, a broken lamp and a wall machine in Dionysus Park, the splicer in the evening dress in all four dresses | Passed: they look as with Vulkan. No fatal error of the engine, free memory 1,570 MB |
| Stress as in play with the last version, 7 minutes, a program changes between the three choices while loading: 87 places, 112 walks, 54 shots, 48 pauses, 5 levels, 19 weapons, 6 quick saves, three of them loaded again with another choice | Passed. No crash, no fatal error of the engine. Free memory at the end 1,514 MB |

Found and fixed with Reborn, by laying its pictures next to those of the plain Remaster:

- The columns and arches of Dionysus Park shone like new marble, with bright stripes, where the Remaster and the game of 2010 have dull moss. The mod gives them the clean material their shape was made for and puts moss on it, but had left them that material's polish, about ten times too strong. The broken counters, the ends of the counters, the wall machines and the glass of the stands in the theater had the same mistake. Now everything shines as much as what it wore before. Earlier versions of the mod have it too.
- Broken wall lamps in Dionysus Park glowed. They are dark again.
- The rubble in Pauper's Drop and the Atlantic Express looked wet.
- With the choice Remaster the columns, arches and broken counters of Dionysus Park were clean and bright, which the plain Remaster does not show. They keep their moss now.
- The splicer in the evening dress has a hard line across her left arm, just above the elbow, in the Remaster and in the game of 2010. Two pieces of her pictures meet there with different brightness. With Reborn one runs into the other now, on all four dresses. Before and after were photographed from the side and from behind.

Found and fixed with Original 2010:

- Water, cloth, statues and skin looked flat in many places: the cloths in the Little Sister's world, the puddles in Pauper's Drop. 38 of the old game's materials keep their bumps in another form than the Remaster's do, and were painted with the Remaster's program, which read them wrong. They get the 2010 game's own program now. Found by laying the pictures of the real game next to the mod's.
- Shiny things and water mirrored the Remaster's rooms, not those of 2010, in 16 of the 18 levels: the pictures for that have other names there.
- For a few materials with a glowing rim, on small cameras and turrets, neither game has a program ready made. They take the one that comes nearest.
- In Dionysus Park, Adonis and the first two levels of Minerva's Den some things were black or had the wrong shadows. A list in the old levels was read too short.
- A quick load after several levels crashed the game ("Ran out of virtual memory", which was not true). The mod leaves out of a saved game what it brought in from 2010, and told its own things from the game's by a number that the engine gives out again later. So now and then real things were left out as well. It knows its own things themselves now.
- A crash of the graphics thread after some minutes. The Remaster writes down what a thing needs to be drawn, and with the shapes of 2010 one of the pictures in that list could be missing. The game then used whatever number happened to be there. The gap now gets a number of its own, and a number that cannot be right is no longer passed on.

One crash was not explained: an earlier build crashed once in the game's own page Graphics Options with Reborn, after a test command had loaded a level while the pause menu was open. A player can't do that. The same steps without it did not crash in three tries.

A few dozen things of the 2010 levels have no counterpart that the mod can use and are not there with Original 2010, most of them clouds of spray in Adonis. The room behind the main menu is always the Remaster's.

Not tested again for this version: controllers, gyro, the updater, display modes and the frame rate limit, which were not changed. Steam's version of the 2010 game was not at hand; the mod looks for it in Steam's folders, but that was not tried.


New in 1.05
-------

| Test | Result |
| --- | --- |
| "PlasmidNameHere" next to the plasmid's picture | Fixed. Seen in Dionysus Park and Adonis without a plasmid: the text is gone. With a plasmid its real name stands there |
| Loading screens at 16:9, 21:9, 32:9, 16:10 and 4:3 | Fixed: at 21:9, 32:9 and 16:10 they were stretched, by a mistake of the mod. Now the round picture is round at each shape, with black beside it |
| Is anything enlarged? | At Render Scale 100% (as it comes) the world is drawn at the screen's own size, menus, text and HUD always are. No FSR anywhere. The films keep the size of their files. One of the mod's own textures, the banner, had a cloth of 1024 points made larger; it now uses the Remaster's cloth of 2048 |
| The 36 remade textures, all made again and delivered ready-made: 35 of them next to the real ones of 2010 from the same spot, in eight levels | Passed by pictures: most can't be told from 2010 from some steps away, and the pictures are as bright (at 23 places they differ by 0 to 3 of 255, no more than drifting mist makes). The first look showed the worn planks too contrasty, the low shop shelves too bright, and the drawers of the office shelves with too much rust and without their brass handles; that was corrected and looked at again. The wooden shelf of Minerva's Den was only seen on its own |
| The same textures from the download, on a PC without a cache | Passed: there after the first loading, nothing is worked out any more. Old results of 1.03 and 1.04 are removed from the cache |
| Lost sounds: what happens was set off by hand, without and with the option | Searching a splicer's pockets (open, close), freezing, thawing, a can of coffee, the creaking train in Pauper's Drop, the butterflies: the game finds no sound without the option and one with it. The answer comes from the game's own sound system; how it sounds was not judged. The recording of the airlock's lever in Adonis is not in the Remaster: it answers with nothing even where everything else is right. So the lever has the sound of the game's other big levers now, and answers. Asked in all 18 levels: the recordings for searching, freezing and the can are in every one, the one for thawing and shattering is missing in Adonis, the Atlantic Express and Ryan Amusements |
| Rewards, the bonus itself read from the game | Drill damage after full research on Big Daddies: 1.0 without, 1.5 with the option. The first "Increased Damage" on Leadheads: 0 without, 10% with it. Footsteps with the tonic Drill Lurker: heard without, not heard with it |
| Fire: the plasmid Incinerate! on a splicer in Fontaine Futuristics and on a door in Pauper's Drop | Passed: without the option the fire says the player does the harm, with it whoever burns. That is what the script of 2010 writes down. A long fight between burning enemies was not watched |
| Hacking a vending machine with a dart: click and right button | Without the option neither does anything. With it the right button gives up and the click stops the needle; the click that fires the dart does not count. Tested with real presses of the mouse for all of Windows |
| Every page and line of the mod's menu again, with the four new lines | Mouse: 547 of 547 checks, after a fix: a quick click into a slider did nothing now and then (3 of about 40 in one run), because the film only looked at the mouse 30 times a second. Keyboard: 526 of 526 |
| A saved game in Pauper's Drop with the lost sounds: saved, loaded, saved again, loaded again, loaded with the option off | Passed: the added entries are there once each time and not at all with the option off, so nothing of them is in the save |
| All 18 levels, loaded one after the other, Vulkan | Passed. Free memory at the end 1,776 MB |
| Stress as in play, Vulkan: 3 minutes with 4 level changes right after the 18 levels, and 2 minutes with 4 level changes with the final version | Passed both times. No crash, no fatal error of the engine. Free memory at the end 1,500 and 1,705 MB |
| Stress with random settings, Vulkan: 3 minutes with 139 settings and 4 level changes | Passed. No crash, no fatal error of the engine. Free memory at the end 1,368 MB |
| DirectX 11: 2 minutes as in play, then 3 minutes with about 130 random settings, 7 level changes | Passed. No crash. Free memory after the first minute 1,519 MB, later numbers were not kept |
| The ZIP of this release (56 MB, seven times as large as the one before) through the mod's own updater, from a file on the disk. The updater is the one of 1.04, unchanged | Passed: all 47 files are taken and put in place |

The menu, the 18 levels, the three runs of 3 minutes and DirectX 11 were tested with the version before the last. After that only the lever's sound and one command for the tests were changed.

The game was also compared with the one of 2010 for this version, outside the game, to find what else got lost. **The same in both games**, so there was nothing to fix:

- the settings of 1,808 sound events (loudness, distance, how many at once), and every event the levels ask for is in the Remaster's sound files, but for a few of a laser weapon that is in neither game
- which sound and which visual effect belongs to what, except for the 26 lost entries, one sound definition and the light of proximity mines, which the Remaster changed, it seems on purpose (green while they are being armed)
- the values of 406 classes: weapons, plasmids, tonics, machines, enemies, things to pick up
- what is placed in the levels, and the texts

Two more things that came up were left alone: the tonic Drill Specialist also has a bonus under a name nobody asks for (less drill fuel), but its text does not promise it. A piece of armor of the player's lost a value in the Remaster, but no level gives it to anybody.


New in 1.04
-------

| Test | Result |
| --- | --- |
| The ride into Pauper's Drop, the moment the Brute kills somebody, in slow motion: the brightness of the left window in 44 pictures one after the other | Fixed. Without the mod's fixes it jumps by up to 9.8 and 12.5 steps of 255 from one picture to the next in two rides, with them by 1.0 to 2.8 in five rides |
| The same ride stopped at three moments, with and without the fixes | Passed by pictures: the panes of the railings and the steam stay behind the train's window. The arrival at Ryan Amusements was watched as well and is steady. The rides in the other levels were not looked at |
| Diving helmet: on, off and on again | Passed by pictures |
| 16:9, 21:9 and 32:9 with the interface at the sides: somebody on the radio, an audio diary, the sign for a new one, a goal, a hint, ADAM, the black bars of a scene, map, pause menu, crafting station, plasmid screen, combination lock, vending machine | Passed by pictures: everything is on the screen and nothing is stretched. The audio diary is as far from the edge as at 16:9 |
| Interface Size at 50% and 150%, 16:9 and 32:9 | Fixed: at 150% audio diaries, goals and subtitles were off the screen, at 50% they floated in the middle. The weapon wheel at 150% was changed too, but not seen |
| Combination lock on wide screens | Fixed: the sides were brighter than the middle |
| Remade textures: the relief of the bookshelves and the rubble | Closer to 2010 now. All 36 were made again in 37 seconds. 23 of them were compared in the game with the real texture and with the untouched Remaster from the same spot |
| The banner "Give yourself unto Her" and the sign "Downtown", painted anew after that: strokes of a half dry brush, wet paint with drips and splashes | Passed by pictures, from the same spots as the real ones: close to them, with letters of the mod's own. Making all 36 textures took 40 seconds. After it 2 minutes of stress as in play with DirectX 11 and 4 level changes: no crash, no fatal error of the engine, 1,481 MB free at the end. The other tests here are from before this change, which touches nothing but the two pictures |
| All 18 levels, loaded one after the other, with the version before the last | Passed |
| A saved game in Dionysus Park: saved, loaded, saved again, loaded again, with the same version | Passed, the pictures look the same |
| Stress as in play, Vulkan: 3 minutes with 10 level changes, right after the 18 levels, with the same version | Passed. No crash, no fatal error of the engine. Free memory at the end 1,474 MB |
| Stress with random settings, Vulkan: 3 minutes with 133 settings and 4 level changes | Passed at the second try. No crash, no fatal error of the engine. Free memory at the end 1,530 MB. In the first try the game ended by itself after a minute, in the ordinary way: the test had left the pause menu open and clicked on Quit. The same run with that command held back hit it again and went on to the end |
| The same ride with DirectX 11 | Passed: 0.9 steps at most, one ride |
| Stress with random settings, DirectX 11: 3 minutes with 135 settings and 4 level changes | Passed. No crash |
| Every page and line of the mod's menu again, with the two new lines | Keyboard: 506 of 506 checks. Mouse: 526 of 527 in the second run. One click in the middle of the Render Scale slider did nothing; the same click then worked 12 times out of 12. In the first run 21 checks on ten neighboring lines failed, because a remote session on the PC took the mouse; the same lines passed in the second |

New in 1.03
-------

The missing and fixed textures (up to 1.05 an option of its own, Remake Lost Textures; since 1.06 part of the choice Reborn). While they were made, most places were looked at three times from the same spot: without the option, with the remade texture, and with the real one out of the game of 2010 (GOG version, on the same PC). That comparison was a tool for the tests; the mod does not read the game of 2010 and has nothing of it.

| Test | Result |
| --- | --- |
| Making the textures at the first start | Passed: 36 textures in 38 seconds while the main menu was open, none failed. Those of older test versions are removed from the cache |
| Bookshelves, stretchers, the broken El Ammo Bandito, the sign to Downtown, the banner, trims, planks and a broken shelf in Ryan Amusements, shelves in Pauper's Drop | Passed by pictures, close to the real ones. The letters and stains are the mod's own and sit differently |
| Dionysus Park: arch, counter ends, broken counters, door frames, wall lamps, wall machines | Passed by pictures. The moss on the counters is a little lighter and more yellow than in 2010 |
| Cabinets, office shelves and sign frames of Inner and Outer Persephone, a stool and rubble in Pauper's Drop, a steel pillar in Fontaine Futuristics | Passed by pictures, with small differences to before. Of these, the stool and the rubble were not held next to the real texture |
| The stairs in the Protector Trials map, the feet of the pillars, the wooden shelves in Minerva's Den | Made and put in place. The pictures show no mistake, but the light there is too low to say more |
| The door in Inner Persephone, the suitcases, the fence posts in Dionysus Park | Made, but no picture showed them well |
| A saved game in Dionysus Park: saved, loaded, saved again, loaded with the option off, loaded with it on, with the version before the last | Passed. The things look the same each time, and with the option off as in 1.02 |
| All 18 levels, loaded one after the other with the option on, with the version before the last and with the final one | Passed both times |
| Stress as in play, Vulkan: twice 3 minutes with 7 and 9 level changes, the first after the 18 levels | Passed. No crash, no fatal error of the engine. Free memory at the end 1,523 and 1,697 MB |
| Stress with random settings, Vulkan: 3 minutes with 110 settings and 8 level changes | Passed. No crash, no fatal error of the engine. Free memory at the end 1,480 MB |
| Stress with random settings, DirectX 11: 3 minutes with 148 settings and 4 level changes | Passed. No crash, no fatal error of the engine. Free memory at the end 888 MB |
| The foot of the open red fridges (Ryan Amusements) | Fixed again. In 1.02 it had stayed bare gray: the mod asked the engine once where a shape keeps its materials, and asked too early |
| Every page and line of the mod's menu again, with the new line | Passed: keyboard 496 of 496 checks, mouse 517 of 517 |

New in 1.02
-------

For this version the Remaster was laid next to the game of 2010: the scripts of all classes, their settings, and 3,338 shapes and 4,435 materials that both have, with 59,630 things placed in 18 levels. That was done outside the game. What came out wrong was tried in the game, each place without and with the option. Nothing of the game of 2010 is in the mod.

| Test | Result |
| --- | --- |
| Round corners of the big windows (Outer Persephone, Fontaine Futuristics, Minerva's Den) and the glass ceiling in the Atlantic Express map of the Protector Trials | Passed by pictures in all but Minerva's Den, where no picture showed one of the six windows. The frame is a frame and the glass is glass. The windows of Outer Persephone and the ceiling also with DirectX 11 |
| Columns, arches, windows, wall lamps, counter ends and the glass of the theater's stands in Dionysus Park, 763 things | Passed by pictures for the columns, arches, lamps, counter ends and the glass. The windows were only seen from far away. The columns are about as dark as the mossy ones, but the moss itself is missing. The counter ends and the glass also with DirectX 11 |
| Pipes and pillows in Siren Alley, open stairs in its Protector Trials map, a blanket and pillows in Ryan Amusements, steel pillars in Fontaine Futuristics | Passed by pictures, the pipes also with DirectX 11. The pipes of the same shape in Fontaine Futuristics, which fit, look as before |
| The loose boards | Laid onto a board's place in the texture. No picture showed one of them |
| What was tried and taken out again | The letters of the emblem in Minerva's Den glowed in 2010. Giving them the glow back made the whole emblem black. The holes in the book pages of Pauper's Drop and a mask on the Gatherer's Garden made no difference that could be seen |
| A saved game in Dionysus Park: saved, loaded, saved again, and loaded with the option off | Passed after two fixes: the first version left the columns too bright after loading, and the second ended the game when a loaded game was saved again. Now the copies are left out of the save, and the columns look the same before and after. The windows, the glass ceiling, the open stairs and the broken counters are saved the way they were put right, with the game's own materials. Loading such a save without the mod was not tried. With the option off they look as the game has them |
| The same in Outer Persephone, saved and loaded once | Passed |
| All 18 levels, loaded one after the other | Passed |
| Loot, the rules in force after the start of a level | Passed: in Pauper's Drop with nothing in the pockets, "give a first aid kit" with a chance of 85% and "give an EVE hypo" with 70%, no more often than every 100 to 140 seconds. With everything full, "take some out" with 95% |
| Loot, all six rules on the 223, 155 and 237 containers of three levels, forced | Passed: gifts go only into a free slot of a container that may get one, never twice the same, and only first aid kits, EVE hypos and ammunition are taken out. The amounts are the ones in the game's files (12 rivets, 6 shells, 5 spears, 1 hack dart, 50 drill fuel; none for the machine gun, as in 2010). Only drill fuel was really given and taken as ammunition in the test, because the test gave the player far too much of the rest |
| Loot, the Remaster's own choice of the ammunition | Ends the game when no weapon needs any. It never ran in the Remaster. The mod makes that choice itself |
| Stress, Vulkan: 3 minutes with 122 random settings and 6 level changes | Passed. No crash, no fatal error of the engine. Free memory at the end 1,339 MB |
| Stress, DirectX 11: 3 minutes with 116 random settings and 7 level changes | Passed. No crash, no fatal error of the engine. Free memory at the end 789 MB |
| Stress, Vulkan, as in play: 2 minutes | Passed. No crash. Free memory at the end 1,752 MB. After this only a sentence in the menu was changed |
| Every page and line of the mod's menu again, with the new line | Passed: keyboard 491 of 491 checks, mouse 512 of 512 |


New in 1.01
-------

| Test | Result |
| --- | --- |
| The crash in fights, forced: the level's list of things is moved as often as the game can, far more than in any fight, while the sound engine asks for it | As the game does it: the game ends within seconds, inside the sound engine's thread, with the same error players report. With the fix: 38,566 moves and 1,203 questions from that thread in 20 seconds with Vulkan, 28,996 moves and 2,113 questions in 15 seconds with DirectX 11. Not one of them met memory that was gone, no crash |
| A "fatal error" of the engine, with its own command for that (`debug crash`) | Passed: the reason is in the mod's log and the game goes on. Without the fix this ends the game |
| Reflective water without and with the option, in pictures of 13 levels, two to four places each | Passed in 9 levels: the water shows what stands behind it. In the other four (Outer Persephone, Inner Persephone and two parts of Minerva's Den) the places could not be judged, because moving there had started a scene of the level with a white or black picture or a camera of its own |
| The game's water shaders in these levels (57) | All of them were translated, without an error |
| Reflective water at a render scale of 50, 100 and 200%, with each anti-aliasing, without Deep Color, at 21:9, and its strength from 50 to 300% | Passed by pictures. Light from the mirrored stairs, measured: 39, 47, 57 and 64 of 255 at 50, 100, 200 and 300%, 33 without the option |
| Flicker of the water while standing, 46 pictures one after the other at two pools | A few more dots flash than without the option (48 against 24, and 9 against 5, of 256,000), because the mirrored room moves with the waves. No jumps |
| What it costs at 3840x2160 | Up to 0.3 ms a picture. At three places 169, 160 and 145 fps without it, 164, 153 and 142 with it. At two places, each measured twice in turn, no difference that could be told from chance (170 and 155 fps both ways) |
| Another program in front, minimized, and a window over the game, with the new checks for the window | Passed: the game goes on each time and comes back with its picture |
| Reflective water with DirectX 11 | Passed by pictures: the same as with Vulkan |
| Stress, Vulkan, Reflective Water on: 6 minutes with 184 random settings and 18 level changes, 6 minutes as in play with 15 level changes, 45 shots and 44 pauses | Passed. No crash, no fatal error of the engine. Free memory 1,397 MB in the last minute of the first half, 1,214 MB in the last minute of the second |
| Stress again with recoil, spears and corrected texts in place: 4 minutes with random settings with Vulkan, 3 with DirectX 11, and seven starts in a row with one and the other | Passed. No crash, no fatal error of the engine |
| The first stress run of 1.01 with DirectX 11: 4 minutes with 175 random settings and 6 level changes, 3 minutes as in play | Passed. No crash. Free memory went down to 756 MB (see 1.00 below: with DirectX 11 it sinks faster) |
| Recoil of the weapons, measured on the view itself, one shot each, with Vulkan | Rivet gun 1.15 degrees up and back, machine gun 0.4, shotgun 2.5, grenade launcher 2.8 with the explosion, spear gun 1.7, a blow with the drill 1.7. With the switch off 0.00, only the explosion still shakes the view. Before 1.01 a shot moved nothing. The hack tool and the laser have a kick too, but were not measured |
| Spears that kill, without and with the fix: people were put in front of the player in Siren Alley and shot with the spear gun | Without: 0 of 7 hang on the wall. With it: 31 of 44. The game gives a body 1.2 seconds to touch a wall, and the others did not. Tested with Vulkan |
| What hangs, in a saved game | Passed: five bodies hung in the same places after saving, closing the game, starting it again and loading |
| A spear taken out of a hanging body | Passed: the body falls down, the others stay |
| The two wrong texts | Passed: the diary, played in the game, is called "The Voice of the Self". The text of the gene tonic was only checked in memory. Other languages are left alone |
| Things with a wrong texture or none: the outlines of 3,189 parts of the game's shapes were laid over all 8,288 pictures in the levels and the large picture files, outside the game. What did not fit was tried in the game, each place without and with the option | Nine are put right. Inner Persephone and Outer Persephone: the frames of the big signs and the office shelves. Inner Persephone: the cabinets. Dionysus Park: the door frames, fence posts, broken counters, and the switch boxes and pipes on the walls. Pauper's Drop: the stools at the dressing tables. Ryan Amusements: the foot of the open red fridges. All by pictures; the cabinets, stools, sign frames and all of Dionysus Park also with DirectX 11. The search takes up to 11 ms after a level is loaded |
| The shapes that BioShock 1 and 2 share: which texture does each game give them? 946 shapes of the two Remasters were compared, outside the game | 629 have the same texture, 120 another one, 197 were changed themselves. Of the 120, three do not fit their shape in BioShock 2 and do in BioShock 1: the slot of the ticket machine in Ryan Amusements, the wires of broken signs, and a cable |
| The slot of the ticket machine and the broken shelf in Ryan Amusements, laid onto the right part of the texture they have | Passed by pictures with Vulkan and DirectX 11, without and with the option. The shelf is not in BioShock 1 with this shape; it was found because its outline fits an older texture |
| Stress after that, the last build: Vulkan 3 minutes with 98 random settings, five level changes with the switch used in each, DirectX 11 3 minutes with 119 settings, Vulkan 2 minutes as in play | Passed. No crash, no fatal error of the engine. Free memory at the end of the random settings 1,686 MB with Vulkan and 1,071 MB with DirectX 11 |
| Fix Wrong Textures (a setting up to 1.05, always on since 1.06), off and on while the game runs | Passed for the cabinets, shelves and stools. The fridges, the ticket machine, the broken shelf and the things in Dionysus Park change after the next loading. The first way to change those at once ended the game at the next level, so it was taken out again |
| Stress with Fix Wrong Textures in place: with Vulkan 4 minutes with 202 random settings and 3 minutes with 109, with DirectX 11 3 minutes with 111, with Vulkan 2 minutes as in play, six changes between Dionysus Park and Inner Persephone with the switch used in each, and four starts in a row | Passed. No crash, no fatal error of the engine. Free memory at the end of the random settings 1,587 MB with Vulkan and 1,035 MB with DirectX 11. After the first of these runs only the tint of the fence posts was changed |
| Every page and line of the mod's menu again, with the four new lines (and once more with the first version of Fix Wrong Textures; the menu was not changed after that) | Passed: keyboard 486 of 486 checks, mouse 507 of 507. An earlier run found the mouse mistake named in "In the mod" below |
| The update from GitHub from start to end, with the published version 1.00: the mod was told to be version 0.99, asked in the main menu, and got a Yes | Passed: it loaded the release's ZIP, put it in place and started the game again. The installed `d3d11.dll` is byte for byte the published one. A mod that says it is 1.00 or 1.01 finds nothing newer and does not ask |


Benchmarks
-------

3840x2160, no limit, no vertical sync, three places in each level, frames per second. "The game alone" is the game without the mod's work, with only the counting added, at its own highest settings (its FXAA on, 16x texture filter).

| Level | The game alone | Mod, original look | Mod, its own settings | The same with DirectX 11 |
| --- | --- | --- | --- | --- |
| Siren Alley | 588 / 555 / 651 | 335 / 327 / 406 | 174 / 165 / 195 | 187 / 174 / 214 |
| Pauper's Drop | 623 / 461 / 705 | 381 / 319 / 440 | 189 / 161 / 211 | 205 / 165 / 231 |
| Dionysus Park | 451 / 743 / 831 | 299 / 419 / 472 | 134 / 213 / 363 | 120 / 225 / 403 |
| Ryan Amusements | 553 / 774 / 449 | 346 / 422 / 294 | 168 / 198 / 134 | 173 / 232 / 121 |
| Fontaine Futuristics | 618 / 550 / 668 | 384 / 329 / 422 | 179 / 174 / 210 | 191 / 184 / 224 |
| Minerva's Den | 565 / 482 / 385 | 392 / 357 / 294 | 208 / 183 / 154 | 221 / 193 / 158 |
| Free of the game's 4 GB | 1,181 to 834 MB | 1,923 to 1,779 MB | 1,922 to 1,755 MB | 1,784 to 1,522 MB |
| Video memory used | 2.8 to 3.2 GB | 2.7 to 3.4 GB | 3.1 to 3.9 GB | 3.5 to 4.0 GB |

The memory was read after each of the six levels, loaded one after the other. In a longer run through 13 levels the game alone went from 1,087 down to 371 MB, with the mod it still had 1,610 MB.

With the mod's own settings 99% of the pictures took 3.3 to 8.7 ms at these places, with DirectX 11 3.3 to 11.4 ms, in the game alone 1.5 to 3.2 ms. The slowest place, the first one in Dionysus Park, is a hall full of light shafts and rain. There Deep Color costs the most.

"Original look" is the look command of the tests: the game's own effects, but with TAA on, which takes about 1 ms at 4K.

Where the time of one picture goes at 4K with the mod's own settings (Ryan Amusements, 5.4 ms, measured before the shadow maps got larger): the game's own drawing 2.3, ambient occlusion 1.5, TAA and SMAA 1.1, the rest 0.5.


What was tested
-------

| Test | Result |
| --- | --- |
| The same 52 places in 13 levels in the game alone and with the mod, compared by eye | Passed after a fix (see "In the mod" below). The same picture with smoother edges (the game's own FXAA was off in these pictures). Three places differ for a reason: at two the level had set off an event at another moment, at one the mod shows mist at the end of a long room that the game leaves out from there |
| Watch for flicker and broken shadows: 15 levels, 3 places each, standing, turning and moving, 14.7 minutes, 150,439 pictures compared one with the next by a program | Passed. Standing still, half as many dots flash as in the original look (42,000 against 81,000). The places that stood out were looked at: falling water, bubbles outside a window, an explosion and a scene of the level. No shadow or wall flickers by itself. Thin bright edges in front of moving water still shimmer a little |
| Stress, Vulkan, 12 minutes: 476 random settings, 119 places, 164 walks, 79 shots, 68 pauses, 22 level changes, after 15 levels in the same run | Passed. No crash. Free memory went from 1,402 to 946 MB: each new mix of settings makes the graphics driver keep more shaders |
| As in play, Vulkan, 20 minutes: 299 places, 344 walks, 182 shots, 128 pauses, 47 level changes, 131 weapons, no settings changed | Passed. No crash. Free memory 1,298 MB at the end, level (1,298 to 1,333 MB) in the last three minutes |
| Both again with the last build, Vulkan: 6 minutes with 297 random settings and 6 level changes, 6 minutes as in play with 16 level changes | Passed. No crash. Free memory 1,419 MB after the first half, 1,255 MB at the end |
| DirectX 11: 6 minutes with 250 random settings and 10 level changes, 8 minutes as in play with 19 level changes | Passed. No crash. Free memory went down to 767 MB with the random settings and to 1,258 MB as in play. It was still sinking at the end, so in very long sessions Vulkan is the safer choice |
| Everything on or at its highest at once, at 4K and drawn at 8K (200%) | Passed. At 4K 142 fps with 4.2 GB of video memory, at 8K 31 to 37 fps with 7.6 GB. 1,959 MB of the game's own 4 GB were free both times |
| Display modes: fullscreen 2560x1440 at 120 Hz, 1920x1080 at 60 Hz and 4K; borderless; a window of 3440x1440 | Passed after a fix: window, screen mode and picture as asked |
| Another program in front, and minimized, in each display mode | Passed after a fix |
| Interface, menus, map, weapon wheel and pause menu at 4:3, 16:9, 21:9 and 32:9 | Passed by pictures, after a fix for the wheel: health and ammo at the sides, everything else in the middle, nothing stretched |
| Is anything drawn smaller than the picture and enlarged? Four levels checked by a program | Only the glow (a blur), the 128x128 waves in water and the edge mask of shadows. Text is drawn at the size it is shown at |
| Render scale 50, 100, 150 and 200% | Passed after a fix: the same picture (mean difference 0.2 to 1.1 of 255) |
| Field of view 60, 90, 120, and 45, 80 and 90 for the weapon | Passed by pictures, after a fix for the helmet (see "In the mod" below) |
| The diving helmet at 4:3, 16:9, 21:9 and 32:9 | Passed by pictures after a fix |
| Shadows with the game's own settings, with the mod's and without any, at 32 places in 5 levels | Passed after a fix: the same shadows in the same places, none missing, none too many. Their maps have four times as many points each way. The edges are as soft as the game's |
| Frame rate limit 30, 60, 117, and vertical sync | Passed after a fix. The limits hold: 30.0, 60.0 and 117.0 fps. Vertical sync: this PC's graphics driver does not wait for the screen, not even for the game alone (819 fps when told to). The mod now sees that and waits by itself: 119.6 to 119.8 fps on the 120 Hz screen, 0.4 ms from one picture to the next (3.9 before). Vulkan: borderless, fullscreen and windowed; DirectX 11: borderless and fullscreen |
| Game speed, height of a jump, length of a walk from 30 to 224 fps | Passed: game clock 1.00 and jump height 64.5 at every rate, walking 181 to 184 from 60 fps on |
| 13 changed settings after a restart | Passed: all 13 kept |
| Every page and every line of the mod's menu with the keyboard | Passed: 470 of 470 checks |
| The same with a controller | Passed: 466 of 466 checks |
| The same with the mouse: moving onto each line, arrows, sliders, clicks, back | Passed: 489 of 489 checks |
| Test controller (made in software): look speeds, curves, dead zones, triggers, A and B swapped, remapping and the pictures that follow, vibration of a shot at 100, 50 and 0%, look centering | Passed: 42 of 42 checks |
| Gyro of the test controller: 1.00 and 3.00, inverted, vertical share, four spaces, only while aiming, slower with a narrow view | Passed (part of the 42). At 1.00 the view turns exactly as far as the controller |
| Button pictures for Xbox, DualShock 4, DualSense and Switch | Passed by pictures: weapon wheel, map, pause menu, training text |
| TAA against the same view drawn at 200%, standing, turning and moving, two places | TAA is closer to it than SMAA, FXAA or no anti-aliasing in every case. At edges it is off by 1.0 to 1.5 of 255, SMAA by 1.8 to 2.0, none by 2.1 to 6.1 |
| Vulkan against DirectX 11 | Passed: 32 places in 8 levels look the same. What differs is where drifting smoke and flickering lamps were at that moment |
| No Vulkan, and a damaged Vulkan library | Passed: the game starts with DirectX 11 by itself both times |
| Update question | Passed after a fix (the question never came up). A few seconds after the main menu appears it asks. No closes it, Never Show Again turns the check off, it does not come up inside a level. Yes was tried with an address that does not exist: it says so and changes nothing. Asked with the releases of another mod, as this one has none yet |
| Installing an update from a file on the disk | Passed: a good ZIP is put in place and runs after the restart. One with a changed byte, one cut in half and one that is not this mod are refused, and nothing is changed |
| Cutscene lock at a field of view of 110, with a scene faked by the test | Passed: the scene has the game's own view of 100, before and after it 110. The black bars are in the same places as in the game alone |
| Camera switches, measured on the view itself | Head bob 4.1 units across, 0.4 when off. Shake 1.5 units, 0.02 when off. A shot of the rivet gun did not kick the view, with the switch on or off (see "New in 1.01") |
| Switches for every effect | Seen working, in pictures or measured: bloom, depth of field, fog, indoor fog, atmosphere, light shafts, sun rays, heat haze, eye adaptation, color tint, soft particles, blood and water on the screen, god rays, halo glow, lens flare, lens dirt, vignette, chromatic aberration, film grain, lens distortion, every slider of the page Color, ambient occlusion, screen space reflections, reflections. The others are listed under "Not tested" |
| The game's own settings files after playing with the mod and closing the game | Passed after a fix: window, size, texture distance, vertical sync and anti-aliasing are as they were before |
| Two quick saves in Dionysus Park, a quick load, loading after a restart of the game, and loading the same save in the game without the mod | Passed: each time back at the place of the save |
| Backups of these saves | Passed: both are in `Save Backups` about three seconds later, byte for byte the same as the save |
| Seven made-up saves, an empty one, and one made just before the game is closed, in a test folder | Passed after a fix for the last case: the five newest are kept, the empty one is left out |
| Alt+F4 and the X of the window | Passed: the game ends. Without the mod nothing happens |
| An ordinary start without any test commands, with the settings as they come | Passed: main menu in 4K, the mod's pages open from Options with the keyboard, the update check runs (there is no release yet, so nothing is asked) |


Found and fixed
-------

In the game:

- Every menu picture was kept twice and never given back, which filled the game's 4 GB.
- The camera's animations (steps, swings, shakes) moved 30 times a second and stuttered at higher frame rates.
- Letters were small pictures of one size, stretched to the size of the screen.
- The brightness option changed the colors of the whole desktop.
- Small things, lights, mist and effects disappeared at a short distance, and people changed to simpler models close by.
- Shadows far away or of small things were drawn from a map of 32 points across, a few squares.
- Reflections were drawn at half the size of the picture.
- On wide screens the weapon's hands were cut off at the wrists, and menus stood in the wrong place after a change of the shape. Narrow screens lost the sides of the view.
- A connected controller turned the mouse off.
- A container with something for the story could be searched again and lose it.
- The game waited up to ten seconds for its launcher at every start.
- Alt+F4 and the X of the window did nothing.
- Fullscreen lost its picture or its size when another program came to the front.
- 1.01: the crash in fights. The game moves the level's list of things when it grows and gives the old piece back at once, while the sound engine's thread may still be reading it. Limiting the game to a few processor cores only makes the two meet less often. Now the old piece stays for at least a second, and a list that is not there is answered with "nothing to hear".
- 1.01: nobody was ever pinned to a wall by a spear. The game asks right after the hit whether it has killed, but works out the damage a moment later.
- 1.01: the animations that move the view with a shot or a blow of the player's weapons are missing in the game's files.
- 1.01: the audio diary "The Voice of the Self" (Dionysus Park) had the title "Truth is in the Body", which belongs to one in Ryan Amusements. The gene tonic Walking Inferno called itself a plasmid.
- 1.01: a number of things have the picture of something else. When the Remaster's larger pictures were made, some went to the wrong thing, often one with the same name in another package. The cabinets, shelves and sign frames of Persephone and the stools of the dressing tables show parts of something else. Their second picture, the one for the shine, is still their own and shows them in their colors, so it is used for both. In Dionysus Park the mossy versions of the door frames, fence posts and wall machinery have pictures with another layout; they get the ones of the clean version. The broken counters there were given the material of another counter and get their own back. The foot of the open red fridges had no material at all and gets that of the other fridges. The slot of the ticket machine and a broken shelf in Ryan Amusements still lie the way an older texture was laid out, which is gone from the files, so they showed pieces of a television and the black gaps between boards. The mod moves their places in the texture onto the part that fits.
- 1.01: pictures that could not be locked, and the question whether the window is in front while there is none, ended the game.
- 1.02: many of the Remaster's new textures have another layout than those of 2010, and the shapes that use them were changed to match. It goes wrong where a thing with a new shape wears a second texture that kept the old layout (the columns and counters of Dionysus Park, the stairs, the pillars), and where a shape was not changed although its texture was (the pipes, pillows, blanket and boards). The first ones get a copy of the material their shape was made for, with a tint. The second ones are moved onto the right part of their texture. In one window and one ceiling two parts changed places, the frame and the glass, and the things in the levels still name them in the old order.
- 1.03: some textures of 2010 are not in the Remaster. Of 8,725 pictures 161 have no counterpart of the same name. Most of those were drawn again, larger, under another name. About twenty were replaced by something that looks different, such as a floor for the bookshelves. The mod makes these anew out of the Remaster's own textures. The average color of each one of 2010 was measured, and the recipe brings the new one to about the same.
- 1.02: the rules that put more or less into the containers. The scripts of 2010 were rewritten as program code for the Remaster, with four mistakes. The manager calls the function that counts a rule as used instead of the one that carries it out, so nothing is ever given or taken. The rules that give ask whether something may be taken. The rules that take look at the class of the wrong thing. The wait between two gifts is worked out and not looked at. Besides, the wrong call leaves the processor's stack out of order. The original scripts are still in the Remaster's files, which is how this was found.
- 1.05: which sound belongs to what is a list in each level. The Remaster uses the one of Minerva's Den everywhere, and in that one 26 entries in a row are gone. The entry before the hole got the end of the last lost one, and the one after it the event of its neighbor. That is how it was found. Eight of the lost entries are still asked for by something in the game.
- 1.05: "50% increase to drill damage" is written down as DrillDamage_Bonus, and the drill asks for DrillDamage_PercentBonus. The first damage bonus for Leadheads is HumanRanged_PercentBonus, asked for is HumanRangedDamage_PercentBonus. Drill Lurker has the bonus for surprise attacks only, not the one that hides steps, which the same tonic of the first game had. All three are the same in the game of 2010.
- 1.05: a fire that gets onto somebody told the script so in 2010. In the Remaster that is a function of the engine, and for fires an empty one.
- 1.05: the Remaster's list of keys for hacking has no mouse buttons. The one of 2010 had both.
- 1.05: the game shows eight texts of its makers ("PlasmidNameHere" is one) until it has something to put there.

In the mod, by these tests:

- With Deep Color everything that looks through something was black: falling water, puddles, glass, drops, hot air over a fire. The game copies the scene for these, and the copy had another format. Found by comparing with the game alone.
- At a render scale other than 100% light shafts were missing and glass showed the wrong part of the scene.
- The field of view was 75 as it came. The game's own is 100, so the picture looked zoomed in.
- The switches for dust, mist and drops on the screen did nothing.
- Fullscreen at a size other than the desktop's turned into a window after it was minimized.
- The smallest stick movements past the dead zone did nothing.
- The first line of each menu page did not react to the mouse, and BACK stood off its place.
- The weapon and plasmid wheel was pulled to the left side of wide screens.
- A higher Shadow Resolution changed almost nothing: only the largest shadows got more points. Now all of them grow with it (at one place 504 points before, 2,040 after).
- "Shadows at Any Distance" and "Invert Mouse" were lines in the menu without any effect. The first is now "Detailed Far Shadows" and does what it says, the second is gone, as the game's own Controls page has it. All 100 lines were checked against the code after that.
- Some of the mod's values (window, size, vertical sync, anti-aliasing, texture distance) were written into the game's own settings files and would have stayed there without the mod. Now these lines keep what they held before.
- At 32:9 the rim of the diving helmet covered the sides of the view, and a wide Weapon Field of View pulled it into the picture from all sides.
- The update question never appeared: it waited for a mark this game never sets. Now the menu itself says when its first page is shown.
- Vertical sync did nothing with a graphics driver that does not wait for the screen.
- A save made in the last three seconds before the game was closed got no backup. Now the next start makes it.
- 1.01: after a quick move of the mouse the line next to the one under it could stay chosen, most often on the first line of a page. Now the line is looked up once more when the mouse comes to rest.
- 1.05: loading screens were stretched on every screen that is not 16:9, and at the sides of a fade to black the last picture stayed.
- 1.05: a quick click into a slider did nothing now and then.


Not fixed, and why
-------

- **Films** are files of 1920x1080 with 30 pictures a second, the plasmid films 640x368, those of Minerva's Den partly 1440x960. They keep their shape on every screen, with no more detail than they have.
- **Shadows** come only from the lamps the level makers chose. The engine has no others. A lamp that flickers also makes its shadows flicker.
- **Light shafts and most mist** are flat pictures in the level, not light. They can be turned off, not turned into real light.
- **Echo of rooms** is not broken but off: the game's own Audio Options have "Use Reverb". Turned on, each room gets its own echo again, also after a menu was open (read from the sound engine, not listened to).
- **Mistakes in the levels and scripts** that players know of are still there, but for the spears, the recoil and the two texts. They sit in the game's own files, which the mod does not change.
- **Pictures and materials the Remaster changed:** glass that is more solid than it was, very dark seaweed, posters, light that is painted into the levels. The files do not say how these looked in 2010, and the mod leaves them as they are. Players also name shadows of moving things and the lamps of turrets and security bots. In this version enemies, doors and most loose things throw shadows, and the lamps go on and off as they should, so nothing was changed there.
- **Wrong textures that were left alone:** about 20 more materials point at themselves or have lost the picture for their shine. Setting them right made no difference that could be seen at 160 places in four levels, so they are as the game has them. The neon letters of the Pink Pearl's sign lie unused in the game's files, but the sign's shape has no part to show them on. A few broken walls, one wire and a station ceiling have parts without a material. What was tried there looked worse, or the same. Seven far buildings in the first level have none either, and the tests did not get to see them. The wires that hang out of broken signs show pieces of the sign, because their own texture is only in the files of another level, but they hang in the dark outside and could not be seen. A ceiling cable has a band of another thing's texture on it. Six broken display cases in Siren Alley have the wrong picture too; the right one is only in the files of Inner Persephone, and in the dark of that shop the difference can hardly be seen. In Minerva's Den a crack in the floor and a few water jars probably have the wrong picture, but the tests did not get to see them, so they are as the game has them. The bent railings and broken columns of Dionysus Park have a mossy picture that does not quite fit either, and there is no better one.
- **What only the game of 2010 has:** about twenty textures themselves, and the recording of the airlock's lever. They belong to the game's makers and can't be in this mod. With Original 2010 the textures come out of your own copy of that game. What the mod has in their place looks much like them, but is made of other textures. The emblem of Rapture Central Computing in Minerva's Den does not glow either way.
- **Memory:** the game is a 32-bit program. It has 4 GB, whatever the PC has.


Not tested
-------

- **Real controllers.** All controller tests used a controller made in software. Vibration, gyro and pictures on a real DualSense, DualShock 4, Xbox or Switch controller were not tried.
- **The game's own list of saves and automatic saves.** Only quick saves were made and loaded.
- **Linux and the Steam Deck.** The steps in the README come from how Wine and Proton work, not from a test.
- **Other graphics cards** (GeForce, Arc, older Radeons), other versions of Windows and screens larger than 4K. 8K was only drawn, on a 4K screen.
- **These switches were not seen at work,** because the tests did not find a place or a moment where the game uses the effect, or the difference was too small to be sure: radial blur, gaussian blur, sun glare, water ripples, motion blur, idle animations, weapon sway.
- **Real cutscenes on ultrawide.** The lock was tested with a faked scene.
- **Loot in real play.** The rules were run by a test command on the containers of three levels, as the game calls them and forced. How it feels over hours of play, on each difficulty, was not tried.
- **A real fight that crashes.** The crash in fights was forced with a test command, as it comes by chance. It did not come up in a fight during any test, with or without the fix.
- **The whole game.** The levels were tested one by one for minutes each, not played from start to end.
- **The first minutes on a new PC,** when the graphics driver has not yet kept any shaders. Short stutters are to be expected then.
