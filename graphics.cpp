#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Network.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>

#include <cmath>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <filesystem>
#include <vector>

#include "components/Animator.hpp"
#include "components/SpriteRenderer.hpp"
#include "components/ShapeRenderer.hpp"
#include "engine/Component.hpp"
#include "engine/GameObject.hpp"
#include "graphics/WindowConfig.hpp"
#include "graphics/WindowManager.hpp"
#include "gameplay/rooms/RoomManager.hpp"
#include "gameplay/rooms/RoomsConstructor.hpp"
#include "graphics/SceneManager.hpp"
#include "utils/Debug.hpp"
#include "gameplay/rooms/RoomTransitioner.hpp"
#include "components/AudioSource.hpp"
#include "graphics/WindowService.hpp"
#include "gameplay/player/PlayerEntity.hpp"

int main() {
	const win::Config winConfig{1280U, 720U, "Looping Rooms", 250U};
	win::Manager windowManager(winConfig);
	win::WindowService::provide(&windowManager);
	
	//win::Scene* menuScene = windowManager.createScene();
	//eng::GameObject* backgroundMenu = menuScene->createGameObject("BackgroundMenu");
	//backgroundMenu->addComponent<comp::SpriteRenderer>("textures/backgrounds/background.png")->fullSize();

	//game creation
	win::Scene* gameScene = windowManager.createScene();
	eng::GameObject* roomsObject = gameScene->createGameObject();
	eng::GameObject* player = gameScene->createGameObject("Player");
	eng::GameObject* blackImage = gameScene->createGameObject();
	//Player inyections
	auto* pm = player->addComponent<gmpl::PlayerEntity>();
	
	//Transition image inyections
	comp::ShapeRenderer* shape = blackImage->addComponent<comp::ShapeRenderer>(sf::Color::Black, sf::Vector2f(128.f, 128.f));
	//Rooms Inyections
	roomsObject->addComponent<gmpl::RoomsConstructor>("./rooms");
	auto* roomsMG = roomsObject->addComponent<gmpl::RoomManager>();
	auto* transitioner = roomsObject->addComponent<gmpl::RoomTransitioner>(shape);

	transitioner->onStartTransition += [pm]() {
		pm->getGameObject()->setActive(false);
		pm->move();
	};
	roomsMG->onRoomUpdate += [pm](const utl::NodeRoom* room) 
	{
		eng::GameObject* plObj = pm->getGameObject();
		const auto& data = room->getData();

		plObj->setActive(data.hasPlayer);
		plObj->transform.setPosition(data.playerPosition);
	};

	windowManager.mainLoop();
	return 0;
}