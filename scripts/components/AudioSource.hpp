#pragma once
#include "engine/Component.hpp"
#include <SFML/Audio.hpp>
#include <filesystem>
#include <variant>
#include <memory>

namespace eng { class GameObject; }


namespace comp 
{
    class AudioSource : public eng::Component 
    {
        public:
            static constexpr std::uintmax_t STREAM_THRESHOLD_BYTES = 1 * 1024 * 1024;

            AudioSource(eng::GameObject* gameObject, const std::filesystem::path& soundFile, bool loop = false,
                float volume = 100.f);
            void play();
            void stop();
            void setLoop(bool loop);
            bool isPlaying() const;
            void setVolume(float volume);
            void setSound(const std::filesystem::path& soundFile);
            bool isStreaming() const { return std::holds_alternative<MusicHandle>(m_audio); }
        private:
            using SoundHandle = std::unique_ptr<sf::Sound>;
            using MusicHandle = std::unique_ptr<sf::Music>;

            std::variant<std::monostate, SoundHandle, MusicHandle> m_audio;
            std::unique_ptr<sf::SoundBuffer> m_soundBuffer;

            bool hasAudio() const { return !std::holds_alternative<std::monostate>(m_audio); }
            void loadAudio(const std::filesystem::path& soundFile);
            static bool shouldStream(const std::filesystem::path& soundFile);
    };
}
