# Banana Console Emulator

Banana is a C++ console emulator that loads a 32 KiB `.slug` program image, executes its setup and loop routines, exposes controller and I/O memory, and renders a framebuffer through SDL2.

The project includes example programs, a simple GPU, controller input support, performance metrics, input recording, video recording, and a toggleable Gaussian blur effect.

## Features

- **CPU emulation** — I-type and R-type instruction dispatch, registers, branches, jumps, and the stack pointer
- **Memory emulation** — 64 KiB address space with ROM, RAM, VRAM, controller input, stdin/stdout/stderr, and stop regions
- **SDL2 graphics** — 64×60 native framebuffer scaled to 640×600
- **Keyboard controller** — directional pad and A, B, Start, and Select buttons
- **Video recording** — optional FFmpeg integration for MP4 capture
- **Input recording** — timestamped controller press and release events
- **Performance metrics** — toggleable FPS, CPU, and memory usage output
- **Gaussian blur** — toggleable 5×5 blur filter

## Example Programs

| Program | Command | Purpose |
|---|---|---|
| Snake | `./build/banana games/snake.slug` | Playable snake game |
| Flappy Bird | `./build/banana games/flappy_bird.slug` | Playable flappy-bird-style game |
| Input test | `./build/banana gpu/input.slug` | Controller input test |
| Image test | `./build/banana gpu/image.slug` | VRAM image test |
| Box test | `./build/banana gpu/box.slug` | GPU drawing test |
| Hello World 1 | `./build/banana hws/hello_world1.slug` | Basic execution example |
| Hello World 2 | `./build/banana hws/hello_world2.slug` | Basic execution example |
| Hello World 3 | `./build/banana hws/hello_world3.slug` | Basic execution example |

## Requirements

- C++17-compatible compiler
- CMake 3.10 or newer
- SDL2
- FFmpeg only when using `--record`
- macOS with Apple Silicon is the primary supported development environment

### macOS with Homebrew

```sh
brew install cmake sdl2 ffmpeg
```

The root `CMakeLists.txt` is currently configured for Apple Silicon and points to an SDL2 installation under `/opt/homebrew/Cellar/sdl2/2.32.0/lib/cmake/SDL2`. Adjust `SDL2_DIR` in `CMakeLists.txt` if your SDL2 version or installation path differs.

### Debian/Ubuntu

```sh
sudo apt update
sudo apt install cmake g++ pkg-config libsdl2-dev libsdl2-2.0-0 ffmpeg
```

For Linux, the Makefile is also available:

```sh
make
```

## Build

### CMake

```sh
cmake -S . -B build
cmake --build build
```

The executable is written to `build/banana`.

### Make

```sh
make
```

The Makefile builds `build/banana` as well.

To remove generated build artifacts:

```sh
make clean
```

## Run

Pass a `.slug` file as the first argument:

```sh
./build/banana games/snake.slug
./build/banana games/flappy_bird.slug
```

The emulator exits when the SDL window is closed or when the loaded program writes to the emulator stop address.

## Controls

| Emulator or console action | Keyboard key |
|---|---|
| Move Right | Right Arrow |
| Move Left | Left Arrow |
| Move Down | Down Arrow |
| Move Up | Up Arrow |
| A button | `X` |
| B button | `Z` |
| Start | Enter |
| Select | Right Shift |
| Toggle Gaussian blur | `Q` |
| Toggle performance metrics | `F` |
| Close emulator | Window close button |

## Optional Recording

### Record gameplay video

```sh
./build/banana games/flappy_bird.slug --record flappy_bird.mp4
```

Video recording creates an H.264 MP4 using FFmpeg and captures the scaled 640×600 SDL display at 30 FPS.

### Record controller input

```sh
./build/banana games/snake.slug --log-input snake_inputs.txt
```

Input logs contain timestamped press and release events for the controller buttons.

Both options can be combined:

```sh
./build/banana games/snake.slug --record snake.mp4 --log-input snake_inputs.txt
```

## Running Tests

The test runner executes a `.slug` program with redirected stdin and compares stdout and stderr against files in a test directory.

```sh
cd tests
./run_test.sh ./hello_world1 ../build/banana ../hws/hello_world1.slug
./run_test.sh ./hello_world2 ../build/banana ../hws/hello_world2.slug
./run_test.sh ./hello_world3 ../build/banana ../hws/hello_world3.slug
```

GitHub Actions include build, formatting, and test workflows for pushes and pull requests.

## Architecture

```text
main.cpp
  └── BananaConsole
        ├── BananaMemory  ── 64 KiB RAM/ROM/VRAM/I/O address space
        ├── BananaCPU     ── setup/loop execution and instruction dispatch
        ├── BananaController ── SDL keyboard event state
        ├── BananaGPU     ── SDL window, framebuffer, blur, and recording
        ├── BananaLogger  ── console diagnostics
        └── InputRecorder ── timestamped input log
```

A `.slug` image must be exactly 32,768 bytes. The memory image is loaded into the upper 32 KiB of the emulator address space. The CPU reads setup and loop function pointers from `0x81E0` and `0x81E4`, while the GPU reads the framebuffer starting at `0x6100`.

## Project Layout

```text
src/          C++ emulator implementation
hws/          sample SLUG programs
games/        snake and flappy-bird SLUG programs
gpu/          GPU and graphics test SLUG programs
tests/        stdin/stdout/stderr integration tests
docs/         project documentation
.github/      build, test, formatting, and release workflows
```

## Contributors

- Prasanth Dendukuri
- Jaskaran Singh
- Kevin Korukonda
- Pranav Purathepparambil
- Varnit Balivada

## License

See `LICENSE` for copyright and redistribution terms.
