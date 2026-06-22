#include "GameObject.hpp"			 // ← primero, es el archivo principal
#include "Component.hpp"			 // ← segundo
#include "graphics/SceneManager.hpp" // ← necesario para winManager.getWindow()
#include "utils/Debug.hpp"

#include <SFML/Graphics.hpp>
#include <fmt/base.h>
#include <stdexcept>
#include <string>

namespace eng
{
	GameObject::GameObject(win::Scene &livingScene, std::string &name) : transform(),
																		 livingScene(livingScene), name(name) {}

	void GameObject::setActive(bool active) { this->isActive = active; }
	
	eng::GameObject *Component::createGameObject() { return createGameObject(""); }
	eng::GameObject* Component::createGameObject(std::string name) 
	{
		if(!gameObject) 
		{
			utl::Debug::error("Component must be attached to gameObject to create a new one");
			return nullptr;
		}

		if(name.empty()) 
		{
			return gameObject->getScene().createGameObject();
		}

		return gameObject->getScene().createGameObject(name);
	}

	void GameObject::update()
	{
		if (!isActive)
			return;

		std::vector<eng::Component *> currentComponents;
		currentComponents.reserve(components.size());

		for (auto &comp : components)
			currentComponents.push_back(comp.get());

		for (auto *comp : currentComponents)
		{
			if (!comp->started)
			{
				comp->start();
				comp->started = true;
			}

			comp->update();
		}

		flushComponents();
	}

	void GameObject::queueDestroy(Component *target)
	{
		if (target == nullptr)
			return;
		pendingComponents.push_back(target);
	}

	void GameObject::flushComponents()
	{
		for (auto *target : pendingComponents)
		{
			auto it = std::find_if(components.begin(), components.end(),
								   [target](const std::unique_ptr<eng::Component> &comp)
								   {
									   return comp.get() == target;
								   });

			if (it != components.end())
				components.erase(it);
		}
		pendingComponents.clear();
	}

	void GameObject::render(sf::RenderWindow &window)
	{
		if (!isActive)
			return;

		for (auto &comp : components)
			comp->render(window);
	}

	void Component::destroy(GameObject *target)
	{
		gameObject->getScene().destroy(target);
	}
	void Component::destroy(Component *target)
	{
		if (target->gameObject == nullptr)
		{
			utl::Debug::error("Target component must be attached to gameObject to be destroyed or deatached");
			return;
		}

		gameObject->queueDestroy(target);
	}

	Component::Component(eng::GameObject *gameObject) : gameObject(gameObject),
		transform(&gameObject->transform) {}
}