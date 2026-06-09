#pragma once

#include <unordered_map>

#include "stb/stb_image.h"

// #include "core/Object.hpp"
#include "core/Objects.h"
#include "core/Sprite.h"
#include "core/File.h"
#include "core/scripting/InteropStructs.h"

namespace Quark {
    enum AssetType{
        TextureAsset,
    };

    class ResourceManager{
    private:
        std::unordered_map<PathDef, ObjectHandle> m_PathHandleMap;
        // std::unordered_map<uint32_t, Asset>
    public:

        AssetType AssetExtensionToType(const std::string extension){
            if (extension == ".png" || extension == ".jpg" || extension == ".jpeg") {
                return AssetType::TextureAsset;
            }
            else{
                Log::error("Type with extension {} is unsopported by resource manager!", extension);
            }
        }

        ObjectHandle loadTexture(const PathDef& path){
            ObjectHandle handle = nullptr;

            glm::ivec2 size;
            int32_t nrChannels = 4;
            stbi_set_flip_vertically_on_load(1);
            std::uint8_t* data = stbi_load(path.string().c_str(), &size.x, &size.y, &nrChannels, 0);
            if (data){
                Log::info("Successfully loaded texture from path: {}", path.string());
                handle = Texture::create(size, nrChannels, data);
                m_PathHandleMap[path] = handle;
            }
            else{
                Log::error("Failed to load texture from path: {}", path.string());
            }
            stbi_image_free(data);
            
            return handle;
        }

        ObjectHandle load(const PathDef& path){
            auto it = m_PathHandleMap.find(path);
            if (it != m_PathHandleMap.end()){
                return it->second;
            }
            auto extension = File::getExtension(path);
            auto type = AssetExtensionToType(extension);
            if (type == AssetType::TextureAsset){
                return loadTexture(path);
            }
            return nullptr;
        }
        void unload(const PathDef& path){
            Core::instance->objectManager->remove<Texture>(m_PathHandleMap[path]);
        }        

        static void reflectionInit(){

        }
    };

    static ObjectHandle ResourceManager_LoadAsset(MonoNativeString* path){
        Core::instance->resourceManager->unload(MonoNativeString::toStandartStringWithFree(path));
    };
    static void ResourceManager_UnloadAsset(MonoNativeString* path){
        Core::instance->resourceManager->load(MonoNativeString::toStandartStringWithFree(path));
    }
}