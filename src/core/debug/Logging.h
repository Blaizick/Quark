//
// Created by Blaizi on 19.05.2026.
//

#ifndef PROJECT17_LOGGING_H
#define PROJECT17_LOGGING_H

#include <iostream>
#include <string>

#include "fmt/format.h"
#include "core/Core.h"

namespace Quark {
    class Logger {
    public:
        virtual ~Logger() = default;

        virtual void log(std::string_view message) = 0;
        virtual void logWarning(std::string_view message) = 0;
        virtual void logError(std::string_view message) = 0;
    };

    class ConsoleLogger : public Logger {
    public:
        void log(std::string_view message){
            printf("%s\n", message.data());
        }
        void logWarning(std::string_view message){
            printf("[WARNING] %s\n", message.data());
        }
        void logError(std::string_view message) {
            printf("[ERROR] %s\n", message.data());
        }
    };

    class Log {
    public:
        static void infoFormatted(std::string_view message){
            Core::instance->logger->log(message);
        }
        static void warningFormatted(std::string_view message){
            Core::instance->logger->logWarning(message);
        }
        static void errorFormatted(std::string_view message){
            Core::instance->logger->logError(message);
        }

        template <typename... Args>
        static void info(fmt::format_string<Args...> format, Args&&... args) {
            infoFormatted(fmt::format(format, std::forward<Args>(args)...));
        }
        template <typename... Args>
        static void warning(fmt::format_string<Args...> format, Args&&... args) {
            warningFormatted(formatString(format, std::forward<Args>(args)...));
        }
        template <typename... Args>
        static void error(fmt::format_string<Args...> format, Args&&... args) {
            errorFormatted(fmt::format(format, std::forward<Args>(args)...));
        }

        template <typename... Args>
        static void infoRuntime(std::string_view format, Args&&... args) {
            infoFormatted(fmt::format(fmt::runtime(format), std::forward<Args>(args)...));
        }
        template <typename... Args>
        static void warningRuntime(std::string_view format, Args&&... args) {
            warningFormatted(formatString(fmt::runtime(format), std::forward<Args>(args)...));
        }
        template <typename... Args>
        static void errorRuntime(std::string_view format, Args&&... args) {
            errorFormatted(fmt::format(fmt::runtime(format), std::forward<Args>(args)...));
        }
    };
} // Quark

#endif //PROJECT17_LOGGING_H
