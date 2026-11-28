#include "Game.hpp"
#include <algorithm>
#include <cmath>

float damageFlash{0.f};

namespace {
float length(sf::Vector2f v) {
    return std::sqrt(v.x * v.x + v.y * v.y);
}
sf::Vector2f normalize(sf::Vector2f v) {
    float l = length(v);
    return l > 0.001f ? v / l : sf::Vector2f{0.f, 0.f};
}
bool circleHit(sf::Vector2f a, float ar, sf::Vector2f b, float br) {
    sf::Vector2f d = a - b;
    float r = ar + br;
    return d.x * d.x + d.y * d.y <= r * r;
}
}

Game::Game()
    : window(sf::VideoMode({1280u, 720u}), "VOIDLINE"),
      player({640.f, 390.f}),
      rng(std::random_device{}()) {
    window.setFramerateLimit(144);
    window.setVerticalSyncEnabled(false);
    window.setMouseCursorVisible(true);
}

void Game::run() {
    sf::Clock clock;

    while (window.isOpen()) {
        processEvents();

        float dt = std::min(clock.restart().asSeconds(), 0.033f);
        if (!paused) update(dt);
        render();
    }
}

void Game::processEvents() {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>())
            window.close();

        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            if (key->scancode == sf::Keyboard::Scancode::Escape)
                window.close();

            if (key->scancode == sf::Keyboard::Scancode::P && !gameOver)
                paused = !paused;

            if (key->scancode == sf::Keyboard::Scancode::R && gameOver) {
                player.reset({640.f, 390.f});
                enemies.clear();
                bullets.clear();
                wave = 0;
                score = 0;
                kills = 0;
                waveTimer = 1.f;
                gameOver = false;
            }
        }
    }
}

void Game::update(float dt) {
    damageFlash = std::max(0.f, damageFlash - dt);
    elapsed += dt;
    shootCooldown = std::max(0.f, shootCooldown - dt);

    player.update(dt, window);

    if (waveTimer > 0.f) {
        waveTimer -= dt;
        if (waveTimer <= 0.f) spawnWave();
    }

    if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
        shoot();

    for (auto& b : bullets) b.update(dt);
    for (auto& e : enemies) e.update(dt, player.position());

    handleCollisions();

    particles.update(dt);

    bullets.erase(
        std::remove_if(bullets.begin(), bullets.end(),
            [](const Bullet& b) { return !b.alive(); }),
        bullets.end());

    enemies.erase(
        std::remove_if(enemies.begin(), enemies.end(),
            [](const Enemy& e) { return !e.alive(); }),
        enemies.end());

    if (enemies.empty() && waveTimer <= 0.f)
        waveTimer = 1.1f;

    if (!player.alive())
        gameOver = true;
}

void Game::spawnWave() {
    ++wave;

    const int amount = 3 + wave * 2;
    for (int i = 0; i < amount; ++i)
        spawnEnemy();
}

void Game::spawnEnemy() {
    std::uniform_real_distribution<float> side(0.f, 1.f);
    std::uniform_real_distribution<float> x(40.f, 1240.f);
    std::uniform_real_distribution<float> y(90.f, 680.f);

    sf::Vector2f p;
    int edge = static_cast<int>(side(rng) * 4.f);

    if (edge == 0) p = {35.f, y(rng)};
    else if (edge == 1) p = {1245.f, y(rng)};
    else if (edge == 2) p = {x(rng), 82.f};
    else p = {x(rng), 685.f};

    EnemyType type = EnemyType::Chaser;

    std::uniform_int_distribution<int> roll(0, 99);
    int r = roll(rng);

    if (wave >= 3 && r < 18)
        type = EnemyType::Dasher;
    if (wave >= 5 && r < 10)
        type = EnemyType::Tank;

    enemies.emplace_back(p, type, wave);
}

void Game::shoot() {
    if (shootCooldown > 0.f || gameOver) return;

    const sf::Vector2i mouse = sf::Mouse::getPosition(window);
    sf::Vector2f target{static_cast<float>(mouse.x), static_cast<float>(mouse.y)};
    sf::Vector2f dir = normalize(target - player.position());

    bullets.emplace_back(player.position() + dir * 22.f, dir);
    particles.burst(player.position() + dir * 24.f, 5, 75.f, 2.2f, .08f);

    shootCooldown = 0.105f;
    audio.shoot();
}

void Game::handleCollisions() {
    for (auto& b : bullets) {
        if (!b.alive()) continue;

        for (auto& e : enemies) {
            if (!e.alive()) continue;

            if (circleHit(b.position(), b.radius(), e.position(), e.radius())) {
                e.hit(22);
                particles.burst(b.position(), 8, 100.f, 2.5f, .16f);
                audio.hit();

                b.consume();

                if (!e.alive()) {
                    score += e.score();
                    ++kills;
                    particles.burst(e.position(), 22, 190.f, 4.f, .45f);
                    audio.explosion();
                }
                break;
            }
        }
    }

    for (auto& e : enemies) {
        if (e.alive() && circleHit(player.position(), player.radius(), e.position(), e.radius())) {
            if (e.canHitPlayer()) {
                player.damage(e.damage());
                e.markPlayerHit();

                damageFlash = 0.18f;

                sf::Vector2f knockback = normalize(player.position() - e.position());

                particles.burst(
                    player.position(),
                    22,
                    180.f,
                    4.f,
                    .35f
    );

    audio.damage();
}
        }
    }
}

void Game::drawBackground() {
    const auto size = window.getSize();

    sf::RectangleShape bg({
        static_cast<float>(size.x),
        static_cast<float>(size.y)
    });
    bg.setFillColor(sf::Color(8, 8, 10));
    window.draw(bg);

    for (int x = 0; x < static_cast<int>(size.x); x += 64) {
        sf::RectangleShape line({1.f, static_cast<float>(size.y)});
        line.setPosition({static_cast<float>(x), 0.f});
        line.setFillColor(sf::Color(18, 18, 20));
        window.draw(line);
    }

    for (int y = 64; y < static_cast<int>(size.y); y += 64) {
        sf::RectangleShape line({static_cast<float>(size.x), 1.f});
        line.setPosition({0.f, static_cast<float>(y)});
        line.setFillColor(sf::Color(18, 18, 20));
        window.draw(line);
    }

    sf::CircleShape arena(300.f);
    arena.setOrigin({300.f, 300.f});
    arena.setPosition({640.f, 395.f});
    arena.setFillColor(sf::Color(255, 255, 255, 4));
    arena.setOutlineThickness(1.f);
    arena.setOutlineColor(sf::Color(40, 40, 44));
    window.draw(arena);

    for (int i = 0; i < 8; ++i) {
        float a = elapsed * (i % 2 ? -0.15f : 0.1f) + i * .785f;
        sf::Vector2f center{640.f, 395.f};
        sf::Vector2f p = center + sf::Vector2f{std::cos(a), std::sin(a)} * 280.f;

        sf::CircleShape marker(2.f);
        marker.setOrigin({2.f, 2.f});
        marker.setPosition(p);
        marker.setFillColor(sf::Color(120, 120, 120, 100));
        window.draw(marker);
    }
}

void Game::drawDigit(int d, sf::Vector2f p, float s, sf::Color c) {
    static const int map[10][7] = {
        // a  b  c  d  e  f  g
        {1, 1, 1, 1, 1, 1, 0}, // 0
        {0, 1, 1, 0, 0, 0, 0}, // 1
        {1, 1, 0, 1, 1, 0, 1}, // 2
        {1, 1, 1, 1, 0, 0, 1}, // 3
        {0, 1, 1, 0, 0, 1, 1}, // 4
        {1, 0, 1, 1, 0, 1, 1}, // 5
        {1, 0, 1, 1, 1, 1, 1}, // 6
        {1, 1, 1, 0, 0, 0, 0}, // 7
        {1, 1, 1, 1, 1, 1, 1}, // 8
        {1, 1, 1, 1, 0, 1, 1}  // 9
    };

    if (d < 0 || d > 9)
        return;

    const float w = 20.f * s;
    const float h = 32.f * s;
    const float t = 4.f * s;

    // a, b, c, d, e, f, g
    const sf::Vector2f pos[7] = {
        {p.x + t,       p.y},
        {p.x + w,       p.y + t},
        {p.x + w,       p.y + h / 2.f},
        {p.x + t,       p.y + h - t},
        {p.x,           p.y + h / 2.f},
        {p.x,           p.y + t},
        {p.x + t,       p.y + h / 2.f - t / 2.f}
    };

    const sf::Vector2f size[7] = {
        {w - 2.f * t, t},          // a
        {t, h / 2.f - t},          // b
        {t, h / 2.f - t},          // c
        {w - 2.f * t, t},          // d
        {t, h / 2.f - t},          // e
        {t, h / 2.f - t},          // f
        {w - 2.f * t, t}           // g
    };

    for (int i = 0; i < 7; ++i) {
        if (!map[d][i])
            continue;

        sf::RectangleShape segment(size[i]);
        segment.setPosition(pos[i]);
        segment.setFillColor(c);
        window.draw(segment);
    }
}

void Game::drawNumber(int value, sf::Vector2f p, float scale, sf::Color c) {
    if (value == 0) {
        drawDigit(0, p, scale, c);
        return;
    }

    std::string s = std::to_string(std::max(0, value));
    float x = p.x;
    for (char ch : s) {
        drawDigit(ch - '0', {x, p.y}, scale, c);
        x += 28.f * scale;
    }
}

void Game::drawUI() {
    const auto size = window.getSize();

    sf::RectangleShape top({static_cast<float>(size.x), 54.f});
    top.setFillColor(sf::Color(5, 5, 7, 235));
    window.draw(top);

    sf::RectangleShape hpBg({220.f, 12.f});
    hpBg.setPosition({24.f, 22.f});
    hpBg.setFillColor(sf::Color(35, 35, 38));
    window.draw(hpBg);

    sf::RectangleShape hp({
        220.f * player.hp() / 100.f,
        12.f
    });
    hp.setPosition({24.f, 22.f});
    hp.setFillColor(player.hp() > 35 ? sf::Color(220, 220, 220) : sf::Color(220, 55, 55));
    window.draw(hp);

    drawNumber(player.hp(), {255.f, 10.f}, .55f, sf::Color(235, 235, 235));

    drawNumber(wave, {600.f, 9.f}, .6f, sf::Color(235, 235, 235));
    drawNumber(score, {1010.f, 9.f}, .6f, sf::Color(235, 235, 235));

    if (damageFlash > 0.f) {
        sf::RectangleShape flash({
            static_cast<float>(size.x),
            static_cast<float>(size.y)
        });

        float alpha = (damageFlash / 0.18f) * 90.f;
        flash.setFillColor(
            sf::Color(255, 40, 40, static_cast<std::uint8_t>(alpha))
        );
        window.draw(flash);
    }

    if (gameOver) {
        sf::RectangleShape overlay({
            static_cast<float>(size.x),
            static_cast<float>(size.y)
        });
        overlay.setFillColor(sf::Color(0, 0, 0, 150));
        window.draw(overlay);

        // Large crosshair-like "dead" indicator.
        sf::RectangleShape h({220.f, 6.f});
        h.setOrigin({110.f, 3.f});
        h.setPosition({640.f, 350.f});
        h.setFillColor(sf::Color(235, 235, 235));
        window.draw(h);

        sf::RectangleShape v({6.f, 220.f});
        v.setOrigin({3.f, 110.f});
        v.setPosition({640.f, 350.f});
        v.setFillColor(sf::Color(235, 235, 235));
        window.draw(v);

        drawNumber(score, {585.f, 430.f}, .8f, sf::Color(235, 235, 235));
    }

    if (paused) {
        sf::RectangleShape overlay({
            static_cast<float>(size.x),
            static_cast<float>(size.y)
        });
        overlay.setFillColor(sf::Color(0, 0, 0, 100));
        window.draw(overlay);

        sf::RectangleShape p1({12.f, 90.f});
        p1.setPosition({620.f, 330.f});
        p1.setFillColor(sf::Color(235, 235, 235));
        window.draw(p1);

        sf::RectangleShape p2({12.f, 90.f});
        p2.setPosition({650.f, 330.f});
        p2.setFillColor(sf::Color(235, 235, 235));
        window.draw(p2);
    }
}

void Game::render() {
    window.clear(sf::Color(8, 8, 10));

    drawBackground();

    for (const auto& b : bullets) b.draw(window);
    for (const auto& e : enemies) e.draw(window);
    particles.draw(window);
    player.draw(window);

    // Cursor / aim reticle.
    const auto mouse = sf::Mouse::getPosition(window);
    sf::Vector2f m{static_cast<float>(mouse.x), static_cast<float>(mouse.y)};

    sf::CircleShape ring(8.f);
    ring.setOrigin({8.f, 8.f});
    ring.setPosition(m);
    ring.setFillColor(sf::Color::Transparent);
    ring.setOutlineThickness(1.5f);
    ring.setOutlineColor(sf::Color(235, 235, 235, 190));
    window.draw(ring);

    sf::RectangleShape cx({18.f, 1.f});
    cx.setOrigin({9.f, .5f});
    cx.setPosition(m);
    cx.setFillColor(sf::Color(235, 235, 235, 130));
    window.draw(cx);

    sf::RectangleShape cy({1.f, 18.f});
    cy.setOrigin({.5f, 9.f});
    cy.setPosition(m);
    cy.setFillColor(sf::Color(235, 235, 235, 130));
    window.draw(cy);

    drawUI();

    window.display();
}
