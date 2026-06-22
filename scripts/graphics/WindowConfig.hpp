#pragma once

namespace win {
    struct Config {
        const unsigned int width;
        const unsigned int height;
        const unsigned int limitFPS;
        const std::string title;

        Config() : width(1280U), height(720U), limitFPS(250U), title("My Window") {}
        Config(const unsigned w, const unsigned h, const std::string& t, const unsigned limitFPS) 
            : width(w), height(h), limitFPS(limitFPS), title(t) {}
    };
}