#include "RoomsConstructor.hpp"
#include "engine/Component.hpp"
#include "engine/GameObject.hpp"
#include "utils/Debug.hpp"
#include "utils/Reader.hpp"
#include "utils/Mathf.hpp"
#include "utils/Node.hpp"
#include "ConsumableRecorder.hpp"

#include <filesystem>
#include <vector>
#include <stdexcept>
#include <cmath>
#include <string>
#include <memory>

namespace gmpl 
{
    RoomsConstructor::RoomsConstructor(eng::GameObject* g, const std::filesystem::path& roomsDir)
        : eng::Component(g), roomsDirectory(roomsDir) {}

    utl::NodeRoom* RoomsConstructor::getRoom(unsigned short index)
    {
        if(index >= rooms.size()) 
        {
            utl::Debug::error("Index out of bound [RoomsConstructor::getRoom]");
            return nullptr;
        }

        return &rooms[index];
    }

    bool RoomsConstructor::build(unsigned deep, float actionsPercentage)
    {
        this->deep = deep;
        try 
        {
            std::vector<std::filesystem::path> roomsFiles = loadRoomFiles();
            buildGraph(roomsFiles);
            assignActionRooms(actionsPercentage);
            connectRemainingNodes();

            return true;
        } 
        catch(const std::runtime_error& e)
        {
            utl::Debug::error(std::string(e.what()));
            return false;
        }
    }

    std::vector<std::filesystem::path> RoomsConstructor::loadRoomFiles() const
    {
        if(!std::filesystem::exists(roomsDirectory)) 
            throw std::runtime_error(roomsDirectory.string() + " does not exist!");

        std::vector<std::filesystem::path> files;
        for (const auto& file : std::filesystem::directory_iterator(roomsDirectory))
        {
            const auto& path = file.path();
            if (file.is_regular_file() && path.extension() == ".json" 
                && !path.filename().string().starts_with("start"))
            {
                files.push_back(path);
            }
        }

        if(files.empty())
            throw std::runtime_error("No rooms files found on " + roomsDirectory.string());

        return files;
    }

    void RoomsConstructor::buildGraph(const std::vector<std::filesystem::path>& files)
    {
        const std::filesystem::path startFile = roomsDirectory / "start.json";
        if(!std::filesystem::exists(startFile))
            throw std::runtime_error(startFile.string() + " does not exist!");
        
        rooms.clear();
        rooms.reserve(deep);
        rooms.emplace_back(utl::Reader::readJSON<utl::RoomData>(startFile));

        for(unsigned i = 1u; i < deep; i++) 
        {
            const int index = utl::Mathf::randomInt(0, static_cast<int>(files.size()) - 1);
            rooms.emplace_back(utl::Reader::readJSON<utl::RoomData>(files[index]));

            if(i == 1u)
            {
                rooms[1].addConnection(&rooms[0]);
                continue;
            }

            std::vector<unsigned> indices(i);
            std::iota(indices.begin(), indices.end(), 0u);
            utl::Mathf::shake_array(indices);

            for(unsigned idx : indices)
            {
                if(rooms[i].tryForceConnection(&rooms[idx]))
                    break;
            }
        }
    }

    void RoomsConstructor::assignActionRooms(float percentage)
    {
        auto* actionsGenerator = gameObject->getComponent<ConsumableRecorder>();
        if(!actionsGenerator)
        {
            utl::Debug::warning("[RoomsConstructor]: ConsumableRecorder component not found");
            return;
        }
        
        percentage = utl::Mathf::clamp(percentage, 0.f, 100.f);
        unsigned short count = static_cast<unsigned short>(
            std::round((percentage / 100.f) * (rooms.size() - 1))
        );
        utl::Debug::log("{}% of {} rooms → {} rooms with actions.", 
                        percentage, rooms.size() - 1, count);

        std::vector<ConsumibleAction*> actions = actionsGenerator->chooseActions(count);
        if(actions.empty()) return;

        std::vector<unsigned> indices(rooms.size() - 1);
        std::iota(indices.begin(), indices.end(), 1u);
        utl::Mathf::shake_array(indices);

        for(unsigned short i = 0u; i < actions.size(); i++)
        {
            utl::NodeRoom& node = rooms[indices[i]];
            utl::Debug::log("Assigned action room to node {}", node.getId());
        }
    }

    void RoomsConstructor::connectRemainingNodes()
    {
        for(unsigned i = 0u; i < rooms.size(); i++)
        {
            utl::NodeRoom& node = rooms[i];
            if(!node.canAddConnection()) continue;

            std::vector<utl::NodeRoom*> available;
            for(unsigned j = i + 1; j < rooms.size(); j++)
            {
                if(rooms[j].canAddConnection() && !rooms[j].isConnectedTo(&node))
                    available.push_back(&rooms[j]);
            }

            if(available.empty()) continue;
            
            utl::Mathf::shake_array(available);
            for(auto* candidate : available)
            {
                if(!node.addConnection(candidate))
                    break;
            }
        }
    }
}