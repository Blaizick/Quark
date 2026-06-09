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
#include "core/resources/ResourceManager.hpp"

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
    // struct MonoObject {
    //     void* ptr;
    // };
    // struct MonoField {
    //     MonoObject object;
    //     uint32_t id;
        
    //     uint32_t getTypeId(){
    //         return 0;
    //     }
    //     NativeString getName(){
    //         return NativeString();
    //     }
    //     void* getValue(){
    //         return nullptr;
    //     }
    // };

    // struct MonoType{
    //     uint32_t typeId;
    //     NativeString name;
    // };

    struct MonoNativeField {
        uint32_t objectTypeId;
        uint32_t id;

        uint32_t getType();
        std::string getName();

        void setInt32Value(void* objGcHandlePtr, int32_t value);
        int32_t getInt32Value(void* objGcHandlePtr);
        void setUint32Value(void* objGcHandlePtr, uint32_t value);
        uint32_t getUint32Value(void* objGcHandlePtr);
        void setBooleanValue(void* objGcHandlePtr, bool value);
        bool getBooleanValue(void* objGcHandlePtr);
        void setFloatValue(void* objGcHandlePtr, float value);
        float getFloatValue(void* objGcHandlePtr);
        void setStringValue(void* objGcHandlePtr, std::string value);
        std::string getStringValue(void* objGcHandlePtr);
    };

    struct ManagedCallbacks {
        using Sandbox_InitFn = void(*)();
        using Sandbox_UpdateFn = void(*)();
        using Sandbox_ExitFn = void(*)();

        using Reflection_GetAllMonoBehaviourTypesFn = MonoNativeArray*(*)();
        using Reflection_GetTypeNameFn = MonoNativeString*(*)(uint32_t typeId);
        using Reflection_GetTypeFieldsFn = MonoNativeArray*(*)(uint32_t typeId);
        // using Reflection_FieldSetValueFn = void(*)(void* objGcHandlePtr, void* value);
        // using Reflection_FieldGetValueFn = void*(*)(void* objGcHandlePtr);

        using Field_GetNameFn = MonoNativeString*(*)(MonoNativeField field);
        using Field_GetTypeFn = uint32_t(*)(MonoNativeField field);
        using Field_SetInt32ValueFn = void(*)(void* objGcHandlePtr, MonoNativeField field, int32_t value);
        using Field_GetInt32ValueFn = int32_t(*)(void* objGcHandlePtr, MonoNativeField field);
        using Field_SetUint32ValueFn = void(*)(void* objGcHandlePtr, MonoNativeField field, uint32_t value);
        using Field_GetUint32ValueFn = uint32_t(*)(void* objGcHandlePtr, MonoNativeField field);
        using Field_SetFloatValueFn = void(*)(void* objGcHandlePtr, MonoNativeField field, float value);
        using Field_GetFloatValueFn = float(*)(void* objGcHandlePtr, MonoNativeField field);
        using Field_SetBooleanValueFn = void(*)(void* objGcHandlePtr, MonoNativeField field, MonoNativeBool value);
        using Field_GetBooleanValueFn = MonoNativeBool(*)(void* objGcHandlePtr, MonoNativeField field);
        using Field_SetStringValueFn = void(*)(void* objGcHandlePtr, MonoNativeField field, MonoNativeString* value);
        using Field_GetStringValueFn = MonoNativeString*(*)(void* objGcHandlePtr, MonoNativeField field);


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
        Reflection_GetTypeFieldsFn Reflection_GetTypeFields;
        // Reflection_FieldSetValueFn Reflection_FieldSetValue;
        // Reflection_FieldGetValueFn Reflection_FieldGetValue;

        Field_GetNameFn Field_GetName;
        Field_GetTypeFn Field_GetType;
        Field_SetInt32ValueFn Field_SetInt32Value;
        Field_GetInt32ValueFn Field_GetInt32Value;
        Field_SetUint32ValueFn Field_SetUint32Value;
        Field_GetUint32ValueFn Field_GetUint32Value;
        Field_SetFloatValueFn Field_SetFloatValue;
        Field_GetFloatValueFn Field_GetFloatValue;
        Field_SetBooleanValueFn Field_SetBooleanValue;
        Field_GetBooleanValueFn Field_GetBooleanValue;
        Field_SetStringValueFn Field_SetStringValue;
        Field_GetStringValueFn Field_GetStringValue;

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

        static void Log_InfoNativeStringFormatted(MonoNativeString* ptr) {
            Log::infoFormatted(std::string_view(ptr->data, ptr->length));
        }

        static void Log_WarningNativeStringFormatted(MonoNativeString* ptr) {
            Log::warningFormatted(std::string_view(ptr->data, ptr->length));
        }

        static void Log_ErrorNativeStringFormatted(MonoNativeString* ptr) {
            Log::errorFormatted(std::string_view(ptr->data, ptr->length));
        }

        static void* Allocate(int32_t size) {
            return malloc(size);
        }
        static void Free(char* ptr) {
            free(ptr);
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
            auto scriptsManager = Core::instance->scriptsManager;
            auto sceneManager = Core::instance->sceneManager;

            auto it = sceneManager->scene->monoCachedObjects->cachedGameObjects.find(id);
            
            if (it == sceneManager->scene->monoCachedObjects->cachedGameObjects.end()){
                auto gcHandlePtr = scriptsManager->managedCallbacks.GameObject_CreateInstance(id);
                sceneManager->scene->monoCachedObjects->cachedGameObjects[id] = MonoObjectWrapper(gcHandlePtr);
                return gcHandlePtr;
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
        static void* Component_Add(uint32_t gameObjectId, uint32_t componentTypeId) {
            auto scriptsManager = Core::instance->scriptsManager;
            auto sceneManager = Core::instance->sceneManager;

            auto gcHandlePtr = scriptsManager->managedCallbacks.Component_CreateInstance(gameObjectId, componentTypeId);
            sceneManager->scene->monoCachedObjects->cachedComponents[MonoComponentSignature(gameObjectId, componentTypeId)] = MonoObjectWrapper(gcHandlePtr);

            if (scriptsManager->monoReflectionManager->isNativeComponent(componentTypeId)) {
                scriptsManager->monoReflectionManager->nativeComponentFunctionsMap[componentTypeId].addFn(gameObjectId);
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
                scriptsManager->monoReflectionManager->nativeComponentFunctionsMap[componentTypeId].removeFn(gameObjectId);
            }
            else{
                scriptsManager->managedCallbacks.MonoBehaviour_CallOnDestroy(gcHandlePtr);
                sceneManager->scene->registry.storage<MonoBehaviourWrapperComponent>(componentTypeId).remove((entt::entity)gameObjectId);
            }

            scriptsManager->managedCallbacks.Core_FreeObject(gcHandlePtr);
            sceneManager->scene->monoCachedObjects->cachedComponents.erase(monoComponentSignature);
        }
        static void* Component_Get(uint32_t gameObjectId, uint32_t componentTypeId){
            auto sceneManager = Core::instance->sceneManager;
            auto scriptsManager = Core::instance->scriptsManager;
            
            auto it = Core::instance->sceneManager->scene->monoCachedObjects->cachedComponents.find(MonoComponentSignature(gameObjectId, componentTypeId));

            if (it == Core::instance->sceneManager->scene->monoCachedObjects->cachedComponents.end()) {
                auto gcHandlePtr = scriptsManager->managedCallbacks.Component_CreateInstance(gameObjectId, componentTypeId);
                sceneManager->scene->monoCachedObjects->cachedComponents[MonoComponentSignature(gameObjectId, componentTypeId)] = MonoObjectWrapper(gcHandlePtr);
                return gcHandlePtr;
                // Log::error("Cant find component with id {} for GameObject with id {}", componentId, gameObjectId);
                // return nullptr;
            }

            return it->second.gcHandlePtr;
        }
        static bool Component_Has(uint32_t gameObjectId, uint32_t componentId){
            return Core::instance->sceneManager->scene->monoCachedObjects->cachedComponents.contains(MonoComponentSignature(gameObjectId, componentId));
        }

        std::vector<uint32_t> getAllMonoBehaviourTypes() {
            return MonoNativeArray::createStandartVectorWithFree<uint32_t>(managedCallbacks.Reflection_GetAllMonoBehaviourTypes());
            // int size;
            // uint32_t* ptr = managedCallbacks.Reflection_GetAllMonoBehaviourTypes(&size);
            // std::vector<uint32_t> result = std::vector(ptr, ptr + size);
            // free(ptr);
            // return result;
        }
        std::string getMonoBehaviourTypeName(uint32_t typeId) {
            return MonoNativeString::toStandartStringWithFree(managedCallbacks.Reflection_GetTypeName(typeId));
        }

        static uint32_t Texture_Load(MonoNativeString* nStr) {
            auto str = MonoNativeString::toStandartStringWithFree(nStr);
            return Core::instance->resourceManager->load(str.c_str()).id;
        }

        static uint32_t Sprite_CreateFromTexture(uint32_t textureId) {
            return Quark::Sprite::create(ObjectHandle(textureId, Core::instance->objectManager.get())).id;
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

        static void NameComponent_SetName(uint32_t goId, MonoNativeString* nStr){
            auto str = MonoNativeString::toStandartString(nStr);
            GameObject((entt::entity)goId, Core::instance->sceneManager->scene.get()).getComponent<NameComponent>().name = str;
        }
        static MonoNativeString* NameComponent_GetName(uint32_t goId){
            auto str = GameObject((entt::entity)goId, Core::instance->sceneManager->scene.get()).getComponent<NameComponent>().name;
            return MonoNativeString::createFromStandartString(str);
        }

        std::vector<MonoNativeField> getTypeFields(uint32_t typeId){
            return MonoNativeArray::createStandartVectorWithFree<MonoNativeField>(managedCallbacks.Reflection_GetTypeFields(typeId));
        }

        const void* unmanagedCallbacks[33] = {
            (void*)Log_InfoNativeStringFormatted,
            (void*)Log_WarningNativeStringFormatted,
            (void*)Log_ErrorNativeStringFormatted,

            (void*)MonoNativeString::create,
            (void*)MonoNativeString::realloc,
            (void*)MonoNativeString::_delete,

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

            (void*)Component_Add,
            (void*)Component_Remove,
            (void*)Component_Has,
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

            (void*)MonoNativeArray::create,
            (void*)MonoNativeArray::_delete,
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

            monoReflectionManager->registerType<int32_t>(3);
            monoReflectionManager->registerType<uint32_t>(4);
            monoReflectionManager->registerType<float>(5);
            monoReflectionManager->registerType<bool>(6);
            monoReflectionManager->registerType<std::string>(7);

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
                Log::error("Fxr: Managed callbacks size mismatches! {}/{}", sizeof(ManagedCallbacks), managedSize);
                return;
            }

            monoTypes = getAllMonoBehaviourTypes();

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