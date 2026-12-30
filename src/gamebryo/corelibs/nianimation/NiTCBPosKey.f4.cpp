// Functions of gamebryo/corelibs/nianimation/NiTCBPosKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <type_traits>
#include <new>
#include "NiPoint3.h"
#include "shared/NiBinaryStream.h"
#include "types/NiSearchPath.h"
#include "types/NiStream.h"

// @f4 0x141c52eb0  gamebryo/corelibs/nianimation/NiTCBPosKey.cpp:273
namespace ns_NiTCBPosKey_CreateFromStream {
class MemoryManager
{
    friend MemoryManager& GetMemoryManager();

protected:
    static void UpdateInitState(char* manager, uint32_t* state);

public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}




inline void NiStreamLoadBinary(NiStream& stream, float& value)
{
    stream.m_pkIstr->Read(&value, 4);
}

class NiAnimationKey
{
public:
    NiAnimationKey() : m_fTime(-1.0f) {}
    ~NiAnimationKey() {}

    void* operator new[](size_t size)
    {
        return GetMemoryManager().Allocate(size, 0, false);
    }
    void operator delete[](void* memory);

    float m_fTime;
};

class NiPosKey : public NiAnimationKey
{
protected:
    void LoadBinary(NiStream& stream);

public:
    NiPoint3 m_Pos;
};

class NiTCBPosKey : public NiPosKey
{
protected:
    static NiAnimationKey* CreateFromStream(NiStream& stream, unsigned int uiNumKeys);

    void LoadBinary(NiStream& stream)
    {
        NiPosKey::LoadBinary(stream);
        NiStreamLoadBinary(stream, m_fTension);
        NiStreamLoadBinary(stream, m_fContinuity);
        NiStreamLoadBinary(stream, m_fBias);
    }

public:
    float m_fTension;
    float m_fContinuity;
    float m_fBias;
    NiPoint3 m_DS;
    NiPoint3 m_DD;
    NiPoint3 m_A;
    NiPoint3 m_B;
};

// src: PC_PDB_2019 0x141c52eb0
NiAnimationKey* NiTCBPosKey::CreateFromStream(NiStream& stream, unsigned int uiNumKeys)
{
    NiTCBPosKey* pkKeys = new NiTCBPosKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
        pkKeys[ui].LoadBinary(stream);
    return pkKeys;
}
}   // namespace ns_NiTCBPosKey_CreateFromStream

// @f4 0x141c53260  gamebryo/corelibs/nianimation/NiTCBPosKey.cpp:71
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
    uint32_t pad[18];

    Elem() : value(0xbf800000U) {}
    ~Elem() {}
};

// Allocates an array of 76-byte elements initialized to -1.0f using MemoryManager.
// src: reasoned name
Elem* AllocFloatElemArray(uint32_t count)
{
    return new Elem[count];
}
