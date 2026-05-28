//
// Created by Blaizi on 19.05.2026.
//

#ifndef PROJECT17_FILE_H
#define PROJECT17_FILE_H

#include <fstream>
#include <ostream>
#include <string>
#include <filesystem>

#include "debug/Logging.h"

namespace Quark {
    class File {
    public:
        static std::string readAllText(const std::string& path) {
            std::ifstream file(path);
            if (!file.is_open()) {
                Log::error("Failed opening file %s", path.c_str());
                return std::string();
            }
            std::stringstream buffer;
            buffer << file.rdbuf();
            return std::string(buffer.str());
        }
        static std::vector<std::uint8_t> readAllBytes(const std::string& path) {
            std::ifstream file(path, std::ios::binary);
            if (!file.is_open()) {
                Log::error("Failed opening file %s", path.c_str());
                return std::vector<std::uint8_t>();
            }
            file.seekg(0, std::ios::end);
            size_t size = file.tellg();
            file.seekg(0, std::ios::beg);
            std::vector<std::uint8_t> buffer(size);
            file.read(reinterpret_cast<char*>(buffer.data()), size);
            return buffer;
        }
        static bool exists(const std::string& path){
            std::ifstream f(path.c_str());
            return f.good();
        }
    };
    class Directory {
    };
    class Path {
    public:
        static std::string getApplicationPath(){
            auto p = SDL_GetBasePath();
            if (!p){
                Log::error("Invalid SDL_GetBasePath call!");
                return std::string();
            }
            auto str = std::string(p);
            return str;
        }
        template<typename... Args>
        static std::string combine(Args&&... args){
            if constexpr (sizeof...(args) == 0)
            {
                return {};
            }
            std::filesystem::path result;
            ((result /= std::filesystem::path(args)), ...);
            return result.string(); 
        }
    };
} // Quark

#endif //PROJECT17_FILE_H
