#include "Animator.hpp"
#include "engine/GameObject.hpp"
#include "engine/Component.hpp"

#include <vector>
#include <stdexcept> 
#include <filesystem>
#include <SFML/Graphics.hpp>

namespace comp {
    Animator::Animator(eng::GameObject* gameObject, const std::vector<std::filesystem::path>& paths,
        bool playOnAwake,const unsigned fps)
     : eng::Component(gameObject), isPlaying(playOnAwake), 
     delay(1.f / static_cast<float>(fps)),
     frames(loadFrames(paths)),
     currentFrame(&frames.at(0)), sprite(*currentFrame)
     {}

     std::vector<sf::Texture> Animator::loadFrames(const std::vector<std::filesystem::path>& paths) {
        std::vector<sf::Texture> result;
        for (const auto& frame : paths) {
            sf::Texture texture;
            if (!texture.loadFromFile(frame)) {
                throw std::runtime_error("Error to load frame: " + frame.string());
            }
            result.emplace_back(std::move(texture));
        }
        if (result.empty()) throw std::runtime_error("Error to load frames on memory");
        return result;
     }

    void Animator::render(sf::RenderWindow& window) {
        if(isPlaying) {
            accumulator += clock.restart().asSeconds();

            if(accumulator >= delay) {
                accumulator -= delay;

                indexFrame = (indexFrame + 1) % frames.size();
                currentFrame = &frames.at(indexFrame);
            }
        }

        sprite.setPosition(transform->getPosition());
    	sprite.setRotation(transform->getRotation());
    	sprite.setScale(transform->getScale());

        sprite.setTexture(*currentFrame);
        window.draw(sprite);
    }

    void Animator::play() { isPlaying = true; }
    void Animator::stop() {
        if(!isPlaying) return;

        isPlaying = false;
        indexFrame = 0;
        accumulator = 0.f;
        currentFrame = &this->frames.at(0);
    }
}