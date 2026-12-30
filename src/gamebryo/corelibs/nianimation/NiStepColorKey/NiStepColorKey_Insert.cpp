#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"

// src: PC_PDB_2019 0x141c50960 (function name)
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

// src: PDB 1.10.155 (members, constructor); a colour starts as zero
class NiColorA
{
public:
    NiColorA(float red = 0.0f, float green = 0.0f, float blue = 0.0f, float alpha = 0.0f)
        : r(red), g(green), b(blue), a(alpha)
    {
    }

    float r;
    float g;
    float b;
    float a;
};

// src: PDB 1.10.155 (base, member, constructor, destructor, GenInterpDefault and its parameters)
class NiColorKey : public NiAnimationKey
{
public:
    NiColorKey() {}
    ~NiColorKey() {}

    NiColorA m_Color;

protected:
    static NiColorA GenInterpDefault(float fTime, NiColorKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
                                     unsigned char ucSize);
};

// src: PDB 1.10.155 (base, constructor, Insert and its parameters)
class NiStepColorKey : public NiColorKey
{
public:
    NiStepColorKey() {}

protected:
    static bool Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys);
};

// Inserts a key at time fTime into the sorted key array, unless one is there already: the array is rebuilt one longer
// with the new key in place, its colour the curve's colour at that time.
bool NiStepColorKey::Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys)
{
    NiStepColorKey* oldKeys = static_cast<NiStepColorKey*>(pkKeys);

    unsigned int uiInsertAt;
    if (OkayToInsert(fTime, oldKeys, uiNumKeys, uiInsertAt, sizeof(NiStepColorKey)))
    {
        NiStepColorKey* newKeys = new NiStepColorKey[uiNumKeys + 1];
        unsigned int size = (uiNumKeys + 1) * sizeof(NiStepColorKey);
        memcpy_s(newKeys, size, oldKeys, uiInsertAt * sizeof(NiStepColorKey));
        if (uiNumKeys > uiInsertAt)
        {
            size = (uiNumKeys - uiInsertAt) * sizeof(NiStepColorKey);
            memcpy_s(&newKeys[uiInsertAt + 1], size, &oldKeys[uiInsertAt], size);
        }

        NiColorA kColor = GenInterpDefault(fTime, oldKeys, STEPKEY, uiNumKeys, sizeof(NiStepColorKey));

        NiStepColorKey* newKey = &newKeys[uiInsertAt];
        newKey->m_fTime = fTime;
        newKey->m_Color = kColor;

        uiNumKeys++;
        delete[] oldKeys;
        pkKeys = newKeys;
        return true;
    }
    else
    {
        return false;
    }
}