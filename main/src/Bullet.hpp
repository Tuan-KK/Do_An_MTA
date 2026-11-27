#pragma once
#include <SFML/Graphics.hpp>

class Bullet {
public:
    Bullet(sf::Vector2f start, sf::Vector2f direction);

    void update(float dt);
    void draw(sf::RenderTarget& target) const;

    sf::Vector2f position() const { return pos; }
    float radius() const { return 3.5f; }
    bool alive() const { return life > 0.f; }
    void consume() { life = 0.f; }

private:
    sf::Vector2f pos;
    sf::Vector2f vel;
    float life{1.0f};
};
