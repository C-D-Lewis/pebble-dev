#include "main_window.h"

// Layout
#define TRAY_HEIGHT scl_y_pp({.o = 500, .c = 750, .g = 750})
#define TRAY_HINT_HEIGHT scl_y(100)
#define ARROW_SIZE_W scl_pp({.o = 18, .e = 20, .g = 20})
#define ARROW_SIZE_H scl_pp({.o = 9, .e = 10, .g = 10})
#define ICON_SIZE_W scl_pp({.o = 28})
#define ICON_SIZE_H scl_pp({.o = 28})
#define CORNER_RADIUS 5
#define APP_ICON_SIZE 50
#define INFO_SCROLL_PAGES 2
#define INFO_PAGE_SIZE scl_y(950)
#define INFO_PAGE_TOTAL_H (INFO_SCROLL_PAGES * INFO_PAGE_SIZE)

static Window *s_window;
static Layer
  *s_splash_layer,
  *s_tray_layer,
  *s_info_layer;

static int
  s_selection = 0,
  s_info_pos_y = 0;
static bool
  s_is_animating = false,
  s_tray_visible = false;

void animate_delta_y(Layer *layer, int dy, int duration_ms);

static void toggle_tray() {
  if (s_is_animating) return;

  // Arrow changes
  bitmaps_destroy_id(RESOURCE_ID_ARROW_DOWN);
  bitmaps_destroy_id(RESOURCE_ID_ARROW_UP);

  if (!s_tray_visible) {
    // Show tray
    s_tray_visible = true;
    animate_delta_y(s_tray_layer, (TRAY_HEIGHT - TRAY_HINT_HEIGHT), 200);
  } else {
    // Hide tray
    s_tray_visible = false;
    animate_delta_y(s_tray_layer, -(TRAY_HEIGHT - TRAY_HINT_HEIGHT), 200);
  }
}

/******************************************** Drawing *********************************************/

static void splash_update_proc(Layer *layer, GContext *ctx) {
  AppState *app_state = data_get_app_state();
  GRect bounds = layer_get_bounds(layer);

  graphics_context_set_fill_color(ctx, PBL_IF_COLOR_ELSE(GColorDarkCandyAppleRed, GColorLightGray));
  graphics_fill_rect(ctx, bounds, 0, GCornerNone);

  graphics_context_set_compositing_mode(ctx, GCompOpSet);
  graphics_draw_bitmap_in_rect(
    ctx,
    bitmaps_get(RESOURCE_ID_APP_ICON),
    GRect(
      (bounds.size.w - APP_ICON_SIZE) / 2,
      ((bounds.size.h - APP_ICON_SIZE) / 2),
      APP_ICON_SIZE,
      APP_ICON_SIZE
    )
  );

  // Error messages
  static char s_err_buff[48];
  if (app_state->sync_state == SyncStateOutOfDate) {
    snprintf(
      s_err_buff,
      sizeof(s_err_buff),
      "Out of date\n(watch v%d, mobile v%d)",
      COMPAT_PROTOCOL_VERSION,
      app_state->compat_protocol_version
    );
  }
  if (app_state->sync_state == SyncStateTimeout) {
    snprintf(
      s_err_buff,
      sizeof(s_err_buff),
      "Sync timeout\nCheck phone app"
    );
  }

  if (strlen(s_err_buff) > 0) {
    vibes_long_pulse();
    graphics_context_set_text_color(ctx, GColorWhite);
    graphics_draw_text(
      ctx,
      s_err_buff,
      scl_get_font(SFI_Small),
      GRect(0, scl_y(700), bounds.size.w, 100),
      GTextOverflowModeTrailingEllipsis,
      GTextAlignmentCenter,
      NULL
    );
  }
}

static void tray_update_proc(Layer *layer, GContext *ctx) {
  AppState *app_state = data_get_app_state();
  GRect bounds = layer_get_bounds(layer);

  // Show up arrow if scrolled info down
  if (s_info_pos_y > 0) {
    graphics_draw_bitmap_in_rect(
      ctx,
      bitmaps_get(RESOURCE_ID_ARROW_UP),
      GRect((PS_DISP_W - ARROW_SIZE_W) / 2, scl_y(30), ARROW_SIZE_W, ARROW_SIZE_H)
    );
    return;
  }

  // Background shape
  graphics_context_set_fill_color(ctx, PBL_IF_COLOR_ELSE(GColorDarkCandyAppleRed, GColorLightGray));
  graphics_fill_rect(ctx, bounds, CORNER_RADIUS, GCornersAll);
  graphics_context_set_fill_color(ctx, PBL_IF_COLOR_ELSE(GColorBulgarianRose, GColorBlack));
  graphics_fill_rect(
    ctx,
    grect_inset(bounds, GEdgeInsets(0, 0, TRAY_HINT_HEIGHT, 0)),
    0,
    GCornerNone
  );

  // Not ready yet
  if (app_state->sync_state != SyncStateSuccess) return;

  // Toggle grid
  const int cols = 3;
  const int rows = 1;
  const int grid_w = bounds.size.w;
  const int grid_h = bounds.size.h - TRAY_HINT_HEIGHT;
  const int cell_s = scl_x(230);
  const int gap_x = (grid_w - (cols * cell_s)) / 4;
  const int gap_y = (grid_h - (rows * cell_s)) / 4;

  const int root_y = scl_y_pp({.o = 0, .c = 170, .g = 170});

  for (int row = 0; row < rows; row++) {
    for (int col = 0; col < cols; col++) {
      const int idx = (row * cols) + col;

      // If not configured, do not show
      if (idx >= TogglesMax) continue;

      GRect cell_r = GRect(
        gap_x + col * (cell_s + gap_x),
        root_y + gap_y + row * (cell_s + gap_y),
        cell_s,
        cell_s
      );

      // Draw border and background
      GColor border_color = GColorBlack;
      const bool is_active = data_is_toggle_active(idx);
      if (is_active) {
        border_color = PBL_IF_COLOR_ELSE(GColorIslamicGreen, GColorLightGray);
      }
      graphics_context_set_fill_color(ctx, border_color);
      graphics_fill_rect(ctx, cell_r, CORNER_RADIUS, GCornersAll);
      graphics_context_set_fill_color(ctx, GColorBlack);
      const int margin = 3;
      graphics_fill_rect(ctx, grect_inset(cell_r, GEdgeInsets(margin)), CORNER_RADIUS, GCornersAll);

      // Draw icon
      graphics_context_set_compositing_mode(ctx, GCompOpSet);
      graphics_draw_bitmap_in_rect(
        ctx,
        bitmaps_get(util_get_toggle_res_id(idx)),
        GRect(
          cell_r.origin.x + (cell_s - ICON_SIZE_W) / 2,
          cell_r.origin.y + (cell_s - ICON_SIZE_H) / 2,
          ICON_SIZE_W,
          ICON_SIZE_H
        )
      );

      // Selection is indicated by highlighting the bottom of the square in white
      if (idx == s_selection) {
        graphics_context_set_fill_color(ctx, GColorWhite);
        GRect sel = GRect(
          cell_r.origin.x + (2 * margin),
          cell_r.origin.y + cell_r.size.h - margin,
          cell_r.size.w - (4 * margin),
          margin
        );
        graphics_fill_rect(ctx, sel, 0, GCornerNone);
      }
    }
  }

  // Current selection text at the bottom
  graphics_context_set_text_color(ctx, GColorWhite);
  graphics_draw_text(
    ctx,
    util_get_toggle_name(s_selection),
    scl_get_font(SFI_Small),
    GRect(0, bounds.size.h - scl_y(240), PS_DISP_W, 50),
    GTextOverflowModeTrailingEllipsis,
    GTextAlignmentCenter,
    NULL
  );

  // Dashed white separator line
  graphics_context_set_stroke_color(ctx, GColorWhite);
  graphics_context_set_stroke_width(ctx, 1);
  const int dash_y = bounds.size.h - TRAY_HINT_HEIGHT;
  for (int x = 0; x < PS_DISP_W; x += 8) {
    graphics_draw_line(ctx, GPoint(x, dash_y), GPoint(x + 4, dash_y));
  }

  // Arrow
  graphics_draw_bitmap_in_rect(
    ctx,
    s_tray_visible ? bitmaps_get(RESOURCE_ID_ARROW_UP) : bitmaps_get(RESOURCE_ID_ARROW_DOWN),
    GRect((PS_DISP_W - ARROW_SIZE_W) / 2, dash_y + scl_y(30), ARROW_SIZE_W, ARROW_SIZE_H)
  );
}

static void draw_info_row(GContext *ctx, const char *label, const char *value, int y, uint32_t img_res_id) {
  const int text_x = scl_x_pp({.o = 210, .c = 360, .e = 180, .g = 360});
  const int icon_x = scl_x_pp({.o = -5, .c = 200, .e = 20, .g = 200});
  
  graphics_context_set_text_color(ctx, GColorWhite);
  graphics_draw_text(
    ctx,
    label,
    scl_get_font(SFI_Small),
    GRect(text_x, y - scl_y_pp({.o = 45, .e = 55, .g = 55}), PS_DISP_W, 100),
    GTextOverflowModeTrailingEllipsis,
    GTextAlignmentLeft,
    NULL
  );
  graphics_draw_text(
    ctx,
    value,
    scl_get_font(SFI_Medium),
    GRect(text_x, y + scl_y_pp({.o = 35, .e = 35, .g = 20}), PS_DISP_W, 100),
    GTextOverflowModeTrailingEllipsis,
    GTextAlignmentLeft,
    NULL
  );
  
  graphics_context_set_compositing_mode(ctx, GCompOpSet);
  graphics_draw_bitmap_in_rect(
    ctx,
    bitmaps_get(img_res_id),
    GRect(icon_x, y, ICON_SIZE_W, ICON_SIZE_H)
  );
}

static void info_update_proc(Layer *layer, GContext *ctx) {
  AppState *app_state = data_get_app_state();

  int row_y = scl_y_pp({.o = 50, .e = 50, .g = 50});
  draw_info_row(ctx, "Device", app_state->device_name, row_y, RESOURCE_ID_PHONE);

  const int row_gap = scl_y_pp({.o = 230, .e = 210, .g = 190});
  
  static char battery_str[16];
  snprintf(battery_str, sizeof(battery_str), "%s%% left", app_state->battery_perc);
  draw_info_row(
    ctx,
    app_state->is_charging ? "Battery (charging)" : "Battery",
    battery_str,
    row_y + row_gap,
    RESOURCE_ID_BATTERY
  );

  static char free_space_str[32];
  snprintf(
    free_space_str,
    sizeof(free_space_str),
    "%s / %s%%",
    app_state->free_space,
    app_state->free_space_perc
  );
  draw_info_row(
    ctx,
    "Free Storage",
    free_space_str,
    row_y + (2 * row_gap),
    RESOURCE_ID_DISK
  );

  draw_info_row(
    ctx,
    "Next Alarm",
    app_state->next_alarm,
    row_y + (3 * row_gap),
    RESOURCE_ID_ALARM
  );

  draw_info_row(
    ctx,
    "Cell Network Type",
    app_state->cell_state,
    row_y + (4 * row_gap),
    RESOURCE_ID_ALARM
  );
}

/******************************************* Animations *******************************************/

static void animation_started_handler(Animation *anim, void *context) {
  s_is_animating = true;
}

static void animation_stopped_handler(Animation *anim, bool finished, void *context) {
  s_is_animating = false;
}

void animate_layer(Layer *layer, GRect start, GRect finish, int duration_ms) {
  if (s_is_animating) return;

  PropertyAnimation *prop_anim = property_animation_create_layer_frame(layer, &start, &finish);
  Animation *anim = property_animation_get_animation(prop_anim);
  animation_set_duration(anim, duration_ms);
  animation_set_curve(anim, AnimationCurveEaseOut);
  animation_set_handlers((Animation*)anim, (AnimationHandlers) {
    .started = animation_started_handler,
    .stopped = animation_stopped_handler
  }, NULL);
  animation_schedule(anim);
}

void animate_delta_y(Layer *layer, int dy, int duration_ms) {
  GRect start = layer_get_frame(layer);
  GRect finish = GRect(start.origin.x, start.origin.y + dy, start.size.w, start.size.h);
  animate_layer(layer, start, finish, duration_ms);
}

/********************************************* Clicks *********************************************/

static void up_click_handler(ClickRecognizerRef recognizer, void *context) {
  // Update tray selection
  if (s_tray_visible && s_selection > 0) {
    s_selection--;
    layer_mark_dirty(s_tray_layer);
    layer_mark_dirty(s_info_layer);
    return;
  }

  // If at top, toggle tray
  if (s_info_pos_y == 0) {
    toggle_tray();
    return;
  }

  // Move the info layer down a page to simulate scrolling up
  // TODO: Add animation
  if (s_info_pos_y > 0) {
    s_info_pos_y -= INFO_PAGE_SIZE;
    if (s_info_pos_y < 0) {
      s_info_pos_y = TRAY_HINT_HEIGHT;
    }

    layer_set_frame(s_info_layer, GRect(0, -s_info_pos_y, PS_DISP_W, INFO_PAGE_SIZE));
    layer_mark_dirty(s_tray_layer);
    layer_mark_dirty(s_info_layer);
    return;
  }
}

static void select_click_handler(ClickRecognizerRef recognizer, void *context) {
  if (!s_tray_visible) return;

  // Toggle selected tray item
  comm_toggle(s_selection);
}

static void down_click_handler(ClickRecognizerRef recognizer, void *context) {
  // Update tray selection
  if (s_tray_visible && s_selection < TogglesMax - 1) {
    s_selection++;
    layer_mark_dirty(s_tray_layer);
    layer_mark_dirty(s_info_layer);
    return;
  }

  // No further action if tray is not visible
  if (s_tray_visible) return;

  // Move the info layer up a page to simulate scrolling down
  if (s_info_pos_y < (INFO_PAGE_TOTAL_H - INFO_PAGE_SIZE)) {
    s_info_pos_y += INFO_PAGE_SIZE;
    if (s_info_pos_y > (INFO_PAGE_TOTAL_H - INFO_PAGE_SIZE)) {
      s_info_pos_y = INFO_PAGE_TOTAL_H - INFO_PAGE_SIZE;
    }

    layer_set_frame(s_info_layer, GRect(0, -s_info_pos_y, PS_DISP_W, INFO_PAGE_TOTAL_H));
    layer_mark_dirty(s_tray_layer);
    layer_mark_dirty(s_info_layer);
    return;
  }
}

static void click_config_provider(void *context) {
  window_single_click_subscribe(BUTTON_ID_UP, up_click_handler);
  window_single_click_subscribe(BUTTON_ID_SELECT, select_click_handler);
  window_single_click_subscribe(BUTTON_ID_DOWN, down_click_handler);
}

/********************************************* Window *********************************************/

static void window_load(Window *window) {
  Layer *window_layer = window_get_root_layer(s_window);
  GRect bounds = layer_get_bounds(window_layer);

  s_info_layer = layer_create(GRect(0, TRAY_HINT_HEIGHT, PS_DISP_W, INFO_PAGE_TOTAL_H));
  layer_set_update_proc(s_info_layer, info_update_proc);
  layer_add_child(window_layer, s_info_layer);

  // Initial position
  GRect tray_bounds = GRect(
    0,
    -(TRAY_HEIGHT) + TRAY_HINT_HEIGHT,
    bounds.size.w,
    TRAY_HEIGHT
  );
  s_tray_layer = layer_create(tray_bounds);
  layer_set_update_proc(s_tray_layer, tray_update_proc);
  layer_add_child(window_layer, s_tray_layer);

#ifdef TEST_EXPAND_TRAY
  toggle_tray();
#endif

  // On top
  s_splash_layer = layer_create(bounds);
  layer_set_update_proc(s_splash_layer, splash_update_proc);
  layer_add_child(window_layer, s_splash_layer);
}

static void window_unload(Window *window) {
  layer_destroy(s_tray_layer);
  layer_destroy(s_info_layer);
  layer_destroy(s_splash_layer);

  window_destroy(window);
  s_window = NULL;
}

void main_window_push() {
  if (!s_window) {
    s_window = window_create();
    window_set_background_color(s_window, GColorBlack);
    window_set_window_handlers(s_window, (WindowHandlers) {
      .load = window_load,
      .unload = window_unload
    });
  }

  window_stack_push(s_window, true);

  comm_request_sync();
}

void main_window_update() {
  AppState *app_state = data_get_app_state();

  // Success
  if (app_state->sync_state == SyncStateSuccess) {
    window_set_click_config_provider(s_window, click_config_provider);
    layer_set_hidden(s_splash_layer, true);
  }

  layer_mark_dirty(s_tray_layer);
  layer_mark_dirty(s_info_layer);
}
