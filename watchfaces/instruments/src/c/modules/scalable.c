#include "scalable.h"

static GFont s_font_20, s_font_22, s_font_29, s_font_50;

void scalable_init() {
  s_font_20 = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_BEBAS_NEUE_20));
  s_font_22 = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_BEBAS_NEUE_22));
  s_font_29 = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_BEBAS_NEUE_29));
  s_font_50 = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_BEBAS_NEUE_50));

  scl_set_fonts(SFI_Date, {.g = s_font_20});
  scl_set_fonts(SFI_DateLarge, {.g = s_font_29});
  scl_set_fonts(SFI_Weather, {.g = s_font_22});
  scl_set_fonts(SFI_Label, {.g = s_font_20});
  scl_set_fonts(SFI_TimeLarge, {.g = s_font_50});
}
