#pragma once
#include <filesystem>
#include <SFML/Graphics.hpp>
#include <SFML/System/Vector2.hpp>
#include <unordered_map>
#include <string>
#include <optional>

#include "RendererComponent.hpp"

namespace eng { class GameObject; }

namespace comp {
    class SpriteRenderer : public comp::RendererComponent<sf::Sprite> {
    public:
        //constructors
        SpriteRenderer(eng::GameObject* gameObject,const std::filesystem::path& path, bool saveInMemory = true);
        SpriteRenderer(eng::GameObject* gameObject);
        
        //render functions
        void render(sf::RenderWindow& window) override;
        void fitToSize(sf::Vector2f size) override;
        std::optional<OutlineContext> loadOutline(sf::Color, float) override;

        //textures - sprites
        virtual void setTexture(const std::filesystem::path& texturePath, bool saveInMemory = true);
        sf::Vector2f getSize() override;
        static sf::Texture defaultTexture(sf::Vector2u size);
        
    private:
        void rearrange();

        sf::Texture texture;
        const static inline std::filesystem::path OUTLINE_SHADER_PATH = "./shaders/outline.frag";
        static inline std::unordered_map<std::string, sf::Texture> memoryTextures;
    };
}
