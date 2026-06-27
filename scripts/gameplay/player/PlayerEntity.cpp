#include "PlayerEntity.hpp"

#include "engine/GameObject.hpp"
#include "engine/Component.hpp"
#include "gameplay/EntityManager.hpp"
#include "components/SpriteRenderer.hpp"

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
}