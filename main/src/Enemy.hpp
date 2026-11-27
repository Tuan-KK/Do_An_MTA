#pragma once
#include <SFML/Graphics.hpp>

enum class EnemyType {
    Chaser,
    Dasher,
    Tank
};

class Enemy {
public:
    Enemy(sf::Vector2f start, EnemyType type, int wave);

    void update(float dt, sf::Vector2f playerPos);
    void draw(sf::RenderTarget& target) const;

    sf::Vector2f position() const { return pos; }
    float radius() const;
    int damage() const;
    int score() const;
    int hp() const { return health; }

    bool alive() const { return health > 0; }
    bool canHitPlayer() const;
    void markPlayerHit() { hitCooldown = 0.65f; }
    void hit(int amount);

private:
    sf::Vector2f pos;
    sf::Vector2f dir{0.f, 0.f};
    EnemyType type;
    int health;
    int maxHealth;
    float speed;
    float hitCooldown{0.f};
    float phase{0.f};
    float flash{0.f};
};
