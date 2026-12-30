#include "f4_common.h"

// src: PC_PDB_2019 0x14039b8f0
// Shared/TESForms/World/TESImageSpaceModifier.cpp

class NiColorA
{
public:
    NiColorA() {}
    NiColorA(float ar, float ag, float ab, float aa) : r(ar), g(ag), b(ab), a(aa) {}

    bool operator==(const NiColorA& akOther) const
    {
        return r == akOther.r && g == akOther.g && b == akOther.b && a == akOther.a;
    }

    float r;    // 0x00
    float g;    // 0x04
    float b;    // 0x08
    float a;    // 0x0c
};

class NiColorKey
{
public:
    NiColorKey() : m_fTime(-1.0f), m_kColor(0.0f, 0.0f, 0.0f, 0.0f) {}
    ~NiColorKey() {}

    float m_fTime;      // 0x00
    NiColorA m_kColor;  // 0x04
};

class NiAnimationKey
{
public:
    enum KeyType
    {
        COLOR_KEY = 1
    };
};

class NiObject
{
public:
    virtual void _vf0();

    unsigned int m_uiRefCount;  // 0x08
    unsigned int m_uiUnk0C;     // 0x0c

protected:
    NiObject();
};

class NiColorData : public NiObject
{
public:
    NiColorData()
    {
        m_uiNumKeys = 0;
        m_pkKeys = 0;
        m_uiNumKeysAllocated = 0;
        m_bAnimatable = false;
    }

    void ReplaceAnim(NiColorKey* apKeys, unsigned int auiNumKeys, NiAnimationKey::KeyType aeType);

    unsigned int m_uiNumKeys;           // 0x10
    NiColorKey* m_pkKeys;               // 0x18
    unsigned int m_uiNumKeysAllocated;  // 0x20
    bool m_bAnimatable;                 // 0x24
};

class NiKeyBasedInterpolator
{
public:
    virtual void _vf0();

    unsigned long long m_unk08;     // 0x08
    unsigned long long m_unk10;     // 0x10
};

class NiColorInterpolator : public NiKeyBasedInterpolator
{
public:
    NiColorInterpolator(NiColorData* apData);

    NiColorA m_kColorValue;         // 0x18
    NiColorData* m_pColorData;      // 0x28
    unsigned int m_uiLastIdx;       // 0x30
};

class TESFile
{
public:
    bool GetChunkData(void* apData, unsigned int auiSize);
};

namespace MemoryManager
{
class AutoScrapBuffer
{
public:
    AutoScrapBuffer(unsigned long long auiSize, unsigned long long auiAlign);
    ~AutoScrapBuffer();

    void* pBuffer;      // 0x00
};
} // namespace MemoryManager

extern "C"
{
    void MemoryManager_UpdateInitState(char* cbuffer, unsigned int* fence);
    void* MemoryManager_Allocate(char* cbuffer, unsigned long long size, unsigned int align, bool unk);
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
}

inline void* operator new(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
}

inline void* operator new[](size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
}

NiColorInterpolator* LoadChunkColor(TESFile* apFile, unsigned int& auiSize, bool banimatable, const NiColorA& aDefault)
{
    MemoryManager::AutoScrapBuffer scrap(auiSize * sizeof(NiColorKey), 8);
    apFile->GetChunkData(scrap.pBuffer, auiSize * sizeof(NiColorKey));

    if (banimatable)
    {
        if (auiSize == 2)
        {
            NiColorKey* pkLoaded = (NiColorKey*)scrap.pBuffer;
            if (aDefault == pkLoaded[0].m_kColor && aDefault == pkLoaded[1].m_kColor)
                auiSize = 0;
        }
    }
    else
    {
        auiSize = 1;
    }

    NiColorInterpolator* pkResult = 0;
    if (auiSize)
    {
        NiColorKey* pkKeys = new NiColorKey[auiSize];
        memcpy_s(pkKeys, auiSize * sizeof(NiColorKey), scrap.pBuffer, auiSize * sizeof(NiColorKey));

        NiColorData* pkData = new NiColorData();
        pkData->ReplaceAnim(pkKeys, auiSize, NiAnimationKey::COLOR_KEY);

        pkResult = new NiColorInterpolator(pkData);
    }

    return pkResult;
}
