#pragma once

#include "core/graphics/Renderer.h"
#include "core/Sprite.h"
#include "core/structs/Structs.h"
#include "core/File.h"
#include "core/debug/Assert.h"
#include "InteropStructs.h"

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <chrono>
#include <iostream>
#include <thread>
#include <vector>
#include <unordered_map>

#include <fxr/nethost.h>

#include <fxr/coreclr_delegates.h>
#include <fxr/hostfxr.h>

#include "MonoBehaviourWrapperComponent.h"
#include "MonoReflectionManager.h"
#include "core/scene/BaseComponents.h"

#ifdef _WIN32
#include <Windows.h>

#define STR(s) L ## s
#define CH(c) L ## c
#define DIR_SEPARATOR L'\\'

#define string_compare wcscmp

#else
#include <dlfcn.h>
#include <limits.h>

#define STR(s) s
#define CH(c) c
#define DIR_SEPARATOR '/'
#define MAX_PATH PATH_MAX

#define string_compare strcmp

#endif


using string_t = std::basic_string<char_t>;
// #define STR(v) = std::basic_string(v);

using Fn = void(*)();

namespace Quark {
    struct TestStruct {
        uint32_t a = 0;
    };

    struct ManagedCallbacks {
        using Sandbox_InitFn = void(*)();
        using Sandbox_UpdateFn = void(*)();
        using Sandbox_ExitFn = void(*)();

        using Reflection_GetAllMonoBehaviourTypesFn = uint32_t*(*)(int* size);
        using Reflection_GetTypeNameFn = NativeString*(*)(uint32_t typeId);

        using GetTestStructFn = TestStruct(*)();

        using Core_CreateObjectByIdFn = void*(*)(uint32_t id);
        using Core_FreeObjectFn = void(*)(void* obj);

        using MonoBehaviour_CallStartFn = void(*)(void* gcHandlePtr);
        using MonoBehaviour_CallUpdateFn = void(*)(void* gcHandlePtr);
        using MonoBehaviour_CallOnDestroyFn = void(*)(void* gcHandlePtr);


        Sandbox_InitFn Sandbox_Init;
        Sandbox_UpdateFn Sandbox_Update;
        Sandbox_ExitFn Sandbox_Exit;

        Reflection_GetAllMonoBehaviourTypesFn Reflection_GetAllMonoBehaviourTypes;
        Reflection_GetTypeNameFn Reflection_GetTypeName;

        GetTestStructFn GetTestStruct;

        Core_CreateObjectByIdFn Core_CreateObjectById;
        Core_FreeObjectFn Core_FreeObject;

        MonoBehaviour_CallStartFn MonoBehaviour_CallStart;
        MonoBehaviour_CallUpdateFn MonoBehaviour_CallUpdate;
        MonoBehaviour_CallOnDestroyFn MonoBehaviour_CallOnDestroy;
    };

    using quarkInitFn = void(*)(ManagedCallbacks*, int32_t*, const void**, int32_t);

    class ScriptsManager {
    public:
        quarkInitFn quarkInitialize = nullptr;

        hostfxr_initialize_for_dotnet_command_line_fn init_for_cmd_line_fptr = nullptr;
        hostfxr_initialize_for_runtime_config_fn init_for_config_fptr = nullptr;
        hostfxr_get_runtime_delegate_fn get_delegate_fptr = nullptr;
        hostfxr_run_app_fn run_app_fptr = nullptr;
        hostfxr_close_fn close_fptr = nullptr;

        load_assembly_and_get_function_pointer_fn load_assembly_and_get_function_pointer = nullptr;

        ManagedCallbacks managedCallbacks;

        std::shared_ptr<MonoReflectionManager> monoReflectionManager = std::make_shared<MonoReflectionManager>();
        std::vector<uint32_t> monoBehaviourTypes;

        bool load_hostfxr(const char_t *app);
        load_assembly_and_get_function_pointer_fn get_dotnet_load_assembly(const char_t *assembly);

        void *load_library(const char_t *);
        void *get_export(void *, const char *);

        static void Log_InfoNativeStringFormatted(NativeString* ptr) {
            Log::infoFormatted(ptr->data);
        }

        static void Log_WarningNativeStringFormatted(NativeString* ptr) {
            Log::warningFormatted(ptr->data);
        }

        static void Log_ErrorNativeStringFormatted(NativeString* ptr) {
            Log::errorFormatted(ptr->data);
        }

        static void* Allocate(int32_t size) {
            return malloc(size);
        }
        static void Free(char* ptr) {
            free(ptr);
        }

        static TestStruct PushTestStruct() {
            return TestStruct{Core::instance->objectManager->add<TestStruct>().id};
        }

        static uint32_t GameObject_Create() {
            return (uint32_t)Core::instance->sceneManager->scene->createGameObject().entity;
        }
        static void GameObject_Destroy(uint32_t id) {
            Core::instance->sceneManager->scene->destroyGameObject(GameObject((entt::entity)id, Core::instance->sceneManager->scene.get()));
        }

        static void Transform_Add(uint32_t gameObjectId) {
            GameObject((entt::entity)gameObjectId, Core::instance->sceneManager->scene.get()).addComponent<TransformComponent>();
        }
        static void Transform_Remove(uint32_t gameObjectId) {
            GameObject((entt::entity)gameObjectId, Core::instance->sceneManager->scene.get()).removeComponent<TransformComponent>();
        }

        static void Transform_SetPosition(uint32_t id, glm::vec2 position) {
            GameObject((entt::entity)id, Core::instance->sceneManager->scene.get()).getComponent<TransformComponent>().position = position;
        }
        static void Transform_SetSize(uint32_t id, glm::vec2 size) {
            GameObject((entt::entity)id, Core::instance->sceneManager->scene.get()).getComponent<TransformComponent>().size = size;
        }
        static void Transform_SetRotation(uint32_t id, float rotation) {
            GameObject((entt::entity)id, Core::instance->sceneManager->scene.get()).getComponent<TransformComponent>().rotation = rotation;
        }
        static glm::vec2 Transform_GetPosition(uint32_t id) {
            return GameObject((entt::entity)id, Core::instance->sceneManager->scene.get()).getComponent<TransformComponent>().position;
        }
        static glm::vec2 Transform_GetSize(uint32_t id) {
            return GameObject((entt::entity)id, Core::instance->sceneManager->scene.get()).getComponent<TransformComponent>().size;
        }
        static float Transform_GetRotation(uint32_t id) {
            return GameObject((entt::entity)id, Core::instance->sceneManager->scene.get()).getComponent<TransformComponent>().rotation;
        }

        static void* MonoBehaviour_Create(uint32_t gameObjectId, uint32_t componentTypeId) {
            auto scriptsManager = Core::instance->scriptsManager.get();
            auto sceneManager = Core::instance->sceneManager.get();
            void* gcHandlePtr = scriptsManager->managedCallbacks.Core_CreateObjectById(componentTypeId);
            auto& storage = sceneManager->scene->registry.storage<MonoBehaviourWrapperComponent>(componentTypeId);
            storage.emplace((entt::entity)gameObjectId, gcHandlePtr);
            scriptsManager->managedCallbacks.MonoBehaviour_CallStart(gcHandlePtr);
            // auto it = std::find(sceneManager->scene->registeredMonoBehaviourTypeIds.begin(), sceneManager->scene->registeredMonoBehaviourTypeIds.end(), componentTypeId);
            // if (it == sceneManager->scene->registeredMonoBehaviourTypeIds.end()) {
                // sceneManager->scene->registeredMonoBehaviourTypeIds.push_back(componentTypeId);
            // }
            return gcHandlePtr;
        }
        static void MonoBehaviour_Destroy(uint32_t gameObjectId, uint32_t componentTypeId) {
            auto scriptsManager = Core::instance->scriptsManager.get();
            auto& storage = Core::instance->sceneManager->scene->registry.storage<MonoBehaviourWrapperComponent>(componentTypeId);
            auto& comp = storage.get((entt::entity)gameObjectId);
            scriptsManager->managedCallbacks.MonoBehaviour_CallOnDestroy(comp.gcHandlePtr);
            scriptsManager->managedCallbacks.Core_FreeObject(comp.gcHandlePtr);
            storage.remove((entt::entity)gameObjectId);
        }
        static void* MonoBehaviour_Get(uint32_t gameObjectId, uint32_t componentTypeId) {
            return Core::instance->sceneManager->scene->registry.storage<MonoBehaviourWrapperComponent>(componentTypeId).get((entt::entity)gameObjectId).gcHandlePtr;
        }
        static bool MonoBehaviour_Has(uint32_t gameObjectId, uint32_t componentTypeId) {
            return Core::instance->sceneManager->scene->registry.storage<MonoBehaviourWrapperComponent>(componentTypeId).contains((entt::entity)gameObjectId);
        }

        static void NativeComponent_Add(uint32_t gameObjectId, uint32_t componentId) {
            auto scriptsManager = Core::instance->scriptsManager;
            auto it = scriptsManager
                ->monoReflectionManager
                ->nativeFunctionsMap.find(componentId);
            Q_ASSERT(it != scriptsManager
                ->monoReflectionManager
                ->nativeFunctionsMap.end(), "Component not registered!");
            Q_ASSERT(it->second.addFn, "Component not registered!");
            it->second.addFn(gameObjectId);
        }
        static void NativeComponent_Remove(uint32_t gameObjectId, uint32_t componentId) {
            Core::instance->scriptsManager->monoReflectionManager->nativeFunctionsMap[componentId].removeFn(gameObjectId);
        }
        static bool NativeComponent_Has(uint32_t gameObjectId, uint32_t componentId) {
            return Core::instance->scriptsManager->monoReflectionManager->nativeFunctionsMap[componentId].hasFn(gameObjectId);
        }

        std::vector<uint32_t> getAllMonoBehaviourTypes() {
            int size;
            uint32_t* ptr = managedCallbacks.Reflection_GetAllMonoBehaviourTypes(&size);
            std::vector<uint32_t> result = std::vector(ptr, ptr + size);
            free(ptr);
            return result;
        }
        std::string getMonoBehaviourTypeName(uint32_t typeId) {
            return NativeString::CreateStandartStringWithFree(managedCallbacks.Reflection_GetTypeName(typeId));
        }

        static uint32_t Texture_Load(NativeString* nStr) {
            auto str = NativeString::CreateStandartStringWithFree(nStr);
            return Quark::Texture_Load(str.c_str()).id;
        }

        static uint32_t Sprite_CreateFromTexture(uint32_t textureId) {
            return Quark::Sprite_Create(ObjectHandle(textureId, Core::instance->objectManager.get())).id;
        }
        static void Sprite_SetTexture(uint32_t spriteId, uint32_t textureId) {
            Core::instance->objectManager->get<Sprite>(ObjectHandle(spriteId, Core::instance->objectManager.get()))->textureHandle = ObjectHandle(textureId, Core::instance->objectManager.get());
        }
        static uint32_t Sprite_GetTexture(uint32_t spriteId) {
            return Core::instance->objectManager->get<Sprite>(ObjectHandle(spriteId, Core::instance->objectManager.get()))->textureHandle.id;
        }

        static void SpriteRendererComponent_SetSprite(uint32_t goId, uint32_t spriteId) {
            GameObject((entt::entity)goId, Core::instance->sceneManager->scene.get()).getComponent<SpriteRendererComponent>().spriteHandle = ObjectHandle(spriteId, Core::instance->objectManager.get());
        }
        static void SpriteRendererComponent_SetColor(uint32_t goId, Color color) {
            GameObject((entt::entity)goId, Core::instance->sceneManager->scene.get()).getComponent<SpriteRendererComponent>().color = color;
        }
        static uint32_t SpriteRendererComponent_GetSprite(uint32_t goId) {
            return GameObject((entt::entity)goId, Core::instance->sceneManager->scene.get()).getComponent<SpriteRendererComponent>().spriteHandle.id;
        }
        static Color SpriteRendererComponent_GetColor(uint32_t goId) {
            return GameObject((entt::entity)goId, Core::instance->sceneManager->scene.get()).getComponent<SpriteRendererComponent>().color;
        }

        const void* unmanagedCallbacks[32] {
            (void*)Log_InfoNativeStringFormatted,
            (void*)Log_WarningNativeStringFormatted,
            (void*)Log_ErrorNativeStringFormatted,

            (void*)NativeString::Create,
            (void*)NativeString::Realloc,
            (void*)NativeString::Delete,

            (void*)Allocate,
            (void*)Free,

            (void*)PushTestStruct,

            (void*)GameObject_Create,
            (void*)GameObject_Destroy,

            (void*)Transform_SetPosition,
            (void*)Transform_SetSize,
            (void*)Transform_SetRotation,
            (void*)Transform_GetPosition,
            (void*)Transform_GetSize,
            (void*)Transform_GetRotation,

            (void*)MonoBehaviour_Create,
            (void*)MonoBehaviour_Destroy,
            (void*)MonoBehaviour_Get,
            (void*)MonoBehaviour_Has,

            (void*)NativeComponent_Add,
            (void*)NativeComponent_Remove,
            (void*)NativeComponent_Has,

            (void*)ScriptsManager::Texture_Load,

            (void*)ScriptsManager::Sprite_CreateFromTexture,
            (void*)ScriptsManager::Sprite_SetTexture,
            (void*)ScriptsManager::Sprite_GetTexture,

            (void*)ScriptsManager::SpriteRendererComponent_SetSprite,
            (void*)ScriptsManager::SpriteRendererComponent_SetColor,
            (void*)ScriptsManager::SpriteRendererComponent_GetSprite,
            (void*)ScriptsManager::SpriteRendererComponent_GetColor,
        };

        const void** getInteropUnmanagedCallbacks(int32_t& size){
            size = sizeof(unmanagedCallbacks);
            return (const void**)unmanagedCallbacks;
        }

        void init(){
            monoReflectionManager->registerNativeComponent(0,
            NativeComponentReflectFunctions(
                [](uint32_t gameObjectId) {
                    Core::instance->sceneManager->scene->registry.emplace<TransformComponent>((entt::entity)gameObjectId);
                },
                [](uint32_t gameObjectId) {
                    Core::instance->sceneManager->scene->registry.remove<TransformComponent>((entt::entity)gameObjectId);
                },
                [](uint32_t gameObjectId) {
                    return Core::instance->sceneManager->scene->registry.any_of<TransformComponent>((entt::entity)gameObjectId);
                }));
            monoReflectionManager->registerNativeComponent(1,
            NativeComponentReflectFunctions(
                [](uint32_t gameObjectId) {
                    Core::instance->sceneManager->scene->registry.emplace<SpriteRendererComponent>((entt::entity)gameObjectId);
                },
                [](uint32_t gameObjectId) {
                    Core::instance->sceneManager->scene->registry.remove<SpriteRendererComponent>((entt::entity)gameObjectId);
                },
                [](uint32_t gameObjectId) {
                    return Core::instance->sceneManager->scene->registry.any_of<SpriteRendererComponent>((entt::entity)gameObjectId);
                }));

            Q_ASSERT(load_hostfxr(nullptr), "Fxr: load_hostfxr!");

            const string_t dotnetConfigPath = STR("CsClassLib.runtimeconfig.json");
            const string_t dotnetlibPath = STR("CsClassLib.dll");
            const char_t *dotnetType = STR("Quark.Interop.Main, CsClassLib");
            const char_t *dotnetTypeMethod = STR("Initialize");

            load_assembly_and_get_function_pointer = get_dotnet_load_assembly(dotnetConfigPath.c_str());
            Q_ASSERT(load_assembly_and_get_function_pointer != nullptr, "Fxr: get_dotnet_load_assembly()");

            int rc = load_assembly_and_get_function_pointer(
                dotnetlibPath.c_str(),
                dotnetType,
                dotnetTypeMethod,
                UNMANAGEDCALLERSONLY_METHOD,
                nullptr,
                (void**)&quarkInitialize
                );

            Q_ASSERT(rc == 0, "Fxr: load_assembly_and_get_function_pointer()!");
            int32_t interopUnmanagedCallbacksSize;
            const void** interopUnmanagedCallbacks = getInteropUnmanagedCallbacks(interopUnmanagedCallbacksSize);
            int32_t managedSize;
            quarkInitialize(&managedCallbacks, &managedSize, interopUnmanagedCallbacks, interopUnmanagedCallbacksSize);
            if (sizeof(ManagedCallbacks) != managedSize) {
                Log::error("Fxr: Managed callbacks size mismatches! %d/%d", sizeof(ManagedCallbacks), managedSize);
                return;
            }

            managedCallbacks.Sandbox_Init();
            monoBehaviourTypes = getAllMonoBehaviourTypes();

            Log::info("C++: %d", managedCallbacks.GetTestStruct().a);
        }

        void update(){
            managedCallbacks.Sandbox_Update();

            for (auto i : monoBehaviourTypes) {
                auto& storage = Core::instance->sceneManager->scene->registry.storage<MonoBehaviourWrapperComponent>(i);
                for (auto& j : storage) {
                    managedCallbacks.MonoBehaviour_CallUpdate(j.gcHandlePtr);
                }
            }
        }

        void exit() {
            managedCallbacks.Sandbox_Exit();
        }
    };
}