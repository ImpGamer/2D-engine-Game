#pragma once
#include <fmt/base.h>
#include <fmt/color.h>
#include <string>

namespace utl
{
    class Debug
    {
    public:
        template<typename... Args>
        static void log(fmt::format_string<Args...> f, Args&&... args)
        {
            fmt::println(f, std::forward<Args>(args)...);
        }

        static void log(const std::string& text)
        {
            fmt::println(fmt::runtime(text));
        }

        template<typename... Args>
        static void warning(fmt::format_string<Args...> f, Args&&... args)
        {
            fmt::print(fg(fmt::color::yellow), f, std::forward<Args>(args)...);
            fmt::print("\n");
        }

        static void warning(const std::string& text)
        {
            fmt::print(fg(fmt::color::yellow), fmt::runtime(text));
            fmt::print("\n");
        }

        template<typename... Args>
        static void error(fmt::format_string<Args...> f, Args&&... args)
        {
            fmt::print(fg(fmt::color::red), f, std::forward<Args>(args)...);
            fmt::print("\n");
        }

        static void error(const std::string& text)
        {
            fmt::print(fg(fmt::color::red), fmt::runtime(text));
            fmt::print("\n");
        }
    };
}