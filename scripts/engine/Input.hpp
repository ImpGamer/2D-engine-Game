#pragma once 
#include <SFML/Graphics.hpp>
#include <unordered_map>

namespace eng {
    class Input 
    {
        public:
            static void update(const sf::RenderWindow& window);
            static void processEvent(const sf::Event& event);

            //Mouse Input
            static bool getMouseButton(sf::Mouse::Button button); //Hold
            static bool getMouseButtonDown(sf::Mouse::Button button); //Pressed
            static bool getMouseButtonUp(sf::Mouse::Button button); //Released
            static bool mouseTriggered();
            static sf::Vector2f getMousePosition();

            //KeyBoard
            static bool getKey(sf::Keyboard::Key key); //Hold
            static bool getKeyDown(sf::Keyboard::Key key); //Pressed
            static bool getKeyUp(sf::Keyboard::Key key); //released
            static bool keyTriggered();
        private:
            static inline sf::Vector2f mousePosition;
            static inline std::unordered_map<int, bool> mouseHeld;
            static inline std::unordered_map<int, bool> mouseDown;   // Solo true 1 frame
            static inline std::unordered_map<int, bool> mouseUp;     // Solo true 1 frame

            // Keyboard
            static inline std::unordered_map<int, bool> keyHeld;
            static inline std::unordered_map<int, bool> keyDown;
            static inline std::unordered_map<int, bool> keyUp;
    };
}