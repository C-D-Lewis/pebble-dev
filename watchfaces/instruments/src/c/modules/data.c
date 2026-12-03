#include "data.h"

static AppState s_app_state;
static PersistData s_persist_data;

void data_init() {
  // Default state always
  s_app_state.data_updated = false;

  // Read existing data if it exists
  if (persist_exists(SK_PersistData)) {
    persist_read_data(SK_PersistData, &s_persist_data, sizeof(PersistData));
  } else {
    // Set default values
    s_persist_data.current_temp = DATA_EMPTY;
    s_persist_data.current_code = DATA_EMPTY;
    s_persist_data.temp_low = DATA_EMPTY;
    s_persist_data.temp_high = DATA_EMPTY;
    s_persist_data.moon_phase = DATA_EMPTY;
    s_persist_data.uv_index_max = DATA_EMPTY;
    s_persist_data.phone_battery = DATA_EMPTY;
  }

  // Defaults - if unset or newly added
  if (strlen(s_persist_data.temp_unit) == 0) {
    snprintf(s_persist_data.temp_unit, sizeof(s_persist_data.temp_unit), "%s", TEMP_UNIT_C);
  }
  if (strlen(s_persist_data.theme) == 0) {
    snprintf(s_persist_data.theme, sizeof(s_persist_data.theme), "%s", THEME_BLUE);
  }
  if (strlen(s_persist_data.slot_1) == 0) {
    snprintf(s_persist_data.slot_1, sizeof(s_persist_data.slot_1), "%s", COMP_STEP_COUNT);
  }
  if (strlen(s_persist_data.slot_2) == 0) {
    snprintf(s_persist_data.slot_2, sizeof(s_persist_data.slot_2), "%s", COMP_NEXT_RAIN);
  }
  if (strlen(s_persist_data.slot_3) == 0) {
    snprintf(s_persist_data.slot_3, sizeof(s_persist_data.slot_3), "%s", COMP_TEMP_RANGE);
  }
  if (strlen(s_persist_data.slot_4) == 0) {
    snprintf(s_persist_data.slot_4, sizeof(s_persist_data.slot_4), "%s", COMP_BATTERY);
  }
  if (strlen(s_persist_data.slot_5) == 0) {
    snprintf(s_persist_data.slot_5, sizeof(s_persist_data.slot_5), "%s", COMP_NONE);
  }
  if (strlen(s_persist_data.slot_6) == 0) {
    snprintf(s_persist_data.slot_6, sizeof(s_persist_data.slot_6), "%s", COMP_NONE);
  }
  if (strlen(s_persist_data.step_goal) == 0) {
    snprintf(s_persist_data.step_goal, sizeof(s_persist_data.step_goal), "%s", STEP_GOAL_10000);
  }
  if (strlen(s_persist_data.time_style) == 0) {
    snprintf(s_persist_data.time_style, sizeof(s_persist_data.time_style), "%s", TIME_STYLE_ANALOG);
  }

  // TEST
  // MAKE SURE ALL CASES SHOW CORRECT TEXT POSITIONS
#ifdef TEST
  snprintf(s_persist_data.theme, sizeof(s_persist_data.theme), "%s", THEME_PURPLE);
  snprintf(s_persist_data.slot_1, sizeof(s_persist_data.slot_1), "%s", COMP_BATTERY);
  snprintf(s_persist_data.slot_2, sizeof(s_persist_data.slot_2), "%s", COMP_STEP_COUNT);
  snprintf(s_persist_data.slot_3, sizeof(s_persist_data.slot_3), "%s", COMP_TEMP_RANGE);
  snprintf(s_persist_data.slot_4, sizeof(s_persist_data.slot_4), "%s", COMP_UV_INDEX_MAX);
  snprintf(s_persist_data.slot_5, sizeof(s_persist_data.slot_5), "%s", COMP_NEXT_RAIN);
  snprintf(s_persist_data.slot_6, sizeof(s_persist_data.slot_6), "%s", COMP_MOON_PHASE);
  snprintf(s_persist_data.step_goal, sizeof(s_persist_data.step_goal), "%s", STEP_GOAL_10000);
  snprintf(s_persist_data.time_style, sizeof(s_persist_data.time_style), "%s", TIME_STYLE_DIGITAL);
#endif

  APP_LOG(APP_LOG_LEVEL_DEBUG, "PersistData size: %d", (int)sizeof(PersistData));
}

void data_deinit() {
  persist_write_data(SK_PersistData, &s_persist_data, sizeof(PersistData));
}

/***************************** Getters / setters ******************************/

AppState* data_get_app_state() {
  return &s_app_state;
}

PersistData* data_get_persist_data() {
  return &s_persist_data;
}

/*********************************** Methods ***********************************/

GColor data_get_theme_day_color() {
  if (strcmp(s_persist_data.theme, THEME_BLUE) == 0) {
    return GColorBlueMoon;
  } else if (strcmp(s_persist_data.theme, THEME_RED) == 0) {
    return GColorRed;
  } else if (strcmp(s_persist_data.theme, THEME_GREEN) == 0) {
    return GColorIslamicGreen;
  } else if (strcmp(s_persist_data.theme, THEME_AQUA) == 0) {
    return GColorTiffanyBlue;
  } else if (strcmp(s_persist_data.theme, THEME_PURPLE) == 0) {
    return GColorVividViolet;
  } else if (strcmp(s_persist_data.theme, THEME_ORANGE) == 0) {
    return GColorOrange;
  } else if (strcmp(s_persist_data.theme, THEME_GRAY) == 0) {
    return GColorDarkGray;
  }

  // Unknown
  return COLOR_ERROR;
}

GColor data_get_theme_night_color() {
  if (strcmp(s_persist_data.theme, THEME_BLUE) == 0) {
    return GColorDukeBlue;
  } else if (strcmp(s_persist_data.theme, THEME_RED) == 0) {
    return GColorBulgarianRose;
  } else if (strcmp(s_persist_data.theme, THEME_GREEN) == 0) {
    return GColorDarkGreen;
  } else if (strcmp(s_persist_data.theme, THEME_AQUA) == 0) {
    return GColorMidnightGreen;
  } else if (strcmp(s_persist_data.theme, THEME_PURPLE) == 0) {
    return GColorImperialPurple;
  } else if (strcmp(s_persist_data.theme, THEME_ORANGE) == 0) {
    return GColorWindsorTan;
  } else if (strcmp(s_persist_data.theme, THEME_GRAY) == 0) {
    return GColorBlack;
  }

  // Unknown
  return COLOR_ERROR;
}

/**
 * Lighter blue means more rain chance
 */
GColor data_get_precip_color(int precip_chance) {
  if (precip_chance <= 10) return GColorBlack;
  if (precip_chance < 33) return GColorDukeBlue;
  if (precip_chance < 66) return GColorBlue;
  if (precip_chance < 90) return GColorBlueMoon;
  return GColorVividCerulean;
};

GColor data_get_weather_color(int code) {
  switch (code) {
    case 0:
    case 1: // Mainly clear
      return GColorBlack;
    case 3: // Overcast
      return GColorDarkGray;
    case 2: // Partly cloudy
    case 45: // Fog
    case 48: // Depositing rime fog
      return GColorLightGray;
    case 51: // Light Drizzle
    case 53: // Moderate Drizzle
    case 55: // Dense Drizzle
    case 56: // Light Freezing Drizzle
    case 57: // Dense Freezing Drizzle
    case 61: // Slight Rain
    case 66: // Light Freezing Rain
    case 80: // Slight Rain showers
      return GColorBlue;
    case 63: // Moderate Rain
    case 65: // Heavy Rain
    case 67: // Heavy Freezing Rain
    case 81: // Moderate Rain showers
    case 82: // Violent Rain showers
      return GColorBlueMoon;
    case 85: // Slight Snow showers
    case 86: // Heavy Snow showers
    case 71: // Slight Snow fall
    case 73: // Moderate Snow fall
    case 75: // Heavy Snow fall
    case 77: // Snow grains
      return GColorWhite;
    case 95: // Thunderstorm: Slight or moderate
    case 96: // Thunderstorm with slight hail
    case 99: // Thunderstorm with heavy hail
      return GColorYellow;
    default:
      return COLOR_ERROR;
  }
};

uint32_t data_get_weather_icon_id() {
  switch (s_persist_data.current_code) {
    case 0:
    case 1: { // Mainly clear
      time_t temp = time(NULL);
      struct tm *t = localtime(&temp);
      const bool is_night = t->tm_hour >= 18 || t->tm_hour < 6;
      return is_night ? RESOURCE_ID_ICON_CLEAR_NIGHT : RESOURCE_ID_ICON_CLEAR;
    }
    case 2: // Partly cloudy
    case 3: // Overcast
      return RESOURCE_ID_ICON_CLOUD;
    case 45: // Fog
    case 48: // Depositing rime fog
      return RESOURCE_ID_ICON_FOG;
    case 51: // Light Drizzle
    case 53: // Moderate Drizzle
    case 55: // Dense Drizzle
    case 56: // Light Freezing Drizzle
    case 57: // Dense Freezing Drizzle
    case 61: // Slight Rain
    case 66: // Light Freezing Rain
    case 80: // Slight Rain showers
      return RESOURCE_ID_ICON_LIGHT_RAIN;
    case 63: // Moderate Rain
    case 65: // Heavy Rain
    case 67: // Heavy Freezing Rain
    case 81: // Moderate Rain showers
    case 82: // Violent Rain showers
      return RESOURCE_ID_ICON_HEAVY_RAIN;
    case 85: // Slight Snow showers
    case 86: // Heavy Snow showers
    case 71: // Slight Snow fall
    case 73: // Moderate Snow fall
    case 75: // Heavy Snow fall
    case 77: // Snow grains
      return RESOURCE_ID_ICON_SNOW;
    case 95: // Thunderstorm: Slight or moderate
    case 96: // Thunderstorm with slight hail
    case 97: // Heavy thunderstorm
    case 99: // Thunderstorm with heavy hail
      return RESOURCE_ID_ICON_STORM;
    case DATA_ERROR:
      return RESOURCE_ID_ICON_WARNING;
    default:
      return RESOURCE_ID_ICON_BLANK;
  }
};

char* data_get_weather_str(int code) {
  switch (code) {
    case 0:
    case 1:
      return "Clear";
    case 3:
    case 2:
      return "Cloud";
    case 45:
    case 48:
      return "Fog";
    case 51:
    case 53:
    case 55:
    case 56:
    case 57:
    case 61:
    case 66:
    case 80:
      return "Showers";
    case 63:
    case 65:
    case 67:
    case 81:
    case 82:
      return "Rain";
    case 85:
    case 86:
    case 71:
    case 73:
    case 75:
    case 77:
      return "Snow";
    case 95:
    case 96:
    case 99:
      return "Thunder";
    default:
      return "?";
  }
}

bool data_is_health_used() {
  return strcmp(s_persist_data.slot_1, COMP_STEP_COUNT) == 0 ||
    strcmp(s_persist_data.slot_2, COMP_STEP_COUNT) == 0 ||
    strcmp(s_persist_data.slot_3, COMP_STEP_COUNT) == 0 ||
    strcmp(s_persist_data.slot_4, COMP_STEP_COUNT) == 0;
}

/**
 * Arrays are two chars per item, 6 items.
 *
 *   "PRECIP": "204050909070",
 */
int data_get_strarr_value(char *arr, int hour) {
  const int index = hour * 2; // Two chars per code
  const char value[3] = {arr[index], arr[index + 1], '\0'};
  return atoi(value);
}

bool data_is_weather_valid() {
  return s_persist_data.current_code != DATA_EMPTY && s_persist_data.current_code != DATA_ERROR;
}

int data_get_complication_count() {
  int count = 0;
  count += strcmp(s_persist_data.slot_1, COMP_NONE) != 0 ? 1 : 0;
  count += strcmp(s_persist_data.slot_2, COMP_NONE) != 0 ? 1 : 0;
  count += strcmp(s_persist_data.slot_3, COMP_NONE) != 0 ? 1 : 0;
  count += strcmp(s_persist_data.slot_4, COMP_NONE) != 0 ? 1 : 0;
  count += strcmp(s_persist_data.slot_5, COMP_NONE) != 0 ? 1 : 0;
  count += strcmp(s_persist_data.slot_6, COMP_NONE) != 0 ? 1 : 0;
  return count;
}

// slots: 1 2 - 3 4 5 6
// want: 3rd filled slot
char* data_get_nth_complication_type(int n) {
  if (n < 0) return COMP_NONE;

  // Make list so we can iterate through it
  char *slots[NUM_SLOTS] = {
    s_persist_data.slot_1,
    s_persist_data.slot_2,
    s_persist_data.slot_3,
    s_persist_data.slot_4,
    s_persist_data.slot_5,
    s_persist_data.slot_6,
  };

  int counted = 0;
  for (int i = 0; i < NUM_SLOTS; i++) {
    // Count this slot as non-empty
    if (strcmp(slots[i], COMP_NONE) != 0) {
      // We found enough, this is the one to use
      if (counted == n) return slots[i];
      
      counted++;
    }
  }

  return COMP_NONE;
}
