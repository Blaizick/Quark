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
#include "debug/Assert.h"

namespace Quark {
    using PathDef = std::filesystem::path;

    class File {
    public:
        static std::string readAllText(const std::string& path) {
            std::ifstream file(path);
            if (!file.is_open()) {
                Log::error("Failed opening file {}", path.c_str());
                return std::string();
            }
            std::stringstream buffer;
            buffer << file.rdbuf();
            return std::string(buffer.str());
        }
        static std::vector<std::uint8_t> readAllBytes(const std::string& path) {
            std::ifstream file(path, std::ios::binary);
            if (!file.is_open()) {
                Log::error("Failed opening file {}", path.c_str());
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
        static std::string getName(const PathDef& path){
            return path.filename().string();
        }
        static std::string getExtension(const PathDef& path){
            return path.extension().string();
        }
    };
    class Path {
    public:
        static bool isDirectory(const PathDef& path){
            return std::filesystem::is_directory(path);
        }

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
            if constexpr (sizeof...(args) == 0) {
                return {};
            }
            std::filesystem::path result;
            ((result /= std::filesystem::path(args)), ...);
            return result.string(); 
        }
    };
    class Directory {
    public:
        static bool exists(const PathDef& dirPath){
            return std::filesystem::exists(dirPath);
        }
        static std::vector<PathDef> getFiles(const PathDef& dirPath){
            std::vector<PathDef> files;
            if (!exists(dirPath) ||
                !Path::isDirectory(dirPath)
            ) {
                return files;
            }
            for (const auto& entry : std::filesystem::directory_iterator(dirPath)) {
                if (entry.is_regular_file()) {
                    files.push_back(entry.path());
                }
            }
            return files;
        }
        static std::vector<PathDef> getDirectories(const PathDef& dirPath){
            std::vector<PathDef> directories;
            if (!exists(dirPath) ||
                !Path::isDirectory(dirPath)
            ) {
                return directories;
            }
            for (const auto& entry : std::filesystem::directory_iterator(dirPath)) { 
                if (entry.is_directory()) {
                    directories.push_back(entry.path());
                }
            }
            return directories;
        }
        static PathDef getParentPath(const PathDef& path){
            Q_CHECK(path.has_parent_path(), "Path: {}, doesnt has parent path", path.string());
            return path.parent_path();
        }
    };
} // Quark

#endif //PROJECT17_FILE_H
