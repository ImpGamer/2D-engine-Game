#pragma once
#include "graphics/WindowManager.hpp"

namespace utl 
{
    class Time 
    {
        public:
            static float deltaTime() { return _deltaTime; }
            static float elapsed() { return _elapsed; } 
            friend class win::Manager;
            
        private:
            static inline float _deltaTime = 0.0f;
            static inline float _elapsed = 0.0f;
    };
}