#include "MouseInteractuable.hpp"
#include "engine/GameObject.hpp"
#include "engine/Input.hpp"
#include "graphics/Cursor.hpp"
#include "RendererComponent.hpp"
#include "utils/Debug.hpp"

#include <filesystem>
#include <SFML/Graphics.hpp>
#include <SFML/Window/Cursor.hpp>
namespace comp 
{
    MouseInteractuable::MouseInteractuable(eng::GameObject* gameObject) : eng::Component(gameObject) {}
    void MouseInteractuable::start() 
    {
        renderer = gameObject->getComponent<IRendererComponent>();
        if(!renderer) 
        {
            utl::Debug::error("Theres no renderer object to apply clickable behaviour");
            return;
        }

        outlineCtx = renderer->loadOutline(sf::Color::White, 3.0f);
    }
    void MouseInteractuable::resetClickConsumption()
    {
        clickConsumed = false;
    }

    void MouseInteractuable::onHover() { win::Cursor::set(sf::Cursor::Type::Hand); }
    void MouseInteractuable::onUnhover() { win::Cursor::set(sf::Cursor::Type::Arrow); }

    void MouseInteractuable::update()
    {
        sf::Vector2f mouse = eng::Input::getMousePosition();
        hovered = renderer->contains(mouse);

        if(outlineCtx.has_value())
            outlineCtx->active(hovered);
        if(hovered && !clickConsumed && eng::Input::getMouseButtonDown(sf::Mouse::Button::Left))
        {
            clickConsumed = true;
            win::Cursor::set(sf::Cursor::Type::Arrow);
            onClick();
        }
        else if(hovered && hasHoverChanged())
        {
            enterHover = hovered;
            onHover();
        } else if(!hovered && hasHoverChanged()) 
        {
            enterHover = hovered;
            onUnhover();
        }
    }

    bool MouseInteractuable::hasHoverChanged() { return enterHover != hovered; }
}
