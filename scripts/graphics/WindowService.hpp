#pragma once
#include "WindowManager.hpp"
#include <SFML/System/Vector2.hpp>

namespace win 
{
    class WindowService 
    {
        public:
            static void provide(Manager* manager) { instance = manager; }
            static sf::Vector2u getWindowSize() 
            {
                return instance->getWindowSize();
            }

            static sf::Vector2f normalizedToPixels(const sf::Vector2f& normalized) 
            {
                return instance->normalizedToPixels(normalized);
            }

        private:
            static inline Manager* instance = nullptr;
    };
}