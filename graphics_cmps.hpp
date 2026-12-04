#pragma once
#include "engine/ecm.hpp"
#include <SFML/Graphics.hpp>

/*

*/
class ShapeComponent : public Component {
public:
  ShapeComponent() = delete;
  explicit ShapeComponent(Entity *const p);

  void update(const float &dt) override;
  void render() override;

  sf::Shape &get_shape() const;

  template <typename T, typename... Targs> void set_shape(Targs... params) {
    _shape = std::make_shared<T>(params...);
  }

protected:
  std::shared_ptr<sf::Shape> _shape;
};

/*

*/
class SpriteComponent : public Component {
protected:
  std::shared_ptr<sf::Sprite> _sprite;
  std::shared_ptr<sf::Texture> _texture;
  // Animation variables
  float _animationTimer = 0.f;
  float _animationSpeed = 0.12f;
  int _currentFrame = 0;
  int _frameCount = 1;
  int _animationRow = 0;
  bool _isMoving = false;

public:
  SpriteComponent() = delete;
  explicit SpriteComponent(Entity *p);
  void update(const float &dt) override;
  void render() override;
  sf::Sprite &get_sprite() const;
  void set_texure(std::shared_ptr<sf::Texture> tex);
  void set_animation(int row, int frameCount, float speed);
  void set_moving(bool moving);
};