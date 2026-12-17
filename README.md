# Guimo Native Linux Port

Native 32-bit Linux (SDL2) port of the 1997 MS-DOS game **Guimo**, compiled directly from the [guimo-decomp-public](https://github.com/experimentos-aleatorios/guimo-decomp-public) decompilation sources.

This repository includes the SDL2 HAL, DJGPP compatibility layer, native overrides, and optional high-resolution replacement assets (`assets/hires/`). Original game data files (`guimo.jbc`, `guimo.dna`) are **not** included — supply your own copy of the game data to play.

## Repository Layout

- `src/hal/` — SDL2 video/audio/input/hi-res HAL (`hal_sdl2.c`) and input recorder (`hal_rec.c`).
- `include/` — Engine and HAL headers.
- `m32/compat/` — 32-bit DJGPP/DOS compatibility shim, entry point, and headers.
- `m32/data/` — Static `.data`/`.rodata`/vtable definitions for native linking.
- `m32/overrides/` — Native-port overrides for decompiled game units that require platform adaptations or enhancements.
- `build/` — Symbol-alias and trampoline generator (`build/gen_syms.py`).
- `assets/hires/` — Optional high-resolution true-color replacement backgrounds, tiles, menus, and font sheets (`--hi-res`).
- `Makefile` — Top-level build targets.

## Prerequisites (Linux)

- 32-bit GCC / G++ (`gcc-multilib`, `g++-multilib` on x86_64 Linux)
- 32-bit SDL2 runtime & headers (`libsdl2-dev` + `libsdl2-2.0-0:i386` / `/usr/lib/i386-linux-gnu/libSDL2-2.0.so.0`)
- `python3`, `make`, `binutils` (`ar`, `nm`)
- A checkout of `guimo-decomp-public` placed alongside this repository (`../guimo-decomp-public`), or specified via `UPSTREAM_DIR=/path/to/guimo-decomp-public`

## Building

```sh
# Release build -> m32/build/guimo
make -j$(nproc)

# Sanitizer debug build (ASan + UBSan) -> m32/build/guimo_san
make san -j$(nproc)

# Custom decomp path
UPSTREAM_DIR=/path/to/guimo-decomp-public make -j$(nproc)

# Clean build artifacts
make clean
```

## Running

Place your copy of `guimo.jbc` in the working directory (or pass `--assets /path/to/dir`), then run:

```sh
# Classic 320x200 VGA look
./m32/build/guimo

# With high-resolution true-color replacement assets
./m32/build/guimo --hi-res
```

### Common Command-Line Options

- `--hi-res` — Enable high-resolution replacement backgrounds, tiles, and UI (`assets/hires/`).
- `--hi-res-dir DIR` — Load hi-res replacement assets from a custom directory.
- `--assets DIR` — Directory containing `guimo.jbc`.
- `--scale N` — Window integer scale factor.
- `--smooth` — Enable linear texture filtering.
- `--no-vsync` — Disable VSync.
- `--fps-overlay` — Display FPS counter.
- `--record FILE` / `--replay FILE` — Record or replay deterministic input traces.
- `--headless` / `--smoke` — Run headless / boot smoke test.
- `--help` — Print all supported options.
