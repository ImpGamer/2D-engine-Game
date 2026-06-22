#pragma once
#include "components/MouseInteractuable.hpp"
#include "utils/RoomData.hpp"

#include <filesystem>
#include <unordered_map>

namespace eng { class GameObject; }
namespace gmpl 
{
    class RoomManager;
    class EntranceBehaviour : public comp::MouseInteractuable
    {
        public:
            EntranceBehaviour(eng::GameObject* gameObject, RoomManager* roomManager);

            void onClick() override;
            void setIndexRoom(unsigned index);
            ~EntranceBehaviour() = default;
        
        private:
            RoomManager* roomManager;
            unsigned indexRoom = 0u;
    };
}