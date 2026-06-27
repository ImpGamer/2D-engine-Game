#pragma once
#include "engine/Component.hpp"

#include <unordered_map>
#include <vector>
#include <SFML/Audio/SoundBuffer.hpp>
#include <filesystem>

namespace eng { class GameObject; }
namespace comp { class AudioSource; }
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

                    void playAudio(Sounds typeSound);
                
                private:
                    std::unordered_map<Sounds, std::vector<sf::SoundBuffer>> sounds;
                    comp::AudioSource* audioSource = nullptr;
            };

            Entity(eng::GameObject* g);
            virtual void move();
        
        protected:
            AudioManager* audioManager = nullptr;
    };
}