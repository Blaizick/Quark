//
// Created by Blaizi on 25.05.2026.
//

#ifndef PROJECT17_INTEROPSTRUCTS_H
#define PROJECT17_INTEROPSTRUCTS_H

#include <cstdint>
#include <string>

#include "core/debug/Logging.h"

namespace Quark {
    struct MonoNativeString {
        char* data = nullptr;
        int length = 0;

        static MonoNativeString* create() {
            return new MonoNativeString();
        }
        static void realloc(MonoNativeString* ptr, int32_t size) {
            if (ptr->data) {
                delete[] ptr->data;
            }
            ptr->data = new char[size + 1];
            ptr->data[size] = '\0';
            ptr->length = size;
        }
        static void _delete(MonoNativeString* ptr) {
            if (ptr == nullptr){
                return;
            }
            if (ptr->data) {
                delete[] ptr->data;
            }
            delete ptr;
        }
        static std::string toStandartString(MonoNativeString* nativeString) {
            if (nativeString == nullptr){
                return std::string();
            }
            return std::string(nativeString->data, nativeString->length);
        }
        static std::string toStandartStringWithFree(MonoNativeString* nativeString) {
            auto str = toStandartString(nativeString);
            _delete(nativeString);
            return str;
        }
        static MonoNativeString* createFromStandartString(const std::string& str) {
            auto nativeString = create();
            realloc(nativeString, (int32_t)str.size());
            memcpy(nativeString->data, str.c_str(), str.size());
            return nativeString;
        }
    };

    struct MonoNativeArray {
        void* data = nullptr;
        struct Layout {
            uint32_t size = 0;
        };
        Layout layout;

        static void invalidate(MonoNativeArray* arr){
            if (arr->data != nullptr)
            {
                free(arr->data);
            }
            arr->data = (void*)(malloc(arr->layout.size));
        }

        MonoNativeArray() = default;
        MonoNativeArray(Layout layout) : layout(std::move(layout)) {
            invalidate(this);
        }

        static MonoNativeArray* create(Layout layout){
            return new MonoNativeArray(layout);
        }
        static void _delete(MonoNativeArray* arr){
            if (arr->data){
                free(arr->data);
            }
            delete arr;
        }

        template <typename T>
        static std::vector<T> createStandartVector(MonoNativeArray* arr){
            static_assert(std::is_trivially_copyable_v<T>);
            std::vector<T> vec;
            vec.resize(arr->layout.size / sizeof(T));
            memcpy(vec.data(), arr->data, arr->layout.size);
            return vec;
        }
        template <typename T>
        static std::vector<T> createStandartVectorWithFree(MonoNativeArray* arr){
            static_assert(std::is_trivially_copyable_v<T>);
            auto vec = createStandartVector<T>(arr);
            _delete(arr);
            return vec;
        }

        template <typename T>
        static MonoNativeArray* createFromStandartVector(const std::vector<T>& vec){
            static_assert(std::is_trivially_copyable_v<T>);
            Layout layout = {
                vec.size() * sizeof(T),
            };
            MonoNativeArray* arr = create(layout);
            memcpy(arr->data, vec.data(), vec.size() * sizeof(T));
            return arr;
        }
    };

    struct MonoNativeBool {
        static constexpr uint8_t FalseValue = 0;
        static constexpr uint8_t TrueValue = 1;

        uint8_t data = FalseValue;

        static bool getValue(MonoNativeBool b){
            return b.data == TrueValue;            
        }
        static void setValue(MonoNativeBool& b, uint8_t v){
            b.data = v ? TrueValue : FalseValue;
        }
    };
}

#endif //PROJECT17_STRUCTS_H
