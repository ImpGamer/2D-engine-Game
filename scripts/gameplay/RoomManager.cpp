#include "RoomManager.hpp"

#include "utils/RoomData.hpp"
#include "utils/Node.hpp"
#include "engine/GameObject.hpp"
#include "engine/Component.hpp"
#include "components/SpriteRenderer.hpp"
#include "utils/Debug.hpp"
#include "EntranceBehaviour.hpp"
#include "RoomTransitioner.hpp"
#include "ActionsRoomsGenerator.hpp"
#include "ActionRoom.hpp"
#include "utils/Mathf.hpp"

#include <SFML/Graphics.hpp>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <memory>
#include <vector>
#include <random>
#include <nlohmann/json.hpp>
#include <algorithm>

using json = nlohmann::json;

namespace gmpl
{
    std::random_device RoomManager::rd;
    std::mt19937 RoomManager::gen(RoomManager::rd());

    RoomManager::RoomManager(eng::GameObject *gameObject, comp::SpriteRenderer *background, eng::GameObject *player,
                             std::filesystem::path roomsDir, unsigned deep)
        : eng::Component(gameObject), background(background), player(player),
          roomsDir(roomsDir), deep(deep) {}

    void RoomManager::updateRoom()
    {
        if (!room)
        {
            utl::Debug::error("Invalid. current room is null");
            return;
        }

        const int missingObjects = static_cast<int>(room->currentConnections()) 
                    - static_cast<int>(entranceObjects.size());
        for(unsigned short i = 0u ; i < missingObjects; i++)
        {
            eng::GameObject* entranceObject = createGameObject(std::format("Entrance {}", entranceObjects.size() + 1));
            entranceObject->addComponent<comp::SpriteRenderer>("textures/signals/arrow.png");
            
            EntranceBehaviour* behaviour = entranceObject->addComponent<EntranceBehaviour>(this);
            entranceObject->setActive(false);
            entranceObjects.emplace_back(entranceObject, behaviour);
        }

        for(unsigned i = 0u ; i < room->currentConnections(); i++)
            entranceObjects.at(i).second->setIndexRoom(i);

        gmpl::ActionRoom* actionRoom = room->getActionRoom();
        if (actionRoom && !actionRoom->isActionDone())
        {
            const bool modifies = actionRoom->modifyScene();
            std::function<void(unsigned, bool)> setEntranceActive;
            std::function<void(const std::filesystem::path& path)> changeBackground;

            if(modifies) {
                setEntranceActive = [this](unsigned i, bool active) 
                {
                    if (i < entranceObjects.size())
                        entranceObjects[i].first->setActive(active);
                };
                changeBackground = [this](const std::filesystem::path& path) { setBackground(path); };
            } else {
                setEntranceActive = [](unsigned, bool) {};
                changeBackground = [](const std::filesystem::path& path){};
            }

            ContextRoom ctx{
                changeBackground,
                player,
                modifies ? room : nullptr,
                setEntranceActive,
                [this]() -> unsigned
                {
                    return static_cast<unsigned>(entranceObjects.size());
                }
            };

            actionRoom->onEnterGuard(ctx);
            if(modifies) return;
        }

        const utl::RoomData &data = room->getData();
        setBackground(data.background);

        player->setActive(data.hasPlayer);
        player->transform.setPosition(data.playerPosition);

        const auto& roomEntrances = room->getFixedEntrances();
        for (unsigned i = 0u; i < room->currentConnections(); i++)
        {
            const utl::Entrance &entrance = roomEntrances.at(i);
            eng::GameObject *entranceObject = entranceObjects.at(i).first;

            entranceObject->transform.setPosition(entrance.position);
            entranceObject->transform.setRotation(sf::degrees(entrance.rotation));
            entranceObject->setActive(true);
        }
    }

    void RoomManager::transitionToRoom(unsigned int nextRoom)
    {
        if (!room)
        {
            utl::Debug::error("Error: current room is null cannot acces to connections");
            return;
        }

        if(gmpl::ActionRoom* exitAction = room->getActionRoom())
            exitAction->onExitGuard();

        utl::Node<utl::RoomData> *connection = room->getConnection(static_cast<std::size_t>(nextRoom));
        room = dynamic_cast<utl::NodeRoom *>(connection);
        for (auto eObject : entranceObjects)
            eObject.first->setActive(false);

        utl::Debug::log("Moving to node {}", connection->getId());
        if (transitioner)
        {
            transitioner->startTransition(0.4f, 2.f, 0.5f);
        }
        else
        {
            utl::Debug::warning("No transitioner, immediate update");
            updateRoom();
        }
    }

    std::vector<std::filesystem::path> RoomManager::loadRoomFiles() const
    {
        if (!std::filesystem::exists(roomsDir))
        {
            return std::vector<std::filesystem::path>();
        }

        std::vector<std::filesystem::path> files;
        for (const auto &file : std::filesystem::directory_iterator(roomsDir))
        {
            const auto &path = file.path();
            if (file.is_regular_file() && path.extension() == ".json" 
                && !path.filename().string().starts_with("start"))
            {
                files.push_back(path);
            }
        }

        return files;
    }

    bool RoomManager::loadStartNode()
    {
        const std::filesystem::path startFile = roomsDir / "start.json";

        if (!std::filesystem::exists(startFile))
        {
            utl::Debug::error("start.json not found in '{}'", roomsDir.string());
            return false;
        }

        roomNodes.clear();
        roomNodes.reserve(deep);
        roomNodes.emplace_back(readFile(startFile));
        return true;
    }

    void RoomManager::buildGraph(const std::vector<std::filesystem::path> &roomsFiles)
    {
        for (unsigned i = 1u; i < deep; i++)
        {
            const unsigned short index = std::uniform_int_distribution<unsigned short>(0u, roomsFiles.size() - 1)(gen);
            roomNodes.emplace_back(readFile(roomsFiles[index]));

            if (i == 1u)
            {
                roomNodes[1].addConnection(&roomNodes[0]);
                continue;
            }

            // conexion 1:1 aleatoria con nodo anterior
            std::vector<unsigned> indices(i);
            std::iota(indices.begin(), indices.end(), 0u);
            std::shuffle(indices.begin(), indices.end(), gen);

            for (unsigned idx : indices)
            {
                if (roomNodes[i].tryForceConnection(&roomNodes[idx]))
                    break;
            }
        }
    }

    void RoomManager::assignActionRooms()
    {
        constexpr unsigned short ACTION_ROOMS_COUNT = 3u;

        auto *actionsGenerator = gameObject->getComponent<ActionsRoomsGenerator>();
        if (!actionsGenerator)
        {
            utl::Debug::error("RoomManager: ActionsRoomsGenerator component not found");
            return;
        }

        std::vector<ActionRoom *> actions = actionsGenerator->chooseActions(ACTION_ROOMS_COUNT, gen);

        // shuffle de indices para asignar a nodos aleatorios
        std::vector<unsigned> indices(roomNodes.size() - 1);
        std::iota(indices.begin(), indices.end(), 1u);
        std::shuffle(indices.begin(), indices.end(), gen);

        for (unsigned short i = 0u; i < actions.size(); i++)
        {
            utl::NodeRoom &node = roomNodes[indices[i]];
            node.setActionRoom(actions[i]);
            utl::Debug::log("Assigned action room to node {}", node.getId());
        }
    }

    void RoomManager::connectRemainingNodes()
    {
        for (unsigned i = 0u; i < roomNodes.size(); i++)
        {
            utl::NodeRoom &node = roomNodes[i];
            if (!node.canAddConnection())
                continue;

            std::vector<utl::NodeRoom *> available;
            for (unsigned j = i + 1; j < roomNodes.size(); j++)
            {
                if (roomNodes[j].canAddConnection() && !roomNodes[j].isConnectedTo(&node))
                    available.push_back(&roomNodes[j]);
            }

            if (available.empty())
                continue;
            std::shuffle(available.begin(), available.end(), gen);
            for (auto *candidate : available)
            {
                if (!node.addConnection(candidate))
                    break;
            }
        }
    }

    void RoomManager::start()
    {
        std::vector<std::filesystem::path> filesRooms = loadRoomFiles();
        if (filesRooms.empty())
        {
            utl::Debug::error("Directory {} does not exist or is empty", roomsDir.string());
            return;
        }

        if (!loadStartNode())
            return;

        buildGraph(filesRooms);
        assignActionRooms();
        connectRemainingNodes();

        transitioner = gameObject->getComponent<RoomTransitioner>();
        room = &roomNodes[0];
        updateRoom();
    }

    void RoomManager::setBackground(const std::filesystem::path& path) 
    {
        if(!background) 
        {
            utl::Debug::error("Background is null, cannot set a new background");
            return;
        }

        background->setTexture(path);
        background->fullSize();
    }

    utl::RoomData RoomManager::readFile(const std::filesystem::path &file)
    {
        std::ifstream roomFile(file);
        if (!roomFile.is_open())
        {
            throw std::runtime_error("Could not open room JSON: " + file.string());
        }

        const json data = json::parse(roomFile);
        return data.get<utl::RoomData>();
    }
}
