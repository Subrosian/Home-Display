// The listening picture: bars that ripple outward from the microphone with the sound it hears.
#pragma once
#include <algorithm>
#include <cmath>
#include "lvgl.h"

class VoiceWave {
 public:
  static constexpr int BARS = 12;  // on each side

  void create(lv_obj_t *parent, lv_obj_t *ring) {
    this->ring_ = ring;
    for (int i = 0; i < BARS * 2; i++) {
      lv_obj_t *bar = lv_obj_create(parent);
      lv_obj_remove_style_all(bar);
      lv_obj_set_style_radius(bar, 7, 0);
      lv_obj_set_style_bg_opa(bar, LV_OPA_COVER, 0);
      // Paler the further out it is
      int distance = i / 2;
      lv_obj_set_style_bg_color(bar, lv_color_mix(lv_color_hex(0x1E3A5F), lv_color_hex(0x60A5FA), distance * 200 / BARS), 0);
      lv_obj_set_size(bar, 14, MIN_HEIGHT);
      int x = 178 + distance * 26;
      lv_obj_align(bar, LV_ALIGN_CENTER, i % 2 ? x : -x, 0);
      this->bars_[i] = bar;
    }
  }

  // Loudness in dB, about every 50 ms. A quiet room is around -64, speech -45 to -25.
  void add(float db) {
    if (this->ring_ == nullptr)
      return;
    float target = std::isfinite(db) ? std::clamp((db + 57) / 32, 0.0f, 1.0f) : 0;
    // Quick up, slower down, like a VU meter
    this->level_ += (target - this->level_) * (target > this->level_ ? 0.8f : 0.35f);
    for (int i = BARS - 1; i > 0; i--)
      this->heights_[i] = this->heights_[i - 1];
    this->heights_[0] = this->level_;
    for (int i = 0; i < BARS * 2; i++) {
      float fade = 1 - 0.5f * (i / 2) / BARS;
      lv_obj_set_height(this->bars_[i], MIN_HEIGHT + (int) (this->heights_[i / 2] * fade * 250));
    }
    int size = 230 + (int) (this->level_ * 60);
    lv_obj_set_size(this->ring_, size, size);
  }

  void clear() {
    this->level_ = 0;
    std::fill(std::begin(this->heights_), std::end(this->heights_), 0.0f);
    this->add(-100);
  }

 protected:
  static constexpr int MIN_HEIGHT = 14;
  lv_obj_t *ring_{nullptr};
  lv_obj_t *bars_[BARS * 2]{};
  float heights_[BARS]{};
  float level_{0};
};

inline VoiceWave voice_wave;
