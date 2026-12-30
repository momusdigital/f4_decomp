// Functions of gamebryo/corelibs/nianimation/NiBezPosKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include "shared/NiBinaryStream.h"

// @f4 0x141c4b6d0  gamebryo/corelibs/nianimation/NiBezPosKey.cpp:244
namespace ns_NiBezPosKey_CreateFromStream {
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t stSize, unsigned int uiAlignment, bool bAligned);
protected:
    static void UpdateInitState(char* pInstance, unsigned int* puiState);
};


class NiStream {
public:
    virtual ~NiStream();
    char pad08[0x390];
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
};

template <class T>
inline void NiStreamLoadBinary(NiStream& stream, T& value)
{
    stream.m_pkIstr->Read(&value, sizeof(T));
}

class NiAnimationKey {
public:
    NiAnimationKey() : m_fTime(-1.0f) {}
    ~NiAnimationKey() {}
    static void* operator new[](size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete[](void* pvMem);
    float m_fTime;
};

class NiPoint3 {
public:
    NiPoint3() {}
    void LoadBinary(NiStream& stream);
    float x, y, z;
};

class NiPosKey : public NiAnimationKey {
protected:
    void LoadBinary(NiStream& stream);
public:
    NiPoint3 m_Pos;
};

class NiBezPosKey : public NiPosKey {
protected:
    static NiAnimationKey* CreateFromStream(NiStream& stream, unsigned int uiNumKeys);
public:
    NiPoint3 m_InTan;
    NiPoint3 m_OutTan;
    NiPoint3 m_A;
    NiPoint3 m_B;
};

// src: PC_PDB_2019 0x141c4b6d0
NiAnimationKey* NiBezPosKey::CreateFromStream(NiStream& stream, unsigned int uiNumKeys)
{
    NiBezPosKey* pkBezKeys = new NiBezPosKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ui++) {
        pkBezKeys[ui].LoadBinary(stream);
        pkBezKeys[ui].m_InTan.LoadBinary(stream);
        pkBezKeys[ui].m_OutTan.LoadBinary(stream);
    }
    return pkBezKeys;
}
}   // namespace ns_NiBezPosKey_CreateFromStream

// @f4 0x141c4b930  gamebryo/corelibs/nianimation/NiBezPosKey.cpp:64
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
    uint32_t pad[15];

    Elem() : value(0xbf800000U) {}
    ~Elem() {}
};

// Allocates an array of 64-byte elements initialized to -1.0f using MemoryManager.
// src: reasoned name
Elem* AllocFloatElemArray(uint32_t count)
{
    return new Elem[count];
}
