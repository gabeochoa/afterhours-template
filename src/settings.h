#pragma once

#include <afterhours/src/plugins/settings.h>
#include <algorithm>

struct GameSettings {
  int width = 1280;
  int height = 720;
  float master_volume = 0.5f;
  float music_volume = 0.5f;
  float sfx_volume = 0.5f;
  bool fullscreen = false;

  json to_json() const {
    return {{"width", width},
            {"height", height},
            {"master_volume", master_volume},
            {"music_volume", music_volume},
            {"sfx_volume", sfx_volume},
            {"fullscreen", fullscreen}};
  }

  static GameSettings from_json(const json &j) {
    GameSettings data;
    data.width = std::clamp(j.value("width", data.width), 320, 7680);
    data.height = std::clamp(j.value("height", data.height), 240, 4320);
    data.master_volume =
        std::clamp(j.value("master_volume", data.master_volume), 0.f, 1.f);
    data.music_volume =
        std::clamp(j.value("music_volume", data.music_volume), 0.f, 1.f);
    data.sfx_volume =
        std::clamp(j.value("sfx_volume", data.sfx_volume), 0.f, 1.f);
    data.fullscreen = j.value("fullscreen", data.fullscreen);
    return data;
  }
};
