#pragma once
#include "engine/Component.hpp"

#include <filesystem>
#include <SFML/Graphics.hpp>
#include <optional>
#include "RendererComponent.hpp"

namespace eng { class GameObject; }
namespace comp {
    class IRendererComponent;
    class MouseInteractuable : public eng::Component {
        public:
            MouseInteractuable(eng::GameObject* gameObject);

            void start() override;
            virtual void onClick() {}
            virtual void onHover();
            virtual void onUnhover();
            static void resetClickConsumption();

            void update() override;
            
        private :
            bool hasHoverChanged();

            std::optional<OutlineContext> outlineCtx;
            IRendererComponent* renderer;
            bool hovered = false;
            bool enterHover = false;
            static inline bool clickConsumed = false;
            const static inline std::filesystem::path SHADER_PATH = "./shaders/outline.frag";
    };
}
