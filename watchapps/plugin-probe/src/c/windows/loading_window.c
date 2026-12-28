#include "loading_window.h"

#define ICON_SIZE 64

static Window *s_window;
static BitmapLayer *s_logo_layer;
static TextLayer *s_progress_layer;

static GBitmap *s_logo_bitmap;
static char s_progress_buff[32];

static void window_load(Window *window) {
  Layer *window_layer = window_get_root_layer(window);
  GRect bounds = layer_get_bounds(window_layer);

  s_logo_bitmap = gbitmap_create_with_resource(RESOURCE_ID_APP_ICON_LARGE);
  GSize logo_size = gbitmap_get_bounds(s_logo_bitmap).size;

  const int logo_x = (bounds.size.w - logo_size.w) / 2;
  const int logo_y = (bounds.size.h - logo_size.h) / 2;
  s_logo_layer = bitmap_layer_create(GRect(logo_x, logo_y - scl_y(150), logo_size.w, logo_size.h));
  bitmap_layer_set_compositing_mode(s_logo_layer, GCompOpSet);
  bitmap_layer_set_bitmap(s_logo_layer, s_logo_bitmap);
  layer_add_child(window_layer, bitmap_layer_get_layer(s_logo_layer));

  s_progress_layer = text_layer_create(GRect(0, logo_y + ICON_SIZE, bounds.size.w, 100));
  text_layer_set_text(s_progress_layer, "Loading...");
  text_layer_set_text_alignment(s_progress_layer, GTextAlignmentCenter);
  text_layer_set_font(s_progress_layer, scl_get_font(SFI_Title));
  layer_add_child(window_layer, text_layer_get_layer(s_progress_layer));
}

static void window_unload(Window *window) {
  bitmap_layer_destroy(s_logo_layer);
  text_layer_destroy(s_progress_layer);
  gbitmap_destroy(s_logo_bitmap);

  window_destroy(window);
  s_window = NULL;
}

void loading_window_push() {
  if (!s_window) {
    s_window = window_create();
    window_set_window_handlers(s_window, (WindowHandlers) {
      .load = window_load,
      .unload = window_unload,
    });
  }
  window_stack_push(s_window, true);
}

void loading_window_update() {
  AppState *app_state = data_get_app_state();
  
  snprintf(
    s_progress_buff,
    sizeof(s_progress_buff),
    "Loading %d/%d",
    app_state->loading_index,
    app_state->loading_total
  );
  text_layer_set_text(s_progress_layer, s_progress_buff);
}
