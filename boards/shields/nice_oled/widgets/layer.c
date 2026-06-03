#include "layer.h"
#include <fonts.h>
#include <zephyr/kernel.h>
#include <zmk/keymap.h>

// Number of cells drawn in the segmented layer bar. Defaults to the keymap's
// layer count when the macro is available, otherwise falls back to 3.
#if defined(ZMK_KEYMAP_LAYERS_LEN)
#define LAYER_CELL_COUNT ZMK_KEYMAP_LAYERS_LEN
#else
#define LAYER_CELL_COUNT 3
#endif

// Cell geometry (logical canvas pixels). Sized so the whole bar fits the
// narrow 32px axis: 3 cells * 8 + 2 gaps * 2 = 28px. Tweak if cramped.
#define LAYER_CELL_W 8
#define LAYER_CELL_H 8
#define LAYER_CELL_GAP 2
#define LAYER_CELL_BORDER 1

// Segmented layer indicator: one cell per layer, the active layer's cell is
// filled solid while the rest are drawn as hollow outlines.
void draw_layer_status(lv_obj_t *canvas, const struct status_state *state) {
    lv_draw_rect_dsc_t rect_fg;
    init_rect_dsc(&rect_fg, LVGL_FOREGROUND);
    lv_draw_rect_dsc_t rect_bg;
    init_rect_dsc(&rect_bg, LVGL_BACKGROUND);

#if IS_ENABLED(CONFIG_NICE_OLED_WIDGET_RESPONSIVE_BONGO_CAT)
    lv_canvas_fill_bg(canvas, LVGL_BACKGROUND, LV_OPA_COVER);
#endif

    const int base_x = CONFIG_NICE_OLED_WIDGET_LAYER_CUSTOM_X;
    const int base_y = CONFIG_NICE_OLED_WIDGET_LAYER_CUSTOM_Y;

    for (int i = 0; i < LAYER_CELL_COUNT; i++) {
        int cell_x = base_x + i * (LAYER_CELL_W + LAYER_CELL_GAP);

        // Foreground cell (solid).
        lv_canvas_draw_rect(canvas, cell_x, base_y, LAYER_CELL_W, LAYER_CELL_H, &rect_fg);

        // Hollow out the center on inactive cells, leaving a foreground outline.
        if (i != state->layer_index) {
            int inner_w = LAYER_CELL_W - 2 * LAYER_CELL_BORDER;
            int inner_h = LAYER_CELL_H - 2 * LAYER_CELL_BORDER;
            if (inner_w > 0 && inner_h > 0) {
                lv_canvas_draw_rect(canvas, cell_x + LAYER_CELL_BORDER,
                                    base_y + LAYER_CELL_BORDER, inner_w, inner_h, &rect_bg);
            }
        }
    }
}
