#include "SpriteRenderer.hpp"
#include "RendererComponent.hpp"
#include "engine/Component.hpp"
#include "engine/GameObject.hpp"
#include "utils/Debug.hpp"

#include <stdexcept>
#include <SFML/Graphics.hpp>
#include <filesystem>
#include <memory>
#include <string>

namespace comp
{
	SpriteRenderer::SpriteRenderer(eng::GameObject *gameObject, const std::filesystem::path &path, bool saveInMemory)
		: RendererComponent(gameObject)
	{
		setTexture(path, saveInMemory);
		renderObject.emplace(texture);
	}
	SpriteRenderer::SpriteRenderer(eng::GameObject* gameObject) : RendererComponent(gameObject)
	{
		texture = defaultTexture({ 128u, 128u });
		renderObject.emplace(texture);

		rearrange(); 
	}

	sf::Texture SpriteRenderer::defaultTexture(sf::Vector2u size)
	{
		return sf::Texture(sf::Image(size, sf::Color::White));
	}

	void SpriteRenderer::render(sf::RenderWindow &window)
	{
		renderObject->setTexture(texture);
		RendererComponent::render(window);
	}

	void SpriteRenderer::fitToSize(sf::Vector2f targetSize)
	{
		sf::Vector2f spriteSize = getSize();
		float scaleX = targetSize.x / spriteSize.x;
		float scaleY = targetSize.y / spriteSize.y;

		transform->setPosition(targetSize / 2.0f);
		transform->setScale({ scaleX, scaleY });
	}

	void SpriteRenderer::setTexture(const std::filesystem::path &texturePath, bool saveInMemory)
	{
		const std::string pathString = texturePath.string();
		auto it = memoryTextures.find(pathString);
		if(it != memoryTextures.end()) 
		{
			utl::Debug::log("{} used from memory", texturePath.string());
			texture = it->second;
			rearrange();
			return;
		}

		const bool couldLoad = std::filesystem::exists(texturePath) && texture.loadFromFile(texturePath);
		if (!couldLoad) 
		{
			texture = defaultTexture({ 128u, 128u });
			utl::Debug::error("Could not load texture {}. Verify path.", pathString);
		}

		rearrange();
		if(!saveInMemory || !couldLoad) return;
		memoryTextures.emplace(pathString, texture);
	}

	void SpriteRenderer::rearrange() 
	{
		sf::Vector2f size = getSize();
		transform->setOrigin(sf::Vector2f(size) / 2.0f);
		renderObject->setTextureRect(sf::IntRect({0, 0}, sf::Vector2i(size)));
	}

	std::optional<OutlineContext> SpriteRenderer::loadOutline(sf::Color color, float thickness) 
	{
		if(!loadShader(OUTLINE_SHADER_PATH)) 
		{
			utl::Debug::error("Cannot load shader {}", OUTLINE_SHADER_PATH.string());
			return std::nullopt;
		}

		shader->setUniform("texture", texture);
		shader->setUniform("textureSize", getSize());
		shader->setUniform("outlineColor", sf::Glsl::Vec4(color));
		shader->setUniform("thickness", thickness);

		return OutlineContext{
			[this](bool active) {
				shader->setUniform("active", active);
			},
			[this](sf::Color newColor) { shader->setUniform("outlineColor", sf::Glsl::Vec4(newColor)); },
			[this](float newThickness) { shader->setUniform("thickness", newThickness); }
		};
	}
	
	sf::Vector2f SpriteRenderer::getSize() { return sf::Vector2f(texture.getSize()); }
}
