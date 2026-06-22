#pragma once

#include <SFML/Window/Cursor.hpp>
#include <unordered_map>
#include <SFML/Graphics/RenderWindow.hpp>

namespace win 
{
    class Cursor 
    {
        public:
            static void Init(sf::RenderWindow& window);
            static void set(sf::Cursor::Type type);

        private:
            static inline std::unordered_map<uint32_t, std::optional<sf::Cursor>> cursors;
            static inline sf::RenderWindow* window = nullptr;
    };
}