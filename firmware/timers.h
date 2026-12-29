// One list for timers set by voice (Home Assistant owns them and sends events) and by touch
// (they live only here). Times are milliseconds since start. No ESPHome code in here, so
// tools/test_timers.cpp can test it on a computer.
#pragma once
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

namespace timers {

struct Item {
  std::string id;
  std::string name;
  uint32_t total;  // seconds
  int64_t end;     // when it is due, while running
  int64_t left;    // milliseconds left, while paused
  bool running;
  bool local;
  bool ringing;

  int64_t remaining(int64_t now) const {
    return std::max<int64_t>(0, this->running ? this->end - now : this->left);
  }
};

class Store {
 public:
  // A voice timer was set or changed
  void update(const std::string &id, const std::string &name, uint32_t total, uint32_t left, bool running,
              int64_t now) {
    if (this->is_closed_(id))
      return;
    Item *t = this->find_(id);
    if (t == nullptr) {
      this->items_.push_back({});
      t = &this->items_.back();
    }
    *t = {id, name, total, now + left * 1000LL, left * 1000LL, running, false, false};
  }

  // Home Assistant says a voice timer is done. True if it should start ringing.
  bool finish(const std::string &id, const std::string &name, uint32_t total, int64_t now) {
    if (this->is_closed_(id))
      return false;
    Item *t = this->find_(id);
    if (t != nullptr && t->ringing)
      return false;
    if (t == nullptr) {
      this->update(id, name, total, 0, true, now);
      t = this->find_(id);
    }
    t->ringing = true;
    return true;
  }

  void add_local(uint32_t seconds, const std::string &name, int64_t now) {
    this->items_.push_back({"touch-" + std::to_string(this->next_local_++), name, seconds, now + seconds * 1000LL,
                            seconds * 1000LL, true, true, false});
  }

  // Removes a timer. Later events for it are ignored, because Home Assistant can't be told
  // that a voice timer was cancelled by touch.
  void cancel(const std::string &id) {
    Item *t = this->find_(id);
    if (t == nullptr)
      return;
    if (!t->local)
      this->close_(id);
    this->items_.erase(this->items_.begin() + (t - this->items_.data()));
  }

  // Starts timers that are due ringing. True if there are new ones. Voice timers get a few
  // seconds' grace, and ring on their own only if Home Assistant's event never comes.
  bool tick(int64_t now) {
    bool started = false;
    for (auto &t : this->items_) {
      if (!t.ringing && t.running && now >= t.end + (t.local ? 0 : 3000))
        t.ringing = started = true;
    }
    return started;
  }

  bool ringing() const {
    return std::any_of(this->items_.begin(), this->items_.end(), [](const Item &t) { return t.ringing; });
  }

  // Stops everything that rings. Returns its description.
  std::string dismiss() {
    std::string names = this->ringing_names();
    for (size_t i = this->items_.size(); i-- > 0;) {
      if (this->items_[i].ringing)
        this->cancel(std::string(this->items_[i].id));
    }
    return names;
  }

  std::string ringing_names() const {
    std::string out;
    for (const auto &t : this->items_) {
      if (t.ringing)
        out += (out.empty() ? "" : ", ") + title(t);
    }
    return out;
  }

  // Timers still counting, the next one due first, paused ones last
  std::vector<Item> counting(int64_t now) const {
    std::vector<Item> out;
    for (const auto &t : this->items_) {
      if (!t.ringing)
        out.push_back(t);
    }
    std::stable_sort(out.begin(), out.end(), [now](const Item &a, const Item &b) {
      if (a.running != b.running)
        return a.running;
      return a.remaining(now) < b.remaining(now);
    });
    return out;
  }

  static std::string duration(uint32_t seconds) {
    uint32_t h = seconds / 3600, m = seconds / 60 % 60, s = seconds % 60;
    std::string out;
    if (h)
      out += std::to_string(h) + " h ";
    if (m)
      out += std::to_string(m) + " min ";
    if (s || out.empty())
      out += std::to_string(s) + " sec ";
    out.pop_back();
    return out;
  }

  static std::string title(const Item &t) { return t.name.empty() ? duration(t.total) : t.name; }

  // Rounded up, so it starts at the full time and reaches 0:00 when it rings
  static std::string clock(int64_t ms) {
    uint32_t s = (ms + 999) / 1000;
    char buf[24];
    if (s >= 3600) {
      snprintf(buf, sizeof(buf), "%u:%02u:%02u", (unsigned) (s / 3600), (unsigned) (s / 60 % 60), (unsigned) (s % 60));
    } else {
      snprintf(buf, sizeof(buf), "%u:%02u", (unsigned) (s / 60), (unsigned) (s % 60));
    }
    return buf;
  }

 protected:
  Item *find_(const std::string &id) {
    for (auto &t : this->items_) {
      if (t.id == id)
        return &t;
    }
    return nullptr;
  }
  bool is_closed_(const std::string &id) const {
    return std::find(this->closed_.begin(), this->closed_.end(), id) != this->closed_.end();
  }
  void close_(const std::string &id) {
    this->closed_.push_back(id);
    if (this->closed_.size() > 20)
      this->closed_.erase(this->closed_.begin());
  }

  std::vector<Item> items_;
  std::vector<std::string> closed_;
  uint32_t next_local_{1};
};

inline Store store;

}  // namespace timers
