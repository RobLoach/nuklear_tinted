# nuklear_tinted

[Tinted Theming](https://github.com/tinted-theming/home) styles for [Nuklear](https://github.com/Immediate-Mode-UI/Nuklear). Over 600 Base16, Base24 and Tinted8 color styles to apply to your Nuklear GUI.

## Screenshot

![nuklear_tinted_demo Screenshot](demo/common/nuklear_tinted_demo.png)

## Setup

nuklear_tinted uses the scheme types from [tinted-c](https://github.com/RobLoach/tinted-c). Add tinted-c to your project, and its `include` directory to your include path:

``` sh
git submodule add https://github.com/RobLoach/tinted-c.git vendor/tinted-c
cc -Ivendor/tinted-c/include ...
```

Or define `NK_TINTED_TYPES_H` as the path to `tinted_types.h` before including `nuklear_tinted.h`.

With CMake, `add_subdirectory(nuklear_tinted)` links the `tinted_c` target: yours when you've already added tinted-c, or its own submodule otherwise.

## Usage

Define `NK_TINTED_IMPLEMENTATION` in exactly one source file, after including `nuklear.h`. Schemes come from [tinted-c](https://github.com/RobLoach/tinted-c)'s `tinted.h`:

``` c
#include "nuklear.h"

#define NK_TINTED_IMPLEMENTATION
#include "nuklear_tinted.h"

#define TINTED_IMPLEMENTATION
#include "tinted.h"

nuklear_tinted_set_scheme(ctx, &base16_dracula);
nuklear_tinted_set_scheme(ctx, tinted_find_scheme(24, "shaman"));

for (int i = 0; i < TINTED_COUNT; i++) {
    printf("%s\n", tinted_schemes[i]->name);
}
```

To include only specific schemes, define them before including `tinted.h`:

``` c
#define TINTED_IMPLEMENTATION
#define TINTED_base16_dracula
#define TINTED_base24_shaman
#include "tinted.h"
```

`nuklear_tinted_color(scheme, TINTED_BASE0D)` gets one of a scheme's colors as an `nk_color`.

### Contrast

Colors are picked so widgets stay readable in every scheme:

- **Widgets** use `base01`, or `base02` when `base01` is too close to the window's `base00`, as in Dracula. They stand out from the window by at least `NK_TINTED_WIDGET_CONTRAST` (default `1.4f`).
- **Hovered and focused widgets** blend toward `base05` until they stand out from the widget by `NK_TINTED_HOVER_CONTRAST` (default `1.65f`), or move away from it when that keeps the text readable.
- **Checkbox ticks and sliders** use `base0D`, or `base0E` or `base0C` when `base0D` stands out from the widget by less than `NK_TINTED_ACCENT_CONTRAST` (default `3.0f`).

### Tinted8

[Tinted8](https://github.com/tinted-theming/home/blob/main/specs/tinted8/styling.md) schemes apply with `nuklear_tinted_set_tinted8_scheme()`, using their UI colors, such as `ui.global.normal.background`. `tinted8.h` works like `tinted.h`:

``` c
#define TINTED_IMPLEMENTATION
#include "tinted8.h"

nuklear_tinted_set_tinted8_scheme(ctx, &tinted8_catppuccin_mocha);
```

## Demos

The demos use the bundled submodules:

``` sh
git submodule update --init

# SDL2
make -C demo/sdl
./demo/sdl/nuklear_tinted_sdl

# SDL3
make -C demo/sdl3_renderer
./demo/sdl3_renderer/nuklear_tinted_sdl3_renderer

# raylib
cmake -S demo/raylib -B build
cmake --build build
./build/nuklear_tinted_demo_raylib
```

## Dependencies

- C99, or C++20
- [tinted-c](https://github.com/RobLoach/tinted-c) C Headers for Base16, Base24 and Tinted8
- [Nuklear](https://github.com/Immediate-Mode-UI/Nuklear) GUI

## License

[MIT](LICENSE)
