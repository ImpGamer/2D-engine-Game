#include "RoomManager.hpp"

#include "utils/RoomData.hpp"
#include "utils/Node.hpp"
#include "engine/GameObject.hpp"
#include "engine/Component.hpp"
#include "components/SpriteRenderer.hpp"
#include "utils/Debug.hpp"
#include "components/MouseInteractuable.hpp"
#include "RoomTransitioner.hpp"
#include "RoomsConstructor.hpp"
#include "utils/Mathf.hpp"

#include <SFML/Graphics.hpp>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <memory>
#include <vector>

namespace gmpl
{
    RoomManager::RoomManager(eng::GameObject *gameObject) : eng::Component(gameObject)
        {
            background = gameObject->addComponent<comp::SpriteRenderer>();
        }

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
            
            comp::MouseInteractuable* behaviour = entranceObject->addComponent<comp::MouseInteractuable>();
            entranceObject->setActive(false);
            entranceObjects.emplace_back(entranceObject, behaviour);
        }

        for(unsigned i = 0u ; i < room->currentConnections(); i++) 
            entranceObjects.at(i).second->onClick = [this, i]() { transitionToRoom(i); };

        const utl::RoomData &data = room->getData();
        setBackground(data.background);

        const auto& roomEntrances = room->getFixedEntrances();
        for (unsigned i = 0u; i < room->currentConnections(); i++)
        {
            const utl::Entrance &entrance = roomEntrances.at(i);
            eng::GameObject *entranceObject = entranceObjects.at(i).first;

            entranceObject->transform.setPosition(entrance.position);
            entranceObject->transform.setRotation(sf::degrees(entrance.rotation));
            entranceObject->setActive(true);
        }

        onRoomUpdate(room);
    }

    void RoomManager::transitionToRoom(unsigned int nextRoom)
    {
        if (!room)
        {
            utl::Debug::error("Error: current room is null cannot acces to connections");
            return;
        }

        utl::Node<utl::RoomData> *connection = room->getConnection(static_cast<std::size_t>(nextRoom));
        room = dynamic_cast<utl::NodeRoom *>(connection);
        for (auto& [obj, _] : entranceObjects)
            obj->setActive(false);

        utl::Debug::log("Moving to node {}", connection->getId());
        if (transitioner)
            transitioner->startTransition(0.4f, 2.f, 0.5f);
        else
        {
            utl::Debug::warning("No transitioner, immediate update");
            updateRoom();
        }
    }

    void RoomManager::start()
    {
        auto* constructor = gameObject->getComponent<RoomsConstructor>();
        if(!constructor) 
        {
            utl::Debug::error("No constructor rooms component, cannot continue with initialization.");
            return;
        }

        if(!constructor->build(5U, 33.3f))
            return;

        if(transitioner = gameObject->getComponent<RoomTransitioner>())
            transitioner->onEndTransition += [this]() { updateRoom(); };

        room = constructor->getRoom(0U);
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
}
