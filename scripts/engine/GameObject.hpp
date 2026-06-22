#pragma once
#include <vector>
#include <memory>
#include <type_traits>
#include <SFML/Graphics.hpp>
#include <string>

#include "Component.hpp"
#include "graphics/SceneManager.hpp"

namespace eng {
    class Component;

    class GameObject {
    public:
        sf::Transformable transform;
        bool isActive = true;

        explicit GameObject(win::Scene& livingScene, std::string& name);
        void setActive(bool active);
        void update();
        void render(sf::RenderWindow& window);
        win::Scene& getScene() { return livingScene; }
        const win::Scene& getScene() const { return livingScene; }
        const std::string& getName() const { return name; }

        template<typename T, typename... Args>
        T* addComponent(Args&&... args) {
            static_assert(std::is_base_of<eng::Component, T>::value,
                "T must inherit from Component");
            auto comp = std::make_unique<T>(this, std::forward<Args>(args)...);
            T* ptr = comp.get();
            components.emplace_back(std::move(comp));
            return ptr;
        }

        template<typename T>
        T* getComponent() {
            static_assert(std::is_base_of<eng::Component, T>::value,
                "T must inherit from Component");
            for (auto& comp : components) {
                if (auto casted = dynamic_cast<T*>(comp.get()))
                    return casted;
            }
            return nullptr;
        }

        void queueDestroy(eng::Component* target);
    private:
        std::vector<std::unique_ptr<eng::Component>> components;
        std::vector<eng::Component*> pendingComponents;
        win::Scene& livingScene;
        std::string name;

        void flushComponents();
    };
}