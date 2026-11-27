#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <random>
#include "Player.hpp"
#include "Enemy.hpp"
#include "Bullet.hpp"
#include "Particle.hpp"
#include "Audio.hpp"

class Game {
public:
    Game();

    void run();

private:
    void processEvents();
    void update(float dt);
    void render();

    void spawnWave();
    void spawnEnemy();
    void shoot();
    void handleCollisions();
    void drawBackground();
    void drawUI();
    void drawNumber(int value, sf::Vector2f pos, float scale, sf::Color color);
    void drawDigit(int digit, sf::Vector2f pos, float scale, sf::Color color);

    sf::RenderWindow window;
    Player player;
    std::vector<Enemy> enemies;
    std::vector<Bullet> bullets;
    ParticleSystem particles;
    Audio audio;

    std::mt19937 rng;
    float shootCooldown{0.f};
    float waveTimer{1.5f};
    float elapsed{0.f};

    int wave{0};
    int score{0};
    int kills{0};

    bool gameOver{false};
    bool paused{false};
};
