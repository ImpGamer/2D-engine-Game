#pragma once
#include <functional>
#include <vector>

namespace eng 
{
    template<typename... Args>
    class Event 
    {
    public:
        using Listener = std::function<void(Args...)>;

        void AddListener(Listener listener)
        {
            m_listeners.push_back(listener);
        }

        void RemoveAllListeners()
        {
            m_listeners.clear();
        }

        void Invoke(Args... args)
        {
            for (auto& listener : m_listeners)
                listener(args...);
        }

        void operator+=(Listener listener) { AddListener(listener); }
        void operator()( Args... args)     { Invoke(args...); }

    private:
        std::vector<Listener> m_listeners;
    };
}