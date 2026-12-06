/**
 * nuklear_tinted: Base16, Base24 and Tinted8 Color Themes for Nuklear
 * https://github.com/robloach/nuklear_tinted
 *
 * @file nuklear_tinted.h
 *
 * License: MIT
 *
 * Copyright (c) 2024 Rob Loach (https://robloach.net)
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#ifndef NUKLEAR_TINTED_H
#define NUKLEAR_TINTED_H

/* Only the scheme types from tinted-c; the caller includes the schemes it uses. */
#ifndef NK_TINTED_TYPES_H
#define NK_TINTED_TYPES_H "tinted_types.h"
#endif
#include NK_TINTED_TYPES_H

#ifndef NK_TINTED_HOVER_CONTRAST
/**
 * How far hovered Base16 widgets stand out from their background, as a contrast ratio. Hover moves from the widget
 * color toward the text color until it reaches this, using an approximate luminance.
 */
#define NK_TINTED_HOVER_CONTRAST 1.65f
#endif

#ifndef NK_TINTED_WIDGET_CONTRAST
/**
 * How far Base16 widgets, like buttons and checkboxes, stand out from the window, as a contrast ratio. Widgets use
 * base01, or base02 when base01 is too close to the window, using an approximate luminance.
 */
#define NK_TINTED_WIDGET_CONTRAST 1.4f
#endif

#ifndef NK_TINTED_ACCENT_CONTRAST
/**
 * How far the Base16 accent, used for checkbox ticks and sliders, stands out from the widget color, as a contrast
 * ratio. The accent is base0D, or base0E or base0C when base0D is too faint, using an approximate luminance.
 */
#define NK_TINTED_ACCENT_CONTRAST 3.0f
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Applies a Base16 or Base24 scheme to the context's style: base00 for the window, base01 for widgets, or base02 when
 * base01 is too close to the window (see NK_TINTED_WIDGET_CONTRAST), base05 for text, and base0D for accents, or
 * base0E or base0C when base0D is too faint (see NK_TINTED_ACCENT_CONTRAST). Hover blends from the widget color
 * toward base05, or away from it when that keeps the text readable; see NK_TINTED_HOVER_CONTRAST. Pressed and
 * selected items invert, with base00 text on base05.
 *
 * Does nothing when ctx or scheme is NULL.
 */
NK_API void nuklear_tinted_set_scheme(struct nk_context* ctx, const tinted_scheme* scheme);

/**
 * Gets one of a scheme's colors by its tinted_base index, from TINTED_BASE00 to TINTED_BASE17.
 *
 * @return The opaque color, or opaque black when scheme is NULL or index is out of range.
 */
NK_API struct nk_color nuklear_tinted_color(const tinted_scheme* scheme, int index);

/**
 * Applies a Tinted8 scheme to the context's style from its ui colors: global.normal for the window and text,
 * highlight.button for widgets, tooltip for hover, cursor.normal for pressed and selected items, and accent.normal for
 * toggles and sliders. When tooltip matches cursor.normal, hover blends from highlight.button toward its text instead.
 *
 * Does nothing when ctx or scheme is NULL.
 */
NK_API void nuklear_tinted_set_tinted8_scheme(struct nk_context* ctx, const tinted8_scheme* scheme);

#ifdef __cplusplus
}
#endif

#endif

#if defined(NK_TINTED_IMPLEMENTATION)
#ifndef NK_TINTED_IMPLEMENTATION_ONCE
#define NK_TINTED_IMPLEMENTATION_ONCE

#ifdef __cplusplus
extern "C" {
#endif

NK_API struct nk_color nuklear_tinted_color(const tinted_scheme* scheme, int index) {
    if (scheme == NULL || index < TINTED_BASE00 || index > TINTED_BASE17) {
        return nk_rgba(0, 0, 0, 255);
    }
    return nk_rgba(scheme->base[index].r, scheme->base[index].g, scheme->base[index].b, 255);
}

// Approximate relative luminance, squaring each channel instead of applying the sRGB curve.
NK_INTERN float nuklear_tinted_luminance(struct nk_color color) {
    float r = color.r / 255.0f, g = color.g / 255.0f, b = color.b / 255.0f;
    return 0.2126f * r * r + 0.7152f * g * g + 0.0722f * b * b;
}

// The approximate contrast ratio between two colors, from 1 for the same color up to 21.
NK_INTERN float nuklear_tinted_contrast(struct nk_color a, struct nk_color b) {
    float a_luminance = nuklear_tinted_luminance(a) + 0.05f;
    float b_luminance = nuklear_tinted_luminance(b) + 0.05f;
    return a_luminance > b_luminance ? a_luminance / b_luminance : b_luminance / a_luminance;
}

// The color from one color toward another that stands out from the first by the given contrast. It stops halfway,
// leaving text in the second color readable on it.
NK_INTERN struct nk_color nuklear_tinted_toward(struct nk_color from, struct nk_color to, float contrast) {
    struct nk_color color = from;
    int step;
    for (step = 1; step <= 50; step++) {
        float t = step / 100.0f;
        color.r = (nk_byte)(from.r + (to.r - from.r) * t + 0.5f);
        color.g = (nk_byte)(from.g + (to.g - from.g) * t + 0.5f);
        color.b = (nk_byte)(from.b + (to.b - from.b) * t + 0.5f);
        if (nuklear_tinted_contrast(color, from) >= contrast) {
            break;
        }
    }
    return color;
}

// The widget color: base01, or base02 when base01 is too close to the window, as long as the text stays readable on
// it. Some schemes, like Dracula, make base01 darker than the window, which hides checkboxes. When neither works, it
// blends from the window toward the text instead.
NK_INTERN struct nk_color nuklear_tinted_widget(const tinted_scheme* scheme) {
    struct nk_color window = nuklear_tinted_color(scheme, TINTED_BASE00);
    struct nk_color text = nuklear_tinted_color(scheme, TINTED_BASE05);
    struct nk_color widget = nuklear_tinted_color(scheme, TINTED_BASE01);
    if (nuklear_tinted_contrast(widget, window) >= NK_TINTED_WIDGET_CONTRAST && nuklear_tinted_contrast(text, widget) >= 4.5f) {
        return widget;
    }
    widget = nuklear_tinted_color(scheme, TINTED_BASE02);
    if (nuklear_tinted_contrast(widget, window) >= NK_TINTED_WIDGET_CONTRAST && nuklear_tinted_contrast(text, widget) >= 4.5f) {
        return widget;
    }
    return nuklear_tinted_toward(window, text, NK_TINTED_WIDGET_CONTRAST);
}

// The hover color: from the widget toward the text until it stands out by NK_TINTED_HOVER_CONTRAST. When that leaves
// the text hard to read, it goes the other way instead, away from the text, if that works.
NK_INTERN struct nk_color nuklear_tinted_hover(struct nk_color widget, struct nk_color text) {
    struct nk_color hover = nuklear_tinted_toward(widget, text, NK_TINTED_HOVER_CONTRAST);
    struct nk_color away;
    if (nuklear_tinted_contrast(hover, widget) >= NK_TINTED_HOVER_CONTRAST && nuklear_tinted_contrast(text, hover) >= 4.5f) {
        return hover;
    }
    away = nuklear_tinted_luminance(text) > nuklear_tinted_luminance(widget) ? nk_rgba(0, 0, 0, 255) : nk_rgba(255, 255, 255, 255);
    away = nuklear_tinted_toward(widget, away, NK_TINTED_HOVER_CONTRAST);
    if (nuklear_tinted_contrast(away, widget) >= NK_TINTED_HOVER_CONTRAST && nuklear_tinted_contrast(text, away) >= 4.5f) {
        return away;
    }
    return hover;
}

// The accent color: base0D, or base0E or base0C when base0D is too faint on the widget, or whichever stands out most
// when none reaches NK_TINTED_ACCENT_CONTRAST.
NK_INTERN struct nk_color nuklear_tinted_accent(const tinted_scheme* scheme, struct nk_color widget) {
    static const int accents[] = {TINTED_BASE0D, TINTED_BASE0E, TINTED_BASE0C};
    struct nk_color best = nuklear_tinted_color(scheme, accents[0]);
    int i;
    for (i = 0; i < 3; i++) {
        struct nk_color accent = nuklear_tinted_color(scheme, accents[i]);
        if (nuklear_tinted_contrast(accent, widget) >= NK_TINTED_ACCENT_CONTRAST) {
            return accent;
        }
        if (nuklear_tinted_contrast(accent, widget) > nuklear_tinted_contrast(best, widget)) {
            best = accent;
        }
    }
    return best;
}

NK_API void nuklear_tinted_set_scheme(struct nk_context* ctx, const tinted_scheme* scheme) {
    struct nk_color table[NK_COLOR_COUNT];
    struct nk_color widget, accent;
    if (ctx == NULL || scheme == NULL) {
        return;
    }
    widget = nuklear_tinted_widget(scheme);
    accent = nuklear_tinted_accent(scheme, widget);

    // Each base color's role is documented with tinted_base in tinted_types.h.

    table[NK_COLOR_TEXT] = nuklear_tinted_color(scheme, TINTED_BASE05);
    table[NK_COLOR_WINDOW] = nuklear_tinted_color(scheme, TINTED_BASE00);
    table[NK_COLOR_HEADER] = nuklear_tinted_color(scheme, TINTED_BASE01);
    table[NK_COLOR_BORDER] = nuklear_tinted_color(scheme, TINTED_BASE02);

    // Pressed and selected items invert, with base00 text on base05, since text on base02 and base03 is often hard
    // to read.
    table[NK_COLOR_BUTTON] = widget;
    table[NK_COLOR_BUTTON_HOVER] = nuklear_tinted_hover(widget, table[NK_COLOR_TEXT]);
    table[NK_COLOR_BUTTON_ACTIVE] = nuklear_tinted_color(scheme, TINTED_BASE05);

    table[NK_COLOR_TOGGLE] = widget;
    table[NK_COLOR_TOGGLE_HOVER] = table[NK_COLOR_BUTTON_HOVER];
    table[NK_COLOR_TOGGLE_CURSOR] = accent;

    table[NK_COLOR_SELECT] = widget;
    table[NK_COLOR_SELECT_ACTIVE] = nuklear_tinted_color(scheme, TINTED_BASE05);

    table[NK_COLOR_SLIDER] = widget;
    table[NK_COLOR_SLIDER_CURSOR] = nuklear_tinted_color(scheme, TINTED_BASE05);
    table[NK_COLOR_SLIDER_CURSOR_HOVER] = accent;
    table[NK_COLOR_SLIDER_CURSOR_ACTIVE] = accent;

    table[NK_COLOR_PROPERTY] = widget;

    table[NK_COLOR_EDIT] = widget;
    table[NK_COLOR_EDIT_CURSOR] = nuklear_tinted_color(scheme, TINTED_BASE05);

    table[NK_COLOR_COMBO] = widget;

    table[NK_COLOR_CHART] = widget;
    table[NK_COLOR_CHART_COLOR] = accent;
    table[NK_COLOR_CHART_COLOR_HIGHLIGHT] = nuklear_tinted_color(scheme, TINTED_BASE09);

    table[NK_COLOR_SCROLLBAR] = widget;
    table[NK_COLOR_SCROLLBAR_CURSOR] = nuklear_tinted_color(scheme, TINTED_BASE04);
    table[NK_COLOR_SCROLLBAR_CURSOR_HOVER] = nuklear_tinted_color(scheme, TINTED_BASE05);
    table[NK_COLOR_SCROLLBAR_CURSOR_ACTIVE] = accent;

    table[NK_COLOR_TAB_HEADER] = widget;

    table[NK_COLOR_KNOB] = table[NK_COLOR_SLIDER];
    table[NK_COLOR_KNOB_CURSOR] = table[NK_COLOR_SLIDER_CURSOR];
    table[NK_COLOR_KNOB_CURSOR_HOVER] = table[NK_COLOR_SLIDER_CURSOR_HOVER];
    table[NK_COLOR_KNOB_CURSOR_ACTIVE] = table[NK_COLOR_SLIDER_CURSOR_ACTIVE];

    nk_style_from_table(ctx, table);

    // The table gives every state the same text color, so use base00 on the inverted pressed and selected items.
    ctx->style.button.text_active = nuklear_tinted_color(scheme, TINTED_BASE00);
    ctx->style.contextual_button.text_active = ctx->style.button.text_active;
    ctx->style.selectable.text_normal_active = nuklear_tinted_color(scheme, TINTED_BASE00);
    ctx->style.selectable.text_hover_active = ctx->style.selectable.text_normal_active;
    ctx->style.selectable.text_pressed_active = ctx->style.selectable.text_normal_active;
}

NK_INTERN struct nk_color nuklear_tinted8_rgb(tinted_color color) {
    return nk_rgba(color.r, color.g, color.b, 255);
}

NK_API void nuklear_tinted_set_tinted8_scheme(struct nk_context* ctx, const tinted8_scheme* scheme) {
    struct nk_color table[NK_COLOR_COUNT];
    struct nk_color hover, hover_text;
    const tinted8_ui* ui;
    if (ctx == NULL || scheme == NULL) {
        return;
    }

    // Each color is the scheme's color for a Tinted8 ui role, which already suits dark and light schemes. The roles
    // were picked by their contrast in tinted-c's schemes, so check them again when tinted-builder-rust changes its
    // default colors.
    ui = &scheme->ui;
    table[NK_COLOR_TEXT] = nuklear_tinted8_rgb(ui->global.normal.foreground);
    table[NK_COLOR_WINDOW] = nuklear_tinted8_rgb(ui->global.normal.background);
    table[NK_COLOR_HEADER] = nuklear_tinted8_rgb(ui->chrome.normal.background);
    table[NK_COLOR_BORDER] = nuklear_tinted8_rgb(ui->border.normal);

    // Hover uses the tooltip's hover surface, which stands apart from buttons while keeping text readable. Pressed and
    // selected items invert like the text cursor, since text on the active text highlight can be hard to read. When
    // the tooltip matches the cursor, as in GitHub Light, hover blends from the button toward its text instead, so
    // pressing still shows.
    hover = nuklear_tinted8_rgb(ui->tooltip.background);
    hover_text = nuklear_tinted8_rgb(ui->tooltip.foreground);
    if (nuklear_tinted_contrast(hover, nuklear_tinted8_rgb(ui->cursor.normal.background)) < NK_TINTED_HOVER_CONTRAST) {
        hover_text = nuklear_tinted8_rgb(ui->highlight.button.foreground);
        hover = nuklear_tinted_hover(nuklear_tinted8_rgb(ui->highlight.button.background), hover_text);
    }
    table[NK_COLOR_BUTTON] = nuklear_tinted8_rgb(ui->highlight.button.background);
    table[NK_COLOR_BUTTON_HOVER] = hover;
    table[NK_COLOR_BUTTON_ACTIVE] = nuklear_tinted8_rgb(ui->cursor.normal.background);

    table[NK_COLOR_TOGGLE] = nuklear_tinted8_rgb(ui->highlight.button.background);
    table[NK_COLOR_TOGGLE_HOVER] = hover;
    table[NK_COLOR_TOGGLE_CURSOR] = nuklear_tinted8_rgb(ui->accent.normal);

    table[NK_COLOR_SELECT] = nuklear_tinted8_rgb(ui->highlight.button.background);
    table[NK_COLOR_SELECT_ACTIVE] = nuklear_tinted8_rgb(ui->cursor.normal.background);

    table[NK_COLOR_SLIDER] = nuklear_tinted8_rgb(ui->highlight.button.background);
    table[NK_COLOR_SLIDER_CURSOR] = nuklear_tinted8_rgb(ui->global.normal.foreground);
    table[NK_COLOR_SLIDER_CURSOR_HOVER] = nuklear_tinted8_rgb(ui->accent.normal);
    table[NK_COLOR_SLIDER_CURSOR_ACTIVE] = nuklear_tinted8_rgb(ui->accent.normal);

    table[NK_COLOR_PROPERTY] = nuklear_tinted8_rgb(ui->highlight.button.background);

    table[NK_COLOR_EDIT] = nuklear_tinted8_rgb(ui->highlight.button.background);
    table[NK_COLOR_EDIT_CURSOR] = nuklear_tinted8_rgb(ui->cursor.normal.background);

    table[NK_COLOR_COMBO] = nuklear_tinted8_rgb(ui->highlight.button.background);

    table[NK_COLOR_CHART] = nuklear_tinted8_rgb(ui->highlight.button.background);
    table[NK_COLOR_CHART_COLOR] = nuklear_tinted8_rgb(ui->accent.normal);
    table[NK_COLOR_CHART_COLOR_HIGHLIGHT] = nuklear_tinted8_rgb(ui->status.info);

    table[NK_COLOR_SCROLLBAR] = nuklear_tinted8_rgb(ui->highlight.button.background);
    table[NK_COLOR_SCROLLBAR_CURSOR] = nuklear_tinted8_rgb(ui->global.dark.foreground);
    table[NK_COLOR_SCROLLBAR_CURSOR_HOVER] = nuklear_tinted8_rgb(ui->global.normal.foreground);
    table[NK_COLOR_SCROLLBAR_CURSOR_ACTIVE] = nuklear_tinted8_rgb(ui->accent.normal);

    table[NK_COLOR_TAB_HEADER] = nuklear_tinted8_rgb(ui->highlight.button.background);

    table[NK_COLOR_KNOB] = table[NK_COLOR_SLIDER];
    table[NK_COLOR_KNOB_CURSOR] = table[NK_COLOR_SLIDER_CURSOR];
    table[NK_COLOR_KNOB_CURSOR_HOVER] = table[NK_COLOR_SLIDER_CURSOR_HOVER];
    table[NK_COLOR_KNOB_CURSOR_ACTIVE] = table[NK_COLOR_SLIDER_CURSOR_ACTIVE];

    nk_style_from_table(ctx, table);

    // The table gives every state the same text color, so pair the text with each state's ui role instead.
    ctx->style.button.text_normal = nuklear_tinted8_rgb(ui->highlight.button.foreground);
    ctx->style.button.text_hover = hover_text;
    ctx->style.button.text_active = nuklear_tinted8_rgb(ui->cursor.normal.foreground);
    ctx->style.contextual_button.text_normal = ctx->style.button.text_normal;
    ctx->style.contextual_button.text_hover = ctx->style.button.text_hover;
    ctx->style.contextual_button.text_active = ctx->style.button.text_active;
    ctx->style.selectable.text_normal_active = nuklear_tinted8_rgb(ui->cursor.normal.foreground);
    ctx->style.selectable.text_hover_active = ctx->style.selectable.text_normal_active;
    ctx->style.selectable.text_pressed_active = ctx->style.selectable.text_normal_active;
}

#ifdef __cplusplus
}
#endif

#endif  // NK_TINTED_IMPLEMENTATION_ONCE
#endif  // NK_TINTED_IMPLEMENTATION
