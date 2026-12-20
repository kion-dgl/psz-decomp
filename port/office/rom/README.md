# Building the desktop story cache

The public input is `port/office/story.pszb`. This is a zlib-compressed
PSZB v1 seed assembled by `base.mjs`. It contains the procedural library,
glass, seated and standing official, constructed moon rooms, tentacle
motion, scene identifiers, texture names and camera placements.
It has no retail textures, story text, sound, animation files or Meshy export.

`tools/port/story_base.py` embeds the seed at compile time. A release
build needs only the checked-in seed and Python's standard library for
this step. To change the authored geometry, regenerate from the repository
root using Node and the following pinned authoring dependencies.

```sh
npm install --prefix port/build/story-author three@0.172.0 sharp@0.34.5
node port/office/base.mjs port/build/story-author
```

## First launch

After the host validates and loads the player's US ROM, `cache.h` uses
the existing NitroFS reader. The following steps run in the desktop
executable without invoking a shell, using the network or saving raw files.

1. Read bounded archive slices, decompress PRS, decode Nitro textures
   and expand model display lists. Sample joint tracks and apply the
   authored gestures to the party.
2. Use the ROM font, class models, 2,520 costume pages, residents,
   scene geometry and boss parts to finish the authored scenes. Some
   supporting roles without dedicated models use hunter stand-ins.
3. Write a temporary PSZO v13 file in the game data directory. Validate
   with the normal scene loader before renaming it into place. The host
   streams costume pages on demand. Headless and extracted-folder runs
   do not generate this file.

The file name depends on the ROM contents, converter source and seed.
Changing any of these produces a new cache. Invalid files are rebuilt.
Previous revisions can be deleted while the game is closed. Keep all
generated caches and private `office.bin` overrides out of Git and ZIPs.

## Format reference

The decoder was written using the project's existing file and graphics
code and the Nitro format research in [apicula](https://github.com/scurest/apicula)
(revision `3d4e91e`). Its license follows.

```
Copyright (C) 2019

Permission to use, copy, modify, and/or distribute this software for any purpose
with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH
REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND
FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT,
INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS
OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER
TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF
THIS SOFTWARE.

```
