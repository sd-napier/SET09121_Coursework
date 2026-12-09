#pragma once
#include "engine/game_system.hpp"
#include "game_parameters.hpp"
#include "graphics_cmps.hpp"
#include "physics_cmps.hpp"
#include "renderer.hpp"
#include "tile_level_loader/level_system.hpp"
#include <iostream>
#include <memory>
#include <string>
#include <vector>

/*

*/
class MenuScene : public Scene {
public:
  void update(const float &dt) override;
  void render() override;
  void load() override;
  void unload() override;
  void handleEvent(const sf::Event &event) override;

private:
  sf::Text _text;
  sf::Font _font;
};

class SettingsScene : public Scene {
public:
  void update(const float &dt) override;
  void render() override;
  void load() override;
  void unload() override;
  void handleEvent(const sf::Event &event) override;

private:
  sf::Text _settingsText;
  sf::Font _settingsFont;
  std::vector<sf::Text> menuItems;
  std::vector<sf::Text> keyTexts;
  bool waitingForKey = false;
  int selectedIndex = 0;
};

class LevelScene : public Scene {
public:
  void update(const float &dt) override;
  void render() override;
  void load() override;
  void unload() override;
  void handleEvent(const sf::Event &event) override;

private:
  std::shared_ptr<Entity> _player;
  std::vector<std::shared_ptr<Entity>> _enemies;
  std::vector<std::shared_ptr<Entity>> _walls;
  void _load_level(const std::string &file_path);
  int _level_index = 0;
  float _timeLeft = 0.f;
  float _hitCooldown = 0.f;
  sf::Font _hubFont;
  sf::Text _hubText;
  void _startRun();
};

class Winscene : public Scene {
public:
  void update(const float &dt) override;
  void render() override;
  void load() override;
  void unload() override;

private:
  sf::Text _winText;
  sf::Font _winFont;
};

class GameOverScene : public Scene {
public: 
  void update(const float &dt) override;
  void render() override;
  void load() override;
  void unload() override;

private:
  sf::Text _gameOverText;
  sf::Font _gameOverFont;
};

struct Scenes {
  //
  static std::shared_ptr<Scene> menu;
  static std::shared_ptr<Scene> level;
  static std::shared_ptr<Scene> settings;
  static std::shared_ptr<Scene> win;
  static std::shared_ptr<Scene> gameover;

  static int finalScore;
  static float timeLeftAtFinish;
  static float screenTimer;
};