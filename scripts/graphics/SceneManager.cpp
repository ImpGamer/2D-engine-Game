#include "SceneManager.hpp"
#include "WindowManager.hpp"

#include "engine/GameObject.hpp"
#include <SFML/Graphics/RenderWindow.hpp>
#include <string>

namespace win
{
    Scene::Scene(win::Manager *windowManager) : windowManager(windowManager) {}

    eng::GameObject *Scene::createGameObject(std::string name)
    {
        auto obj = std::make_unique<eng::GameObject>(*this, name);
        eng::GameObject *ptr = obj.get();

        liveGameObjects.emplace_back(std::move(obj));
        return ptr;
    }

    eng::GameObject* Scene::createGameObject() 
    {
        std::string objectName = std::format("GameObject {}", liveGameObjects.size() + 1);
        return createGameObject(objectName);
    }

    void Scene::destroy(eng::GameObject *obj)
    {
        if (obj == nullptr)
            return;
        pendingDestruction.push_back(obj);
    }

    void Scene::flushDestroy()
    {
        for (auto *target : pendingDestruction)
        {
            auto it = std::find_if(liveGameObjects.begin(), liveGameObjects.end(),
                                   [target](const std::unique_ptr<eng::GameObject> &obj)
                                   {
                                       return obj.get() == target;
                                   });

            if (it != liveGameObjects.end())
                liveGameObjects.erase(it);
        }
        pendingDestruction.clear();
    }

    void Scene::update()
    {
        std::vector<eng::GameObject*> current;
        current.reserve(liveGameObjects.size());

        for(auto& obj : liveGameObjects)
            current.push_back(obj.get());

        for(eng::GameObject* obj : current)
            obj->update();

        flushDestroy();
    }

    void Scene::render(sf::RenderWindow &window)
    {
        for (auto &obj : liveGameObjects)
        {
            obj->render(window);
        }
    }
}