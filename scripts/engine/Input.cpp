#include "Input.hpp"

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>
#include <unordered_map>

namespace eng
{
    void Input::update(const sf::RenderWindow& window)
    {
        mouseDown.clear();
        mouseUp.clear();
        keyDown.clear();
        keyUp.clear();

        mousePosition = window.mapPixelToCoords(sf::Mouse::getPosition(window));
    }

    void Input::processEvent(const sf::Event& event)
    {
        if (const auto* e = event.getIf<sf::Event::MouseButtonPressed>()) {
            int btn = static_cast<int>(e->button);
            if (!mouseHeld[btn]) mouseDown[btn] = true; // Solo si no estaba held
            mouseHeld[btn] = true;
        }
        else if (const auto* e = event.getIf<sf::Event::MouseButtonReleased>()) {
            int btn = static_cast<int>(e->button);
            mouseHeld[btn] = false;
            mouseUp[btn]   = true;
        }
        else if (const auto* e = event.getIf<sf::Event::KeyPressed>()) {
            int key = static_cast<int>(e->code);
            if (!keyHeld[key]) keyDown[key] = true;
            keyHeld[key] = true;
        }
        else if (const auto* e = event.getIf<sf::Event::KeyReleased>()) {
            int key = static_cast<int>(e->code);
            keyHeld[key] = false;
            keyUp[key]   = true;
        }
    }

    bool Input::getMouseButton(sf::Mouse::Button button)    { return mouseHeld[static_cast<int>(button)]; }
    bool Input::getMouseButtonDown(sf::Mouse::Button button){ return mouseDown[static_cast<int>(button)]; }
    bool Input::getMouseButtonUp(sf::Mouse::Button button)  { return mouseUp[static_cast<int>(button)];   }
    bool Input::mouseTriggered() { return !mouseDown.empty(); }
    sf::Vector2f Input::getMousePosition()                  { return mousePosition; }

    bool Input::getKey(sf::Keyboard::Key key)    { return keyHeld[static_cast<int>(key)]; }
    bool Input::getKeyDown(sf::Keyboard::Key key){ return keyDown[static_cast<int>(key)]; }
    bool Input::getKeyUp(sf::Keyboard::Key key)  { return keyUp[static_cast<int>(key)];   }
    bool Input::keyTriggered() { return !keyDown.empty(); }
}