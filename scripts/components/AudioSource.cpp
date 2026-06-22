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
    AudioSource::AudioSource(eng::GameObject* gameObject, const std::filesystem::path& soundFile, bool loop, float volume)
    : eng::Component(gameObject) 
    {
        loadAudio(soundFile);
        setLoop(loop);
        setVolume(volume);
    }

    bool AudioSource::shouldStream(const std::filesystem::path& soundFile) 
    {
        std::error_code ec;
        auto fileSize = std::filesystem::file_size(soundFile, ec);
        if(ec) 
        {
            return false;
        }
        return fileSize > STREAM_THRESHOLD_BYTES;
    }

    void AudioSource::loadAudio(const std::filesystem::path& soundFile) 
    {
        m_audio = std::monostate{};
        m_soundBuffer.reset();

        if(shouldStream(soundFile)) 
        {
            auto music = std::make_unique<sf::Music>();
            if(!music->openFromFile(soundFile.string())) 
            {
                utl::Debug::error("[Engine::AudioSource] Failed to load music " + soundFile.string());
                return;
            }

            m_audio = std::move(music);
        } else 
        {
            m_soundBuffer = std::make_unique<sf::SoundBuffer>();
            if(!m_soundBuffer->loadFromFile(soundFile.string()))
            {
                utl::Debug::error("[Engine::AudioSource] failed to load sound "+ soundFile.string());
                m_soundBuffer.reset();
                return;
            }

            auto sound = std::make_unique<sf::Sound>(*m_soundBuffer);
            m_audio = std::move(sound);
        }
    }

    void AudioSource::play()
    {
        if(!hasAudio())
            return;

        if(isStreaming()) 
        {
            std::get<MusicHandle>(m_audio)->play();
        } else 
        {
            std::get<SoundHandle>(m_audio)->play();
        }
    }

    void AudioSource::stop() 
    {
        if(!hasAudio())
            return;

        if(isStreaming())
            std::get<MusicHandle>(m_audio)->stop();
        else
            std::get<SoundHandle>(m_audio)->stop();
    }
    void AudioSource::setLoop(bool loop) 
    {
        if(!hasAudio())
            return;

        if(isStreaming())
            std::get<MusicHandle>(m_audio)->setLooping(loop);
        else
            std::get<SoundHandle>(m_audio)->setLooping(loop);
    }
    void AudioSource::setVolume(float volume) 
    {
        if(!hasAudio())
            return;

        if(isStreaming())
            std::get<MusicHandle>(m_audio)->setVolume(volume);
        else
            std::get<SoundHandle>(m_audio)->setVolume(volume);
    }
    bool AudioSource::isPlaying() const 
    {
        if(!hasAudio())
            return false;

        if(isStreaming()) 
        {
            return std::get<MusicHandle>(m_audio)->getStatus() == sf::SoundSource::Status::Playing;
        } else
            return std::get<SoundHandle>(m_audio)->getStatus() == sf::SoundSource::Status::Playing;
    }

    void AudioSource::setSound(const std::filesystem::path& soundFile) 
    {
        stop();
        loadAudio(soundFile);
    }
}
