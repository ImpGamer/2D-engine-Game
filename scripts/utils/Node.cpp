#include "Node.hpp"
#include "utils/Debug.hpp"

#include <random>
#include <algorithm>
#include <random>

namespace utl
{
    std::random_device NodeRoom::rd;
    std::mt19937 NodeRoom::gen(NodeRoom::rd());

    NodeRoom::NodeRoom(const RoomData &data) : Node<RoomData>(data)
    {
        const unsigned short minConnections = data.next_rooms.min;
        const unsigned short maxConnections = getMaxConnections();

        desiredConnections = std::uniform_int_distribution<unsigned short>(
            minConnections, maxConnections)
        (gen);
    }

    const std::vector<Entrance>& NodeRoom::getFixedEntrances()
    {
        if(fixedEntrances.empty())
        {
            fixedEntrances = data.next_rooms.entrances;
            std::shuffle(fixedEntrances.begin(), fixedEntrances.end(), gen);
        }
        return fixedEntrances;
    }

    bool NodeRoom::addConnection(NodeRoom *connection)
    {
        if (!canAddConnection())
        {
            utl::Debug::warning("[NodeRoom::addConnection] REJECTED — {} → {} | reason: caller at capacity (desired: {}, current: {})",
                            getId(), connection->getId(), desiredConnections, currentConnections());
            return false;
        }
        if (!connection->canAddConnection())
        {
            utl::Debug::warning("[NodeRoom::addConnection] REJECTED — {} → {} | reason: target at capacity (desired: {}, current: {})",
                            getId(), connection->getId(), connection->getDesiredConnections(), connection->currentConnections());
            return false;
        }

        bool state = Node<RoomData>::addConnection(static_cast<Node<RoomData> *>(connection));
        if (state) 
        {
            utl::Debug::log("[NodeRoom::addConnection] OK — {} | desired: {} | current: {} | max: {}",
                getId(), desiredConnections, currentConnections(), data.maxConnections());

            utl::Debug::log("[NodeRoom::addConnection] OK — {} | desired: {} | current: {} | max: {}",
                connection->getId(), connection->getDesiredConnections(), connection->currentConnections(), 
                connection->data.maxConnections());
        }
        return state;
    }

    bool NodeRoom::tryForceConnection(NodeRoom *connection)
    {
        if (currentConnections() >= getMaxConnections())
        {
            utl::Debug::warning("[NodeRoom::tryForceConnection] REJECTED — {} → {} | reason: caller at max ({}/{})",
                getId(), connection->getId(), currentConnections(), getMaxConnections());
            return false;
        }
        
        if(connection->currentConnections() >= connection->getMaxConnections())
        {
            utl::Debug::warning("[NodeRoom::tryForceConnection] REJECTED — {} → {} | reason: target at max ({}/{})",
                getId(), connection->getId(), connection->currentConnections(), connection->getMaxConnections());
            return false;
        }
        bool state = Node<RoomData>::addConnection(static_cast<Node<RoomData> *>(connection));
        if(state) 
        {
            utl::Debug::log("[NodeRoom::tryForceConnection] OK — {} | desired: {} | current: {} | max: {}",
                getId(), desiredConnections, currentConnections(), data.maxConnections());

            utl::Debug::log("[NodeRoom::tryForceConnection] OK — {} | desired: {} | current: {} | max: {}",
                connection->getId(), connection->getDesiredConnections(), connection->currentConnections(), 
                connection->data.maxConnections());
        }
        return state;
    }

    bool NodeRoom::isConnectedTo(NodeRoom* node) const {
        return Node<RoomData>::isConnectedTo(static_cast<Node<RoomData>*>(node));
    }

    bool NodeRoom::canAddConnection() const
    {
        return currentConnections() < desiredConnections;
    }
}
