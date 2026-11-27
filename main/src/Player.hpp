#pragma once
#include <SFML/Graphics.hpp>

class Player {
public:
    explicit Player(sf::Vector2f start);

    void update(float dt, const sf::RenderWindow& window);
    void draw(sf::RenderTarget& target) const;

    sf::Vector2f position() const { return pos; }
    float radius() const { return 15.f; }

    int hp() const { return health; }
    bool alive() const { return health > 0; }

    void damage(int amount);
    void reset(sf::Vector2f start);

private:
    sf::Vector2f pos;
    sf::Vector2f aim{1.f, 0.f};
    float speed{330.f};
    int health{100};
    float hitFlash{0.f};
};
