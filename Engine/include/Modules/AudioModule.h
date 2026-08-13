#pragma once

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include <SFML/Audio/Sound.hpp>
#include <SFML/Audio/SoundBuffer.hpp>
#include <SFML/Audio/Music.hpp>

#include "Core/Module.h"

class AudioModule final : public Module
{
public:
    void Start() override;

    void PlaySound(const std::string& _filename, float _volume = 100.f);

    void PlayMusic(const std::string& _filename, float _volume = 100.f, bool _loop = true);
    void StopMusic();

    bool IsMuted() const { return muted; }
    void SetMuted(bool _muted);

private:
    ~AudioModule() override = default;

    std::unordered_map<std::string, sf::SoundBuffer> buffers;

    static constexpr size_t PoolSize = 32;
    std::vector<sf::Sound> soundPool;

    std::unique_ptr<sf::Music> currentMusic;
    std::string currentMusicName;

    bool muted = false;
};