#pragma once

#include <afterhours/src/singleton.h>
#include <optional>

SINGLETON_FWD(GameStateManager)
struct GameStateManager {
  SINGLETON(GameStateManager)

  enum struct GameState { Menu, Playing, Paused } current_state =
      GameState::Menu;

  enum struct Screen { None, Main, Settings } active_screen = Screen::Main;

  std::optional<Screen> next_screen;

  void start_game() {
    current_state = GameState::Playing;
    active_screen = Screen::None;
  }
  void pause_game() {
    if (current_state == GameState::Playing) {
      current_state = GameState::Paused;
      active_screen = Screen::Main;
    }
  }
  void unpause_game() {
    if (current_state == GameState::Paused) {
      current_state = GameState::Playing;
      active_screen = Screen::None;
    }
  }
  void set_next_screen(Screen screen) { next_screen = screen; }
  void update_screen() {
    if (next_screen) {
      active_screen = *next_screen;
      next_screen = {};
    }
  }
  [[nodiscard]] bool is_menu_active() const {
    return current_state != GameState::Playing;
  }
  [[nodiscard]] bool is_paused() const {
    return current_state == GameState::Paused;
  }
};
