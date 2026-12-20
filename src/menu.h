#pragma once

#include "app.h"
#include "game_state_manager.h"
#include "settings.h"
#include <afterhours/src/plugins/ui.h>
#include <afterhours/src/plugins/ui/form.h>
#include <string>

using namespace afterhours;
using namespace afterhours::ui;
using namespace afterhours::ui::imm;

inline std::string e2e_test_name;
inline bool running = true;

struct Menu : System<DefaultUIContext> {
  void for_each_with(Entity &entity, DefaultUIContext &ctx, float) override {
    auto &game = GameStateManager::get();
    game.update_screen();

    if (input::is_pressed(DefaultAction::MenuBack)) {
      if (game.current_state == GameStateManager::GameState::Playing)
        game.pause_game();
      else if (game.active_screen == GameStateManager::Screen::Settings)
        game.set_next_screen(GameStateManager::Screen::Main);
      else if (game.is_paused())
        game.unpause_game();
    }

    auto root = div(ctx, mk(entity),
                    ComponentConfig{}
                        .with_size(ComponentSize{percent(1.f), percent(1.f)})
                        .with_flex_direction(FlexDirection::Column)
                        .with_padding(Padding::all(pixels(48)))
                        .with_gap(pixels(16))
                        .with_debug_name("root"));

    if (!e2e_test_name.empty())
      div(ctx, mk(root.ent(), 0),
          ComponentConfig{}
              .with_size(ComponentSize{pixels(600), pixels(24)})
              .with_label(e2e_test_name)
              .with_debug_name("e2e_test_name"));

    if (!game.is_menu_active()) {
      div(ctx, mk(root.ent(), 1),
          ComponentConfig{}
              .with_size(ComponentSize{pixels(600), pixels(48)})
              .with_label("Playing. Press Escape to pause.")
              .with_debug_name("playing"));
      return;
    }

    div(ctx, mk(root.ent(), 1),
        ComponentConfig{}
            .with_size(ComponentSize{pixels(600), pixels(64)})
            .with_font(UIComponent::DEFAULT_FONT, pixels(40))
            .with_label(APP_NAME)
            .with_debug_name("title"));

    if (game.active_screen == GameStateManager::Screen::Settings) {
      auto &data = settings::get_data<GameSettings>();
      auto panel = div(ctx, mk(root.ent(), 2),
                       ComponentConfig{}
                           .with_size(ComponentSize{pixels(640), pixels(360)})
                           .with_flex_direction(FlexDirection::Column)
                           .with_gap(pixels(16))
                           .with_debug_name("settings_panel"));
      form::slider(ctx, mk(panel.ent(), 0), "Master volume", data.master_volume);
      form::slider(ctx, mk(panel.ent(), 1), "Music volume", data.music_volume);
      form::slider(ctx, mk(panel.ent(), 2), "SFX volume", data.sfx_volume);
      form::checkbox(ctx, mk(panel.ent(), 3), "Fullscreen", data.fullscreen);
      if (button(ctx, mk(panel.ent(), 4),
                 ComponentConfig{}
                     .with_size(ComponentSize{pixels(240), pixels(48)})
                     .with_label("Back")
                     .with_debug_name("back"))) {
        settings::save<GameSettings>();
        game.set_next_screen(GameStateManager::Screen::Main);
      }
      return;
    }

    if (button(ctx, mk(root.ent(), 2),
               ComponentConfig{}
                   .with_size(ComponentSize{pixels(240), pixels(48)})
                   .with_label(game.is_paused() ? "Resume" : "Play")
                   .with_debug_name("play"))) {
      if (game.is_paused())
        game.unpause_game();
      else
        game.start_game();
    }
    if (button(ctx, mk(root.ent(), 3),
               ComponentConfig{}
                   .with_size(ComponentSize{pixels(240), pixels(48)})
                   .with_label("Settings")
                   .with_debug_name("settings")))
      game.set_next_screen(GameStateManager::Screen::Settings);
    if (button(ctx, mk(root.ent(), 4),
               ComponentConfig{}
                   .with_size(ComponentSize{pixels(240), pixels(48)})
                   .with_label("Quit")
                   .with_debug_name("quit")))
      running = false;
  }
};
