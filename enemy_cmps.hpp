#pragma once
#include "engine/ecm.hpp"

/*
    Enemy AI Component
    Basic patrol behavior for the enemy rats.
    The rats will walk in one direction until they reach the edge of 
    the platform, then they will turn around and walk in the opposite direction.
*/


class EnemyAIComponent : public Component {
    protected:
        float _speed;
        float _feetOffset; // The distance from the center of the enemy to the edge of the bottom of the sprite.
        float _bodyOffset; // The distance from the center of the enemy to the edge of the side of the sprite.
        int _direction = 1; // 1 for right, -1 for left
        bool _groundAhead(int dir) const; // Is there ground ahead of the enemy


    public:
        EnemyAIComponent() = delete;
        explicit EnemyAIComponent(Entity *p, float feetOffset, float speed = 60.f, float bodyOffset = 14.f);

    void update(const float &dt) override;

    void render() override {}
};