#include "graphics_cmps.hpp"
#include "engine/renderer.hpp"
#include "game_parameters.hpp"

void ShapeComponent::update(const float &dt) {
  _shape->setPosition(_parent->get_position());
}

void ShapeComponent::render() { Renderer::queue(_shape.get()); }

sf::Shape &ShapeComponent::get_shape() const { return *_shape; }

ShapeComponent::ShapeComponent(Entity *p)
    : Component(p), _shape(std::make_shared<sf::CircleShape>()) {}

void SpriteComponent::set_texure(std::shared_ptr<sf::Texture> tex) {
  //
  _texture = tex;
  _sprite->setTexture(*_texture);
}

void SpriteComponent::set_animation(int row, int frameCount, float speed) {
  _animationRow = row;
  _frameCount = frameCount;
  _animationSpeed = speed;
  _currentFrame = 0;
  _animationTimer = 0.f;
  _sprite->setTextureRect(sf::IntRect(0, row * 48, 48, 48));
}

void SpriteComponent::set_moving(bool moving) { _isMoving = moving; }

sf::Sprite &SpriteComponent::get_sprite() const { return *_sprite; }

SpriteComponent::SpriteComponent(Entity *p)
    : Component(p), _sprite(std::make_shared<sf::Sprite>()) {}

void SpriteComponent::update(const float &dt) {
  _sprite->setPosition(_parent->get_position());
  _sprite->setRotation((_parent->get_rotation()) / M_PI * 180.f);
  // Animate sprite if animation is enabled
  if (_frameCount > 1) {
    _animationTimer += dt;
    if (_animationTimer >= _animationSpeed) {
      _animationTimer -= _animationSpeed;
      _currentFrame = (_currentFrame + 1) % _frameCount;
      _sprite->setTextureRect(
          sf::IntRect(_currentFrame * 48, _animationRow * 48, 48, 48));
    }
  }
}

void SpriteComponent::render() { Renderer::queue(_sprite.get()); }