#pragma once

namespace utl
{
    class Mathf
    {
    public:
        static float lerp(float a, float b, float t)
        {
            return a + (b - a) * t;
        }

        template<typename T>
        static T clamp(T value, T min, T max)
        {
            return std::max(min, std::min(max, value));
        }

        static float clamp01(float value)
        {
            return clamp(value, 0.f, 1.f);
        }
    };
}