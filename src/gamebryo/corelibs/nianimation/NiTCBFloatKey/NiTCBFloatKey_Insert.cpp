#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"

// src: PC_PDB_2019 0x141c527a0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter, local and enumerator names, layouts)

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


// src: PDB 1.10.155 (the game's global array new and delete over the memory manager, and their parameters)
inline void* operator new[](unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

inline void operator delete[](void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (member, constructor, destructor, KeyType and its enumerators, OkayToInsert and its parameters);
// a new key's time starts at -1, as the game's array construction stores it
class NiAnimationKey
{
public:
    enum KeyType
    {
        NOINTERP = 0,
        LINKEY = 1,
        BEZKEY = 2,
        TCBKEY = 3,
        EULERKEY = 4,
        STEPKEY = 5,
        NUMKEYTYPES = 6
    };

    NiAnimationKey() : m_fTime(-1.0f) {}
    ~NiAnimationKey() {}

    static bool OkayToInsert(float fTime, const NiAnimationKey* pkKeys, unsigned int uiNumKeys,
                             unsigned int& uiInsertAt, unsigned char ucSize);

    float m_fTime;
};

// src: PDB 1.10.155 (base, member, constructor, destructor, GenInterpDefault and its parameters)
class NiFloatKey : public NiAnimationKey
{
public:
    NiFloatKey() {}
    ~NiFloatKey() {}

    float m_fValue;

protected:
    static float GenInterpDefault(float fTime, NiFloatKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
                                  unsigned char ucSize);
};

// src: PDB 1.10.155 (base, members, constructor, Insert, FillDerivedVals and their parameters)
class NiTCBFloatKey : public NiFloatKey
{
public:
    NiTCBFloatKey() {}

    float m_fTension;
    float m_fContinuity;
    float m_fBias;
    float m_fDS;
    float m_fDD;

protected:
    static bool Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys);
    static void FillDerivedVals(NiAnimationKey* pkKeys, unsigned int uiNumKeys, unsigned char ucSize);
};

// Inserts a key at time fTime into the sorted key array, unless one is there already: the array is rebuilt one longer
// with the new key in place, its value the curve's value at that time and its tension, continuity and bias 0, and the
// keys' derived values are computed again.
bool NiTCBFloatKey::Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys)
{
    NiTCBFloatKey* oldKeys = static_cast<NiTCBFloatKey*>(pkKeys);

    unsigned int uiInsertAt = 0;
    if (OkayToInsert(fTime, oldKeys, uiNumKeys, uiInsertAt, sizeof(NiTCBFloatKey)))
    {
        NiTCBFloatKey* newKeys = new NiTCBFloatKey[uiNumKeys + 1];
        unsigned int size = (uiNumKeys + 1) * sizeof(NiTCBFloatKey);
        memcpy_s(newKeys, size, oldKeys, uiInsertAt * sizeof(NiTCBFloatKey));
        if (uiNumKeys > uiInsertAt)
        {
            size = (uiNumKeys - uiInsertAt) * sizeof(NiTCBFloatKey);
            memcpy_s(&newKeys[uiInsertAt + 1], size, &oldKeys[uiInsertAt], size);
        }

        float value = GenInterpDefault(fTime, oldKeys, TCBKEY, uiNumKeys, sizeof(NiTCBFloatKey));

        NiTCBFloatKey* newKey = &newKeys[uiInsertAt];
        newKey->m_fTime = fTime;
        newKey->m_fValue = value;
        newKey->m_fTension = 0.0f;
        newKey->m_fContinuity = 0.0f;
        newKey->m_fBias = 0.0f;

        uiNumKeys++;
        delete[] oldKeys;
        pkKeys = newKeys;
        FillDerivedVals(pkKeys, uiNumKeys, sizeof(NiTCBFloatKey));
        return true;
    }
    else
    {
        return false;
    }
}
