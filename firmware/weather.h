// Home Assistant's weather conditions, as an icon (Material Design Icons) and words.
#pragma once
#include <cstring>

struct WeatherLook {
  const char *condition;
  const char *icon;
  const char *text;
};

inline const WeatherLook &weather_look(const char *condition) {
  static const WeatherLook LOOKS[] = {
      {"clear-night", "\U000F0594", "Clear"},
      {"cloudy", "\U000F0590", "Cloudy"},
      {"exceptional", "\U000F0F2F", "Unusual weather"},
      {"fog", "\U000F0591", "Fog"},
      {"hail", "\U000F0592", "Hail"},
      {"lightning", "\U000F0593", "Thunder"},
      {"lightning-rainy", "\U000F067E", "Thunder and rain"},
      {"partlycloudy", "\U000F0595", "Partly cloudy"},
      {"pouring", "\U000F0596", "Heavy rain"},
      {"rainy", "\U000F0597", "Rain"},
      {"snowy", "\U000F0598", "Snow"},
      {"snowy-rainy", "\U000F067F", "Sleet"},
      {"sunny", "\U000F0599", "Sunny"},
      {"windy", "\U000F059D", "Windy"},
      {"windy-variant", "\U000F059E", "Windy and cloudy"},
  };
  static const WeatherLook UNKNOWN = {"", "", ""};
  for (const auto &look : LOOKS) {
    if (strcmp(look.condition, condition) == 0)
      return look;
  }
  return UNKNOWN;
}
