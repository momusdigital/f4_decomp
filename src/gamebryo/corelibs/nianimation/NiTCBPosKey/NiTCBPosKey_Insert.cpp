#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"

// src: PC_PDB_2019 0x141c53360 (function name)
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

// src: PDB 1.10.155 (members, constructors, assignment)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (base, member, constructor, destructor, GenInterpDefault and its parameters)
class NiPosKey : public NiAnimationKey
{
public:
    NiPosKey() {}
    ~NiPosKey() {}

    NiPoint3 m_Pos;

protected:
    static NiPoint3 GenInterpDefault(float fTime, NiPosKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
                                     unsigned char ucSize);
};

// src: PDB 1.10.155 (base, members, constructor, Insert, FillDerivedVals and their parameters)
class NiTCBPosKey : public NiPosKey
{
public:
    NiTCBPosKey() {}

    float m_fTension;
    float m_fContinuity;
    float m_fBias;
    NiPoint3 m_DS;
    NiPoint3 m_DD;
    NiPoint3 m_A;
    NiPoint3 m_B;

protected:
    static bool Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys);
    static void FillDerivedVals(NiAnimationKey* pkKeys, unsigned int uiNumKeys, unsigned char ucSize);
};

// Inserts a key at time fTime into the sorted key array, unless one is there already: the array is rebuilt one longer
// with the new key in place, its position the path's position at that time and its tension, continuity and bias 0,
// and the keys' derived values are computed again.
bool NiTCBPosKey::Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys)
{
    NiTCBPosKey* oldKeys = static_cast<NiTCBPosKey*>(pkKeys);

    unsigned int uiInsertAt;
    if (OkayToInsert(fTime, oldKeys, uiNumKeys, uiInsertAt, sizeof(NiTCBPosKey)))
    {
        NiTCBPosKey* newKeys = new NiTCBPosKey[uiNumKeys + 1];
        unsigned int size = (uiNumKeys + 1) * sizeof(NiTCBPosKey);
        memcpy_s(newKeys, size, oldKeys, uiInsertAt * sizeof(NiTCBPosKey));
        if (uiNumKeys > uiInsertAt)
        {
            size = (uiNumKeys - uiInsertAt) * sizeof(NiTCBPosKey);
            memcpy_s(&newKeys[uiInsertAt + 1], size, &oldKeys[uiInsertAt], size);
        }

        NiPoint3 kPt = GenInterpDefault(fTime, oldKeys, TCBKEY, uiNumKeys, sizeof(NiTCBPosKey));

        NiTCBPosKey* newKey = &newKeys[uiInsertAt];
        newKey->m_fTime = fTime;
        newKey->m_Pos = kPt;
        newKey->m_fTension = 0.0f;
        newKey->m_fContinuity = 0.0f;
        newKey->m_fBias = 0.0f;

        uiNumKeys++;
        delete[] oldKeys;
        pkKeys = newKeys;
        FillDerivedVals(pkKeys, uiNumKeys, sizeof(NiTCBPosKey));
        return true;
    }
    else
    {
        return false;
    }
}