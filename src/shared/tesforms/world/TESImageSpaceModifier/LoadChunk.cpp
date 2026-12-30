#include "MemoryManager.h"
#include "NiRefObject.h"
#include <new>

// src: PC_PDB_2019 0x1400030d0
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140042ee0
inline void* operator new[](size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x14039b6f0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts of the stand-in types)

// src: PDB 1.10.155 (class, GetChunkData and its parameters, the size, 0x3c0)
class TESFile
{
public:
    bool GetChunkData(void* apData, unsigned int auiMaxSize);

    uint8_t unknown000[0x3c0];
};

// src: PDB 1.10.155 (class, the constructors, member, KeyType with its enumerators)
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

    NiAnimationKey(float afTime);
    NiAnimationKey() : m_fTime(-1.0f) {}
    ~NiAnimationKey() {}

    float m_fTime;
};

// src: PDB 1.10.155 (base, member)
class NiFloatKey : public NiAnimationKey
{
public:
    float GetValue() const { return m_fValue; }

    float m_fValue;
};

// src: PDB 1.10.155 (base, the constructor, the virtual destructor)
class NiObject : public NiRefObject
{
protected:
    NiObject();

public:
    virtual ~NiObject();
};

class NiFloatKey;

// src: PDB 1.10.155 (base, members, the constructor, the virtual destructor, ReplaceAnim and its parameters)
class NiFloatData : public NiObject
{
public:
    NiFloatData() : m_uiNumKeys(0), m_pkKeys(0), m_eType(NiAnimationKey::NOINTERP), m_ucKeySize(0) {}
    virtual ~NiFloatData();

    void ReplaceAnim(NiFloatKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);

    unsigned int m_uiNumKeys;
    NiFloatKey* m_pkKeys;
    NiAnimationKey::KeyType m_eType;
    unsigned char m_ucKeySize;
};

// src: PDB 1.10.155 (base, members, the constructor and its parameter)
class NiFloatInterpolator : public NiObject
{
public:
    NiFloatInterpolator(NiFloatData* pkFloatData);

    uint8_t unknown010[0x8];
    float m_fFloatValue;
    uint8_t unknown01c[0x4];
    NiFloatData* m_spFloatData;
    unsigned int m_uiLastIdx;
};

NiFloatInterpolator* LoadChunk(TESFile* apFile, unsigned int& auiSize, bool banimatable, float afDefault)
{
    MemoryManager::AutoScrapBuffer scrap(auiSize * sizeof(NiFloatKey), 8);
    apFile->GetChunkData(scrap.pPtr, auiSize * sizeof(NiFloatKey));

    if (banimatable)
    {
        if (auiSize == 2)
        {
            NiFloatKey* pkKeys = static_cast<NiFloatKey*>(scrap.pPtr);
            if (pkKeys[0].GetValue() == afDefault && pkKeys[1].GetValue() == afDefault)
                auiSize = 0;
        }
    }
    else
    {
        auiSize = 1;
    }

    NiFloatInterpolator* pkInterpolator = 0; // Q14: holds the result, declared after the guard for the bytes (the PDB lists no such local); 496 B as written, 501 B declared before the guard, 504 B without the local

    if (auiSize)
    {
        NiFloatKey* pkKeys = new NiFloatKey[auiSize];
        memcpy_s(pkKeys, auiSize * sizeof(NiFloatKey), scrap.pPtr, auiSize * sizeof(NiFloatKey));

        NiFloatData* pkData = new NiFloatData;
        pkData->ReplaceAnim(pkKeys, auiSize, NiAnimationKey::LINKEY);

        pkInterpolator = new NiFloatInterpolator(pkData);
    }

    return pkInterpolator;
}
