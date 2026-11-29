#define NK_TINTED_IMPLEMENTATION
#include "../../nuklear_tinted.h"

/* Every scheme, as tinted_schemes and tinted8_schemes */
#define TINTED_IMPLEMENTATION
#include "../../vendor/tinted-c/include/tinted.h"
#include "../../vendor/tinted-c/include/tinted8.h"

#include <math.h>
#include <string.h>
#include <time.h>
#include <limits.h>
#include <stdio.h>
/* The overview must match the nuklear.h in use, so backends bundling their own may override it */
#ifndef NK_TINTED_DEMO_OVERVIEW
#define NK_TINTED_DEMO_OVERVIEW "../../vendor/nuklear/demo/common/overview.c"
#endif
#include NK_TINTED_DEMO_OVERVIEW

static int selected_scheme = -1;

void nuklear_tinted_demo(struct nk_context* ctx, int screenWidth, int screenHeight) {
    int flags = NK_WINDOW_TITLE | NK_WINDOW_BORDER;
    int width = 300;

    /* The Base16 and Base24 schemes are numbered first, then the Tinted8 schemes */
    if (selected_scheme == -1) {
        selected_scheme = TINTED_COUNT;
        nuklear_tinted_set_tinted8_scheme(ctx, tinted8_schemes[0]);
    }

    if (nk_begin(ctx, "Tinted", nk_rect(screenWidth - width, 0, width, screenHeight), flags)) {
        nk_layout_row_dynamic(ctx, 0, 1);

        /* A label before each system's schemes: Base16, Base24, then Tinted8 */
        for (int i = 0; i < TINTED_COUNT; i++) {
            nk_bool active = selected_scheme == i;
            if (i == 0 || tinted_schemes[i]->system != tinted_schemes[i - 1]->system) {
                nk_label(ctx, tinted_schemes[i]->system == 24 ? "Base24" : "Base16", NK_TEXT_LEFT);
            }
            if (nk_radio_label(ctx, tinted_schemes[i]->name, &active)) {
                nuklear_tinted_set_scheme(ctx, tinted_schemes[i]);
                selected_scheme = i;
            }
        }

        nk_label(ctx, "Tinted8", NK_TEXT_LEFT);
        for (int i = 0; i < TINTED8_COUNT; i++) {
            nk_bool active = selected_scheme == TINTED_COUNT + i;
            if (nk_radio_label(ctx, tinted8_schemes[i]->name, &active)) {
                nuklear_tinted_set_tinted8_scheme(ctx, tinted8_schemes[i]);
                selected_scheme = TINTED_COUNT + i;
            }
        }
    }
    nk_end(ctx);

    overview(ctx);
}
