#pragma once
#include "engine/Component.hpp"
#include "components/AudioSource.hpp"
#include "utils/Debug.hpp"

#include <unordered_map>
#include <vector>
#include <SFML/Audio/SoundBuffer.hpp>

namespace eng { class GameObject; }
namespace gmpl 
{
    class Entity 
    {
        public:
            enum class Sounds 
            {
                Steps,
                Breathing,
            }
        class AudioManager : public eng::Component
        {
            public:
                AudioManager(eng::GameObject* gameObject, 
                    std::unordered_map<Sounds, std::vector<std::filesystem::path>> pathSounds)
                    : eng::Component(gameObject)
                {
                    for(const auto& [key, paths] : pathSounds)
                    {
                        for(const auto& p : paths)
                        {
                            auto audio = comp::AudioSource::loadAudio(p);
                            if(!audio.has_value()) continue;

                            if(auto* s = std::get_if<sf::SoundBuffer>(&audio.value()))
                            {
                                sounds[key].push_back(std::move(*s));
                            } else 
                            {
                                utl::Debug::warning("{} too big size for an effect sound.", p.string());
                            }
                        }
                    }
                }

                void playAudio(Sounds typeSound) 
                {
                    //auto it = sounds.find(typeSound);
                }
            
            protected:
                std::unordered_map<Sounds, std::vector<sf::SoundBuffer>> sounds;
        };
    }
}