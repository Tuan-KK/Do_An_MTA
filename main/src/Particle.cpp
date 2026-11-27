#include "Particle.hpp"
#include <cstdint>
#include <random>
#include <cmath>
#include <algorithm>

namespace {
std::mt19937& rng() {
    static std::mt19937 gen(std::random_device{}());
    return gen;
}
float frand(float a, float b) {
    std::uniform_real_distribution<float> d(a, b);
    return d(rng());
}
}

void ParticleSystem::burst(sf::Vector2f pos, int count, float speed, float size, float life) {
    for (int i = 0; i < count; ++i) {
        float a = frand(0.f, 6.2831853f);
        float s = frand(speed * .35f, speed);
        Particle p;
        p.pos = pos;
        p.vel = {std::cos(a) * s, std::sin(a) * s};
        p.life = p.maxLife = frand(life * .55f, life);
        p.size = frand(size * .5f, size);
        particles.push_back(p);
    }
}

void ParticleSystem::update(float dt) {
    for (auto& p : particles) {
        p.pos += p.vel * dt;
        p.vel *= std::pow(0.04f, dt);
        p.life -= dt;
    }

    particles.erase(
        std::remove_if(particles.begin(), particles.end(),
            [](const Particle& p) { return p.life <= 0.f; }),
        particles.end());
}

void ParticleSystem::draw(sf::RenderTarget& target) const {
    for (const auto& p : particles) {
        float alpha = std::clamp(p.life / p.maxLife, 0.f, 1.f);
        std::uint8_t a = static_cast<std::uint8_t>(255.f * alpha);

        sf::CircleShape c(p.size);
        c.setOrigin({p.size, p.size});
        c.setPosition(p.pos);
        c.setFillColor(sf::Color(235, 235, 235, a));
        target.draw(c);
    }
}
