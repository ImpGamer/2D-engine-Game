#pragma once
#include <vector>
#include <memory>
#include <SFML/System/Vector2.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/Graphics.hpp>
#include <cstdint>
#include "WindowConfig.hpp"

namespace eng { class GameObject; }

namespace win {
    class Scene;

    class Manager {
    public:
        Manager(const Config& config);
        const sf::RenderWindow& getWindow() const;
        sf::Vector2u getWindowSize();
        void setStyle(uint32_t style, bool fullScreen);
        Scene* createScene();
        void mainLoop(unsigned short startScene = 0U);
        sf::Vector2f normalizedToPixels(const sf::Vector2f& normalized);
        
    private:
        void handleEvents();
        std::vector<std::unique_ptr<Scene>> scenes;
        Scene* activeScene = nullptr;
        sf::RenderWindow window;
        sf::Clock clock;
        const Config& config;
    };
}