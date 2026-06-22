#include "PatternKeyAction.hpp"
#include "ActionRoom.hpp"
#include "engine/GameObject.hpp"
#include "engine/Component.hpp"
#include "utils/Debug.hpp"
#include "utils/Node.hpp"
#include "engine/Input.hpp"

namespace gmpl
{
    PatternKeyAction::PatternKeyAction(eng::GameObject* gameObject) : ActionRoom(gameObject) {}
    void PatternKeyAction::onEnter() {}
    void PatternKeyAction::onAction() 
    {
        if(eng::Input::keyTriggered()) 
        {
            if(eng::Input::getKeyDown(sf::Keyboard::Key::Space)) {
                utl::Debug::log("Right! Space pressed");
            } else {
                utl::Debug::log("Wrong!");
            }
        }
    }
    void PatternKeyAction::onExit() 
    {
        utl::Debug::log("{} stopped behaviour", gameObject->getName());
    }
    bool PatternKeyAction::modifyScene() { return true; }
}