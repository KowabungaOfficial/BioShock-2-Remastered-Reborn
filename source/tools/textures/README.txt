How the 36 pictures in BioShock2Reborn\textures were made
=========================================================

The Remaster lost 36 textures of the game of 2010 (or shows other ones in their place). These are not
those: they were painted anew out of the Remaster's own pictures of the same things, with the scripts
in this folder. (Two, the stretcher and the relief of the broken floor, still lie unused in the
Remaster's files and only got finer grain or nothing at all.) No picture of the game of 2010 is in the mod, in this folder or in the download.

What was taken from the game of 2010 are measures, not pictures:
 - where on a picture the parts of a shape lie (both games have the same shapes with other
   coordinates on the picture; laying one over the other gives a table, one .uv file for a texture)
 - how bright, how red and how rough a picture is on the whole, so that the new one looks the same
   from some steps away
   (match() in mk3.py reads the three average color values off the old picture, nothing else)
 - what is to be seen on it: this many boards, a rivet here, a sign that says "Downtown"

  remake.cpp, remake.h, *.inc   the first step: the Remaster's own picture of the thing (its shine, its
                                relief, a newer version of it, the same material somewhere else) is laid
                                out the way the shape wants it
  mk1.py mk2.py mk3.py          the second step: grain, paint, rust, cracks, wood and letters at the full
                                size, so that nothing is only a small picture made larger
  fin.py                        the last touches after a look at them in the game
  lib.py                        what all of them use
  pk.cpp                        packs a picture as the graphics card wants it (DXT1 or DXT5, with its
                                smaller versions) into a .pst file

  repair.py                     something else: the hard line across the left arm of the splicer in the
                                evening dress. Two pieces of her pictures meet there with different
                                brightness, in both games. The script finds where they meet on the body and
                                lets one run into the other. Only the blocks that change are kept, in
                                repairs.fix. The mod lays them over the Remaster's own picture while the game
                                loads it
  fdx.py                        reads DXT pictures

The scripts want Python with numpy, OpenCV and Pillow, and a folder with the Remaster's textures
unpacked; the paths at the top of lib.py say where. They are here to show how it was done. Nobody needs
them to play or to build the mod: the finished pictures are in BioShock2Reborn\textures.
