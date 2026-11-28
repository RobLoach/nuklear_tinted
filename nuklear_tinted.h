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

/* Only the scheme types; the caller includes the schemes it uses. */
#include "vendor/tinted-c/include/tinted_types.h"

#ifndef NK_TINTED_HOVER_CONTRAST
/**
 * How far hovered Base16 widgets stand out from their background, as a contrast ratio. Hover moves from the widget
 * color toward the text color until it reaches this, using an approximate luminance.
 */
#define NK_TINTED_HOVER_CONTRAST 1.65f
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Applies a Base16 or Base24 scheme to the context's style: base00 for the window, base01 for widgets, base05 for text
 * and base0D for accents. Hover blends from base01 toward base05; see NK_TINTED_HOVER_CONTRAST.
 *
 * Does nothing when ctx or scheme is NULL.
 */
NK_API void nuklear_tinted_set_scheme(struct nk_context* ctx, const tinted_scheme* scheme);

/**
 * Gets one of a scheme's colors, from base00 at index 0 through base17 at 23.
 *
 * @return The opaque color, or opaque black when scheme is NULL or index is out of range.
 */
NK_API struct nk_color nuklear_tinted_color(const tinted_scheme* scheme, int index);

/**
 * Applies a Tinted8 scheme to the context's style from its ui colors: global.normal for the window and text,
 * highlight.button for widgets, tooltip for hover, cursor.normal for pressed and selected items, and accent.normal for
 * toggles and sliders.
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
    if (scheme == NULL || index < 0 || index >= 24) {
        return nk_rgba(0, 0, 0, 255);
    }
    return nk_rgba(scheme->base[index].r, scheme->base[index].g, scheme->base[index].b, 255);
}

// Approximate relative luminance, squaring each channel instead of applying the sRGB curve.
NK_INTERN float nuklear_tinted_luminance(struct nk_color color) {
    float r = color.r / 255.0f, g = color.g / 255.0f, b = color.b / 255.0f;
    return 0.2126f * r * r + 0.7152f * g * g + 0.0722f * b * b;
}

// The color from the widget toward the text that stands out from the widget by NK_TINTED_HOVER_CONTRAST, so hover
// shows in schemes whose base02 barely differs from base01. It stops halfway, leaving the text readable on it.
NK_INTERN struct nk_color nuklear_tinted_hover(struct nk_color widget, struct nk_color text) {
    float widget_luminance = nuklear_tinted_luminance(widget) + 0.05f;
    struct nk_color hover = widget;
    int step;
    for (step = 1; step <= 50; step++) {
        float t = step / 100.0f;
        float hover_luminance;
        hover.r = (nk_byte)(widget.r + (text.r - widget.r) * t + 0.5f);
        hover.g = (nk_byte)(widget.g + (text.g - widget.g) * t + 0.5f);
        hover.b = (nk_byte)(widget.b + (text.b - widget.b) * t + 0.5f);
        hover_luminance = nuklear_tinted_luminance(hover) + 0.05f;
        if (hover_luminance / widget_luminance >= NK_TINTED_HOVER_CONTRAST || widget_luminance / hover_luminance >= NK_TINTED_HOVER_CONTRAST) {
            break;
        }
    }
    return hover;
}

NK_API void nuklear_tinted_set_scheme(struct nk_context* ctx, const tinted_scheme* scheme) {
    struct nk_color table[NK_COLOR_COUNT];
    if (ctx == NULL || scheme == NULL) {
        return;
    }

    // base00 - Default Background
    // base01 - Lighter Background (Used for status bars, line number and folding marks)
    // base02 - Selection Background
    // base03 - Comments, Invisibles, Line Highlighting
    // base04 - Dark Foreground (Used for status bars)
    // base05 - Default Foreground, Caret, Delimiters, Operators
    // base06 - Light Foreground (Not often used)
    // base07 - Brightest Foreground (Not often used)
    // base08 - Variables, XML Tags, Markup Link Text, Markup Lists, Diff Deleted
    // base09 - Integers, Boolean, Constants, XML Attributes, Markup Link Url
    // base0A - Classes, Markup Bold, Search Text Background
    // base0B - Strings, Inherited Class, Markup Code, Diff Inserted
    // base0C - Support, Regular Expressions, Escape Characters, Markup Quotes
    // base0D - Functions, Methods, Attribute IDs, Headings
    // base0E - Keywords, Storage, Selector, Markup Italic, Diff Changed
    // base0F - Deprecated, Opening/Closing Embedded Language Tags, e.g. <?php ?>

    table[NK_COLOR_TEXT] = nuklear_tinted_color(scheme, 5);
    table[NK_COLOR_WINDOW] = nuklear_tinted_color(scheme, 0);
    table[NK_COLOR_HEADER] = nuklear_tinted_color(scheme, 1);
    table[NK_COLOR_BORDER] = nuklear_tinted_color(scheme, 2);

    table[NK_COLOR_BUTTON] = nuklear_tinted_color(scheme, 1);
    table[NK_COLOR_BUTTON_HOVER] = nuklear_tinted_hover(table[NK_COLOR_BUTTON], table[NK_COLOR_TEXT]);
    table[NK_COLOR_BUTTON_ACTIVE] = nuklear_tinted_color(scheme, 3);

    table[NK_COLOR_TOGGLE] = nuklear_tinted_color(scheme, 1);
    table[NK_COLOR_TOGGLE_HOVER] = table[NK_COLOR_BUTTON_HOVER];
    table[NK_COLOR_TOGGLE_CURSOR] = nuklear_tinted_color(scheme, 0x0D);

    table[NK_COLOR_SELECT] = nuklear_tinted_color(scheme, 1);
    table[NK_COLOR_SELECT_ACTIVE] = nuklear_tinted_color(scheme, 2);

    table[NK_COLOR_SLIDER] = nuklear_tinted_color(scheme, 1);
    table[NK_COLOR_SLIDER_CURSOR] = nuklear_tinted_color(scheme, 5);
    table[NK_COLOR_SLIDER_CURSOR_HOVER] = nuklear_tinted_color(scheme, 0x0D);
    table[NK_COLOR_SLIDER_CURSOR_ACTIVE] = nuklear_tinted_color(scheme, 0x0D);

    table[NK_COLOR_PROPERTY] = nuklear_tinted_color(scheme, 1);

    table[NK_COLOR_EDIT] = nuklear_tinted_color(scheme, 1);
    table[NK_COLOR_EDIT_CURSOR] = nuklear_tinted_color(scheme, 5);

    table[NK_COLOR_COMBO] = nuklear_tinted_color(scheme, 1);

    table[NK_COLOR_CHART] = nuklear_tinted_color(scheme, 1);
    table[NK_COLOR_CHART_COLOR] = nuklear_tinted_color(scheme, 0x0D);
    table[NK_COLOR_CHART_COLOR_HIGHLIGHT] = nuklear_tinted_color(scheme, 9);

    table[NK_COLOR_SCROLLBAR] = nuklear_tinted_color(scheme, 1);
    table[NK_COLOR_SCROLLBAR_CURSOR] = nuklear_tinted_color(scheme, 4);
    table[NK_COLOR_SCROLLBAR_CURSOR_HOVER] = nuklear_tinted_color(scheme, 5);
    table[NK_COLOR_SCROLLBAR_CURSOR_ACTIVE] = nuklear_tinted_color(scheme, 0x0D);

    table[NK_COLOR_TAB_HEADER] = nuklear_tinted_color(scheme, 1);

    table[NK_COLOR_KNOB] = table[NK_COLOR_SLIDER];
    table[NK_COLOR_KNOB_CURSOR] = table[NK_COLOR_SLIDER_CURSOR];
    table[NK_COLOR_KNOB_CURSOR_HOVER] = table[NK_COLOR_SLIDER_CURSOR_HOVER];
    table[NK_COLOR_KNOB_CURSOR_ACTIVE] = table[NK_COLOR_SLIDER_CURSOR_ACTIVE];

    nk_style_from_table(ctx, table);
}

NK_INTERN struct nk_color nuklear_tinted8_rgb(tinted_color color) {
    return nk_rgba(color.r, color.g, color.b, 255);
}

NK_API void nuklear_tinted_set_tinted8_scheme(struct nk_context* ctx, const tinted8_scheme* scheme) {
    struct nk_color table[NK_COLOR_COUNT];
    const tinted8_ui* ui;
    if (ctx == NULL || scheme == NULL) {
        return;
    }

    // Each color is the scheme's color for a Tinted8 ui role, which already suits dark and light schemes. The roles
    // were picked by their contrast in tinted-c's schemes, built with tinted-builder-rust 0.21.0, so check them again
    // when a newer builder changes its default colors.
    ui = &scheme->ui;
    table[NK_COLOR_TEXT] = nuklear_tinted8_rgb(ui->global.normal.foreground);
    table[NK_COLOR_WINDOW] = nuklear_tinted8_rgb(ui->global.normal.background);
    table[NK_COLOR_HEADER] = nuklear_tinted8_rgb(ui->chrome.normal.background);
    table[NK_COLOR_BORDER] = nuklear_tinted8_rgb(ui->border.normal);

    // Hover uses the tooltip's hover surface, which stands apart from buttons while keeping text readable. Pressed and
    // selected items invert like the text cursor, since text on the active text highlight can be hard to read.
    table[NK_COLOR_BUTTON] = nuklear_tinted8_rgb(ui->highlight.button.background);
    table[NK_COLOR_BUTTON_HOVER] = nuklear_tinted8_rgb(ui->tooltip.background);
    table[NK_COLOR_BUTTON_ACTIVE] = nuklear_tinted8_rgb(ui->cursor.normal.background);

    table[NK_COLOR_TOGGLE] = nuklear_tinted8_rgb(ui->highlight.button.background);
    table[NK_COLOR_TOGGLE_HOVER] = nuklear_tinted8_rgb(ui->tooltip.background);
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
    ctx->style.button.text_hover = nuklear_tinted8_rgb(ui->tooltip.foreground);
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
