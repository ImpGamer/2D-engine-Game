#pragma once
#include "engine/Component.hpp"
#include "ActionRoom.hpp"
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
    class ActionsRoomsGenerator : public eng::Component
    {
        public:
            ActionsRoomsGenerator(eng::GameObject* gameObject) : eng::Component(gameObject) {}
            
            template <typename T, typename... Args>
            void registerAction(Args&&... args)
            {
                static_assert(std::is_base_of<ActionRoom, T>::value,
                    "T must inherit from ActionRoom");                
                
                eng::GameObject* actionObj = createGameObject(std::format("{} {}", typeid(T).name(), actionsRooms.size() + 1));
                ActionRoom* action = actionObj->addComponent<T>(std::forward<Args>(args)...);
                actionObj->setActive(false);
                
                actionsRooms.push_back(action);
            }

            std::vector<ActionRoom*> chooseActions(unsigned short count, std::mt19937& seed)
            {
                if(count > actionsRooms.size())
                {
                    utl::Debug::warning("Requested {} action but only {} are registered", count, actionsRooms.size());
                    count = actionsRooms.size();
                }

                std::vector<ActionRoom*> chosen(count);
                for(unsigned short i = 0u ; i < count ; i++) 
                {
                    unsigned short index = std::uniform_int_distribution<unsigned short>(0u, actionsRooms.size() - 1)(seed);
                    chosen[i] = actionsRooms[index];
                }

                return chosen;
            }

        private:
            std::vector<ActionRoom*> actionsRooms;
    };
}