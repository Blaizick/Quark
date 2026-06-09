

#pragma once

#include <filesystem>
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <memory>
#include <array>
#include <cstdint>
#include <stb/stb_image.h>

#include "debug/Logging.h"
#include "Objects.h"
#include "Core.h"
#include "resources/Asset.hpp"

namespace Quark{
    // class Texture {
    // public:
    //     glm::ivec2 size;
    //     std::int32_t nrChannels;
    //     std::uint32_t texture;
    //
    //     static Texture* create(glm::ivec2 size, std::int32_t nrChannels, std::uint8_t* data){
    //         auto tex = new Texture();
    //
    //         tex->size = size;
    //         tex->nrChannels = nrChannels;
    //
    //         glGenTextures(1, &tex->texture);
    //         glBindTexture(GL_TEXTURE_2D, tex->texture);
    //
    //         glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    //
    //         glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    //         glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    //         glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    //         glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    //
    //         uint32_t internalFormat, format;
    //         switch (nrChannels) {
    //             case 1:
    //                 format = GL_R;
    //                 internalFormat = GL_R8;
    //                 break;
    //             case 2:
    //                 format = GL_RG;
    //                 internalFormat = GL_RG8;
    //                 break;
    //             case 3:
    //                 format = GL_RGB;
    //                 internalFormat = GL_RGB8;
    //                 break;
    //             case 4:
    //                 format = GL_RGBA;
    //                 internalFormat = GL_RGBA8;
    //                 break;
    //             default:
    //                 format = GL_RGBA;
    //                 internalFormat = GL_RGBA8;
    //                 break;
    //         }
    //
    //         glTexImage2D(
    //             GL_TEXTURE_2D,
    //             0,
    //             internalFormat,
    //             tex->size.x,
    //             tex->size.y,
    //             0,
    //             format,
    //             GL_UNSIGNED_BYTE,
    //             data
    //             );
    //
    //         return tex;
    //     }
    //
    //     static Texture* load(const char* path){
    //         Texture* texture = nullptr;
    //
    //         glm::ivec2 size;
    //         int32_t nrChannels = 4;
    //         stbi_set_flip_vertically_on_load(1);
    //         std::uint8_t* data = stbi_load(path, &size.x, &size.y, &nrChannels, 0);
    //         if (data){
    //             Log::info("Successfully loaded texture from path: %s", path);
    //             texture = create(size, nrChannels, data);
    //         }
    //         else{
    //             Log::error("Failed to load texture from path: %s", path);
    //         }
    //         stbi_image_free(data);
    //
    //         return texture;
    //     }
    // };
    //
    // class Sprite {
    // public:
    //     Texture* texture;
    //     glm::ivec2 rectPos;
    //     glm::ivec2 rectSize;
    //
    //     static Sprite* create(Texture* texture){
    //         auto sprite = new Sprite();
    //         sprite->texture = texture;
    //         sprite->rectPos = glm::ivec2();
    //         sprite->rectSize = texture->size;
    //         return sprite;
    //     }
    //
    //     static std::array<glm::vec2, 2> getCorners(Sprite* sprite){
    //         auto texture = sprite->texture;
    //         glm::vec2 relPos = (glm::vec2)sprite->rectPos / (glm::vec2)texture->size;
    //         glm::vec2 relSize = (glm::vec2)sprite->rectSize / (glm::vec2)texture->size;
    //         return{
    //             relPos,
    //             relPos + relSize,
    //         };
    //     }
    //
    //     static std::array<float, 8> getTexCoords(Sprite* sprite){
    //         auto texture = sprite->texture;
    //         glm::vec2 relPos = glm::vec2(sprite->rectPos) / glm::vec2(texture->size);
    //         glm::vec2 relSize = glm::vec2(sprite->rectSize) / glm::vec2(texture->size);
    //         return {
    //             relPos.x, relPos.y,
    //             relPos.x + relSize.x, relPos.y,
    //             relPos.x + relSize.x, relPos.y + relSize.y,
    //             relPos.x, relPos.y + relSize.y,
    //         };
    //     }
    // };
    class Texture : public Asset {
    public:
        glm::ivec2 size = glm::ivec2();
        std::int32_t nrChannels = 0;
        std::uint32_t texture = 0;

        Texture() = default;

        static ObjectHandle create(glm::ivec2 size, std::int32_t nrChannels, std::uint8_t* data){
            auto handle = Core::instance->objectManager->add<Texture>();
            auto tex = Core::instance->objectManager->get<Texture>(handle);

            tex->size = size;
            tex->nrChannels = nrChannels;

            glGenTextures(1, &tex->texture);
            glBindTexture(GL_TEXTURE_2D, tex->texture);

            glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

            uint32_t internalFormat, format;
            switch (nrChannels) {
                case 1:
                    format = GL_R;
                    internalFormat = GL_R8;
                    break;
                case 2:
                    format = GL_RG;
                    internalFormat = GL_RG8;
                    break;
                case 3:
                    format = GL_RGB;
                    internalFormat = GL_RGB8;
                    break;
                case 4:
                    format = GL_RGBA;
                    internalFormat = GL_RGBA8;
                    break;
                default:
                    format = GL_RGBA;
                    internalFormat = GL_RGBA8;
                    break;
            }

            glTexImage2D(
                GL_TEXTURE_2D,
                0,
                internalFormat,
                tex->size.x,
                tex->size.y,
                0,
                format,
                GL_UNSIGNED_BYTE,
                data
                );

            return handle;
        }
    };

    // static ObjectHandle Texture_Create(glm::ivec2 size, std::int32_t nrChannels, std::uint8_t* data){
    //     auto handle = Core::instance->objectManager->add<Texture>();
    //     auto tex = Core::instance->objectManager->get<Texture>(handle);

    //     tex->size = size;
    //     tex->nrChannels = nrChannels;

    //     glGenTextures(1, &tex->texture);
    //     glBindTexture(GL_TEXTURE_2D, tex->texture);

    //     glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    //     glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    //     glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    //     glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    //     glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    //     uint32_t internalFormat, format;
    //     switch (nrChannels) {
    //         case 1:
    //             format = GL_R;
    //             internalFormat = GL_R8;
    //             break;
    //         case 2:
    //             format = GL_RG;
    //             internalFormat = GL_RG8;
    //             break;
    //         case 3:
    //             format = GL_RGB;
    //             internalFormat = GL_RGB8;
    //             break;
    //         case 4:
    //             format = GL_RGBA;
    //             internalFormat = GL_RGBA8;
    //             break;
    //         default:
    //             format = GL_RGBA;
    //             internalFormat = GL_RGBA8;
    //             break;
    //     }

    //     glTexImage2D(
    //         GL_TEXTURE_2D,
    //         0,
    //         internalFormat,
    //         tex->size.x,
    //         tex->size.y,
    //         0,
    //         format,
    //         GL_UNSIGNED_BYTE,
    //         data
    //         );

    //     return handle;
    // }

    // static ObjectHandle Texture_Load(const char* path){
    //     ObjectHandle handle = nullptr;

    //     glm::ivec2 size;
    //     int32_t nrChannels = 4;
    //     stbi_set_flip_vertically_on_load(1);
    //     std::uint8_t* data = stbi_load(path, &size.x, &size.y, &nrChannels, 0);
    //     if (data){
    //         Log::info("Successfully loaded texture from path: {}", path);
    //         handle = Texture_Create(size, nrChannels, data);
    //     }
    //     else{
    //         Log::error("Failed to load texture from path: {}", path);
    //     }
    //     stbi_image_free(data);
        
    //     return handle;
    // }

    class Sprite : public Asset {
    public:
        ObjectHandle textureHandle;
        glm::ivec2 rectPos;
        glm::ivec2 rectSize;

        static ObjectHandle create(ObjectHandle textureHandle){
            auto texture = Core::instance->objectManager->get<Texture>(textureHandle);
            auto spriteHandle = Core::instance->objectManager->add<Sprite>();
            auto sprite = Core::instance->objectManager->get<Sprite>(spriteHandle);
            sprite->textureHandle = textureHandle;
            sprite->rectPos = glm::ivec2();
            sprite->rectSize = texture->size;
            return spriteHandle;
        }
        static std::array<glm::vec2, 2> getCorners(ObjectHandle spriteHandle){
            auto sprite = Core::instance->objectManager->get<Sprite>(spriteHandle);
            auto texture = Core::instance->objectManager->get<Texture>(sprite->textureHandle);
            glm::vec2 relPos = (glm::vec2)sprite->rectPos / (glm::vec2)texture->size;
            glm::vec2 relSize = (glm::vec2)sprite->rectSize / (glm::vec2)texture->size;
            return {relPos, relPos + relSize};
        }

        static std::array<float, 8> getTexCoords(ObjectHandle spriteHandle){
            auto sprite = Core::instance->objectManager->get<Sprite>(spriteHandle);
            auto texture = Core::instance->objectManager->get<Texture>(sprite->textureHandle);
            glm::vec2 relPos = glm::vec2(sprite->rectPos) / glm::vec2(texture->size);
            glm::vec2 relSize = glm::vec2(sprite->rectSize) / glm::vec2(texture->size);
            return {
                relPos.x, relPos.y,
                relPos.x + relSize.x, relPos.y,
                relPos.x + relSize.x, relPos.y + relSize.y,
                relPos.x, relPos.y + relSize.y,
            };
        }
    };

    // static ObjectHandle Sprite_Create(ObjectHandle textureHandle){
    //     auto texture = Core::instance->objectManager->get<Texture>(textureHandle);
    //     auto spriteHandle = Core::instance->objectManager->add<Sprite>();
    //     auto sprite = Core::instance->objectManager->get<Sprite>(spriteHandle);
    //     sprite->textureHandle = textureHandle;
    //     sprite->rectPos = glm::ivec2();
    //     sprite->rectSize = texture->size;
    //     return spriteHandle;
    // }
    // static std::array<glm::vec2, 2> Sprite_GetCorners(ObjectHandle spriteHandle){
    //     auto sprite = Core::instance->objectManager->get<Sprite>(spriteHandle);
    //     auto texture = Core::instance->objectManager->get<Texture>(sprite->textureHandle);
    //     glm::vec2 relPos = (glm::vec2)sprite->rectPos / (glm::vec2)texture->size;
    //     glm::vec2 relSize = (glm::vec2)sprite->rectSize / (glm::vec2)texture->size;
    //     return {relPos, relPos + relSize};
    // }

    // static std::array<float, 8> Sprite_GetTexCoords(ObjectHandle spriteHandle){
    //     auto sprite = Core::instance->objectManager->get<Sprite>(spriteHandle);
    //     auto texture = Core::instance->objectManager->get<Texture>(sprite->textureHandle);
    //     glm::vec2 relPos = glm::vec2(sprite->rectPos) / glm::vec2(texture->size);
    //     glm::vec2 relSize = glm::vec2(sprite->rectSize) / glm::vec2(texture->size);
    //     return {
    //         relPos.x, relPos.y,
    //         relPos.x + relSize.x, relPos.y,
    //         relPos.x + relSize.x, relPos.y + relSize.y,
    //         relPos.x, relPos.y + relSize.y,
    //     };
    // }
}