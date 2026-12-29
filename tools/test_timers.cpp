// c++ -std=c++20 -Wall -Wextra -o /tmp/test_timers tools/test_timers.cpp && /tmp/test_timers
#include "../firmware/timers.h"
#include <cstdlib>
#define CHECK(x) do { if (!(x)) { printf("FAILED line %d: %s\n", __LINE__, #x); exit(1); } } while (0)
using timers::Store;

int main() {
  {  // touch timer
    Store s;
    s.add_local(60, "", 1000);
    CHECK(!s.tick(60999) && !s.ringing());
    CHECK(s.tick(61000) && s.ringing());
    CHECK(!s.tick(61250));  // only reported once
    CHECK(s.counting(61250).empty());
    CHECK(s.dismiss() == "1 min" && !s.ringing());
  }
  {  // voice timer, the normal way
    Store s;
    s.update("a", "Pasta", 600, 600, true, 0);
    CHECK(!s.tick(600500));
    CHECK(s.finish("a", "Pasta", 600, 600600));
    CHECK(!s.finish("a", "Pasta", 600, 600700));
    CHECK(s.dismiss() == "Pasta");
    CHECK(!s.finish("a", "Pasta", 600, 600800));
  }
  {  // Home Assistant goes away: rings by itself, and a late event doesn't ring again
    Store s;
    s.update("a", "", 60, 60, true, 0);
    CHECK(!s.tick(62999));
    CHECK(s.tick(63000));
    s.dismiss();
    CHECK(!s.finish("a", "", 60, 70000) && !s.ringing());
  }
  {  // unknown timer finishing still rings
    Store s;
    CHECK(s.finish("x", "Tea", 180, 5) && s.ringing_names() == "Tea");
  }
  {  // pause, add time, resume
    Store s;
    s.update("a", "", 100, 40, false, 60000);
    CHECK(!s.tick(9000000));
    CHECK(s.counting(9000000)[0].remaining(9000000) == 40000);
    s.update("a", "", 160, 100, true, 9000000);
    CHECK(s.counting(9001000)[0].remaining(9001000) == 99000);
  }
  {  // cancelled by touch: later events are ignored
    Store s;
    s.update("a", "", 60, 60, true, 0);
    s.cancel("a");
    s.update("a", "", 90, 80, true, 10);
    CHECK(s.counting(20).empty());
    CHECK(!s.finish("a", "", 60, 60000));
    s.cancel("nope");
  }
  {  // several: order, and two ringing together while a third keeps going
    Store s;
    s.add_local(300, "", 0);
    s.update("p", "Paused", 50, 10, false, 0);
    s.update("a", "Eggs", 60, 60, true, 0);
    s.add_local(60, "", 0);
    auto c = s.counting(0);
    CHECK(c.size() == 4 && c[0].name == "Eggs" && c[2].total == 300 && c[3].name == "Paused");
    CHECK(s.tick(63000) && s.ringing_names() == "Eggs, 1 min");
    s.dismiss();
    CHECK(s.counting(63000).size() == 2);
  }
  CHECK(Store::clock(0) == "0:00" && Store::clock(1) == "0:01" && Store::clock(60000) == "1:00");
  CHECK(Store::clock(3600000) == "1:00:00" && Store::clock(3599001) == "1:00:00" && Store::clock(59000) == "0:59");
  CHECK(Store::duration(90) == "1 min 30 sec" && Store::duration(3600) == "1 h" && Store::duration(0) == "0 sec");
  printf("all passed\n");
}
