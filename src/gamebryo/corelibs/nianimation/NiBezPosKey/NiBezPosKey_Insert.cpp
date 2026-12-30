#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"

// src: PC_PDB_2019 0x141c4ba30 (function name)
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

// src: PDB 1.10.155 (member, constructor, destructor, GetTime, KeyType and its enumerators, OkayToInsert and its parameters);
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

    float GetTime() const { return m_fTime; }

    static bool OkayToInsert(float fTime, const NiAnimationKey* pkKeys, unsigned int uiNumKeys,
                             unsigned int& uiInsertAt, unsigned char ucSize);

    float m_fTime;
};

// src: PDB 1.10.155 (members, constructors, assignment, ZERO)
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

// NiPoint3::ZERO (src: PDB 1.10.155), a static member the shared map does not name
extern const NiPoint3 NiPoint3_ZERO;

// src: PDB 1.10.155 (base, member, constructor, destructor, GetPos, GenInterpDefault and its parameters)
class NiPosKey : public NiAnimationKey
{
public:
    NiPosKey() {}
    ~NiPosKey() {}

    const NiPoint3& GetPos() const { return m_Pos; }

    NiPoint3 m_Pos;

protected:
    static NiPoint3 GenInterpDefault(float fTime, NiPosKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
                                     unsigned char ucSize);
};

// src: PDB 1.10.155 (AdjustBezier and its parameters)
class NiInterpScalar
{
public:
    static void AdjustBezier(float fLastValue, float fLastTime, float& fLastOut, float fNextValue, float fNextTime,
                             float& fNextIn, float fNewTime, float fNewValue, float& fNewIn, float& fNewOut);
};

// src: PDB 1.10.155 (base, members, constructor, tangent accessors, Insert, FillDerivedVals and their parameters)
class NiBezPosKey : public NiPosKey
{
public:
    NiBezPosKey() {}

    const NiPoint3& GetInTan() const { return m_InTan; }
    const NiPoint3& GetOutTan() const { return m_OutTan; }
    void SetInTan(const NiPoint3& kInTan) { m_InTan = kInTan; }
    void SetOutTan(const NiPoint3& kOutTan) { m_OutTan = kOutTan; }

    NiPoint3 m_InTan;
    NiPoint3 m_OutTan;
    NiPoint3 m_A;
    NiPoint3 m_B;

protected:
    static bool Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys);
    static void FillDerivedVals(NiAnimationKey* pkKeys, unsigned int uiNumKeys, unsigned char ucSize);
};

// Inserts a key at time fTime into the sorted key array, unless one is there already: the array is rebuilt one longer
// with the new key in place at the path's position at that time. A key between two others gets tangents fitted to
// its neighbours (which have theirs adjusted too), one at either end gets zero tangents; the keys' derived values are
// computed again.
bool NiBezPosKey::Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys)
{
    NiBezPosKey* oldKeys = static_cast<NiBezPosKey*>(pkKeys);

    unsigned int uiInsertAt;
    if (OkayToInsert(fTime, oldKeys, uiNumKeys, uiInsertAt, sizeof(NiBezPosKey)))
    {
        NiBezPosKey* newKeys = new NiBezPosKey[uiNumKeys + 1];
        unsigned int size = (uiNumKeys + 1) * sizeof(NiBezPosKey);
        memcpy_s(newKeys, size, oldKeys, uiInsertAt * sizeof(NiBezPosKey));
        if (uiNumKeys > uiInsertAt)
        {
            size = (uiNumKeys - uiInsertAt) * sizeof(NiBezPosKey);
            memcpy_s(&newKeys[uiInsertAt + 1], size, &oldKeys[uiInsertAt], size);
        }

        NiPoint3 kPt = GenInterpDefault(fTime, oldKeys, BEZKEY, uiNumKeys, sizeof(NiBezPosKey));

        NiBezPosKey* newKey = &newKeys[uiInsertAt];
        newKey->m_fTime = fTime;
        newKey->m_Pos = kPt;
        newKey->m_InTan = NiPoint3_ZERO;
        newKey->m_OutTan = NiPoint3_ZERO;

        if (uiInsertAt != 0 && uiInsertAt != uiNumKeys)
        {
            // between two keys: fit the tangents, one coordinate at a time
            NiBezPosKey* lastKey = &newKeys[uiInsertAt - 1];
            NiPoint3 lastValue = lastKey->GetPos();
            float lastTime = lastKey->GetTime();
            NiPoint3 kLastOut = lastKey->GetOutTan();

            NiPoint3 currentValue = newKey->GetPos();
            float currentTime = newKey->GetTime();
            NiPoint3 kCurrentIn, kCurrentOut;

            NiBezPosKey* nextKey = &newKeys[uiInsertAt + 1];
            NiPoint3 nextValue = nextKey->GetPos();
            float nextTime = nextKey->GetTime();
            NiPoint3 kNextIn = nextKey->GetInTan();

            NiInterpScalar::AdjustBezier(lastValue.x, lastTime, kLastOut.x, nextValue.x, nextTime, kNextIn.x,
                                         currentTime, currentValue.x, kCurrentIn.x, kCurrentOut.x);
            NiInterpScalar::AdjustBezier(lastValue.y, lastTime, kLastOut.y, nextValue.y, nextTime, kNextIn.y,
                                         currentTime, currentValue.y, kCurrentIn.y, kCurrentOut.y);
            NiInterpScalar::AdjustBezier(lastValue.z, lastTime, kLastOut.z, nextValue.z, nextTime, kNextIn.z,
                                         currentTime, currentValue.z, kCurrentIn.z, kCurrentOut.z);

            lastKey->SetOutTan(kLastOut);
            newKey->SetInTan(kCurrentIn);
            newKey->SetOutTan(kCurrentOut);
            nextKey->SetInTan(kNextIn);
        }

        uiNumKeys++;
        delete[] oldKeys;
        pkKeys = newKeys;
        FillDerivedVals(pkKeys, uiNumKeys, sizeof(NiBezPosKey));
        return true;
    }
    else
    {
        return false;
    }
}