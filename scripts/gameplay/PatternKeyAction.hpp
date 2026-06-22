#pragma once
#include "engine/Component.hpp"
#include "ActionRoom.hpp"

#include <filesystem>

namespace eng { class GameObject; }
namespace gmpl 
{
    class PatternKeyAction : public ActionRoom
    {
        public:
            explicit PatternKeyAction(eng::GameObject* gameObject);
            bool modifyScene() override;
        protected:
            void onExit() override;
            void onEnter() override;
            void onAction() override;
        private:
            sf::Keyboard::Key selectedPattern[4];
            static inline sf::Keyboard::Key patterns[4][4] = 
            {
                { sf::Keyboard::Key::W, sf::Keyboard::Key::A, sf::Keyboard::Key::S, sf::Keyboard::Key::D },
                { sf::Keyboard::Key::Up, sf::Keyboard::Key::Left, sf::Keyboard::Key::Down, sf::Keyboard::Key::Right },
                { sf::Keyboard::Key::I, sf::Keyboard::Key::J, sf::Keyboard::Key::K, sf::Keyboard::Key::L },
                { sf::Keyboard::Key::T, sf::Keyboard::Key::F, sf::Keyboard::Key::G, sf::Keyboard::Key::H }
            };
    };
}