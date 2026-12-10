#include "enemy_cmps.hpp"
#include "level_system.hpp"

using ls = LevelSystem;

EnemyAIComponent::EnemyAIComponent(Entity *p, float feetOffset, float speed,
                                   float bodyOffset)
    : Component(p), _speed(speed), _feetOffset(feetOffset),
      _bodyOffset(bodyOffset) {}

// checks a location slightly infront of the rat to see if there is a platform
// there.
bool EnemyAIComponent::_groundAhead(int dir) const {
  const sf::Vector2f pos = _parent->get_position();
  const sf::Vector2f point(pos.x + dir * _bodyOffset,
                           pos.y + _feetOffset + 4.f);
  return ls::get_tile_at(point) == ls::WALL;
}

// This part changes enemy direction if there is no ground ahead on the ledge
void EnemyAIComponent::update(const float &dt) {
  if (!_groundAhead(_direction)) {
    _direction *= -1;
    if (!_groundAhead(_direction)) {
      return;
    } // if there is no ground on either side don't move.
  }

  // This part sets the position
  sf::Vector2f pos = _parent->get_position();
  pos.x += _direction * _speed * dt;
  _parent->set_position(pos);
}
