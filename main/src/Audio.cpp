#include "Audio.hpp"
#include <fstream>
#include <vector>
#include <cmath>
#include <filesystem>
#include <algorithm>

namespace {
void put16(std::ofstream& f, std::uint16_t v) {
    f.put(static_cast<char>(v & 0xff));
    f.put(static_cast<char>((v >> 8) & 0xff));
}
void put32(std::ofstream& f, std::uint32_t v) {
    for (int i = 0; i < 4; ++i) f.put(static_cast<char>((v >> (8 * i)) & 0xff));
}
}

void Audio::writeWav(const std::string& path, const std::vector<std::int16_t>& s, unsigned rate) {
    std::ofstream f(path, std::ios::binary);
    if (!f) return;

    const std::uint32_t dataBytes = static_cast<std::uint32_t>(s.size() * sizeof(std::int16_t));

    f.write("RIFF", 4);
    put32(f, 36 + dataBytes);
    f.write("WAVE", 4);

    f.write("fmt ", 4);
    put32(f, 16);
    put16(f, 1);
    put16(f, 1);
    put32(f, rate);
    put32(f, rate * 2);
    put16(f, 2);
    put16(f, 16);

    f.write("data", 4);
    put32(f, dataBytes);
    f.write(reinterpret_cast<const char*>(s.data()), dataBytes);
}

void Audio::generateWav(const std::string& path, int type) {
    constexpr unsigned rate = 44100;
    float duration = type == 3 ? .18f : .08f;
    int n = static_cast<int>(rate * duration);
    std::vector<std::int16_t> s(n);

    for (int i = 0; i < n; ++i) {
        float t = static_cast<float>(i) / rate;
        float env = std::exp(-t * (type == 3 ? 16.f : 35.f));
        float sample = 0.f;

        if (type == 0) {
            float f = 850.f - 500.f * (t / duration);
            sample = std::sin(6.2831853f * f * t) * env;
        } else if (type == 1) {
            float f = 180.f + 80.f * std::sin(t * 70.f);
            sample = std::sin(6.2831853f * f * t) * env;
        } else if (type == 2) {
            float f = 90.f - 50.f * (t / duration);
            sample = std::sin(6.2831853f * f * t) * env;
            sample += 0.25f * std::sin(6.2831853f * 430.f * t) * env;
        } else {
            float f = 55.f - 35.f * (t / duration);
            sample = std::sin(6.2831853f * f * t) * env;
        }

        sample = std::clamp(sample, -1.f, 1.f);
        s[i] = static_cast<std::int16_t>(sample * 30000.f);
    }

    writeWav(path, s, rate);
}

Audio::Audio() {
    const std::filesystem::path dir = "assets/generated";
    std::filesystem::create_directories(dir);

    const std::string shoot = (dir / "shoot.wav").string();
    const std::string hit = (dir / "hit.wav").string();
    const std::string explosion = (dir / "explosion.wav").string();
    const std::string damage = (dir / "damage.wav").string();

    if (!std::filesystem::exists(shoot)) generateWav(shoot, 0);
    if (!std::filesystem::exists(hit)) generateWav(hit, 1);
    if (!std::filesystem::exists(explosion)) generateWav(explosion, 2);
    if (!std::filesystem::exists(damage)) generateWav(damage, 3);

    shootBuffer.loadFromFile(shoot);
    hitBuffer.loadFromFile(hit);
    explosionBuffer.loadFromFile(explosion);
    damageBuffer.loadFromFile(damage);

    for (auto& s : shootSounds) s = std::make_unique<sf::Sound>(shootBuffer);
    for (auto& s : hitSounds) s = std::make_unique<sf::Sound>(hitBuffer);
    for (auto& s : explosionSounds) s = std::make_unique<sf::Sound>(explosionBuffer);
    for (auto& s : damageSounds) s = std::make_unique<sf::Sound>(damageBuffer);
}

void Audio::shoot() {
    auto& s = shootSounds[shootIndex++ % shootSounds.size()];
    s->setPitch(0.92f + static_cast<float>((shootIndex % 7)) * 0.025f);
    s->play();
}
void Audio::hit() {
    auto& s = hitSounds[hitIndex++ % hitSounds.size()];
    s->play();
}
void Audio::explosion() {
    auto& s = explosionSounds[explosionIndex++ % explosionSounds.size()];
    s->play();
}
void Audio::damage() {
    auto& s = damageSounds[damageIndex++ % damageSounds.size()];
    s->play();
}
