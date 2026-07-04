#include "PatrolEntity.hpp"
#include "engine/GameObject.hpp"
#include "engine/Component.hpp"
#include "utils/Mathf.hpp"
#include "utils/Node.hpp"
#include "utils/Debug.hpp"

namespace gmpl 
{
    PatrolEntity::PatrolEntity(eng::GameObject* g) : Entity(g)
    {
        audioManager = gameObject->addComponent<Entity::AudioManager>(
            Entity::AudioManager::SoundMap {
                { Entity::Sounds::Steps, { "./sounds/distortion.mp3" } }
        });
    }

    void PatrolEntity::move(utl::NodeRoom* playerRoom) 
    {
        if(!initialize) 
        {
            distance = playerRoom->getMaxDistance();
            initialize = true;
        }
        else 
        {
            unsigned realDistance = currentRoom->getDistanceTo(playerRoom);
            int delta = utl::Mathf::randomInt(-1, 1);

            distance = utl::Mathf::clamp((int) realDistance + delta, 0, playerRoom->getMaxDistance());
        }

        utl::Debug::log("{} distance from player.", distance);
        
    }
}
