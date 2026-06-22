#include "RoomTransitioner.hpp"
#include "RoomManager.hpp"

#include "engine/GameObject.hpp"
#include "engine/Component.hpp"
#include "engine/Time.hpp"
#include "utils/Debug.hpp"
#include "utils/Mathf.hpp"
#include "components/ShapeRenderer.hpp"
#include "components/AudioSource.hpp"

#include <filesystem>
#include <SFML/Audio.hpp>

namespace gmpl
{
    RoomTransitioner::RoomTransitioner(eng::GameObject *gameObject, comp::ShapeRenderer *img) : 
        eng::Component(gameObject), image(img) {}

    void RoomTransitioner::start()
    {
        roomManager = gameObject->getComponent<RoomManager>();
        audioSource = gameObject->getComponent<comp::AudioSource>();

        if (!roomManager)
            utl::Debug::error("No room manager on room transitioner object");

        image->setColor(sf::Color::Transparent);
        image->fullSize();
    }

    void RoomTransitioner::startTransition(float fadeIn, float transition, float fadeOut)
    {
        this->transition = transition;
        this->fadeOut = fadeOut;

        targetTime = fadeIn;
        elapsed = 0.f;
        phase = Phase::FADE_IN;
        onTransition = true;
    }
    void RoomTransitioner::update()
    {
        if (!onTransition)
            return;

        elapsed += utl::Time::deltaTime();

        if (phase != Phase::TRANSITION)
        {
            float a = phase == Phase::FADE_IN ? 0.0f : 255.0f;
            float b = phase == Phase::FADE_IN ? 255.0f : 0.0f;

            float alpha = utl::Mathf::lerp(a, b, utl::Mathf::clamp01(elapsed / targetTime));
            image->setColor(sf::Color(0, 0, 0, static_cast<uint8_t>(alpha)));
        }

        if (elapsed >= targetTime)
        {
            switch (phase)
            {
            case Phase::FADE_IN:
            {
                image->setColor(sf::Color::Black);

                phase = Phase::TRANSITION;
                targetTime = transition;
                audioSource->play();
            }
            break;
            case Phase::TRANSITION:
            {
                roomManager->updateRoom();

                phase = Phase::FADE_OUT;
                targetTime = fadeOut;
            }
            break;
            case Phase::FADE_OUT:
            {
                image->setColor(sf::Color::Transparent);
                onTransition = false;
            }
            break;
            }

            elapsed = 0.0f;
        }
    }
}