# Anarch - M5 Cardputer port
- [ESPboy project details](www.espboy.com)
- [Original Anarch code](https://gitlab.com/drummyfish/anarch)
- ESPboy digital music and sound FX player by [Shiru](https://www.patreon.com/shiru8bit/posts)

Input : 
  /*
  
  e = up
  
  s = down
  
  d = right
  
  a = left

  , = A - fire
  
  . = B - cancel
  
  / = C - jump
  
  ; = MAP
  
  */

## What Works
- fast rendering to cardputer display via draw bitmap
- cardputer input mapped to anarch input
- plays nicely with m5launcher
## TODO
- sounds
- saves
- rendering optimisations
- size optimisations

![](media/logo_big.png)

*extremely small, completely public domain, no-dependency, no-file,
portable suckless anarcho-pacifist from-scratch 90s-style Doom clone that runs
everywhere, made for the benefit of all living beings*

[website](https://drummyfish.gitlab.io/anarch) - [trailer](https://libre.video/videos/watch/c968774a-c12d-46d6-8851-0c578ffa8dcb) - [play in browser](https://drummyfish.gitlab.io/anarch/bin/web/anarch.html) - [itch.io](https://drummyfish.itch.io/anarch)

![](media/3screens.png)

![](media/anarch.mp4)

This game got some attention on 4chan: [1](https://archive.li/Yzcwt), [2](https://archive.li/xY4ia), [3](https://archive.li/tFWrL).

- [why this game is special](#why-this-game-is-special)
- [stats and comparisons (for version 1.0)](#stats-and-comparisons-for-version-10)
- [manifesto](#manifesto)
- [FAQ](#faq)
- [code guide](#code-guide)
- [contributing](#contributing)
- [usage rights](#usage-rights)

## Why this game is special

- **Completely public domain (CC0) free softare, free culture, libre game** for the benefit of all living beings in the Universe, **no conoditions on use whatsoever**. **All art is original** work and licensed CC0 (as well as code).
- **100% non-commercial**, free of any ads, spyware, microtransactions, corporate logos, planned obsolescence etc.
- **Extemely low HW demands** (much less than Doom, no GPU, no FPU, just kilobytes of RAM and storage).
- **Suckless, KISS, minimal, simple**, short code (~10000 LOC).
- **Extremely portable**. So far officially ported to and tested on:
  - GNU/Linux PC: SDL, csfml, terminal
  - Winshit XP SDL
  - Browser
  - Pokitto (220 x 116, 48 MHz ARM, 36 KB RAM, 256 KB flash)
  - Gamebino Meta (80 x 64, 48 MHz ARM, 32 KB RAM, 256 KB flash)
  - Ringo/MAKERphone (160 x 128, 160 MHz ARM, 520 KB RAM, 4 MB flash)
  - ESPboy (128 x 128, 160 MHz)
  - unofficial [bare metal Raspberry Pi port](https://github.com/msx80/anarch-baremetalpi) by msx80
- Has **completely NO external dependencies**, not even rendering or IO, that is left to each platform's frontend, but each frontend is very simple. Uses **no dynamic heap allocation** (no malloc).
- Can fit into **less than 256 kb** (including all content, textures etc.).
- Uses **no build system**, can typically be compiled with a single run of compiler (**single compilation unit**).
- **Works without any file IO**, i.e. can work without config files, save files, **all content and configs are part of the source code**.
- **Doesn't use any floating point**, everything is integer math (good for platforms without FPU).
- Written in **pure C99**, also a **subset of C++** (i.e. runs as C++ as well, good for systems that are hard C++ based).
- Made to **last for centuries** without maintenance.
- Goes beyond technical design and also **attempts to avoid possible cultural dependencies and barriers** (enemies are only robots, no violence on living beings).
- **Created with only free software** (GNU/Linux, GIMP, Audacity, gcc, Vim, ...).
- **Single compilation unit** (only one .c file to compile, very fast and simple). No build systems.
- Uses a **custom-made 256 color palette** (but can run on platforms with fever colors, even just two).
- **Well documented and commented code**, written with tinkering and remixing in mind.
- Has the oldschool feel of games like **Doom** or **Wolf3D**.

## Stats and comparisons (for version 1.0)

source code stats (80 column wrapping, a lot of empty lines):

| file                                  | LOC     | file size |
| --------------------------------------| ------- | --------- |
| game.h (main game logic)              | 4979    | 140 KB    |
| raycastlib.h (ray casting library)    | 2058    | 64 KB     |
| images.h, levels.h, sounds.h (assets) | 3868    | 340 KB    |
| settings.h, constants.h               | 1088    | 36 KB     |
| main_sdl.c (SDL frontend)             | 498     | 16 KB     |
| **total (cloc of all sources)**       | 14402   | 672 KB    |
| Doom source code                      | 38000   | 1.6 MB    |
| Wolf 3D source code                   | 25000   | 916 KB    |

compiled:

| binary               | size                                       | target FPS         | resolution | RAM usage (total)  |
| -------------------- | ------------------------------------------ | ------------------ | ---------- | ------------------ |
| GNU/Linux, SDL       | 196 KB (gcc), 184 KB (clang), 184 KB (tcc) | 60                 | 700 * 512  | ~40 MB             |
| GNU/Linux, terminal  | 184 KB (gcc), 176 KB (clang), 176 KB (tcc) | 30                 | 127 * 42   | ~5 MB              |
| Pokitto              | 180 KB                                     | 35 (overclock), 22 | 110 * 88   | < 32 KB            |
| Gamebuino Meta       | 215 KB                                     | 18                 | 80 * 64    | < 32 KB            |
| Ringo (MAKERphone)   | 1.3 MB                                     | 35                 | 160 * 128  |                    |
| ESPboy               | 376 KB                                     | 22                 | 128 * 128  |                    |
| browser              | 884 KB (whole output)                      | 35                 | 512 * 320  | ~20 MB             |

system requirements:

| type               | Anarch                           | Wolf 3D                     | Doom                       |
| ------------------ | -------------------------------- | --------------------------- | -------------------------- |
| CPU                | ~40 MHz, 32 bit                  | Intel 286, ~10 MHz 16 bit   | Intel 386, ~40 MHz, 32 bit |
| RAM                | 32 KB                            | 528 KB                      | 4 MB                       |
| storage            | 200 KB                           | 8 MB                        | 12 MB                      |
| display            | 60 x 32, 8 colors, double buffer | ?                           | ?                          |
| additional         | 7 buttons, frame buffer          | HDD, frame buffer           | HDD, frame buffer          |

features:

| type                          | Anarch                           | Wolf 3D           | Doom              |
| ----------------------------- | -------------------------------- | ----------------- | ----------------- |
| levels                        | 10                               | 60 (10 shareware) | 27 (9 shareware)  |
| variable floor/ceiling height | yes                              | no                | yes               |
| engine                        | ray casting                      | ray casting       | BSP               |
| movement inertia              | no                               | no                | yes               |
| head/weapon bobbing           | yes                              | no                | yes               |
| shearing (up/down look)       | yes                              | no                | no                |
| non-square based levels       | no                               | no                | yes               |
| jumping                       | yes                              | no                | no                |
| weapons                       | 6                                | 4                 | 8                 |
| enemy types                   | 7                                | 9                 | 10                |
| ammo types                    | 3                                | 1                 | 4                 |
| armor                         | no                               | no                | yes               |
| difficulty levels             | no                               | 4                 | 5                 |


