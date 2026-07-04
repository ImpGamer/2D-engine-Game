#pragma once
#include "engine/Component.hpp"

#include <unordered_map>
#include <vector>
#include <SFML/Audio/SoundBuffer.hpp>
#include <filesystem>
#include "components/AudioSource.hpp"

namespace eng { class GameObject; }
namespace utl { class NodeRoom; }
namespace gmpl 
{
    class Entity : public eng::Component
    {
        public:
            enum class Sounds 
            {
                Steps,
                Breathing,
            };
            class AudioManager : public eng::Component
            {
                public:
                    using SoundMap = std::unordered_map<Sounds, std::vector<std::filesystem::path>>;
                    AudioManager(eng::GameObject* gameObject, 
                        const SoundMap& pathSounds);

                    void playAudio(Sounds typeSound, float volume);
                    comp::AudioSource::Settings& soundSettings() { return audioSource->settings; }
                
                private:
                    std::unordered_map<Sounds, std::vector<sf::SoundBuffer>> sounds;
                    comp::AudioSource* audioSource = nullptr;
            };

            Entity(eng::GameObject* g);
            virtual void move(utl::NodeRoom* room) {}
            void playEffect(Sounds effect, float volume = 100.f);
        
        protected:
            AudioManager* audioManager = nullptr;
            utl::NodeRoom* currentRoom = nullptr;
    };
}