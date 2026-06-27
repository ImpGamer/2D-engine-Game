#pragma once
#include <functional>
#include <filesystem>
#include <optional>

#include "engine/Component.hpp"
#include "utils/Debug.hpp"
#include "engine/GameObject.hpp"

namespace comp { class SpriteRenderer; }
namespace utl { class NodeRoom; }

namespace gmpl
{
    class ConsumibleAction : public eng::Component
    {
        public:
            ConsumibleAction(eng::GameObject* go) : eng::Component(go) {}
            virtual ~ConsumibleAction() = default;
            void onEnterGuard()
            {
                if(actionTriggered)
                {
                    utl::Debug::log("{} has already activated", gameObject->getName());
                    return;
                }
                
                gameObject->setActive(true);
                actionTriggered = true;
                onEnter();
            }

            void update() override
            {
                if(!actionTriggered) return;
                onAction();
            }
            void onExitGuard() 
            {
                if(!actionTriggered) 
                {
                    utl::Debug::warning("The action room {} has not triggered to be stopped", gameObject->getName());
                    return;
                }

                gameObject->setActive(false);
                onExit();
            }
            
            bool isActionDone() { return actionTriggered; }
            virtual bool modifyScene() = 0;
            
            protected:
                virtual void onExit() {}
                virtual void onEnter() {}
                virtual void onAction() {}

                bool actionTriggered = false;
    };
}