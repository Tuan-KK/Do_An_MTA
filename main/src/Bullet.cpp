#include "Bullet.hpp"

Bullet::Bullet(sf::Vector2f start, sf::Vector2f direction)
    : pos(start), vel(direction * 900.f) {}

void Bullet::update(float dt) {
    pos += vel * dt;
    life -= dt;
}

void Bullet::draw(sf::RenderTarget& target) const {
    sf::CircleShape c(radius());
    c.setOrigin({radius(), radius()});
    c.setPosition(pos);
    c.setFillColor(sf::Color(245, 245, 245));
    target.draw(c);
}
