// c++ -std=c++20 -Wall -Wextra -o /tmp/test_night tools/test_night.cpp && /tmp/test_night
#include "../firmware/night.h"
#include <cstdio>
#include <cstdlib>
#define CHECK(x) do { if (!(x)) { printf("FAILED line %d: %s\n", __LINE__, #x); exit(1); } } while (0)

int main() {
  const int ten_pm = 22 * 60, seven_am = 7 * 60;
  CHECK(!is_night(ten_pm - 1, ten_pm, seven_am) && is_night(ten_pm, ten_pm, seven_am));
  CHECK(is_night(0, ten_pm, seven_am) && is_night(seven_am - 1, ten_pm, seven_am));
  CHECK(!is_night(seven_am, ten_pm, seven_am) && !is_night(12 * 60, ten_pm, seven_am));
  CHECK(is_night(90, 60, 120) && !is_night(120, 60, 120) && !is_night(30, 60, 120));  // same day
  CHECK(!is_night(60, 60, 60));  // same time twice: never
  printf("all passed\n");
}
