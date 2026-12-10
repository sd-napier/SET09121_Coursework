#include "graphics_cmps.hpp"
#include "engine/renderer.hpp"
#include <cmath>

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
  _applyTextureRect();
}

// This part applies textures to the rectangles consisting of the sprite shapes
void SpriteComponent::_applyTextureRect() {
  _sprite->setTextureRect(sf::IntRect(_currentFrame * _framewidth,
                                      _animationRow * _frameheight, _framewidth,
                                      _frameheight));
}

// Sets the sizes of the sprites
void SpriteComponent::setFrameSize(int w, int h) {
  _framewidth = w;
  _frameheight = h;
  _applyTextureRect();
}

void SpriteComponent::set_animation(int row, int frameCount, float speed) {

  if (row == _animationRow && frameCount == _frameCount &&
      speed == _animationSpeed) {
    return; // Stops the same animation from being reapplied and making
            // animations look frozen
  }

  _animationRow = row;
  _frameCount = frameCount;
  _animationSpeed = speed;
  _currentFrame = 0;
  _animationTimer = 0.f;
  _applyTextureRect();
}

// Stores the idle animation for the sprite
void SpriteComponent::setIdleAnimation(int row, int frameCount, float speed) {
  _idleAnimation = {row, frameCount, speed, true};
  if (!_isMoving) {
    set_animation(row, frameCount, speed);
  }
}

// Stores the moving animation for the sprite
void SpriteComponent::setMovingAnimation(int row, int frameCount, float speed) {
  _movingAnimation = {row, frameCount, speed, true};
  if (_isMoving) {
    set_animation(row, frameCount, speed);
  }
}

// Changes between idle and moving animations and is called from update when
// the player is moving or idle
void SpriteComponent::set_moving(bool moving) {
  _isMoving = moving;
  // creates a read only reference to the correct abimation based on if the
  // player is moving or idle
  const Animation &anim = moving ? _movingAnimation : _idleAnimation;
  if (anim.valid) {
    set_animation(anim.row, anim.frames, anim.speed);
  } else if (!moving && _movingAnimation.valid) {
    set_animation(_movingAnimation.row, 1, _movingAnimation.speed);
  }
}

// Sets the direction the player is facing and is called from update when
// the player is moving right
void SpriteComponent::setFacingRight(bool right) { _faceRight = right; }

// Turns on and off the automatic detection of the players facing direction.
void SpriteComponent::setAutoDetect(bool enable) { _autoDetect = enable; }

sf::Sprite &SpriteComponent::get_sprite() const { return *_sprite; }

SpriteComponent::SpriteComponent(Entity *p)
    : Component(p), _sprite(std::make_shared<sf::Sprite>()) {}

void SpriteComponent::update(const float &dt) {
  const sf::Vector2f pos = _parent->get_position();

  // Checks to see if the player is facing the right way
  if (_autoDetect) {
    if (_firstUpdate) {
      _lastPosition = pos;
      _firstUpdate = false;
      // Start in the idle state
      set_moving(false);
    }

    const float dx = pos.x - _lastPosition.x;
    const float dy = pos.y - _lastPosition.y; // vertical movement (jumping)
    _lastPosition = pos;

    // Only moving sideways changes which way the cat faces
    if (std::abs(dx) > 0.3f) {
      _faceRight = dx > 0.f;
    }

    // Moving sideways or jumping counts as moving
    // so the run animation plays while in the air
    const bool moving = std::abs(dx) > 0.3f || std::abs(dy) > 0.3f;

    if (moving) {
      _idleTimer = 0.f;
      if (!_isMoving)
        set_moving(true);
    } else {
      // Only go idle after being still for 0.1 seconds
      _idleTimer += dt;
      if (_isMoving && _idleTimer > 0.1f)
        set_moving(false);
    }
  }

  // Flip to face left or right worked out with previous position and current
  // position
  sf::Vector2f scale = _sprite->getScale();
  scale.x = std::abs(scale.x) * (_faceRight ? 1.f : -1.f);
  _sprite->setScale(scale);

  _sprite->setRotation(_parent->get_rotation());

  // Updates the animation to the next frame
  if (_frameCount > 1) {
    _animationTimer += dt;
    if (_animationTimer >= _animationSpeed) {
      _animationTimer -= _animationSpeed;
      _currentFrame = (_currentFrame + 1) % _frameCount;
      _applyTextureRect();
    }
  }
}

// This renders the sprite
void SpriteComponent::render() {
  _sprite->setPosition(_parent->get_position());
  Renderer::queue(_sprite.get());
}
