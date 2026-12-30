#include "util.h"

void util_menu_draw(GContext *ctx, char *row_1, char *row_2, char *row_3) {
  GTextAlignment alignment = PBL_IF_ROUND_ELSE(GTextAlignmentCenter, GTextAlignmentLeft);
  const int row_x = PBL_IF_ROUND_ELSE(0, scl_x(40));

  graphics_draw_text(
    ctx,
    row_1,
    scl_get_font(SFI_Title),
    GRect(row_x, scl_y_pp({.o = -20, .g = -5}), PS_DISP_W, 100),
    GTextOverflowModeWordWrap,
    alignment,
    NULL
  );
  graphics_draw_text(
    ctx,
    row_2,
    scl_get_font(SFI_Body),
    GRect(row_x, scl_y_pp({.o = 80, .g = 85}), PS_DISP_W, 100),
    GTextOverflowModeWordWrap,
    alignment,
    NULL
  );

  if (row_3 != NULL && strlen(row_3) > 0) {
    graphics_draw_text(
      ctx,
      row_3,
      scl_get_font(SFI_Body),
      GRect(row_x, scl_y_pp({.o = 170, .g = 170}), PS_DISP_W, 100),
      GTextOverflowModeWordWrap,
      alignment,
      NULL
    );
  }
}
