#pragma once
#include "engine/Component.hpp"
#include "utils/RoomData.hpp"
#include "utils/Node.hpp"

#include <filesystem>
#include <vector>
#include <unordered_map>
#include <random>

namespace eng { class GameObject; }
namespace comp { class SpriteRenderer; }

namespace gmpl {
    class RoomTransitioner;
    class EntranceBehaviour;

    class RoomManager : public eng::Component {
        public:
            RoomManager(eng::GameObject* gameObject, comp::SpriteRenderer* background, eng::GameObject* player,
                std::filesystem::path roomsDir, unsigned deep = 20U);

            void updateRoom();
            void transitionToRoom(const unsigned int nextRoom);
            void start() override;
        
        private:
            std::vector<std::filesystem::path> loadRoomFiles() const;
            void setBackground(const std::filesystem::path& path);
            bool loadStartNode();
            void buildGraph(const std::vector<std::filesystem::path>& files);
            void assignActionRooms();
            void connectRemainingNodes();
            utl::RoomData readFile(const std::filesystem::path& file);
            comp::SpriteRenderer* background;
            eng::GameObject* player;

            RoomTransitioner* transitioner = nullptr;
            std::vector<utl::NodeRoom> roomNodes;
            utl::NodeRoom* room = nullptr;
            unsigned deep = 20;
            std::filesystem::path roomsDir;
            
            std::vector<std::pair<eng::GameObject*, EntranceBehaviour*>> entranceObjects;
            static std::random_device rd;
            static std::mt19937 gen;
    };
}
