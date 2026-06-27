#pragma once

#include <fstream>
#include <filesystem>
#include <nlohmann/json.hpp>
#include <stdexcept>

namespace utl
{
    using json = nlohmann::json;

    class Reader
    {
        public:
            template <typename T>
            requires requires(const json& j) { j.get<T>(); }
            static T readJSON(const std::filesystem::path &file)
            {
                std::ifstream streamFile(file);
                if (!streamFile.is_open())
                    throw std::runtime_error("Cannot read JSON: " + file.string());

                try 
                {
                    return json::parse(streamFile).get<T>();
                } catch(const nlohmann::json::exception& e) 
                {
                    throw std::runtime_error("JSON error in "+file.string()+ ": "+ e.what());
                }
            }
    };
}