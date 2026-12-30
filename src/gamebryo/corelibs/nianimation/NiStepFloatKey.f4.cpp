// Functions of gamebryo/corelibs/nianimation/NiStepFloatKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include "NiPoint3.h"
#include "types/NiStream.h"

// @f4 0x141c50dc0  gamebryo/corelibs/nianimation/NiStepFloatKey.cpp:128
namespace ns_NiStepFloatKey_CreateFromStream {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(char* manager, unsigned int* state) throw();
void* MemoryManager_Allocate(void* manager, unsigned long long size, unsigned int alignment, bool aligned) throw();


class NiAnimationKey
{
protected:
    NiAnimationKey() : m_fTime(-1.0f) {}

public:
    float m_fTime;      // 0x00
};

class NiFloatKey : public NiAnimationKey
{
protected:
    NiFloatKey() {}
    void LoadBinary(NiStream& stream);

public:
    float m_fValue;     // 0x04
};

class NiStepFloatKey : public NiFloatKey
{
public:
    NiStepFloatKey() {}
    ~NiStepFloatKey() {}

    static void* operator new[](size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
    }

    static void operator delete[](void* p) throw();

protected:
    static NiAnimationKey* CreateFromStream(NiStream& stream, unsigned int uiNumKeys);
};

// src: PC_PDB_2019 0x141c50dc0
NiAnimationKey* NiStepFloatKey::CreateFromStream(NiStream& stream, unsigned int uiNumKeys)
{
    NiStepFloatKey* pkKeys = new NiStepFloatKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
        pkKeys[ui].LoadBinary(stream);
    return pkKeys;
}
}   // namespace ns_NiStepFloatKey_CreateFromStream

// @f4 0x141c50f40  gamebryo/corelibs/nianimation/NiStepFloatKey.cpp:72
namespace ns_NiStepFloatKey_CreateArray {
// The memory manager's one-time construction flag.  src: reasoned name
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// The engine memory manager singleton.  src: reasoned name
extern "C" char MemoryManager_Instance_cbuffer[];

// Builds the memory manager on first use.  src: traced callee
extern "C" void MemoryManager_UpdateInitState(void* manager, void* once);

// Allocates a block through the memory manager.  src: traced callee
extern "C" void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t align, bool flag);

// One array entry: a value and a second float that the constructor leaves
// untouched.  src: reasoned name
struct Entry {
    float value;  // 0x00
    float other;  // 0x04

    Entry() : value(-1.0f) {}
    ~Entry() {}

    static void* operator new[](size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
    }

    static void operator delete[](void* block) throw();
};

// Allocates an entry array with every value initialised to -1.
// src: reasoned name
Entry* NiStepFloatKey_CreateArray(uint32_t uiNumKeys)
{
    return new Entry[uiNumKeys];
}
}   // namespace ns_NiStepFloatKey_CreateArray

// @f4 0x141c51040  gamebryo/corelibs/nianimation/NiStepFloatKey.cpp:84
namespace ns_NiStepFloatKey_Insert {
class MemoryManager;
MemoryManager& GetMemoryManager();

class MemoryManager
{
public:
    void* Allocate(uint64_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* p, bool aligned);
protected:
    static void UpdateInitState(char* manager, uint32_t* state);
    friend MemoryManager& GetMemoryManager();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class NiMemObject
{
public:
    static void* operator new[](size_t size) { return GetMemoryManager().Allocate(size, 0, false); }
    static void operator delete[](void* p) { GetMemoryManager().Deallocate(p, false); }
};

class NiAnimationKey : public NiMemObject
{
public:
    enum KeyType { NOINTERP, LINKEY, BEZKEY, TCBKEY, EULERKEY, STEPKEY, NUMKEYTYPES };

    NiAnimationKey() : m_fTime(-1.0f) {}
    ~NiAnimationKey() {}

    static bool OkayToInsert(float fTime, const NiAnimationKey* pkKeys, unsigned int uiNumKeys,
        unsigned int& uiInsertAt, unsigned char ucSize);

    float m_fTime;  // +0x0
};

class NiFloatKey : public NiAnimationKey
{
public:
    float m_fValue;  // +0x4
protected:
    static float GenInterpDefault(float fTime, NiFloatKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
        unsigned char ucSize);
};

class NiStepFloatKey : public NiFloatKey
{
protected:
    static bool Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys);
};

// src: PC_PDB_2019 0x141c51040
bool NiStepFloatKey::Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys)
{
    unsigned int uiInsertAt = 0;
    NiStepFloatKey* pkOldKeys = (NiStepFloatKey*)pkKeys;
    if (OkayToInsert(fTime, pkOldKeys, uiNumKeys, uiInsertAt, sizeof(NiStepFloatKey)))
    {
        NiStepFloatKey* pkNewKeys = new NiStepFloatKey[uiNumKeys + 1];
        unsigned int uiDestSize = (uiNumKeys + 1) * sizeof(NiStepFloatKey);
        memcpy_s(pkNewKeys, uiDestSize, pkOldKeys, uiInsertAt * sizeof(NiStepFloatKey));
        if (uiNumKeys > uiInsertAt)
        {
            unsigned int uiSize = (uiNumKeys - uiInsertAt) * sizeof(NiStepFloatKey);
            memcpy_s(&pkNewKeys[uiInsertAt + 1], uiSize, &pkOldKeys[uiInsertAt], uiSize);
        }

        float fValue = GenInterpDefault(fTime, pkOldKeys, STEPKEY, uiNumKeys, sizeof(NiStepFloatKey));
        NiStepFloatKey* pkNewKey = &pkNewKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->m_fValue = fValue;
        uiNumKeys++;
        delete[] pkOldKeys;
        pkKeys = pkNewKeys;
        return true;
    }
    return false;
}
}   // namespace ns_NiStepFloatKey_Insert
