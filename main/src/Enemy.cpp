#include "Enemy.hpp"
#include <cmath>
#include <algorithm>

namespace {
float length(sf::Vector2f v) {
    return std::sqrt(v.x * v.x + v.y * v.y);
}
sf::Vector2f normalize(sf::Vector2f v) {
    float l = length(v);
    return l > 0.001f ? v / l : sf::Vector2f{0.f, 0.f};
}
}

Enemy::Enemy(sf::Vector2f start, EnemyType t, int wave)
    : pos(start), type(t) {
    phase = static_cast<float>((static_cast<int>(start.x) + static_cast<int>(start.y)) % 100) * 0.1f;

    switch (type) {
        case EnemyType::Chaser:
            maxHealth = health = 28 + wave * 3;
            speed = 85.f + wave * 2.5f;
            break;
        case EnemyType::Dasher:
            maxHealth = health = 20 + wave * 2;
            speed = 125.f + wave * 3.f;
            break;
        case EnemyType::Tank:
            maxHealth = health = 85 + wave * 8;
            speed = 48.f + wave * 1.5f;
            break;
    }
}

float Enemy::radius() const {
    switch (type) {
        case EnemyType::Chaser: return 13.f;
        case EnemyType::Dasher: return 10.f;
        case EnemyType::Tank: return 20.f;
    }
    return 13.f;
}

int Enemy::damage() const {
    switch (type) {
        case EnemyType::Chaser: return 8;
        case EnemyType::Dasher: return 13;
        case EnemyType::Tank: return 20;
    }
    return 8;
}

int Enemy::score() const {
    switch (type) {
        case EnemyType::Chaser: return 10;
        case EnemyType::Dasher: return 18;
        case EnemyType::Tank: return 45;
    }
    return 10;
}

bool Enemy::canHitPlayer() const {
    return hitCooldown <= 0.f;
}

void Enemy::hit(int amount) {
    health = std::max(0, health - amount);
    flash = 0.07f;
}

void Enemy::update(float dt, sf::Vector2f playerPos) {
    hitCooldown = std::max(0.f, hitCooldown - dt);
    flash = std::max(0.f, flash - dt);

    sf::Vector2f toPlayer = playerPos - pos;
    dir = normalize(toPlayer);

    if (type == EnemyType::Dasher) {
        const float wobble = std::sin(phase + playerPos.x * 0.002f) * 0.55f;
        sf::Vector2f side{-dir.y, dir.x};
        dir = normalize(dir + side * wobble);
    }

    pos += dir * speed * dt;
    phase += dt * (type == EnemyType::Dasher ? 7.f : 2.f);

    if (length(toPlayer) < radius() + 16.f && hitCooldown <= 0.f)
        hitCooldown = 0.65f;
}

void Enemy::draw(sf::RenderTarget& target) const {
    const float r = radius();

    sf::CircleShape aura(r + 6.f);
    aura.setOrigin({r + 6.f, r + 6.f});
    aura.setPosition(pos);
    aura.setFillColor(sf::Color(255, 255, 255, 12));
    target.draw(aura);

    sf::Color fill = flash > 0.f ? sf::Color(255, 255, 255) : sf::Color(70, 70, 70);

    if (type == EnemyType::Chaser) {
        sf::CircleShape body(r);
        body.setOrigin({r, r});
        body.setPosition(pos);
        body.setFillColor(fill);
        body.setOutlineThickness(2.f);
        body.setOutlineColor(sf::Color(210, 210, 210));
        target.draw(body);

        sf::CircleShape eye(3.f);
        eye.setOrigin({3.f, 3.f});
        eye.setPosition(pos + dir * 6.f);
        eye.setFillColor(sf::Color(245, 245, 245));
        target.draw(eye);
    }
    else if (type == EnemyType::Dasher) {
        sf::ConvexShape body(4);
        body.setPoint(0, {-r, 0.f});
        body.setPoint(1, {0.f, -r});
        body.setPoint(2, {r, 0.f});
        body.setPoint(3, {0.f, r});
        body.setPosition(pos);
        body.setFillColor(fill);
        body.setOutlineThickness(2.f);
        body.setOutlineColor(sf::Color(220, 220, 220));
        target.draw(body);
    }
    else {
        sf::RectangleShape body({r * 1.7f, r * 1.7f});
        body.setOrigin({r * .85f, r * .85f});
        body.setPosition(pos);
        body.setFillColor(fill);
        body.setOutlineThickness(3.f);
        body.setOutlineColor(sf::Color(225, 225, 225));
        target.draw(body);

        sf::RectangleShape core({7.f, 7.f});
        core.setOrigin({3.5f, 3.5f});
        core.setPosition(pos);
        core.setFillColor(sf::Color(230, 230, 230));
        target.draw(core);
    }

    const float barW = r * 2.f;
    sf::RectangleShape bg({barW, 3.f});
    bg.setOrigin({barW / 2.f, 1.5f});
    bg.setPosition(pos + sf::Vector2f{0.f, -r - 7.f});
    bg.setFillColor(sf::Color(30, 30, 30));
    target.draw(bg);

    sf::RectangleShape hp({barW * static_cast<float>(health) / maxHealth, 3.f});
    hp.setPosition({pos.x - barW / 2.f, pos.y - r - 8.5f});
    hp.setFillColor(sf::Color(235, 235, 235));
    target.draw(hp);
}
