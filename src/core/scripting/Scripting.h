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

        using GameObject_CreateInstanceFn = void*(*)(uint32_t id);

        using Component_CreateInstanceFn = void*(*)(uint32_t gameObjectId, uint32_t componentId);


        Sandbox_InitFn Sandbox_Init;
        Sandbox_UpdateFn Sandbox_Update;
        Sandbox_ExitFn Sandbox_Exit;

        Reflection_GetAllMonoBehaviourTypesFn Reflection_GetAllMonoBehaviourTypes;
        Reflection_GetTypeNameFn Reflection_GetTypeName;

        Core_CreateObjectByIdFn Core_CreateObjectById;
        Core_FreeObjectFn Core_FreeObject;

        MonoBehaviour_CallStartFn MonoBehaviour_CallStart;
        MonoBehaviour_CallUpdateFn MonoBehaviour_CallUpdate;
        MonoBehaviour_CallOnDestroyFn MonoBehaviour_CallOnDestroy;

        GameObject_CreateInstanceFn GameObject_CreateInstance;
        
        Component_CreateInstanceFn Component_CreateInstance;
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
        std::vector<uint32_t> monoTypes;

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

        static void* GameObject_Create() {
            auto scriptsManager = Core::instance->scriptsManager;
            auto sceneManager = Core::instance->sceneManager;

            auto id = (uint32_t)sceneManager->scene->createGameObject().entity;
            auto gcHandlePtr = scriptsManager->managedCallbacks.GameObject_CreateInstance(id);

            sceneManager->scene->monoCachedObjects->cachedGameObjects[id] = MonoObjectWrapper(gcHandlePtr);
            
            return gcHandlePtr;
        }
        static void* GameObject_Get(uint32_t id){
            auto scene = Core::instance->sceneManager->scene.get();
            auto it = scene->monoCachedObjects->cachedGameObjects.find(id);
            if (it == scene->monoCachedObjects->cachedGameObjects.end()){
                Log::error("Cant find GameObject with id %d", id);
                return nullptr;
            }
            return it->second.gcHandlePtr;
        }
        static void GameObject_Destroy(uint32_t id) {
            auto scriptsManager = Core::instance->scriptsManager;
            auto sceneManager = Core::instance->sceneManager;

            for (auto i : scriptsManager->monoTypes) {
                auto& storage = sceneManager->scene->registry.storage<MonoBehaviourWrapperComponent>(i);
                for (auto& j : storage) {
                    scriptsManager->managedCallbacks.MonoBehaviour_CallOnDestroy(j.gcHandlePtr);
                }
            }
            //TODO Cache destroy calls to end of frame

            scriptsManager->managedCallbacks.Core_FreeObject(GameObject_Get(id));
            sceneManager->scene->monoCachedObjects->cachedGameObjects.erase(id);
        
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

        // static void* MonoBehaviour_Add(uint32_t gameObjectId, uint32_t componentTypeId) {
        //     auto scriptsManager = Core::instance->scriptsManager.get();
        //     auto sceneManager = Core::instance->sceneManager.get();
        //     void* gcHandlePtr = scriptsManager->managedCallbacks.Core_CreateObjectById(componentTypeId);
        //     auto& storage = sceneManager->scene->registry.storage<MonoBehaviourWrapperComponent>(componentTypeId);
        //     storage.emplace((entt::entity)gameObjectId, gcHandlePtr);
        //     // auto it = std::find(sceneManager->scene->registeredMonoBehaviourTypeIds.begin(), sceneManager->scene->registeredMonoBehaviourTypeIds.end(), componentTypeId);
        //     // if (it == sceneManager->scene->registeredMonoBehaviourTypeIds.end()) {
        //         // sceneManager->scene->registeredMonoBehaviourTypeIds.push_back(componentTypeId);
        //     // }
        //     sceneManager->scene->monoCachedObjects->cachedComponents[MonoComponentSignature(gameObjectId, componentTypeId)] = MonoObjectWrapper(gcHandlePtr);
        //     return gcHandlePtr;
        // }
        // static void MonoBehaviour_Remove(uint32_t gameObjectId, uint32_t componentTypeId) {
        //     auto scriptsManager = Core::instance->scriptsManager.get();
        //     auto sceneManager = Core::instance->sceneManager.get();
        //     auto& storage = Core::instance->sceneManager->scene->registry.storage<MonoBehaviourWrapperComponent>(componentTypeId);
        //     auto& comp = storage.get((entt::entity)gameObjectId);
        //     // scriptsManager->managedCallbacks.MonoBehaviour_CallOnDestroy(comp.gcHandlePtr);
        //     scriptsManager->managedCallbacks.Core_FreeObject(comp.gcHandlePtr);
        //     sceneManager->scene->monoCachedObjects->cachedComponents.erase(MonoComponentSignature(gameObjectId, componentTypeId));
        //     // sceneManager->scene->monoCachedObjects->cachedComponents[MonoComponentSignature(gameObjectId, componentTypeId)] = MonoObjectWrapper(gcHandlePtr);
        //     storage.remove((entt::entity)gameObjectId);
        // }
        // static void* MonoBehaviour_Get(uint32_t gameObjectId, uint32_t componentTypeId) {
        //     return Core::instance->sceneManager->scene->registry.storage<MonoBehaviourWrapperComponent>(componentTypeId).get((entt::entity)gameObjectId).gcHandlePtr;
        // }
        // static bool MonoBehaviour_Has(uint32_t gameObjectId, uint32_t componentTypeId) {
        //     return Core::instance->sceneManager->scene->registry.storage<MonoBehaviourWrapperComponent>(componentTypeId).contains((entt::entity)gameObjectId);
        // }

        // static void NativeComponent_Add(uint32_t gameObjectId, uint32_t componentId) {
        //     auto scriptsManager = Core::instance->scriptsManager;
        //     auto sceneManager = Core::instance->sceneManager;

        //     scriptsManager->monoReflectionManager->nativeFunctionsMap[componentId].addFn(gameObjectId);
        // }
        // static void NativeComponent_Remove(uint32_t gameObjectId, uint32_t componentId) {
        //     auto scriptsManager = Core::instance->scriptsManager;
        //     auto sceneManager = Core::instance->sceneManager;
            
        //     auto monoComponentSignature = MonoComponentSignature(gameObjectId, componentId);
        //     scriptsManager->managedCallbacks.Core_FreeObject(sceneManager->scene->monoCachedObjects->cachedComponents[monoComponentSignature].gcHandlePtr);
        //     sceneManager->scene->monoCachedObjects->cachedComponents.erase(monoComponentSignature);

        //     scriptsManager->monoReflectionManager->nativeFunctionsMap[componentId].removeFn(gameObjectId);
        // }
        // static bool NativeComponent_Has(uint32_t gameObjectId, uint32_t componentId) {
        //     return Core::instance->scriptsManager->monoReflectionManager->nativeFunctionsMap[componentId].hasFn(gameObjectId);
        // }

        // static void Component_Register(uint32_t gameObjectId, uint32_t componentId, void* gcHandlePtr){
        //     Core::instance->sceneManager->scene->monoCachedObjects->cachedComponents[MonoComponentSignature(gameObjectId, componentId)] = MonoObjectWrapper(gcHandlePtr);
        // }
        // static void Component_Unregister(uint32_t gameObjectId, uint32_t componentId){
        //     Core::instance->sceneManager->scene->monoCachedObjects->cachedComponents.erase(MonoComponentSignature(gameObjectId, componentId));
        // }

        static void* Component_Add(uint32_t gameObjectId, uint32_t componentTypeId) {
            auto scriptsManager = Core::instance->scriptsManager;
            auto sceneManager = Core::instance->sceneManager;

            auto gcHandlePtr = scriptsManager->managedCallbacks.Component_CreateInstance(gameObjectId, componentTypeId);
            sceneManager->scene->monoCachedObjects->cachedComponents[MonoComponentSignature(gameObjectId, componentTypeId)] = MonoObjectWrapper(gcHandlePtr);

            if (scriptsManager->monoReflectionManager->isNativeComponent(componentTypeId)) {
                scriptsManager->monoReflectionManager->nativeFunctionsMap[componentTypeId].addFn(gameObjectId);
            }
            else{
                sceneManager->scene->registry.storage<MonoBehaviourWrapperComponent>(componentTypeId).emplace((entt::entity)gameObjectId, gcHandlePtr);
                scriptsManager->managedCallbacks.MonoBehaviour_CallStart(gcHandlePtr);
            }

            return gcHandlePtr;
        }
        static void Component_Remove(uint32_t gameObjectId, uint32_t componentTypeId) {
            auto scriptsManager = Core::instance->scriptsManager;
            auto sceneManager = Core::instance->sceneManager;

            auto monoComponentSignature = MonoComponentSignature(gameObjectId, componentTypeId);
            auto gcHandlePtr = sceneManager->scene->monoCachedObjects->cachedComponents[monoComponentSignature].gcHandlePtr;

            if (scriptsManager->monoReflectionManager->isNativeComponent(componentTypeId)) {
                scriptsManager->monoReflectionManager->nativeFunctionsMap[componentTypeId].removeFn(gameObjectId);
            }
            else{
                scriptsManager->managedCallbacks.MonoBehaviour_CallOnDestroy(gcHandlePtr);
                sceneManager->scene->registry.storage<MonoBehaviourWrapperComponent>(componentTypeId).remove((entt::entity)gameObjectId);
            }

            scriptsManager->managedCallbacks.Core_FreeObject(gcHandlePtr);
            sceneManager->scene->monoCachedObjects->cachedComponents.erase(monoComponentSignature);
        }
        static void* Component_Get(uint32_t gameObjectId, uint32_t componentId){
            auto it = Core::instance->sceneManager->scene->monoCachedObjects->cachedComponents.find(MonoComponentSignature(gameObjectId, componentId));
            if (it == Core::instance->sceneManager->scene->monoCachedObjects->cachedComponents.end()) {
                Log::error("Cant find component with id %d for GameObject with id %d", componentId, gameObjectId);
                return nullptr;
            }
            return it->second.gcHandlePtr;
        }
        static bool Component_Has(uint32_t gameObjectId, uint32_t componentId){
            return Core::instance->sceneManager->scene->monoCachedObjects->cachedComponents.contains(MonoComponentSignature(gameObjectId, componentId));
        }

        std::vector<uint32_t> getAllMonoTypes() {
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

        static void NameComponent_SetName(uint32_t goId, NativeString* nStr){
            auto str = NativeString::CreateStandartString(nStr);
            GameObject((entt::entity)goId, Core::instance->sceneManager->scene.get()).getComponent<NameComponent>().name = str;
        }
        static NativeString* NameComponent_GetName(uint32_t goId){
            auto str = GameObject((entt::entity)goId, Core::instance->sceneManager->scene.get()).getComponent<NameComponent>().name;
            return NativeString::CreateFromStandartString(str);
        }

        const void* unmanagedCallbacks[31] = {
            (void*)Log_InfoNativeStringFormatted,
            (void*)Log_WarningNativeStringFormatted,
            (void*)Log_ErrorNativeStringFormatted,

            (void*)NativeString::Create,
            (void*)NativeString::Realloc,
            (void*)NativeString::Delete,

            (void*)Allocate,
            (void*)Free,

            (void*)GameObject_Create,
            (void*)GameObject_Destroy,
            (void*)GameObject_Get,

            (void*)Transform_SetPosition,
            (void*)Transform_SetSize,
            (void*)Transform_SetRotation,
            (void*)Transform_GetPosition,
            (void*)Transform_GetSize,
            (void*)Transform_GetRotation,

            // (void*)MonoBehaviour_Add,
            // (void*)MonoBehaviour_Remove,
            // (void*)MonoBehaviour_Get,
            // (void*)MonoBehaviour_Has,

            // (void*)NativeComponent_Add,
            // (void*)NativeComponent_Remove,
            // (void*)NativeComponent_Has,

            (void*)Component_Add,
            (void*)Component_Remove,
            (void*)Component_Has,
            // (void*)Component_Register,
            // (void*)Component_Unregister,
            (void*)Component_Get,

            (void*)ScriptsManager::Texture_Load,

            (void*)ScriptsManager::Sprite_CreateFromTexture,
            (void*)ScriptsManager::Sprite_SetTexture,
            (void*)ScriptsManager::Sprite_GetTexture,

            (void*)SpriteRendererComponent_SetSprite,
            (void*)SpriteRendererComponent_SetColor,
            (void*)SpriteRendererComponent_GetSprite,
            (void*)SpriteRendererComponent_GetColor,

            (void*)NameComponent_SetName,
            (void*)NameComponent_GetName,
        };

        const void** getInteropUnmanagedCallbacks(int32_t& size){
            size = sizeof(unmanagedCallbacks);
            return (const void**)unmanagedCallbacks;
        }

        void init(){
            monoReflectionManager->registerNativeComponent<TransformComponent>(0,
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
            monoReflectionManager->registerNativeComponent<SpriteRendererComponent>(1,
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
            monoReflectionManager->registerNativeComponent<NameComponent>(2,
            NativeComponentReflectFunctions(
                [](uint32_t gameObjectId) {
                    Core::instance->sceneManager->scene->registry.emplace<NameComponent>((entt::entity)gameObjectId);
                },
                [](uint32_t gameObjectId) {
                    Core::instance->sceneManager->scene->registry.remove<NameComponent>((entt::entity)gameObjectId);
                },
                [](uint32_t gameObjectId) {
                    return Core::instance->sceneManager->scene->registry.any_of<NameComponent>((entt::entity)gameObjectId);
                }));
            monoReflectionManager->nativeComponntsRangeMin = 0;
            monoReflectionManager->nativeComponntsRangeMax = 3;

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

            monoTypes = getAllMonoTypes();

            managedCallbacks.Sandbox_Init();
        }

        void update(){
            managedCallbacks.Sandbox_Update();

            for (auto i : monoTypes) {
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