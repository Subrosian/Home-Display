// Is it night? Times are minutes since midnight. Tested by tools/test_night.cpp.
#pragma once

inline bool is_night(int now, int start, int end) {
  if (start <= end)
    return now >= start && now < end;
  return now >= start || now < end;  // past midnight
}
