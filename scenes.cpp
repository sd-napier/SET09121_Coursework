#include "scenes.hpp"
#include "SFML/Window/Keyboard.hpp"
#include "game_parameters.hpp"
#include "graphics_cmps.hpp"
#include "keybindmanager.hpp"
#include "physics_cmps.hpp"
#include "renderer.hpp"
#include "tile_level_loader/level_system.hpp"
#include <iostream>
#include <memory>

using ls = LevelSystem;
using param = Parameters;
using gs = GameSystem;

std::shared_ptr<Scene> Scenes::menu;
std::shared_ptr<Scene> Scenes::level;
std::shared_ptr<Scene> Scenes::settings;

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
      case 3:
        action = "Meow";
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
  std::vector<std::string> options = {"MoveLeft", "MoveRight", "Jump", "Meow"};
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

void LevelScene::load() { _load_level(param::level_1); }

void LevelScene::_load_level(const std::string &file_path) {
  //
  ls::load_level(file_path, param::tile_size);
  _player = make_entity();
  _player->set_position(ls::get_start_position());
  // Need a collection here to hold all the enemy entities
  std::vector<std::vector<sf::Vector2i>> enemyGroups =
      ls::get_groups(ls::ENEMY);

  // Finds all enemy markers in the level
  for (const auto &group : enemyGroups) {
    if (group.empty())
      continue;
    // Creates enemies
    auto enemy = make_entity();
    // Positions each entity on the tile it's set to
    sf::Vector2i spawn = group.front();
    // Search downwards for the first wall tile
    int groundY = spawn.y;
    while (groundY < ls::get_height() &&
           ls::get_tile({spawn.x, groundY}) != ls::WALL) {
      groundY++;
    }
    if (groundY < ls::get_height()) {
      sf::Vector2f position = ls::get_tile_position({spawn.x, groundY});
      // Position the rat on top of the platform
      position.y -= 26.f;
      enemy->set_position(position);

      // sf::Vector2f pos = enemy->get_position();
    }
    // Stores the enemies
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
  // Assign the texture atlas to the sprite.
  playerSprite->set_texure(playerTexture);

  // Set the initial frame to the first idle frame.
  // Idle is row 2, and each frame is 48 x 48 pixels.
  playerSprite->get_sprite().setTextureRect(sf::IntRect(0, 2 * 48, 48, 48));

  // Centre the sprite around the player's position.
  playerSprite->get_sprite().setOrigin(24.f, 38.f);

  // Scale the player/cat sprite to match the player's physics size
  playerSprite->get_sprite().setScale(2.5f, 2.5f);

  for (const auto &enemy : _enemies) {
    auto enemySprite = enemy->add_component<SpriteComponent>();

    // Sets the rat texture
    enemySprite->set_texure(ratTexture);

    // Set the initial frame to the first idle frame.
    // Idle is row 2, and each frame is 4 of 32 x 32 pixels.
    enemySprite->get_sprite().setTextureRect(sf::IntRect(0, 0, 32, 32));

    // Centre the sprite around the enemy's position.
    enemySprite->get_sprite().setOrigin(16.f, 22.f);

    // Scale the enemy sprite the same way as above
    enemySprite->get_sprite().setScale(2.5f, 2.5f);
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

// This loads the level, unless it is the end level/level 2, then it unloads
// the level
void LevelScene::update(const float &dt) {
  //
  Scene::update(dt);
  _entities.update(dt);
  if (ls::get_tile_at(_player->get_position()) == ls::END) {
    unload();
    _load_level(param::level_2);
  }
}

// This renders the scene and entities
void LevelScene::render() {
  //
  ls::render(Renderer::get_window());
  Scene::render();
  // Test removal of code below, concerned it might duplicate rendering of
  // entities
  // _entities.render();
}

/*Added event handling here so that if in game and Esc is pressed, then it
 * takes you right back to the loading menu. If from there you press Esc, you
 * exit the game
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