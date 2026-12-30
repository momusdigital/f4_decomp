// Functions of gamebryo/corelibs/nianimation/NiStepBoolKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include "types/NiStream.h"

// @f4 0x141c50030  gamebryo/corelibs/nianimation/NiStepBoolKey.cpp:116
namespace ns_NiStepBoolKey_CreateFromStream {
extern "C" {
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
    void MemoryManager_UpdateInitState(char*, unsigned int*);
}


class NiAnimationKey
{
public:
    float m_fTime;
    NiAnimationKey() : m_fTime(-1.0f) {}
    ~NiAnimationKey() throw() {}
};

class NiBoolKey : public NiAnimationKey
{
public:
    float m_fValue;
    NiBoolKey() : NiAnimationKey() {}
protected:
    void LoadBinary(NiStream& stream);
};

class NiLinBoolKey : public NiBoolKey
{
public:
    static void* operator new[](size_t uiSize)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate(uiSize, 0, false);
    }

protected:
    // src: PC_PDB_2019 0x141c4eb60
    static NiAnimationKey* CreateFromStream(NiStream& stream, unsigned int uiNumKeys);
};

NiAnimationKey* NiLinBoolKey::CreateFromStream(NiStream& stream, unsigned int uiNumKeys)
{
    NiLinBoolKey* keys = new NiLinBoolKey[uiNumKeys];
    for (unsigned int i = 0; i < uiNumKeys; ++i)
        keys[i].LoadBinary(stream);
    return keys;
}
}   // namespace ns_NiStepBoolKey_CreateFromStream

// @f4 0x141c501b0  gamebryo/corelibs/nianimation/NiStepBoolKey.cpp:60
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
    uint32_t pad[1];

    Elem() : value(0xbf800000U) {}
    ~Elem() {}
};

// Allocates an array of 8-byte elements initialized to -1.0f using MemoryManager.
// src: reasoned name
Elem* AllocFloatElemArray(uint32_t count)
{
    return new Elem[count];
}

// @f4 0x141c502b0  gamebryo/corelibs/nianimation/NiStepBoolKey.cpp:72
namespace ns_NiStepBoolKey_Insert {
// src: PC_PDB_2019 0x141c502b0
// NiStepBoolKey::Insert: inserts a step bool key at fTime, growing the key array by one and filling the new key
// with the default interpolated value.

extern char MemoryManager_Instance_cbuffer[];          // MemoryManager singleton storage
extern unsigned int MemoryManager_Instance_uiinitFence;    // its init state

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// Gamebryo's checked memcpy.  src: PC_PDB_2019
inline void NiMemcpy(void* pvDest, size_t uiDestSize, const void* pvSrc, size_t uiCount)
{
    memcpy_s(pvDest, uiDestSize, pvSrc, uiCount);
}

// src: PC_PDB_2019
class NiAnimationKey {
public:
    enum KeyType { NOINTERP, LINKEY, BEZKEY, TCBKEY, EULERKEY, STEPKEY, NUMKEYTYPES };

    NiAnimationKey() : m_fTime(-1.0f) {}
    ~NiAnimationKey() {}

    static void* operator new[](unsigned __int64 uiSize)
    {
        return MemoryManager::GetSingleton().Allocate(uiSize, 0, false);
    }
    static void operator delete[](void* pvMem)
    {
        MemoryManager::GetSingleton().Deallocate(pvMem, false);
    }

    static bool OkayToInsert(float fTime, const NiAnimationKey* pkKeys, unsigned int uiNumKeys,
        unsigned int& uiInsertAt, unsigned char ucSize);

    float m_fTime;
};

// src: PC_PDB_2019
class NiBoolKey : public NiAnimationKey {
public:
    NiBoolKey() {}

    void SetBool(bool bValue) { m_bBool = bValue; }

    bool m_bBool;

protected:
    static bool GenInterpDefault(float fTime, NiBoolKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
        unsigned char ucSize);
};

// src: PC_PDB_2019
class NiStepBoolKey : public NiBoolKey {
protected:
    static bool Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys);
};

bool NiStepBoolKey::Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys)
{
    NiStepBoolKey* pkOldKeys = (NiStepBoolKey*)pkKeys;
    unsigned int uiInsertAt = 0;
    if (OkayToInsert(fTime, pkOldKeys, uiNumKeys, uiInsertAt, sizeof(NiStepBoolKey)))
    {
        NiStepBoolKey* pkNewKeys = new NiStepBoolKey[uiNumKeys + 1];
        unsigned int uiDestSize = (uiNumKeys + 1) * sizeof(NiStepBoolKey);
        NiMemcpy(pkNewKeys, uiDestSize, pkOldKeys, uiInsertAt * sizeof(NiStepBoolKey));
        if (uiNumKeys > uiInsertAt)
        {
            uiDestSize = (uiNumKeys - uiInsertAt) * sizeof(NiStepBoolKey);
            NiMemcpy(&pkNewKeys[uiInsertAt + 1], uiDestSize, &pkOldKeys[uiInsertAt], uiDestSize);
        }

        bool bValue = GenInterpDefault(fTime, pkOldKeys, STEPKEY, uiNumKeys, sizeof(NiStepBoolKey));

        NiStepBoolKey* pkNewKey = &pkNewKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->SetBool(bValue);

        uiNumKeys++;
        delete[] pkOldKeys;
        pkKeys = pkNewKeys;
        return true;
    }
    return false;
}
}   // namespace ns_NiStepBoolKey_Insert
