#pragma once
#include "engine/Component.hpp"

#include <filesystem>
#include <SFML/Audio/Sound.hpp>
#include <SFML/Audio/SoundBuffer.hpp>

namespace eng { class GameObject; }
namespace comp 
{
     class ShapeRenderer;
     class AudioSource;
}

namespace gmpl 
{
    class RoomManager;
    class RoomTransitioner : public eng::Component
    {
    public:
         RoomTransitioner(eng::GameObject* gameObject, comp::ShapeRenderer* img);
         void startTransition(float fadeIn, float transition, float fadeOut);
         void update() override;
         void start() override;

    private:
        enum class Phase
        {
            FADE_IN,
            TRANSITION,
            FADE_OUT
        };
        
        comp::ShapeRenderer* image = nullptr;
        RoomManager* roomManager = nullptr;
        comp::AudioSource* audioSource = nullptr;

        float fadeOut = 0.0f;
        float transition = 0.f;
        float targetTime = 0.f;

        bool onTransition = false;
        float elapsed = 0.0f;
        Phase phase = Phase::FADE_IN;
    };
}