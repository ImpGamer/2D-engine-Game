#include "AudioSource.hpp"
#include "engine/GameObject.hpp"
#include "engine/Component.hpp"
#include "utils/Debug.hpp"

#include <filesystem>
#include <stdexcept>
#include <variant>
#include <memory>
#include <SFML/Audio.hpp>
namespace comp 
{
    AudioSource::AudioSource(eng::GameObject* gameObject)
    : eng::Component(gameObject) {}

    void AudioSource::start()
    {
        if(settings.playOnStart)
            play();
    }

    std::optional<std::variant<sf::SoundBuffer, std::unique_ptr<sf::Music>>> AudioSource::loadAudio(const std::filesystem::path& path) 
    {
        if(!std::filesystem::exists(path))
        {
            utl::Debug::warning("Path {} does not exist to load.", path.string());
            return std::nullopt;
        }

        std::error_code ec;
        auto fileSize = std::filesystem::file_size(path, ec);
        if(ec)
        {
            utl::Debug::error("Cannot read {} path.", path.string());
            return std::nullopt;
        }

        constexpr std::uintmax_t STREAM_THRESHOLD_BYTES = 1 * 1024 * 1024;
        if(fileSize > STREAM_THRESHOLD_BYTES)
        {
            auto music = std::make_unique<sf::Music>();
            if(!music->openFromFile(path)) 
            {
                utl::Debug::error("Cannot open music stream {}.", path.string());
                return std::nullopt;
            }

            return music;
        }

        sf::SoundBuffer buffer;
        if(!buffer.loadFromFile(path)) 
        {
            utl::Debug::error("Cannot load sound buffer {}.", path.string());
            return std::nullopt;
        }

        return buffer;
    }

    void AudioSource::setSound(sf::SoundBuffer* data) { m_audio = data; }
    void AudioSource::setSound(sf::Music* data) { m_audio = data; }

    void AudioSource::play()
    {
        if(!hasSound())
        {
            utl::Debug::warning("{} has no audio to play.", gameObject->getName());
            return;
        }

        std::visit([&](auto& arg)
        {
            using T = std::decay_t<decltype(arg)>;
            if constexpr (std::is_same_v<T, sf::SoundBuffer*>)
            {
                if(!bufferSound.has_value())
                    bufferSound.emplace(*arg);
                
                auto status = bufferSound->getStatus();
                if(status == sf::SoundSource::Status::Playing) 
                {
                    utl::Debug::warning("{} already playing.", gameObject->getName());
                    return;
                }

                if(status == sf::SoundSource::Status::Paused)
                {
                    bufferSound->play();
                    return;
                }
                
                bufferSound->setBuffer(*arg);
                bufferSound->setVolume(settings.getVolume());
                bufferSound->setLooping(settings.loop);
                bufferSound->play();
            } else if constexpr (std::is_same_v<T, sf::Music*>)
            {
                auto status = arg->getStatus();
                if(status == sf::SoundSource::Status::Playing)
                {
                    utl::Debug::warning("{} audio already playing.", gameObject->getName());
                    return;
                }
                if(status == sf::SoundSource::Status::Paused) 
                {
                    arg->play();
                    return;
                }
                
                arg->setVolume(settings.getVolume());
                arg->setLooping(settings.loop);
                arg->play();
            }
        }, m_audio);
    }

    void AudioSource::stop()
    {
        if(!hasSound())
            return;
        
        std::visit([&](auto& arg) 
        {
            using T  =std::decay_t<decltype(arg)>;
            if constexpr (std::is_same_v<T, sf::SoundBuffer*>) 
            {
                if(bufferSound.has_value())
                    bufferSound->stop();
            } else if constexpr (std::is_same_v<T, sf::Music*>)
            {
                arg->stop();
            }
        }, m_audio);
    }

    void AudioSource::pause() 
    {
        if(!hasSound()) return;

        std::visit([&](auto& arg) 
        {
            using T = std::decay_t<decltype(arg)>;

            if constexpr (std::is_same_v<T, sf::SoundBuffer*>) 
            {
                if(bufferSound.has_value())
                    bufferSound->pause();
            } else if constexpr(std::is_same_v<T, sf::Music*>) 
            {
                arg->pause();
            }
        }, m_audio);
    }
}
