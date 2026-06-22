#include "ShapeRenderer.hpp"
#include "engine/GameObject.hpp"
#include "RendererComponent.hpp"

#include <SFML/Graphics/Color.hpp>
#include <SFML/System/Vector2.hpp>

namespace comp 
{
    ShapeRenderer::ShapeRenderer(eng::GameObject* gameObject, sf::Color color, sf::Vector2f size) 
        : RendererComponent(gameObject)
    {
        renderObject.emplace();
        setColor(color);
        setSize(size);
    }

    void ShapeRenderer::setColor(sf::Color color) { renderObject->setFillColor(color); }
    void ShapeRenderer::setSize(sf::Vector2f size) 
    {
        renderObject->setSize(size);
        transform->setOrigin(size / 2.0f);
    }

    std::optional<OutlineContext> ShapeRenderer::loadOutline(sf::Color color, float thickness) 
    {
        renderObject->setOutlineColor(color);
        renderObject->setOutlineThickness(thickness);

        return OutlineContext{
            [this, thickness](bool active) {
                renderObject->setOutlineThickness(active ? thickness : 0.f);
            },
            [this](sf::Color newColor) {
                renderObject->setOutlineColor(newColor);
            },
            [this](float newThickness) { renderObject->setOutlineThickness(newThickness); }
        };
    }

    void ShapeRenderer::fitToSize(sf::Vector2f targetSize) 
    {
        setSize(targetSize);
        transform->setPosition(targetSize / 2.0f);
    }
    sf::Vector2f ShapeRenderer::getSize() { return renderObject->getSize(); }
}