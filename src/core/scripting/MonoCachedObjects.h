#pragma once

#include <unordered_map>
#include <cstdint>
#include <bitset>

#include "MonoObjectWrapper.h"

namespace Quark {
    struct MonoComponentSignature {
        uint32_t gameObjectId;
        uint32_t componentId;
    
        MonoComponentSignature() = default;
        MonoComponentSignature(uint32_t gameObjectId, uint32_t componentId) : gameObjectId(gameObjectId), componentId(componentId) {}
    
        bool operator==(const MonoComponentSignature &other) const { 
            return (gameObjectId == other.gameObjectId
                && componentId == other.componentId);
        }
    };
}

template <>
struct std::hash<Quark::MonoComponentSignature>
{
    std::size_t operator()(const Quark::MonoComponentSignature& k) const noexcept {
        using std::size_t;
        using std::hash;
        
        return ((hash<uint32_t>()(k.gameObjectId)
            ^ (hash<uint32_t>()(k.componentId) << 1)) >> 1);;
    }
};

namespace Quark {
    class MonoCachedObjects {
    public:
        std::unordered_map<uint32_t, MonoObjectWrapper> cachedGameObjects;
        std::unordered_map<MonoComponentSignature, MonoObjectWrapper> cachedComponents;
    };
}