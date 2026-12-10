#include "game_system.hpp"
#include "physics.hpp"
#include "renderer.hpp"
#include <SFML/Audio/Music.hpp>
#include <iostream>

std::shared_ptr<Scene> GameSystem::_active_scene;
bool GameSystem::_physics_enabled;
// Added unique pointer for music playing to prevent segmentation fault
std::unique_ptr<sf::Music> GameSystem::_game_music = nullptr;
/*

*/
void GameSystem::start(unsigned int width, unsigned int height,
                       const std::string &name, const float &time_step,
                       bool physics_enabled) {
  _physics_enabled = physics_enabled;
  sf::RenderWindow window(sf::VideoMode({width, height}), name);

  // Added this code to try get around the game border not being correctly drawn
  sf::View gameView(sf::FloatRect(0.f, 0.f, static_cast<float>(width),
                                  static_cast<float>(height)));

  window.setView(gameView);
  Renderer::initialise(window);
  _init();
  sf::Event event;
  _game_music = std::make_unique<sf::Music>();
  // This section loads the audio/game audio, loops it until the game closes
  if (!_game_music->openFromFile("resources/audio/Battle.ogg")) {
    std::cout << "Issue with audio loading" << std::endl;
  } else {
    _game_music->setVolume(50.f);
    _game_music->play();
    _game_music->setLoop(true);
  }
  while (window.isOpen()) {
    static sf::Clock clock;
    float dt = clock.restart().asSeconds();
    while (window.pollEvent(event)) {
      if (event.type == sf::Event::Closed) {
        window.close();
        _game_music->stop();
        clean();
        return;
      }
      // Pass the event to the active scene, needed for keyboard settings menu
      _active_scene->handleEvent(event);
    }

    window.clear();
    _update(dt);
    _render();
    sf::sleep(sf::seconds(time_step));
    // Wait for Vsync
    window.display();
  }
  // Stops audio upon end of game loop
  window.close();
  clean();
}

void GameSystem::set_active_scene(const std::shared_ptr<Scene> &act_sc) {
  _active_scene = act_sc;
}

void GameSystem::_init() {}

void GameSystem::clean() { _active_scene->unload(); }

void GameSystem::_update(const float &dt) {
  _active_scene->update(dt);
  if (_physics_enabled)
    Physics::update(Physics::time_step);
  Renderer::update(dt);
}

void GameSystem::_render() {
  _active_scene->render();
  Renderer::render();
}

void Scene::update(const float &dt) {
  for (std::shared_ptr<Entity> &ent : _entities.list) {
    ent->update(dt);
  }
}

void Scene::render() {
  for (std::shared_ptr<Entity> &ent : _entities.list) {
    ent->render();
  }
}

void Scene::unload() { _entities.list.clear(); }

const std::shared_ptr<Entity> &Scene::make_entity() {
  //
  std::shared_ptr<Entity> entity = std::make_shared<Entity>();
  _entities.list.push_back(entity);
  return _entities.list.back();
}