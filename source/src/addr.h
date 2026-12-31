// BioShock 2 Remastered: every place in Bioshock2HD.exe the mod reads, calls or hooks (GOG build 122864, linked to 0x10900000).
#pragma once
namespace A {
// ---- the engine's variables
constexpr unsigned Engine = 0x12394318, Names = 0x12393a40, Malloc = 0x1239430c, RenderThread = 0x12182528, MouseDevice = 0x123ab3c4, Rhi = 0x1219a10c;
constexpr unsigned DataFrom = 0x11e2c000, DataTo = 0x124f9000, CodeFrom = 0x10901000, CodeTo = 0x11a0bad0;      // where variables and code lie
// ---- one turn of the game
constexpr unsigned MainLoop = 0x1093fe00;
// ---- pictures the engine draws into: the makers of a color and of a depth picture get its name, the one of all of them has the shadow maps' size
constexpr unsigned NewColor = 0x10f27760, NewDepth = 0x10f278d0, SceneBuffers = 0x10f4d110, ShadowSize = 0x10f4d71c, SetRes = 0x10f1bd30;
// ---- the player and the camera
constexpr unsigned PcTick = 0x109bc480, CamAnims = 0x109bc880, Event = 0x109a3870, SceneNode = 0x10b9b040, CamStep = 0x109bc776;
// ---- the window
constexpr unsigned OpenWindow = 0x11115e90, ToggleFull = 0x111170e0, ToggleByCommand = 0x11114a06, ToggleByKey = 0x11115706;
// ---- Flash
constexpr unsigned Film = 0x10a4f490, MenuCommand = 0x10a5c8f0, FlashBegin = 0x10f7cd70, FlashBitmap = 0x10f7cc70, BitmapTex = 0x10f7c840, BitmapGone = 0x10f7b880, ImageDone = 0x110556b5, FlashRoot = 0x11055b40, FlashHandler = 0x123a3ef0;
constexpr unsigned LoadFilm = 0x1219cbc4;      // the loading screen, which a thread of its own draws
constexpr unsigned FilmScaleIs = 0x11059280, ScaleVt[3] = {0x11b6fe0c, 0x11b6d654, 0x11b6d7ec};      // "how large is the screen", and the classes that ask
constexpr unsigned LetterAt = 0x1107c81a, LetterSmall = 0x1107c820, LetterShape = 0x1107c83f, LetterNext = 0x1107c866;
// ---- effects
constexpr unsigned Emit = 0x10ac5610, MeshSection = 0x109ce770;
// ---- what is left out with the distance: a thing's own distance, and the lights'
constexpr unsigned ApplyBonuses = 0x10d720c0, StepsAreHeard = 0x10d01ac0, MakeName = 0x10fae8e0;      // what a bonus does to a number; may others hear this one; a name out of its letters
constexpr unsigned DamageEmitterTable = 0x11ab4b14, BaseChangeEmpty = 0x1095cbb0;      // the functions of ADamageEmitter; the one at +35c does nothing
constexpr unsigned SeeThrough = 0x10c0c0a0;      // a part that is seen through gets its place in the order of drawing
constexpr unsigned HelmetShown = 0x10d1f70d;      // "is the helmet to be shown", where the player's settings say no
constexpr unsigned Proxy = 0x10bb9180, ProxyRead = 0x10bb91dd, LightFar = 0x10c144e7;
// ---- searching containers again
constexpr unsigned CanReRoll = 0x10dbf420;
// ---- the game's own settings files: a value read, a value set, the files written
constexpr unsigned CfgGet = 0x10910b60, CfgSet = 0x109194b0, CfgFlush = 0x1090f230;
// ---- the engine's allocator gives memory back
constexpr unsigned Free = 0x10937810, Realloc = 0x1093f230;
// ---- crashes: the level's list as the sound reads it, "is the window in front" in three places, a picture to be written, the end on purpose
constexpr unsigned AddCam = 0x109b81d0, SpearHit = 0x10d948f0, Blow = 0x10d8e150, SpearTouch = 0x10d95900;      // visual.cpp: an animation for the view; a spear hits; its damage; a speared body touches something
constexpr unsigned DeviceMaterial = 0x10f76a10, ShaderLoaded = 0x10a7b9b0, MeshLoaded = 0x109d0e90, ActorLoaded = 0x109a2300, MakeObject = 0x10fa9d00, SavePackage = 0x10fa60e0, ErrorOut = 0x11e54fe0, ListAdd = 0x1090c670, NewLevel = 0x10ad88f0, TlsIndex = 0x123ab498;      // materials.cpp: the drawing form of a material, made once and kept in the material
constexpr unsigned LootFill = 0x10d5db00, LootGive = 0x10d5dc60, LootTake = 0x10d5dbe0, LootAmmo = 0x10d5c4c0;      // loot.cpp: a container is filled; what the rules that give and that take have at the same place of their tables
// ---- "Textures: Original 2010" (whole.cpp, original.cpp, twice.cpp, programs.cpp). Files of the engine: a thing reads itself; a thing is made; a file is closed; a package is opened; a new empty one; a row of stored light, its kind, it is read
constexpr unsigned ReadThing = 0x10fe5790, MakeThing = 0x10fe3530, FileGone = 0x10fe3c20, OpenPackage = 0x10f9f0c0, MakePackage = 0x10f9c9e0, LightRow = 0x109c4310, LightRowKind = 0x11a52b20, ReadLightRow = 0x109cb990, ClothGone = 0x10c23920, ObjectList = 0x1238a9b8, LetGo = 0x10fa4ea0;
constexpr unsigned TextureLoaded = 0x10adf840, TextureWhere = 0x10b9d4e0, StreamOpen = 0x10fe9090, StringSet = 0x1090b3b0;      // a texture was read from a file; where its large sizes are; the file for them is opened; a text is set
constexpr unsigned Used = 0x10fa3c80, SaveNames = 0x10f9a240, NameThing = 0x10f9a560, EmptyA = 0x10b10b20, EmptyB = 0x10b10ad0;      // what is still used; the things a saved game names; one is named; a level's lists are emptied
constexpr unsigned ProgramKey = 0x10f14310, ProgramFind = 0x1142ac30, DrawKept = 0x10f80790, TreeTable = 0x11b532a0;      // how a material and a drawing pass name the program they need; it is looked for in the store
constexpr int DeviceBind = 0x84, DrawSlot = 0x104;      // in a material: its drawing forms; in a thread's own data: which of them that thread uses
constexpr int SpearWaits = 0x590, SpearHas = 0x598;      // in a spear: who listens for the wall; who hangs on it
constexpr unsigned HeardList = 0x11037394, FocusFilm = 0x10c3de9a, FocusTurn = 0x10c5d70b, FocusPause = 0x10c5da4d, Lock2D = 0x11010c50, Unlock2D = 0x11011180, Fatal[2] = {0x10f8c649, 0x10f8c6c7};
}
