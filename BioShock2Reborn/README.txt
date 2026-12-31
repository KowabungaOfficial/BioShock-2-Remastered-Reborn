BioShock 2 Remastered Reborn 1.06
================================

Modern PC fixes and options for BioShock 2 Remastered (GOG).

All settings are in the game: Options, then Reborn Options, in the main menu
and in the pause menu. They work with a controller, the keyboard and the mouse.


INSTALL
-------
1. Copy d3d11.dll and the BioShock2Reborn folder to Build\Final in the game's
   folder, next to Bioshock2HD.exe.
2. Start the game as ever.

None of the game's files is changed. The mod's settings are in
BioShock2Reborn\BioShock2Reborn.ini.

UNINSTALL
  Delete d3d11.dll and the BioShock2Reborn folder.


LINUX AND STEAM DECK
--------------------
Wine and Proton have a d3d11.dll of their own and use that one unless they are
told otherwise:

  Heroic       Settings of the game, Advanced, Environment Variables:
               WINEDLLOVERRIDES with the value d3d11=n,b
  Lutris       Configure, Runner options, DLL overrides:
               d3d11 with the value n,b
  Steam        launch options (as a non-Steam game with Proton):
               WINEDLLOVERRIDES="d3d11=n,b" %command%
  Wine alone   WINEDLLOVERRIDES="d3d11=n,b" wine Bioshock2HD.exe

The driver has to have Vulkan 1.3. This was not tested on Linux yet.


UPDATES
-------
A few seconds after the start the mod asks GitHub's list of releases whether
there is a newer version
(github.com/KowabungaOfficial/BioShock-2-Remastered-Reborn). Nothing else is
sent. When there is one, the main menu asks once:

  Update Available (1.06 -> 1.07)
  Would you like to download and install the latest update?
  [Yes]  [No]  [Never Show Again]

  Yes               the ZIP of the release is loaded, looked over and put in
                    place, and the game starts again. Settings and saved games
                    are not touched
  No                it asks again after the next start
  Never Show Again  it does not look any more. The page Game and Updates turns
                    it on again
Nothing is ever downloaded or installed without your Yes.


THREE LOOKS
-----------
Reborn Options, Image Quality, Textures. A new choice needs a restart of the
game, and the menu asks before it does that. Saved games go with all three.

  Reborn            the Remaster with every wrong texture put right and all
                    the textures of this mod
  Remaster          the Remaster's own textures. Things that wear the wrong
                    one are pointed to the right one in the game's own files.
                    The mossy columns, arches and broken counters of Dionysus
                    Park stay as they are
  Original 2010     the old game's textures, materials, models, characters,
                    weapons, lamps, light and effects, read out of your own
                    copy of BioShock 2 (2010)

For Original 2010 that game has to be on the same PC. The mod looks next to
the Remaster and where GOG and Steam have it installed. For any other folder
write a line into BioShock2Reborn\BioShock2Reborn.ini under [Graphics]:

  originalGame=D:\Games\BioShock 2

If it is not there, the menu says so and the game looks like Reborn. None of
its files is changed, and none of them is in this download.


MISSING AND FIXED TEXTURES
--------------------------
Some textures of the BioShock 2 of 2010 are missing in the Remaster, and others
no longer fit its shapes. The mod brings 36 textures for them in
BioShock2Reborn\textures, made from the Remaster's own ones to look like those
of 2010. The hard line across the arm of the splicer in the evening dress, which
both games have, is gone too. Nothing has to be made on your PC. You do not need
the game of 2010, and none of its pictures are in this download. They belong to
the choice Reborn. To play without them, choose Remaster.


SAVED GAMES
-----------
Each time the game saves, the mod keeps a copy. The last five are in
Documents\BioshockHD\Bioshock2\Save Backups, Backup 1 is the newest. To go back
to one, copy it to the folder SaveGames next to it. The page Game and Updates
turns this off.


WHEN SOMETHING IS WRONG
-----------------------
  No picture with Vulkan    the next start uses DirectX 11 by itself. To choose
                            it: page Display, Renderer
  A setting went wrong      press Restore Defaults on its page, or delete
                            BioShock2Reborn\BioShock2Reborn.ini
  What the mod did          BioShock2Reborn\BioShock2Reborn.log


LICENCES
--------
The mod: MIT. DXVK, SDL 3, MinHook, GamepadMotionHelpers, SMAA and
SDL_GameControllerDB: see BioShock2Reborn\licenses.
