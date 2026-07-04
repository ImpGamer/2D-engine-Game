#include "Node.hpp"
#include "Debug.hpp"
#include "Mathf.hpp"

#include <vector>
#include <unordered_map>
#include <queue>
#include <unordered_set>

namespace utl
{
    NodeRoom::NodeRoom(const RoomData &data) : Node<RoomData>(data)
    {
        const unsigned short minConnections = data.next_rooms.min;
        const unsigned short maxConnections = getMaxConnections();

        desiredConnections = static_cast<unsigned short>(Mathf::randomInt(minConnections, maxConnections));
    }

    const std::vector<Entrance> &NodeRoom::getFixedEntrances()
    {
        if (fixedEntrances.empty())
        {
            fixedEntrances = data.next_rooms.entrances;
            Mathf::shake_array(fixedEntrances);
        }
        return fixedEntrances;
    }

    bool NodeRoom::addConnection(NodeRoom *connection)
    {
        if (!canAddConnection())
        {
            Debug::warning("[NodeRoom::addConnection] REJECTED — {} → {} | reason: caller at capacity (desired: {}, current: {})",
                           getId(), connection->getId(), desiredConnections, currentConnections());
            return false;
        }
        if (!connection->canAddConnection())
        {
            Debug::warning("[NodeRoom::addConnection] REJECTED — {} → {} | reason: target at capacity (desired: {}, current: {})",
                           getId(), connection->getId(), connection->getDesiredConnections(), connection->currentConnections());
            return false;
        }

        bool state = Node<RoomData>::addConnection(static_cast<Node<RoomData> *>(connection));
        if (state)
        {
            Debug::log("[NodeRoom::addConnection] OK — {} | desired: {} | current: {} | max: {}",
                       getId(), desiredConnections, currentConnections(), data.maxConnections());

            Debug::log("[NodeRoom::addConnection] OK — {} | desired: {} | current: {} | max: {}",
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

        if (connection->currentConnections() >= connection->getMaxConnections())
        {
            Debug::warning("[NodeRoom::tryForceConnection] REJECTED — {} → {} | reason: target at max ({}/{})",
                           getId(), connection->getId(), connection->currentConnections(), connection->getMaxConnections());
            return false;
        }
        bool state = Node<RoomData>::addConnection(static_cast<Node<RoomData> *>(connection));
        if (state)
        {
            Debug::log("[NodeRoom::tryForceConnection] OK — {} | desired: {} | current: {} | max: {}",
                       getId(), desiredConnections, currentConnections(), data.maxConnections());

            Debug::log("[NodeRoom::tryForceConnection] OK — {} | desired: {} | current: {} | max: {}",
                       connection->getId(), connection->getDesiredConnections(), connection->currentConnections(),
                       connection->data.maxConnections());
        }
        return state;
    }

    unsigned NodeRoom::getDistanceTo(NodeRoom *room)
    {
        if (room == this)
            return 0U;

        // Cache hit
        auto it = distances.find(room);
        if (it != distances.end())
            return it->second;

        std::queue<NodeRoom *> queue;
        std::unordered_set<NodeRoom *> localVisited;

        queue.push(this);
        localVisited.insert(this);
        unsigned distance = 0U;
        bool found = false;

        while (!queue.empty() && !found)
        {
            std::size_t levelSize = queue.size();
            distance++;

            for (std::size_t i = 0; i < levelSize && !found; i++)
            {
                NodeRoom *current = queue.front();
                queue.pop();

                for (std::size_t j = 0; j < current->currentConnections(); j++)
                {
                    NodeRoom *neighbor = dynamic_cast<NodeRoom*>(current->getConnection(j));

                    if (distances.contains(neighbor))
                        continue;
                    if (localVisited.contains(neighbor))
                        continue;

                    localVisited.insert(neighbor);
                    distances.emplace(neighbor, distance);

                    if (neighbor == room)
                    {
                        found = true;
                        break;
                    }

                    queue.push(neighbor);
                }
            }
        }

        if (!found && !distances.contains(room))
            distances[room] = UINT_MAX;

        return distances.at(room);
    }

    int NodeRoom::getMaxDistance()
    {
        if (maxDistance != -1)
            return maxDistance;

        std::queue<NodeRoom *> queue;
        std::unordered_set<NodeRoom *> visited;

        queue.push(this);
        visited.insert(this);

        while (!queue.empty())
        {
            NodeRoom *current = queue.front();
            queue.pop();

            for (std::size_t i = 0; i < current->currentConnections(); i++)
            {
                NodeRoom *neighbor = dynamic_cast<NodeRoom*>(current->getConnection(i));

                if (visited.contains(neighbor))
                    continue;

                visited.insert(neighbor);

                unsigned d = getDistanceTo(neighbor);

                if (d != UINT_MAX && static_cast<int>(d) > maxDistance)
                    maxDistance = static_cast<int>(d);

                queue.push(neighbor);
            }
        }

        return maxDistance;
    }

    std::vector<NodeRoom *> NodeRoom::getRoomsAtDistance(unsigned d)
    {
        if (d == 0U)
            return { this };

        std::vector<NodeRoom *> result;

        if (!distances.empty())
        {
            bool cacheComplete = true;

            for (auto &[node, dist] : distances)
            {
                if (dist == d && node != this)
                    result.push_back(node);

                if (dist < d)
                    cacheComplete = false;
            }
            if (cacheComplete)
                return result;

            result.clear();
        }

        std::unordered_set<NodeRoom *> visited;
        std::queue<NodeRoom *> queue;

        visited.insert(this);
        queue.push(this);
        unsigned currentDistance = 0U;

        while (!queue.empty())
        {
            std::size_t levelSize = queue.size();
            currentDistance++;

            for (std::size_t i = 0; i < levelSize; i++)
            {
                NodeRoom *current = queue.front();
                queue.pop();

                for (std::size_t j = 0; j < current->currentConnections(); j++)
                {
                    NodeRoom *neighbor = dynamic_cast<NodeRoom*>(current->getConnection(j));

                    if (visited.contains(neighbor))
                        continue;

                    visited.insert(neighbor);
                    distances.emplace(neighbor, currentDistance);

                    if (currentDistance == d)
                        result.push_back(neighbor);
                    else
                        queue.push(neighbor);
                }
            }

            if (currentDistance == d)
                break;
        }

        return result;
    }

    bool NodeRoom::isConnectedTo(NodeRoom *node) const
    {
        return Node<RoomData>::isConnectedTo(static_cast<Node<RoomData> *>(node));
    }

    bool NodeRoom::canAddConnection() const
    {
        return currentConnections() < desiredConnections;
    }
}
