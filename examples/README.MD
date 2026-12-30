# Examples

This directory contains self-contained example projects that demonstrate how to use the EVK API. Each example focuses on a specific aspect of the API.

## Prerequisites

- A C compiler (gcc/clang/msvc)
- EVK library API (the examples use the header-only version)
- Vulkan and Vulkan Validation Layers
- Platform-specific dependencies:
  - Windows: user32;
  - X11: X11, m;
  - Wayland: wayland-client, xkbcommon, m;

## Building the Examples

### X11

* Compile:
```bash
clang x11_hellosprite.c -o x11_hellosprite -I../build/headeronly -I../build/thirdparty -lm -lX11
```

* Run: ```./x11_hellosprite ```

### Wayland

* Generate header file:
```bash
wayland-scanner client-header /usr/share/wayland-protocols/stable/xdg-shell/xdg-shell.xml xdg-shell-client-protocol.h
```
* Generate source file:
```bash
wayland-scanner private-code /usr/share/wayland-protocols/stable/xdg-shell/xdg-shell.xml xdg-shell-protocol.c
```

* Compile:
```bash
clang wl_hellosprite.c xdg-shell-protocol.c xdg-decoration-protocol.c -o wl_hellosprite -I../build/headeronly  -I../build/thirdparty -lm -lwayland-client -lxkbcommon
```



* Run: ```./wl_hellosprite```