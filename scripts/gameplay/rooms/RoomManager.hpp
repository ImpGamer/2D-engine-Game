#pragma once
#include "engine/Component.hpp"
#include "utils/RoomData.hpp"
#include "engine/Event.hpp"

#include <filesystem>
#include <vector>
#include <unordered_map>
#include <memory>

namespace eng { class GameObject; }
namespace comp 
{ 
    class SpriteRenderer;
    class MouseInteractuable;
}
namespace utl { class NodeRoom; }

namespace gmpl {
    class RoomTransitioner;

    class RoomManager : public eng::Component {
        public:
            RoomManager(eng::GameObject* gameObject);

            void updateRoom();
            void transitionToRoom(const unsigned int nextRoom);
            void start() override;

            eng::Event<utl::NodeRoom*> onRoomUpdate;
        private:
            void setBackground(const std::filesystem::path& path);

            comp::SpriteRenderer* background;
            RoomTransitioner* transitioner = nullptr;
            utl::NodeRoom* room = nullptr;
            
            std::vector<std::pair<eng::GameObject*, comp::MouseInteractuable*>> entranceObjects;
    };
}
