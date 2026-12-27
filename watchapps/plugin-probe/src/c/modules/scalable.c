#include "scalable.h"

static GFont
  s_font_g18,
  s_font_g24,
  s_font_g24b;

void scalable_init() {
  s_font_g18 = fonts_get_system_font(FONT_KEY_GOTHIC_18);
  s_font_g24 = fonts_get_system_font(FONT_KEY_GOTHIC_24);
  s_font_g24b = fonts_get_system_font(FONT_KEY_GOTHIC_24_BOLD);

  scl_set_fonts(SFI_Title, {.o = s_font_g24b});
  scl_set_fonts(SFI_Body, {.o = s_font_g18});
}
