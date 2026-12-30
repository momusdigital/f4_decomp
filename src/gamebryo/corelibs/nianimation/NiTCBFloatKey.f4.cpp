// Functions of gamebryo/corelibs/nianimation/NiTCBFloatKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <type_traits>
#include <new>
#include "NiPoint3.h"
#include "shared/NiBinaryStream.h"

// @f4 0x141c52340  gamebryo/corelibs/nianimation/NiTCBFloatKey.cpp:206
namespace ns_NiTCBFloatKey_CreateFromStream {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern long MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, long* state);


// src: RTTI
class NiStream {
public:
    std::aligned_storage<0x398, 8>::type streamState;
    NiBinaryStream* input;

    void ReadFloat(float& value)
    {
        input->Read(&value, sizeof(value));
    }
};

// src: reasoned from the streamed value and the three interpolation parameters
struct TCBFloatKey {
    TCBFloatKey() throw() : time(-1.0f) {}
    ~TCBFloatKey() {}

    static void* operator new[](size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    static void operator delete[](void* memory, size_t size);

    float time;
    float value;
    float tension;
    float continuity;
    float bias;
    float incomingTangent;
    float outgoingTangent;
};

void NiFloatKey_LoadBinary(TCBFloatKey* key, NiStream* stream);

// src: reasoned as loading an array of interpolation keys
TCBFloatKey* NiTCBFloatKey_CreateFromStream(NiStream& stream, uint32_t uiNumKeys)
{
    TCBFloatKey* keys = new TCBFloatKey[uiNumKeys];
    for (uint32_t index = 0; index < uiNumKeys; ++index) {
        TCBFloatKey& key = keys[index];
        NiFloatKey_LoadBinary(&key, &stream);
        stream.ReadFloat(key.tension);
        stream.ReadFloat(key.continuity);
        stream.ReadFloat(key.bias);
    }
    return keys;
}
}   // namespace ns_NiTCBFloatKey_CreateFromStream

// @f4 0x141c526a0  gamebryo/corelibs/nianimation/NiTCBFloatKey.cpp:81
extern "C" {
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    void MemoryManager_UpdateInitState(void* mm, uint32_t* flag);
}

struct Elem {
    void* operator new[](size_t bytes)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate(bytes, 0, false);
    }

    void operator delete[](void*) {}

    uint32_t value;
    uint32_t pad[6];

    Elem() : value(0xbf800000U) {}
    ~Elem() {}
};

// Allocates an array of 28-byte elements initialized to -1.0f using MemoryManager.
// src: reasoned name
Elem* AllocFloatElemArray(uint32_t count)
{
    return new Elem[count];
}
