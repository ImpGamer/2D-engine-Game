#pragma once
#include "EntityManager.hpp"

namespace eng { class GameObject; }
namespace utl { class NodeRoom; }
namespace gmpl 
{
    class PatrolEntity : public Entity
    {
        public:
            PatrolEntity(eng::GameObject* g);
            void move(utl::NodeRoom* room) override;
        
        private:
            unsigned distance = 0U;
            bool initialize = false;
    };
}