#pragma once
#include "engine/Component.hpp"
#include "utils/Node.hpp"

#include <filesystem>
#include <vector>
#include <memory>

namespace eng { class GameObject; }
namespace gmpl 
{
    class RoomsConstructor : public eng::Component 
    {
        public:
            RoomsConstructor(eng::GameObject* g, const std::filesystem::path& roomsDir);
            bool build(unsigned deep, float actionsPercentage);
            utl::NodeRoom* getRoom(unsigned short index);
        
        private:
            std::vector<std::filesystem::path> loadRoomFiles() const;
            void buildGraph(const std::vector<std::filesystem::path>& files);
            void assignActionRooms(float percentage);
            void connectRemainingNodes();

            const std::filesystem::path roomsDirectory;
            std::vector<utl::NodeRoom> rooms;
            unsigned deep = 0u;
    };
}