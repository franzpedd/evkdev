# EVK

A graphics API for rendering 2D and 3D drawables in C.

EVK uses Vulkan under the hood and abstracts it away, so you can focus on what you want to draw instead of managing instances, pipelines, command buffers and synchronization.

## Features

- 2D and 3D drawables, including sprites and billboards
- Written in C (C90)
- Builds as a static or shared library
- Optional validation and log messages (`EVK_ENABLE_VALIDATIONS`)

## Requirements

- CMake 3.21 or newer
- A C compiler
- Vulkan SDK (or your distribution's Vulkan development packages)
- A GPU and driver with Vulkan support

## Building

From the project root:

```bash
cmake -S . -B build
cmake --build build
```

The libraries are placed in `build/<platform>-<arch>/`, under `static/` and `dynamic/`. Public headers are copied to `build/include/`.

To disable validation and log messages:

```bash
cmake -S . -B build -DEVK_ENABLE_VALIDATIONS=OFF
```

## Third-party

| Library | License |
|---|---|
| [volk](https://github.com/zeux/volk) | MIT |
| [stb_image](https://github.com/nothings/stb) | MIT or Public Domain |
| [jsmn](https://github.com/zserge/jsmn) | MIT |

## License

EVK is released under the MIT License. See [LICENSE](LICENSE) for details.