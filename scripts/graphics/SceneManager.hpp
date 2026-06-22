#pragma once

#include "WindowManager.hpp"
#include "engine/GameObject.hpp"
#include <vector>
#include <memory>
#include <SFML/Graphics/RenderWindow.hpp>
#include <string>

namespace win {
    class Scene {
        public:
            Scene(win::Manager*);
            eng::GameObject* createGameObject(std::string);
            eng::GameObject* createGameObject();

            void destroy(eng::GameObject* obj);
            void update();
            friend class Manager;
            
        private:
            void render(sf::RenderWindow& window);
            void flushDestroy();
            win::Manager* windowManager;
            std::vector<std::unique_ptr<eng::GameObject>> liveGameObjects;
            std::vector<eng::GameObject*> pendingDestruction;
    };
}