#pragma once
#include <SFML/Audio.hpp>
#include <array>
#include <memory>
#include <string>

class Audio {
public:
    Audio();

    void shoot();
    void hit();
    void explosion();
    void damage();

private:
    sf::SoundBuffer shootBuffer;
    sf::SoundBuffer hitBuffer;
    sf::SoundBuffer explosionBuffer;
    sf::SoundBuffer damageBuffer;

    std::array<std::unique_ptr<sf::Sound>, 8> shootSounds;
    std::array<std::unique_ptr<sf::Sound>, 8> hitSounds;
    std::array<std::unique_ptr<sf::Sound>, 4> explosionSounds;
    std::array<std::unique_ptr<sf::Sound>, 4> damageSounds;

    std::size_t shootIndex{};
    std::size_t hitIndex{};
    std::size_t explosionIndex{};
    std::size_t damageIndex{};

    static void generateWav(const std::string& path, int type);
    static void writeWav(const std::string& path, const std::vector<std::int16_t>& samples, unsigned sampleRate);
};
