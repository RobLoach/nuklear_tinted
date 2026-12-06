# nuklear_tinted

[Tinted Theming](https://github.com/tinted-theming/home) styles for [Nuklear](https://github.com/Immediate-Mode-UI/Nuklear). Over 600 Base16, Base24 and Tinted8 color styles to apply to your Nuklear GUI.

## Screenshot

![nuklear_tinted_demo Screenshot](demo/common/nuklear_tinted_demo.png)

## Setup

The scheme data comes from the [tinted-c](https://github.com/RobLoach/tinted-c) submodule, so clone recursively:

``` sh
git clone --recursive https://github.com/RobLoach/nuklear_tinted.git
# Or, in an existing clone:
git submodule update --init
```

## Usage

Include `nuklear.h` first, then define `NK_TINTED_IMPLEMENTATION` in exactly one source file before including `nuklear_tinted.h`. Schemes come from [tinted-c](https://github.com/RobLoach/tinted-c)'s `tinted.h`, with `TINTED_IMPLEMENTATION` to compile their data. Define the schemes you want with a `TINTED_` prefix, or none to have every scheme:

``` c
#include "nuklear.h"

#define NK_TINTED_IMPLEMENTATION
#include "nuklear_tinted.h"

#define TINTED_IMPLEMENTATION
#define TINTED_base16_dracula
#define TINTED_base24_shaman
#include "vendor/tinted-c/include/tinted.h"

nuklear_tinted_set_scheme(ctx, &base16_dracula);
```

`tinted_schemes` holds the included schemes, with `TINTED_COUNT` entries, and `tinted_find_scheme()` finds one by its system and slug:

``` c
for (int i = 0; i < TINTED_COUNT; i++) {
    printf("%s\n", tinted_schemes[i]->name);
}

nuklear_tinted_set_scheme(ctx, tinted_find_scheme(24, "shaman"));
```

`nuklear_tinted_color(scheme, TINTED_BASE0D)` gets one of a scheme's colors as an `nk_color`, by its [`tinted_base`](https://github.com/RobLoach/tinted-c) name.

Widgets, like buttons and checkboxes, use `base01`, or `base02` when `base01` is too close to the window's `base00` to see, as in Dracula. They stand out from the window by a contrast ratio of at least `NK_TINTED_WIDGET_CONTRAST` (default `1.4f`). Hovered and focused widgets use a color between the widget color and `base05` that stands out from the widget by `NK_TINTED_HOVER_CONTRAST` (default `1.65f`), or one further from `base05` when that keeps the text readable. Checkbox ticks and sliders use the accent `base0D`, or `base0E` or `base0C` when `base0D` stands out from the widget by less than `NK_TINTED_ACCENT_CONTRAST` (default `3.0f`).

### Tinted8

[Tinted8](https://github.com/tinted-theming/home/blob/main/specs/tinted8/styling.md) schemes apply with `nuklear_tinted_set_tinted8_scheme()`, using each scheme's colors for the Tinted8 UI roles, such as `ui.global.normal.background`. `tinted8.h` works like `tinted.h`, with `tinted8_schemes` and `TINTED8_COUNT`:

``` c
#define TINTED_IMPLEMENTATION
#define TINTED_tinted8_catppuccin_mocha
#include "vendor/tinted-c/include/tinted8.h"

nuklear_tinted_set_tinted8_scheme(ctx, &tinted8_catppuccin_mocha);
```

## Demos

``` sh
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
