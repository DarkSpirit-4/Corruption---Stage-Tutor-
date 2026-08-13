#include "Modules/AudioModule.h"

#include <SFML/Audio/PlaybackDevice.hpp>

#include "EngineConfig.h"
#include "Utils/Logger/Logger.h"

void AudioModule::Start()
{
    Module::Start();

    auto default_device = sf::PlaybackDevice::getDefaultDevice();

    if (default_device.has_value())
    {
        sf::PlaybackDevice::setDevice(default_device.value());
    }

    soundPool.reserve(PoolSize);

    sf::SoundBuffer empty_buffer;
    for (size_t i = 0; i < PoolSize; ++i)
    {
        soundPool.emplace_back(empty_buffer);
    }
}

void AudioModule::PlaySound(const std::string& _filename, const float _volume)
{
    if (muted)
        return;

    if (!buffers.contains(_filename))
    {
        sf::SoundBuffer buffer;

        const std::filesystem::path path = std::filesystem::current_path() / EngineConfig::AssetsFolderName / _filename;

        if (!buffer.loadFromFile(path))
        {
            Logger::Log(ELogLevel::Error, "Failed to load sound: {}", path.string());
            return;
        }

        buffers[_filename] = buffer;
    }

    for (sf::Sound& sound : soundPool)
    {
        if (sound.getStatus() == sf::Sound::Status::Stopped)
        {
            sound.setBuffer(buffers[_filename]);
            sound.setVolume(_volume);
            sound.play();
            return;
        }
    }

    Logger::Log(ELogLevel::Warning, "AudioModule: pool sature, son ignore ({})", _filename);
}

void AudioModule::PlayMusic(const std::string& _filename, const float _volume, const bool _loop)
{
    if (currentMusic && currentMusicName == _filename && currentMusic->getStatus() == sf::Music::Status::Playing)
        return;

    const std::filesystem::path path = std::filesystem::current_path() / EngineConfig::AssetsFolderName / _filename;

    auto music = std::make_unique<sf::Music>();

    if (!music->openFromFile(path))
    {
        Logger::Log(ELogLevel::Error, "Failed to load music: {}", path.string());
        return;
    }

    music->setLooping(_loop);
    music->setVolume(_volume);

    if (!muted)
        music->play();

    currentMusic = std::move(music);
    currentMusicName = _filename;
}

void AudioModule::StopMusic()
{
    if (currentMusic)
    {
        currentMusic->stop();
        currentMusic.reset();
        currentMusicName.clear();
    }
}

void AudioModule::SetMuted(const bool _muted)
{
    muted = _muted;

    if (currentMusic)
    {
        if (muted)
            currentMusic->pause();
        else
            currentMusic->play();
    }
}