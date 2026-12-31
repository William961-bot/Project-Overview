# Computing IV Project Portfolio

C++ projects by William Nosike for Computing IV, Spring 2025. They cover graphics, simulation, games, dynamic programming, text generation and log parsing.

The full write-up, with design notes and code listings, is in [Portfolio.pdf](Portfolio.pdf).

## Projects

| Folder | Project | What it does |
|---|---|---|
| [ps0-aura-farming-game](ps0-aura-farming-game) | Aura Farming | Small SFML game with a door, a timed enemy and a health bar |
| [ps1a-lfsr](ps1a-lfsr) | LFSR | 16-bit Fibonacci linear feedback shift register that generates pseudo-random bits |
| [ps1b-photomagic](ps1b-photomagic) | PhotoMagic | Encrypts an image with the LFSR; running it again with the same seed decrypts it |
| [ps2-triangle-fractal](ps2-triangle-fractal) | Triangle Fractal | Draws a recursive, rotating triangle fractal |
| [ps3a-solar-system-display](ps3a-solar-system-display) | N-Body, part A | Loads and displays the solar system from a data file |
| [ps3b-solar-system-simulation](ps3b-solar-system-simulation) | N-Body, part B | Animates the solar system using Newtonian gravity |
| [ps4a-sokoban-display](ps4a-sokoban-display) | Sokoban, part A | Loads and draws Sokoban levels |
| [ps4b-sokoban-game](ps4b-sokoban-game) | Sokoban, part B | Playable game with movement, box pushing, reset and win detection |
| [ps5-dna-alignment](ps5-dna-alignment) | DNA Alignment | Finds the edit distance and best alignment of two sequences |
| [ps6-text-generator](ps6-text-generator) | RandWriter | Generates text in the style of its input using a Markov model |
| [ps7-log-parser](ps7-log-parser) | Kronos Log Parser | Finds device boots in a log file and reports how long each took |

PS2 and PS5 were made with Jordan Charlot.

## Build

You need `g++`, `make`, SFML 2 and Boost. On Ubuntu 24.04:

```bash
sudo apt install g++ make libsfml-dev libboost-test-dev libboost-date-time-dev
```

Each folder builds on its own. Run each program from inside its folder so it can find its images and data:

```bash
cd ps4b-sokoban-game
make
./Sokoban sokoban/level2.lvl
```

## Run

| Folder | Command |
|---|---|
| ps0-aura-farming-game | `./sfml-app` (needs a `sprite.png` player image, which is not in the repository) |
| ps1a-lfsr | `./test` (library and tests only) |
| ps1b-photomagic | `./PhotoMagic cat.png encrypted.png 1011011000110110` |
| ps2-triangle-fractal | `./Triangle 100 4` (side length, recursion depth, optional rotation) |
| ps3a-solar-system-display | `./NBody` |
| ps3b-solar-system-simulation | `./NBody 31557600 25000` (simulated seconds, time step) |
| ps4a-sokoban-display | `./Sokoban` |
| ps4b-sokoban-game | `./Sokoban sokoban/level2.lvl` (arrows or WASD to move, R to reset, Esc to quit) |
| ps5-dna-alignment | `./EDistance < sequence/example10.txt` |
| ps6-text-generator | `./TextWriter 5 200 < tomsawyer.txt` (k-gram length, output length) |
| ps7-log-parser | `./ps7 logs/device5_intouch.log` (the input logs are not in the repository) |

PS1a, PS1b, PS3a, PS3b, PS4b, PS5 and PS6 have Boost unit tests. Run them with `./test` after building.

## PS7 files

`ps7.cpp` writes boot reports. The samples in `ps7-log-parser/reports` also cover exceptions, software loads and the upload service. Those report types come from `kronos_parser`, a separate Linux program kept as a binary because its source is not in the repository.
