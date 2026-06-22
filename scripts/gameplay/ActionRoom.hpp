#pragma once
#include <functional>
#include <filesystem>
#include "engine/Component.hpp"
#include "utils/Debug.hpp"
#include "engine/GameObject.hpp"

namespace comp { class SpriteRenderer; }
namespace utl { class NodeRoom; }

namespace gmpl
{
    struct ContextRoom
    {
        std::function<void(const std::filesystem::path& path)> setBackground;
        eng::GameObject* player;
        utl::NodeRoom* room;

        std::function<void(unsigned i, bool active)> setEntranceActive;
        std::function<unsigned()> getEntranceCount;
    };

    class ActionRoom : public eng::Component
    {
        public:
            ActionRoom(eng::GameObject* go) : eng::Component(go) {}
            virtual ~ActionRoom() = default;
            void onEnterGuard(const ContextRoom& inCtx)
            {
                if(actionTriggered)
                {
                    utl::Debug::log("{} has already activated", gameObject->getName());
                    return;
                }
                
                ctx = inCtx;
                gameObject->setActive(true);
                actionTriggered = true;
                onEnter();
            }

            void update() override
            {
                if(!ctx.has_value()) return;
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
            bool isActionDone() { return this->actionTriggered; }
            virtual bool modifyScene() = 0;
            
            protected:
            virtual void onExit() {}
            virtual void onEnter() {}
            virtual void onAction() {}

            std::optional<ContextRoom> ctx = std::nullopt;
            bool actionTriggered = false;
    };
}