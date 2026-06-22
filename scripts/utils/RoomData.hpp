#pragma once
#include <string>
#include <SFML/System/Vector2.hpp>
#include <vector>
#include <nlohmann/json.hpp>
#include <algorithm>
#include "graphics/WindowService.hpp"

namespace utl {
    struct Entrance {
        float rotation;
        sf::Vector2f position;
    };

    struct NestedRooms {
        unsigned short min;
        std::vector<Entrance> entrances;
    };

    struct RoomData {
        std::string background;
        bool hasPlayer;
        sf::Vector2f playerPosition;
        NestedRooms next_rooms;

        unsigned short maxConnections() const { return static_cast<unsigned short>(next_rooms.entrances.size()); }
    };

    inline sf::Vector2f vector2FromJson(const nlohmann::json& j) {
        const sf::Vector2f clampedVector(
            std::clamp(j.at("x").get<float>(), 0.f, 1.f),
            std::clamp(j.at("y").get<float>(), 0.f, 1.f)
        );

        return win::WindowService::normalizedToPixels(clampedVector);
    }

    inline void from_json(const nlohmann::json& j, Entrance& entrance) {
        j.at("rotation").get_to(entrance.rotation);
        entrance.position = vector2FromJson(j.at("position"));
    }

    inline void from_json(const nlohmann::json& j, NestedRooms& rooms) {
        j.at("min").get_to(rooms.min);
        j.at("entrances").get_to(rooms.entrances);

        if(rooms.min > rooms.entrances.size()) throw std::runtime_error("Min entrances cannot be greater than total entrances");
    }

    inline void from_json(const nlohmann::json& j, RoomData& roomData) {
        j.at("background").get_to(roomData.background);
        j.at("hasPlayer").get_to(roomData.hasPlayer);
        roomData.playerPosition = vector2FromJson(j.at("playerPosition"));

        j.at("next_rooms").get_to(roomData.next_rooms);
    }
}
