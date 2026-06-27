#pragma once
#include "engine/Component.hpp"
#include "ConsumibleAction.hpp"
#include "utils/Debug.hpp"

#include <vector>
#include <unordered_map>
#include <algorithm>
#include <typeinfo>
#include <format>

namespace eng { class GameObject; }
namespace comp { class SpriteRenderer; }
namespace gmpl 
{
    class ConsumableRecorder : public eng::Component
    {
        public:
            ConsumableRecorder(eng::GameObject* gameObject) : eng::Component(gameObject) {}
            
            template <typename T, typename... Args>
            void registerAction(Args&&... args)
            {
                static_assert(std::is_base_of<ConsumibleAction, T>::value,
                    "T must inherit from ConsumibleAction");                
                
                eng::GameObject* actionObj = createGameObject(std::format("{} {}", typeid(T).name(), actionsRooms.size() + 1));
                ConsumibleAction* action = actionObj->addComponent<T>(std::forward<Args>(args)...);
                actionObj->setActive(false);
                
                actionsRooms.push_back(action);
            }

            std::vector<ConsumibleAction*> chooseActions(const unsigned short count)
            {
                if(actionsRooms.empty()) 
                {
                    utl::Debug::warning("No consumible actions registered");
                    return std::vector<ConsumibleAction*>();
                }

                std::vector<ConsumibleAction*> chosen(count);
                for(unsigned short i = 0u ; i < count ; i++) 
                {
                    const int index = actionsRooms.size() > 1 
                        ? utl::Mathf::randomInt(0, static_cast<int>(actionsRooms.size()) - 1)
                        : 0;
                    chosen[i] = actionsRooms[index];
                }

                return chosen;
            }

        private:
            std::vector<ConsumibleAction*> actionsRooms;
    };
}