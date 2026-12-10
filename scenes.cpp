#include "scenes.hpp"
#include "SFML/Window/Keyboard.hpp"
#include "enemy_cmps.hpp"
#include "game_parameters.hpp"
#include "graphics_cmps.hpp"
#include "keybindmanager.hpp"
#include "physics_cmps.hpp"
#include "renderer.hpp"
#include "tile_level_loader/level_system.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <memory>
#include <string>

using ls = LevelSystem;
using param = Parameters;
using gs = GameSystem;

namespace {
const char *levels[] = {param::level_1, param::level_2};
constexpr int num_levels = sizeof(levels) / sizeof(levels[0]);
} // namespace

std::shared_ptr<Scene> Scenes::menu;
std::shared_ptr<Scene> Scenes::level;
std::shared_ptr<Scene> Scenes::settings;
std::shared_ptr<Scene> Scenes::win;
std::shared_ptr<Scene> Scenes::gameover;
int Scenes::finalScore = 0;
float Scenes::timeLeftAtFinish = 0.f;
float Scenes::screenTimer = 0.f;

// Instantiate the key bind manager here, note that a reference is used because
// otherwise a copy of the object would be created/would not compile
KeyBindManager &settingsKeyBind = KeyBindManager::get_instance();

void MenuScene::update(const float &dt) {
  // Responds to user key presses that match type "Space" and passes float &dt.
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space)) {
    gs::set_active_scene(Scenes::level);
    // Pressing K opens keyboard settings
  } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::K)) {
    gs::set_active_scene(Scenes::settings);
  }
  Scene::update(dt);
}

void MenuScene::handleEvent(const sf::Event &event) {
  if (event.type == sf::Event::KeyPressed) {
    if (event.key.code == sf::Keyboard::Escape) {
      Renderer::get_window().close();
    }
  }
}

void MenuScene::render() {
  //
  Renderer::queue(&_text);
  Scene::render();
}

void SettingsScene::update(const float &dt) { Scene::update(dt); }

void SettingsScene::handleEvent(const sf::Event &event) {
  if (event.type == sf::Event::KeyPressed) {
    // Check if we're waiting for a new key press
    if (waitingForKey) {
      std::string action;
      switch (selectedIndex) {
      case 0:
        action = "MoveLeft";
        break;
      case 1:
        action = "MoveRight";
        break;
      case 2:
        action = "Jump";
        break;
      }
      settingsKeyBind.setBinding(action, event.key.code);
      keyTexts[selectedIndex].setString(
          settingsKeyBind.getKeyName(event.key.code));
      settingsKeyBind.writeToFile(settingsKeyBind.filepath);
      waitingForKey = false;
      return;
    }

    if (event.key.code == sf::Keyboard::Down) {
      menuItems[selectedIndex].setFillColor(sf::Color::White);
      selectedIndex++;
      if (selectedIndex >= menuItems.size()) {
        selectedIndex = 0;
      }
      menuItems[selectedIndex].setFillColor(sf::Color::Yellow);
    } else if (event.key.code == sf::Keyboard::Up) {
      menuItems[selectedIndex].setFillColor(sf::Color::White);
      selectedIndex--;
      if (selectedIndex < 0) {
        selectedIndex = menuItems.size() - 1;
      }
      menuItems[selectedIndex].setFillColor(sf::Color::Yellow);
    } else if (event.key.code == sf::Keyboard::Escape) {
      gs::set_active_scene(Scenes::menu);
    } else if (event.key.code == sf::Keyboard::Enter) {
      waitingForKey = true;
      keyTexts[selectedIndex].setString("Press a key...");
    }
  }
}

void SettingsScene::render() {
  // Draw the heading
  Renderer::queue(&_settingsText);
  // Draw each menu option
  for (int i = 0; i < menuItems.size(); i++) {
    Renderer::queue(&menuItems[i]);
    Renderer::queue(&keyTexts[i]);
  }
  // Render the rest of the scene
  Scene::render();
}

void MenuScene::load() {
  //
  _font.loadFromFile("resources/fonts/PixelGameFont.ttf");
  _text.setFont(_font);
  _text.setCharacterSize(60);
  _text.setString(
      "Welcome to Koal the Kat!\n\nPress Space to start\n\nPress Esc "
      "to close\n\nPress K to change Keyboard settings");
}

void SettingsScene::load() {
  // Load the font
  _settingsFont.loadFromFile("resources/fonts/PixelGameFont.ttf");
  // Set up the heading
  _settingsText.setFont(_settingsFont);
  _settingsText.setCharacterSize(50);
  _settingsText.setString("Press Enter to change a key:\n");
  _settingsText.setPosition(100.f, 40.f);
  // Load keyboard bindings
  settingsKeyBind.loadFromFile(settingsKeyBind.filepath);
  // Menu options
  std::vector<std::string> options = {"MoveLeft", "MoveRight", "Jump"};
  // Clear the existing menu items
  menuItems.clear();
  // Clear any key text on screen
  keyTexts.clear();
  // Start with the first option selected
  selectedIndex = 0;
  // The check for whether a key is being pressed
  waitingForKey = false;
  // Create each menu item
  for (int i = 0; i < options.size(); i++) {
    sf::Text option;
    option.setFont(_settingsFont);
    option.setString(options[i]);
    option.setCharacterSize(40);
    option.setPosition(250.f, 150.f + i * 70.f);
    if (i == 0) {
      option.setFillColor(sf::Color::Yellow);
    } else {
      option.setFillColor(sf::Color::White);
    }
    menuItems.push_back(option);

    sf::Text key;
    key.setFont(_settingsFont);
    key.setCharacterSize(35);
    key.setPosition(550.f, 150.f + i * 70.f);
    key.setString(
        settingsKeyBind.getKeyName(settingsKeyBind.getBinding(options[i])));
    keyTexts.push_back(key);
  }
}

void SettingsScene::unload() { Scene::unload(); }

void MenuScene::unload() {};

void LevelScene::load() {
  // Set up the on-screen timer (top-left, above the level area)
  _hubFont.loadFromFile("resources/fonts/PixelGameFont.ttf");
  _hubText.setFont(_hubFont);
  _hubText.setCharacterSize(40);
  _hubText.setPosition(60.f, 30.f);
  _startRun();
}

void LevelScene::_startRun() {
  _level_index = 0;
  _timeLeft = param::level_time;
  _hitCooldown = 0.f;
  _load_level(levels[_level_index]);
}

void LevelScene::_load_level(const std::string &file_path) {

  if (_player) {
    unload();
  }

  ls::load_level(file_path, param::tile_size);
  _player = make_entity();
  _player->set_position(ls::get_start_position());

  constexpr float rat_scale = 2.5f;
  constexpr float rat_frame_h = 32.f;
  constexpr float rat_origin_y = 22.f;
  const float rat_feet_offset = (rat_frame_h - rat_origin_y) * rat_scale;

  // Finds all enemy markers in the level
  for (const auto &group : ls::get_groups(ls::ENEMY)) {
    if (group.empty())
      continue;
    const sf::Vector2i spawn = group.front();

    int ground_y = spawn.y;
    while (ground_y < ls::get_height() &&
           ls::get_tile({spawn.x, ground_y}) != ls::WALL) {
      ground_y++;
    }

    if (ground_y >= ls::get_height()) {
      std::cout << "No platform below enemy marker at " << spawn.x << ","
                << spawn.y << std::endl;
      continue;
    }
    // This part creates the enemies according to pre-set positions
    auto enemy = make_entity();
    sf::Vector2f pos = ls::get_tile_position({spawn.x, ground_y});
    pos.x += param::tile_size / 2.f;
    pos.y -= rat_feet_offset;
    enemy->set_position(pos);
    _enemies.push_back(enemy);
  }

  // Initialises the player/cat texture pointer
  static std::shared_ptr<sf::Texture> playerTexture =
      std::make_shared<sf::Texture>();
  // Check whether the texture has already loaded.
  if (playerTexture->getSize().x == 0) {
    if (!playerTexture->loadFromFile("resources/textures/Cat-sheet.png")) {
      std::cout << "Failed to load player texture!" << std::endl;
    }
  }
  // Initialise the rat texture pointer
  static std::shared_ptr<sf::Texture> ratTexture =
      std::make_shared<sf::Texture>();
  // Check whether the texture has already loaded.
  if (ratTexture->getSize().x == 0) {
    if (!ratTexture->loadFromFile("resources/textures/Rat-Blonde-Walk.png")) {
      std::cout << "Failed to load rat texture!" << std::endl;
    }
  }
  // Adds the sprites
  std::shared_ptr<SpriteComponent> playerSprite =
      _player->add_component<SpriteComponent>();

  playerSprite->set_texure(playerTexture);
  playerSprite->setFrameSize(48, 48);

  playerSprite->setIdleAnimation(2, 12, 0.15f);
  playerSprite->setMovingAnimation(3, 15, 0.08f);

  // Centre the sprite around the player's position.
  playerSprite->get_sprite().setOrigin(24.f, 38.f);

  // Scale the player/cat sprite to match the player's physics size
  playerSprite->get_sprite().setScale(2.5f, 2.5f);

  for (const auto &enemy : _enemies) {
    auto enemySprite = enemy->add_component<SpriteComponent>();

    // Sets the rat texture and tells the sprite its frames are 32x32
    enemySprite->set_texure(ratTexture);
    enemySprite->setFrameSize(32, 32);

    // Walking animation (fill in from the rat sheet, see below)
    enemySprite->setMovingAnimation(0, 4, 0.12f);

    // Centre the sprite around the enemy's position.
    enemySprite->get_sprite().setOrigin(16.f, 22.f);

    // Scale the enemy sprite the same way as the player
    enemySprite->get_sprite().setScale(2.5f, 2.5f);
    enemy->add_component<EnemyAIComponent>(rat_feet_offset);
  }

  //
  std::shared_ptr<PlayerPhysicsComponent> cmp =
      _player->add_component<PlayerPhysicsComponent>(
          sf::Vector2f(param::player_size[0], param::player_size[1]));

  // Creates a capsule shape that prevents "sticking" when jumping onto it
  cmp->create_capsule_shape(
      sf::Vector2f(param::player_size[0], param::player_size[1]),
      param::player_weight, param::player_friction, param::player_restitution);

  // Gets the wall items that are grouped together, of type WALL
  std::vector<std::vector<sf::Vector2i>> wall_groups = ls::get_groups(ls::WALL);

  //
  for (const std::vector<sf::Vector2i> &walls : wall_groups) {
    _walls.push_back(make_entity());
    _walls.back()->add_component<PlatformComponent>(walls);
  }
}

void LevelScene::update(const float &dt) {
  Scene::update(dt);
  _entities.update(dt);

  _timeLeft -= dt;
  if (_hitCooldown > 0.f) {
    _hitCooldown -= dt;
  }

  if (_hitCooldown <= 0.f) {
    const sf::Vector2f pp = _player->get_position();
    for (const auto &enemy : _enemies) {
      const sf::Vector2f ep = enemy->get_position();
      if (std::abs(pp.x - ep.x) < param::hit_range_x &&
          std::abs(pp.y - ep.y) < param::hit_range_y) {
        _timeLeft -= param::hit_penalty;
        _hitCooldown = param::hit_cooldown;
        break; // one hit per frame is enough
      }
    }
  }

  if (_timeLeft <= 0.f) {
    Scenes::finalScore = 0;
    Scenes::timeLeftAtFinish = 0.f;
    Scenes::screenTimer = 0.f;
    _startRun(); // reset now so the next run starts fresh
    gs::set_active_scene(Scenes::gameover);
    return;
  }

  _hubText.setString("Time: " +
                     std::to_string(static_cast<int>(std::ceil(_timeLeft))));
  _hubText.setFillColor(_timeLeft < 10.f ? sf::Color::Red : sf::Color::White);

  if (ls::get_tile_at(_player->get_position()) == ls::END) {
    if (_level_index == num_levels - 1) {
      Scenes::finalScore =
          static_cast<int>(_timeLeft * param::score_per_second);
      Scenes::timeLeftAtFinish = _timeLeft;
      Scenes::screenTimer = 0.f;
      gs::set_active_scene(Scenes::win);
    } else {
      _level_index++;
      _load_level(levels[_level_index]);
    }
  }
}

// This renders the scene and entities
void LevelScene::render() {
  ls::render(Renderer::get_window());
  Renderer::queue(&_hubText);
  Scene::render();
}

/*Added event handling here so that if in game and Esc is pressed, then it
 * takes you right back to the loading menu (Scenes::menu). If from there you
 * press Esc, you exit the game
 */
void LevelScene::handleEvent(const sf::Event &event) {
  if (event.type == sf::Event::KeyPressed) {
    if (event.key.code == sf::Keyboard::Escape) {
      gs::set_active_scene(Scenes::menu);
    }
  }
}

void LevelScene::unload() {
  // Unload level geometry and clean up the player.
  Scene::unload();
  _player.reset();
  _walls.clear();
  _enemies.clear();
}

void Winscene::load() {
  _winFont.loadFromFile("resources/fonts/PixelGameFont.ttf");
  _winText.setFont(_winFont);
  _winText.setCharacterSize(60);
  _winText.setPosition(500.f, 250.f);
}

void Winscene::update(const float &dt) {
  _winText.setString(
      "YOU WIN!\n\nTime left: " +
      std::to_string(static_cast<int>(Scenes::timeLeftAtFinish)) +
      "s\nScore: " + std::to_string(Scenes::finalScore) +
      "\n\nReturning to the menu...");
  Scenes::screenTimer += dt;
  if (Scenes::screenTimer >= param::end_screen_time) {
    gs::set_active_scene(Scenes::menu);
  }
  Scene::update(dt);
}

void Winscene::render() {
  Renderer::queue(&_winText);
  Scene::render();
}

void Winscene::unload() { Scene::unload(); }

void GameOverScene::load() {
  _gameOverFont.loadFromFile("resources/fonts/PixelGameFont.ttf");
  _gameOverText.setFont(_gameOverFont);
  _gameOverText.setCharacterSize(60);
  _gameOverText.setPosition(500.f, 250.f);
  _gameOverText.setString(
      "GAME OVER\n\nYou ran out of time!\n\nReturning to the menu...");
}

void GameOverScene::update(const float &dt) {
  Scenes::screenTimer += dt;
  if (Scenes::screenTimer >= param::end_screen_time) {
    gs::set_active_scene(Scenes::menu);
  }
  Scene::update(dt);
}

void GameOverScene::render() {
  Renderer::queue(&_gameOverText);
  Scene::render();
}

void GameOverScene::unload() { Scene::unload(); }