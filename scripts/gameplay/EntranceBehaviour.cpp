#include "EntranceBehaviour.hpp"
#include "engine/GameObject.hpp"
#include "components/MouseInteractuable.hpp"
#include "RoomManager.hpp"
#include "utils/Debug.hpp"

#include <SFML/Graphics.hpp>

namespace gmpl 
{
    EntranceBehaviour::EntranceBehaviour(eng::GameObject* gameObject, RoomManager* roomManager)
        : comp::MouseInteractuable(gameObject), roomManager(roomManager) {}
    
    void EntranceBehaviour::setIndexRoom(unsigned index) { this->indexRoom = index; }
    void EntranceBehaviour::onClick()
    {
        roomManager->transitionToRoom(indexRoom);
    }
} 