#include "EntityManager.hpp"
#include "engine/GameObject.hpp"
#include "engine/Component.hpp"
#include "utils/Debug.hpp"
#include "utils/Mathf.hpp"
#include "utils/Node.hpp"
#include "components/AudioSource.hpp"

#include <unordered_map>
#include <filesystem>
#include <SFML/Audio/SoundBuffer.hpp>
#include <vector>

namespace gmpl
{
    Entity::Entity(eng::GameObject* g) : eng::Component(g) {}

    void Entity::playEffect(Sounds effect, float volume) 
    {
        if(!audioManager) 
        {
            utl::Debug::warning("No audio manager set to this entity. {}", gameObject->getName());
            return;
        }

        audioManager->playAudio(effect, volume);
    }

    //AudioManager implementations
    Entity::AudioManager::AudioManager(eng::GameObject *gameObject,
                                       const SoundMap& pathSounds) : eng::Component(gameObject)
    {
        for (const auto &[key, paths] : pathSounds)
        {
            for (const auto &p : paths)
            {
                auto audio = comp::AudioSource::loadAudio(p);
                if (!audio.has_value())
                    continue;

                if (auto *s = std::get_if<sf::SoundBuffer>(&audio.value()))
                {
                    sounds[key].push_back(std::move(*s));
                }
                else
                {
                    utl::Debug::warning("{} too big size for an effect sound.", p.string());
                }
            }
        }
        audioSource = gameObject->addComponent<comp::AudioSource>();
    }

    void Entity::AudioManager::playAudio(Sounds typeSound, float volume)
    {
        auto it = sounds.find(typeSound);
        if (it == sounds.end() || it->second.empty())
        {
            utl::Debug::warning("No set audio to this type audio");
            return;
        }

        auto &buffers = it->second;
        const int index = buffers.size() > 1
                              ? utl::Mathf::randomInt(0, (int)buffers.size() - 1)
                              : 0;

        audioSource->setSound(&buffers[index]);
        audioSource->settings.setVolume(volume);
        audioSource->settings.loop = false;

        audioSource->play();
    }
}