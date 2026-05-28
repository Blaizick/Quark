//
// Created by Blaizi on 19.05.2026.
//

#ifndef PROJECT17_LOGGING_H
#define PROJECT17_LOGGING_H

#include <iostream>
#include <string>

#include "core/Core.h"
#include "core/scripting/InteropStructs.h"

namespace Quark {
    class Logger {
    public:
        virtual ~Logger() = default;

        virtual void log(const char* message) = 0;
        virtual void logWarning(const char* message) = 0;
        virtual void logError(const char* message) = 0;
    };

    class ConsoleLogger : public Logger {
    public:
        void log(const char* message){
            printf("%s\n", message);
        }
        void logWarning(const char* message){
            printf("[WARNING] %s\n", message);
        }
        void logError(const char* message) {
            printf("[ERROR] %s\n", message);
        }
    };

    class Log {
    public:
        static void infoFormatted(const char* fmt){
            Core::instance->logger->log(fmt);
        }
        static void warningFormatted(const char* fmt){
            Core::instance->logger->logWarning(fmt);
        }
        static void errorFormatted(const char* fmt){
            Core::instance->logger->logError(fmt);
        }

        template <typename... Args>
        static void info(const char* fmt, Args... args) {
            char buffer[2048];
            snprintf(buffer, sizeof(buffer), fmt, std::forward<Args>(args)...);
            infoFormatted(buffer);
        }
        template <typename... Args>
        static void warning(const char* fmt, Args... args) {
            char buffer[2048];
            snprintf(buffer, sizeof(buffer), fmt, std::forward<Args>(args)...);
            warningFormatted(buffer);
        }
        template <typename... Args>
        static void error(const char* fmt, Args... args) {
            char buffer[2048];
            snprintf(buffer, sizeof(buffer), fmt, std::forward<Args>(args)...);
            errorFormatted(buffer);
        }
    };
} // Quark

#endif //PROJECT17_LOGGING_H
