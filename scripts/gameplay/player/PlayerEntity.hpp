#pragma once
#include "engine/Component.hpp"
#include "gameplay/EntityManager.hpp"

namespace eng { class GameObject; }
namespace gmpl 
{
    class PlayerEntity : public Entity
    {
        public:
            PlayerEntity(eng::GameObject* gameObject);
    };
}