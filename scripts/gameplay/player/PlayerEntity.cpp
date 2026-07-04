#include "PlayerEntity.hpp"

#include "engine/GameObject.hpp"
#include "engine/Component.hpp"
#include "gameplay/EntityManager.hpp"
#include "components/SpriteRenderer.hpp"
#include "utils/Node.hpp"

namespace gmpl
{
    PlayerEntity::PlayerEntity(eng::GameObject *gameObject) : Entity(gameObject)
    {
        gameObject->addComponent<comp::SpriteRenderer>("textures/player.png", false);
        audioManager = gameObject->addComponent<Entity::AudioManager>(
            Entity::AudioManager::SoundMap {
                { Entity::Sounds::Steps, { "./sounds/carpet_footsteps.mp3" }}
            });
    }

    void PlayerEntity::move(utl::NodeRoom* room) 
    {
        currentRoom = room;
        const auto& roomData = room->getData();

        gameObject->setActive(roomData.hasPlayer);
        gameObject->transform.setPosition(roomData.playerPosition);
    }
}