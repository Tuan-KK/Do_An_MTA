#include "Player.hpp"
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

Player::Player(sf::Vector2f start) : pos(start) {}

void Player::reset(sf::Vector2f start) {
    pos = start;
    health = 100;
    hitFlash = 0.f;
}

void Player::damage(int amount) {
    health = std::max(0, health - amount);
    hitFlash = 0.12f;
}

void Player::update(float dt, const sf::RenderWindow& window) {
    sf::Vector2f move{0.f, 0.f};

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::W)) move.y -= 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::S)) move.y += 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::A)) move.x -= 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::D)) move.x += 1.f;

    move = normalize(move);
    pos += move * speed * dt;

    const auto size = window.getSize();
    pos.x = std::clamp(pos.x, 24.f, static_cast<float>(size.x) - 24.f);
    pos.y = std::clamp(pos.y, 70.f, static_cast<float>(size.y) - 24.f);

    const sf::Vector2i mouse = sf::Mouse::getPosition(window);
    sf::Vector2f target{static_cast<float>(mouse.x), static_cast<float>(mouse.y)};
    aim = normalize(target - pos);

    hitFlash = std::max(0.f, hitFlash - dt);
}

void Player::draw(sf::RenderTarget& target) const {
    const float r = radius();

    sf::CircleShape glow(r + 7.f);
    glow.setOrigin({r + 7.f, r + 7.f});
    glow.setPosition(pos);
    glow.setFillColor(sf::Color(220, 220, 220, 28));
    target.draw(glow);

    sf::CircleShape body(r);
    body.setOrigin({r, r});
    body.setPosition(pos);
    body.setFillColor(hitFlash > 0.f ? sf::Color(255, 255, 255) : sf::Color(205, 205, 205));
    body.setOutlineThickness(2.f);
    body.setOutlineColor(sf::Color(30, 30, 30));
    target.draw(body);

    sf::CircleShape core(5.f);
    core.setOrigin({5.f, 5.f});
    core.setPosition(pos + aim * 8.f);
    core.setFillColor(sf::Color(25, 25, 25));
    target.draw(core);

    sf::RectangleShape gun({25.f, 4.f});
    gun.setOrigin({0.f, 2.f});
    gun.setPosition(pos + aim * 9.f);
    gun.setRotation(sf::radians(std::atan2(aim.y, aim.x)));
    gun.setFillColor(sf::Color(245, 245, 245));
    target.draw(gun);
}
