#include "Cursor.hpp"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Cursor.hpp>
#include <vector>

namespace win
{
    void Cursor::Init(sf::RenderWindow& win)
    {
        window = &win;
        std::vector<sf::Cursor::Type> preloadCursors = 
        {
            sf::Cursor::Type::Arrow,
            sf::Cursor::Type::Hand
        };

        for(auto cursor : preloadCursors)
        {
            uint32_t key = static_cast<uint32_t>(cursor);
            cursors[key] = sf::Cursor::createFromSystem(cursor);
        }

        set(sf::Cursor::Type::Arrow);
    }

    void Cursor::set(sf::Cursor::Type type)
    {
        if(!window) return;

        uint32_t key = static_cast<uint32_t>(type);
        if(!cursors.contains(key))
            cursors[key] = sf::Cursor::createFromSystem(type);
        
        if(cursors[key].has_value())
            window->setMouseCursor(cursors[key].value());
    }
}