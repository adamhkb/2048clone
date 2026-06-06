# 2048clone (C++ terminal game)

A clean, portfolio-ready C++ implementation of the classic 2048 game.

## Requirements

- macOS / Linux terminal
- A C++ compiler (macOS: `clang++` via Xcode Command Line Tools)
- Optional: CMake (nice-to-have, not required)

### macOS: install compiler tools (one-time)

```bash
xcode-select --install
```

### Optional: install CMake

If you use Homebrew:

```bash
brew install cmake
```

## Get the code

```bash
git clone <your-repo-url>
cd 2048clone
```

## Build (Option A: CMake)

If you have CMake installed:

```bash
cmake -S . -B build
cmake --build build
```

## Build (Option B: no CMake)

This is the simplest path if you don’t have CMake installed.

```bash
mkdir -p build
clang++ -std=c++17 -O2 -Wall -Wextra -pedantic -Isrc \
  src/2048/main.cpp src/2048/Game.cpp src/2048/Input.cpp src/2048/Render.cpp \
  -o build/2048
clang++ -std=c++17 -O2 -Wall -Wextra -pedantic -Isrc \
  src/2048/tests.cpp src/2048/Game.cpp \
  -o build/2048_tests
```

## Run

```bash
./build/2048
```

Note: this is an **interactive** terminal app. It clears the screen and waits for a keypress; you won’t see characters echoed while it’s running.

## Controls

- Move: `W/A/S/D` or arrow keys
- `R`: restart
- `H`: help
- `Q`: quit

## Tests

```bash
./build/2048_tests
```

## Troubleshooting

- `zsh: command not found: cmake` → use **Option B (no CMake)** above, or install CMake.
- “It does nothing” → it’s waiting for input; press `W/A/S/D` (or arrows). Press `Q` to quit.
- Clean rebuild:

```bash
rm -rf build
```