#pragma once
#include "engine/Component.hpp"

#include <vector>
#include <SFML/Audio.hpp>
#include <filesystem>
#include <variant>
#include <memory>
#include <algorithm>
#include <queue>

namespace eng { class GameObject; }


namespace comp 
{
    class AudioSource : public eng::Component 
    {
        public:
            struct Settings 
            {
                public:
                    Settings() = default;
                    void setVolume(float nVolume) { volume = std::clamp(nVolume, 0.f, 100.f); }
                    float getVolume() const { return volume; }
                    bool loop = false;
                    bool playOnStart = false;
                private:
                    float volume = 100.f;
            };

            AudioSource(eng::GameObject* gameObject);
            Settings settings;
            static std::optional<std::variant<sf::SoundBuffer, std::unique_ptr<sf::Music>>> loadAudio(const std::filesystem::path& path);

            void start() override;
            void setSound(sf::SoundBuffer* data);
            void setSound(sf::Music* data);
            void play();
            void stop();
            void pause();

        private:
            std::variant<std::monostate, sf::SoundBuffer*, sf::Music*> m_audio;
            std::optional<sf::Sound> bufferSound = std::nullopt;

            static constexpr uint16_t MAX_CONCURRENT = 8U;
            bool hasSound() const { return !std::holds_alternative<std::monostate>(m_audio); }
    };
}
