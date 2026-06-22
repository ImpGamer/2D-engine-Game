#include "engine/Component.hpp"
#include <vector>
#include <filesystem>

#include <SFML/System/Clock.hpp>
#include <SFML/Graphics.hpp>

namespace eng { class GameObject; }

namespace comp {
    class Animator : public eng::Component {
        public:
            Animator(eng::GameObject* gameObject, const std::vector<std::filesystem::path>& frames, 
                bool playOnAwake = true,const unsigned fps = 24);
            void play();
            void stop();
            void render(sf::RenderWindow& window) override;

        private:
            std::vector<sf::Texture> loadFrames(const std::vector<std::filesystem::path>& paths);
            std::vector<sf::Texture> frames;
            sf::Texture* currentFrame = nullptr;
            sf::Sprite sprite;
            sf::Clock clock;
            
            bool isPlaying;
            float delay = 0.f;
            unsigned indexFrame = 0U;
            float accumulator = 0.f;
    };
}