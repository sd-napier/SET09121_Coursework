#pragma once
#include "engine/ecm.hpp"
#include <SFML/Graphics.hpp>
#include <memory>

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

struct Animation {
    int row = 0;
    int frames = 1;
    float speed = 0.12f;
    bool valid = false;
  };

  std::shared_ptr<sf::Sprite> _sprite;
  std::shared_ptr<sf::Texture> _texture;

  // Animation variables
  float _idleTimer = 0.f;
  float _animationTimer = 0.f;
  float _animationSpeed = 0.12f;
  int _currentFrame = 0;
  int _frameCount = 1;
  int _animationRow = 0;

  int _framewidth = 48;
  int _frameheight = 48;

  //Direction and movement variables
  bool _isMoving = false;
  bool _faceRight = true;
  bool _autoDetect = true;
  bool _firstUpdate = true;
  sf::Vector2f _lastPosition;
  Animation _idleAnimation;
  Animation _movingAnimation;

//recuts the current animation if the entity is moving or idle
  void _applyTextureRect();


public:
  SpriteComponent() = delete;
  explicit SpriteComponent(Entity *p);
  void update(const float &dt) override;
  void render() override;
  sf::Sprite &get_sprite() const;
  void set_texure(std::shared_ptr<sf::Texture> tex);


  void setFrameSize(int w, int h);
  void set_animation(int row, int frameCount, float speed);
  void setIdleAnimation(int row, int frameCount, float speed);
  void setMovingAnimation(int row, int frameCount, float speed);
  void set_moving(bool moving);
  void setFacingRight(bool right);
  
  //Automatic detection for player direction
  void setAutoDetect(bool enable);
  bool isMoving() const {
    return _isMoving;
  };

  bool isFacingRight() const {
    return _faceRight;
  };
};