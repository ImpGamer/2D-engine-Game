#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Network.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>

#include <cmath>
#include <cstdint>
#include <string>

#include "components/Animator.hpp"
#include "components/SpriteRenderer.hpp"
#include "components/ShapeRenderer.hpp"
#include "engine/Component.hpp"
#include "engine/GameObject.hpp"
#include "graphics/WindowConfig.hpp"
#include "graphics/WindowManager.hpp"
#include "gameplay/RoomManager.hpp"
#include "graphics/SceneManager.hpp"
#include "components/MouseInteractuable.hpp"
#include "utils/Debug.hpp"
#include "gameplay/RoomTransitioner.hpp"
#include "components/AudioSource.hpp"
#include "gameplay/ActionsRoomsGenerator.hpp"
#include "gameplay/PatternKeyAction.hpp"
#include "graphics/WindowService.hpp"

int main() {
	const win::Config winConfig{1280U, 720U, "Looping Rooms", 250U};
	win::Manager windowManager(winConfig);
	win::WindowService::provide(&windowManager);
	
	//win::Scene* menuScene = windowManager.createScene();
	//eng::GameObject* backgroundMenu = menuScene->createGameObject("BackgroundMenu");
	//backgroundMenu->addComponent<comp::SpriteRenderer>("textures/backgrounds/background.png")->fullSize();

	//game creation
	win::Scene* gameScene = windowManager.createScene();

	eng::GameObject* background = gameScene->createGameObject();
	comp::SpriteRenderer* backgroundRender = background->addComponent<comp::SpriteRenderer>();
	eng::GameObject* player = gameScene->createGameObject("Player");

	player->addComponent<comp::SpriteRenderer>("textures/player.png", false);

	eng::GameObject* roomManager = gameScene->createGameObject();
	roomManager->addComponent<gmpl::RoomManager>(backgroundRender, player, "./rooms", 3U);

	eng::GameObject* blackImage = gameScene->createGameObject();
	comp::ShapeRenderer* shape = blackImage->addComponent<comp::ShapeRenderer>(sf::Color::Black, sf::Vector2f(128.f, 128.f));
	roomManager->addComponent<gmpl::RoomTransitioner>(blackImage->getComponent<comp::ShapeRenderer>());
	roomManager->addComponent<comp::AudioSource>("sounds/carpet_footsteps.mp3");

	gmpl::ActionsRoomsGenerator* actionsGenerator = roomManager->addComponent<gmpl::ActionsRoomsGenerator>();
	actionsGenerator->registerAction<gmpl::PatternKeyAction>();
	windowManager.mainLoop();
	return 0;
}