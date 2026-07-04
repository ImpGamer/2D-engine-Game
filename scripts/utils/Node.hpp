#pragma once
#include "RoomData.hpp"
#include "utils/Debug.hpp"
#include "gameplay/rooms/ConsumibleAction.hpp"

#include <memory>
#include <vector>
#include <string>
#include <unordered_map>

namespace utl
{
    template <typename T>
    class Node
    {
    private:
        inline static unsigned int counter = 0u;

    protected:
        std::vector<Node<T> *> connections;
        unsigned int id;
        T data;

    public:
        Node(const T &data) : data(data), id(++counter) {}
        virtual ~Node() = default;

        const T& getData() const { return data; }

        bool addConnection(Node<T> *connection)
        {
            if (!connection || connection == this)
            {
                utl::Debug::warning("[Node::addConnection] REJECTED — {} | reason: {}",
                                getId(), !connection ? "null pointer" : "self-connection attempt");
                return false;
            }
            if (isConnectedTo(connection))
            {
                utl::Debug::warning("[Node::addConnection] REJECTED — {} → {} | reason: already connected",
                                getId(), connection->getId());
                return false;
            }

            if (!connection->isConnectedTo(this))
            {
                connections.push_back(connection);
                connection->connections.push_back(this);

                utl::Debug::log("[Node::addConnection] LINKED — {} → {} | {}'s connections: {}",
                                getId(), connection->getId(), getId(), currentConnections());
                utl::Debug::log("[Node::addConnection] LINKED — {} → {} | {}'s connections: {}",
                                connection->getId(), getId(), connection->getId(), connection->currentConnections());
                return true;
            }

            return false;
        }

        inline bool isConnectedTo(Node<T> *node) const
        {
            if (node == this)
                return true;
            return std::find(connections.begin(), connections.end(), node) != connections.end();
        }

        unsigned currentConnections() const { return static_cast<unsigned>(connections.size()); }
        Node<T> *getConnection(std::size_t index) const
        {
            if (index >= connections.size())
                return nullptr;
            return connections[index];
        }

        unsigned int getId() { return id; }
    };

    class NodeRoom : public Node<RoomData>
    {
    public:
        NodeRoom(const RoomData &data);
        bool addConnection(NodeRoom *connection);
        bool tryForceConnection(NodeRoom *connection);

        bool canAddConnection() const;
        bool isConnectedTo(NodeRoom* node) const;
        unsigned short getDesiredConnections() { return desiredConnections; }
        unsigned short getMaxConnections() { return data.maxConnections(); }
        unsigned getDistanceTo(NodeRoom* room);
        int getMaxDistance();
        std::vector<NodeRoom*> getRoomsAtDistance(unsigned d);
        const std::vector<Entrance>& getFixedEntrances();
        
    private:
        unsigned short desiredConnections = 0u;
        std::unordered_map<NodeRoom*, unsigned> distances;
        int maxDistance = -1;

        std::vector<utl::Entrance> fixedEntrances;
    };
}
