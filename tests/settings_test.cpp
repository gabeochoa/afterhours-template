#include "../src/app.h"
#include "../src/settings.h"

#include <afterhours/src/plugins/files.h>
#include <cstdio>
#include <fstream>

using namespace afterhours;

int main() {
  int failures = 0;
  const auto check = [&](bool ok, const char *what) {
    if (!ok) {
      ++failures;
      std::fprintf(stderr, "FAIL: %s\n", what);
    }
  };
  files::TestRoots roots;
  files::init(APP_NAME, "resources");
  settings::init<GameSettings>(APP_NAME, "settings.json");
  check(!settings::load<GameSettings>(), "missing settings do not load");
  check(settings::get_data<GameSettings>().width == 1280, "defaults survive");

  auto &data = settings::get_data<GameSettings>();
  data.master_volume = 0.25f;
  data.fullscreen = true;
  check(settings::save<GameSettings>(), "settings save");
  data = GameSettings{};
  check(settings::load<GameSettings>(), "settings reload");
  check(data.master_volume == 0.25f && data.fullscreen, "values round-trip");

  const auto path = files::get_save_path() / "settings.json";
  std::ofstream(path) << R"({"width": 10, "master_volume": 4, "sfx_volume": -1})";
  check(settings::load<GameSettings>(), "out-of-range settings load");
  check(data.width == 320 && data.master_volume == 1.f && data.sfx_volume == 0.f,
        "values are clamped");

  std::ofstream(path) << "{oops";
  check(!settings::load<GameSettings>(), "corrupt settings do not load");
  check(data.width == 320, "a corrupt load leaves live data alone");
  if (!failures)
    std::printf("settings_test: all checks passed\n");
  return failures ? 1 : 0;
}
