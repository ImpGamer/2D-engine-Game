#include "WindowManager.hpp"
#include "WindowConfig.hpp"
#include "engine/GameObject.hpp"
#include "engine/Input.hpp"
#include "components/MouseInteractuable.hpp"
#include "Cursor.hpp"
#include "engine/Time.hpp"

#include <SFML/Graphics.hpp>
#include <SFML/System/Clock.hpp>
#include <imgui.h>
#include <imgui-SFML.h>
#include <fmt/base.h>

namespace win
{
    Manager::Manager(const Config &config) : config(config)
    {
        setStyle(sf::Style::Close, true);
        window.setFramerateLimit(config.limitFPS);
    }

    const sf::RenderWindow &Manager::getWindow() const
    {
        return window;
    }

    Scene* Manager::createScene()
    {
        auto scene = std::make_unique<Scene>(this);
        Scene* ptr = scene.get();

        scenes.emplace_back(std::move(scene));
        return ptr;
    }

    void Manager::mainLoop(unsigned short startScene)
    {
        activeScene = scenes.at(startScene).get();
        ImGui::SFML::Init(window);
        Cursor::Init(window);

        while (window.isOpen())
        {
            utl::Time::_deltaTime = clock.restart().asSeconds();
            utl::Time::_elapsed += utl::Time::deltaTime();
            handleEvents();

            activeScene->update();
            window.clear();
            activeScene->render(window);

            ImGui::SFML::Render(window);
            window.display();
        }

        ImGui::SFML::Shutdown();
    }

    void Manager::handleEvents()
    {
        ImGui::SFML::Update(window, clock.restart());
        eng::Input::update(window);

        while (const auto event = window.pollEvent())
        {
            ImGui::SFML::ProcessEvent(window, *event);
            eng::Input::processEvent(*event);

            if (event->is<sf::Event::Closed>())
                window.close();
        }

        comp::MouseInteractuable::resetClickConsumption();
    }

    sf::Vector2u Manager::getWindowSize() { return window.isOpen() ? window.getSize() : sf::Vector2u(0, 0); }
    sf::Vector2f Manager::normalizedToPixels(const sf::Vector2f& normalized) 
    {
        sf::Vector2u windowSize = getWindowSize();
        return 
        {
            normalized.x * static_cast<float>(windowSize.x),
            normalized.y * static_cast<float>(windowSize.y)
        };
    }
    void Manager::setStyle(const uint32_t style, bool fullScreen)
    {
        auto mode = fullScreen
                        ? sf::VideoMode::getDesktopMode()
                        : sf::VideoMode({config.width, config.height});

        window.create(
            mode,
            config.title,
            style);
    }
}
