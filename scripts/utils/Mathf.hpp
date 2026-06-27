#pragma once
#include <algorithm>
#include <random>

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
        static int randomInt(int min, int max) 
        {
            std::uniform_int_distribution<int> dist(min, max);
            return dist(gen);
        }
        static float randomFloat(float min, float max) 
        {
            std::uniform_real_distribution<float> dist(min, max);
            return dist(gen);
        }
        static float randomFloat01() { return randomFloat(0.f, 1.f); }

        template<typename Container>
        requires requires(Container c) { c.begin(); c.end(); }
        static void shake_array(Container& container) { std::shuffle(container.begin(), container.end(), gen); }

    private:
        inline static std::mt19937 gen{std::random_device{}()};
    };
}