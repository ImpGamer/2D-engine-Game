#pragma once
#include <SFML/Graphics.hpp>
#include <string>

namespace eng {
    class GameObject;

    class Component {
    protected:
        bool started = false;
        eng::GameObject* gameObject = nullptr;

    public:
        sf::Transformable* transform = nullptr;
        Component(eng::GameObject* gameObject);
        virtual ~Component() = default;
        virtual void start() {}
        virtual void update() {}
        virtual void render(sf::RenderWindow& window) {}

        GameObject* createGameObject();
        GameObject* createGameObject(std::string);
        void destroy(GameObject* target);
        void destroy(Component* target);

        eng::GameObject* getGameObject() const { return gameObject; }
        friend class eng::GameObject;
    };
}