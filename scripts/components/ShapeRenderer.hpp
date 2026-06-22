#pragma once
#include <components/RendererComponent.hpp>
#include <SFML/System/Vector2.hpp>
#include <optional>

namespace eng { class GameObject; }

namespace comp
{
    class ShapeRenderer : public comp::RendererComponent<sf::RectangleShape>
    {
        public:
            ShapeRenderer(eng::GameObject* gameObject, sf::Color color, sf::Vector2f size);
            void setColor(sf::Color color);
            void setSize(sf::Vector2f size);
            std::optional<OutlineContext> loadOutline(sf::Color color, float thickness) override;

            void fitToSize(sf::Vector2f size) override;
            sf::Vector2f getSize() override;
    };
}
