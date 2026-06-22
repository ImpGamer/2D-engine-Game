#pragma once
#include "engine/Component.hpp"
#include "utils/Debug.hpp"
#include "graphics/WindowService.hpp"

#include <SFML/System/Vector2.hpp>
#include <SFML/Graphics.hpp>
#include <optional>
#include <filesystem>
#include <string>
#include <functional>

namespace eng { class GameObject; }
namespace comp 
{
    struct OutlineContext 
    {
        std::function<void(bool active)> active;
        std::function<void(sf::Color c)> setColor;
        std::function<void(float thickness)> setThickness;
    };

    class IRendererComponent : public eng::Component 
    {
        public:
            IRendererComponent(eng::GameObject* gameObject) : eng::Component(gameObject) {}

            virtual bool contains(sf::Vector2f point) = 0;

            //Shader methods
            virtual bool loadShader(const std::filesystem::path& path) = 0;
            virtual sf::Shader* getShader() { return shader.has_value() ? &shader.value() : nullptr; }
            void removeShader() { shader.reset(); }
            virtual std::optional<OutlineContext> loadOutline(sf::Color color, float thickness) { return std::nullopt; }

            //size methods
            virtual void fitToSize(sf::Vector2f size) = 0;
            virtual void fullSize() = 0;
            virtual sf::Vector2f getSize() = 0;
        protected:
            std::optional<sf::Shader> shader;
    };

    template<typename T>
    concept Drawable = std::derived_from<T, sf::Drawable>;

    template<Drawable T>
    class RendererComponent : public IRendererComponent 
    {
        public:
            RendererComponent(eng::GameObject* gameObject) : IRendererComponent(gameObject) {}
            virtual void render(sf::RenderWindow& window) override 
            {
                renderObject->setOrigin(transform->getOrigin());
                renderObject->setPosition(transform->getPosition());
                renderObject->setRotation(transform->getRotation());
                renderObject->setScale(transform->getScale());

                sf::RenderStates states;
                if (shader.has_value())
                    states.shader = &shader.value();

                window.draw(*renderObject, states);
            }
            
            bool contains(sf::Vector2f point) override { return renderObject->getGlobalBounds().contains(point); }
            bool loadShader(const std::filesystem::path& path) 
            {
                shader.emplace();
                if(!shader->loadFromFile(path, sf::Shader::Type::Fragment)) 
                {
                    utl::Debug::error("Cannot load {} shader. Verify path", path.string());
                    removeShader();
                    return false;
                }

                return true;
            }

            void fullSize() override { fitToSize(sf::Vector2f(win::WindowService::getWindowSize())); }
            T& getDrawable() { return renderObject.value(); }
        
        protected:
            std::optional<T> renderObject = std::nullopt;
    };
}