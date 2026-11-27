#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

struct Particle {
    sf::Vector2f pos;
    sf::Vector2f vel;
    float life;
    float maxLife;
    float size;
};

class ParticleSystem {
public:
    void burst(sf::Vector2f pos, int count, float speed, float size, float life);
    void update(float dt);
    void draw(sf::RenderTarget& target) const;

private:
    std::vector<Particle> particles;
};
