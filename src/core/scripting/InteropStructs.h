//
// Created by Blaizi on 25.05.2026.
//

#ifndef PROJECT17_INTEROPSTRUCTS_H
#define PROJECT17_INTEROPSTRUCTS_H

#include <cstdint>
#include <string>

namespace Quark {
    struct NativeString {
        char* data = nullptr;
        int length = 0;

        static NativeString* Create() {
            return new NativeString();
        }
        static void Realloc(NativeString* ptr, int32_t size) {
            if (ptr->data) {
                delete[] ptr->data;
            }
            ptr->data = new char[size + 1];
            ptr->data[size] = '\0';
            ptr->length = size;
        }
        static void Delete(NativeString* ptr) {
            if (ptr->data) {
                delete[] ptr->data;
            }
            delete ptr;
        }
        static std::string CreateStandartString(NativeString* nativeString) {
            return std::string(nativeString->data, nativeString->length);
        }
        static std::string CreateStandartStringWithFree(NativeString* nativeString) {
            auto str = std::string(nativeString->data, nativeString->length);
            Delete(nativeString);
            return str;
        }
        static NativeString* CreateFromStandartString(const std::string& str) {
            auto nativeString = Create();
            Realloc(nativeString, (int32_t)str.size());
            memcpy(nativeString->data, str.c_str(), str.size());
            return nativeString;
        }
    };

    struct NativeArray {
        void* data;
        int size;
    };
}

#endif //PROJECT17_STRUCTS_H
