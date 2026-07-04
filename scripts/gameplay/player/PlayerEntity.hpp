#pragma once
#include "engine/Component.hpp"
#include "gameplay/EntityManager.hpp"

namespace eng { class GameObject; }
namespace utl { class NodeRoom; }
namespace gmpl 
{
    class PlayerEntity : public Entity
    {
        public:
            PlayerEntity(eng::GameObject* gameObject);
            void move(utl::NodeRoom* room) override;
    };
}