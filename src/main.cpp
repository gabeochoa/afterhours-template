#include "app.h"
#include "menu.h"
#include "settings.h"
#include <afterhours/src/graphics.h>
#include <afterhours/src/plugins/e2e_testing/app.h>
#include <afterhours/src/plugins/e2e_testing/ui_commands.h>
#include <afterhours/src/plugins/files.h>
#include <afterhours/src/plugins/present.h>
#include <afterhours/src/plugins/profiling.h>
#include <cstring>

int main(int argc, char *argv[]) {
  files::maybe_install_e2e_test_roots(argc, argv);
  files::init(APP_NAME, "resources");
  settings::init<GameSettings>(APP_NAME, "settings.json");
  settings::load<GameSettings>();
  auto &data = settings::get_data<GameSettings>();

  auto e2e = testing::E2EApp::create(
      argc, argv,
      [](SystemManager &handlers) {
        testing::ui_commands::register_ui_commands<DefaultAction>(handlers);
      },
      "output/screenshots");
  if (testing::should_run_e2e(argc, argv) && !e2e)
    return 1;

  graphics::Config config;
  config.display = e2e ? e2e->args.display_mode()
                       : graphics::DisplayMode::Windowed;
  config.width = data.width;
  config.height = data.height;
  config.title = APP_NAME;
  config.audio = false;
  if (e2e)
    e2e->args.apply_to(config);
  if (!graphics::init(config))
    return 1;
  graphics::set_exit_key(0);
  if (!e2e && data.fullscreen)
    graphics::toggle_fullscreen();

  input::add_singleton_components(EntityHelper::createEntity(),
                                  ui::default_keymap<DefaultAction>());
  SystemManager systems;
  input::register_update_systems(systems);
  ui::setup_with_resolution<>(
      systems, window_manager::Resolution{config.width, config.height},
      std::make_unique<Menu>());
  ui::register_render_systems<DefaultAction>(systems);

  profiling::Collector collector;
  bool profile = false;
  for (int i = 1; i < argc; ++i)
    profile = profile || std::strcmp(argv[i], "--profile") == 0;
  if (profile && !collector.start())
    log_warn("--profile needs AFTERHOURS_ENABLE_PROFILING=1");

  while (running && (graphics::is_headless() || !graphics::window_should_close())) {
    if (e2e) {
      if (e2e->finished())
        break;
      e2e->tick(1.f / 60.f);
      if (auto script = e2e->runner.current_script())
        e2e_test_name = script->name;
    }
    {
      AFTERHOURS_PROFILE_ZONE("frame");
      graphics::begin_frame();
      graphics::clear_background(imm::ThemeDefaults::get().theme.background);
      systems.run(e2e ? 1.f / 60.f : graphics::get_frame_time());
      graphics::end_frame();
    }
    if (e2e)
      e2e->post_render(graphics::get_render_texture());
    if (!graphics::is_headless()) {
      graphics::begin_drawing();
      graphics::clear_background(Color{0, 0, 0, 255});
      present_render_texture();
      graphics::end_drawing();
    }
    collector.end_frame();
  }

  if (profile) {
    const auto snapshot = collector.snapshot();
    log_info("profile: {} frames, {:.2f} ms average, {:.2f} ms p99",
             snapshot.frames, snapshot.average_frame_ms, snapshot.p99_ms);
  }
  const int result = e2e ? e2e->finish() : 0;
  if (!e2e)
    settings::save<GameSettings>();
  graphics::shutdown();
  return result;
}
