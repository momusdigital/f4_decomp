#include "f4_common.h"

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool aAligned);
    void Deallocate(void* apMemory, bool aAligned);

protected:
    static void __cdecl UpdateInitState(char* apBuffer, unsigned int* apFence);
};

inline void* operator new[](size_t aSize)
{
    return MemoryManager::GetSingleton().Allocate(aSize, 0, false);
}

inline void operator delete[](void* apMemory)
{
    MemoryManager::GetSingleton().Deallocate(apMemory, false);
}

class NiColorA
{
public:
    NiColorA() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}

    float r;
    float g;
    float b;
    float a;
};

class NiAnimationKey
{
public:
    enum KeyType
    {
        NOINTERP,
        LINKEY,
        BEZKEY,
        TCBKEY,
        EULERKEY,
        STEPKEY,
        NUMKEYTYPES
    };

    NiAnimationKey() : m_fTime(-1.0f) {}
    ~NiAnimationKey() {}

    void SetTime(float fTime) { m_fTime = fTime; }

    static bool __cdecl OkayToInsert(float fTime, const NiAnimationKey* pkKeys, unsigned int uiNumKeys, unsigned int& uiInsertAt,
                                     unsigned char ucKeySize);

    float m_fTime;
};

class NiColorKey : public NiAnimationKey
{
public:
    void SetColor(const NiColorA& kColor) { m_Color = kColor; }

protected:
    static NiColorA __cdecl GenInterpDefault(float fTime, NiColorKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
                                             unsigned char ucKeySize);

    NiColorA m_Color;
};

class NiLinColorKey : public NiColorKey
{
protected:
    static bool __cdecl Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys);
};

// src: PC_PDB_2019 0x141c4e740
bool NiLinColorKey::Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys)
{
    NiLinColorKey* pkOldKeys = static_cast<NiLinColorKey*>(pkKeys);
    unsigned int uiInsertAt;
    if (NiAnimationKey::OkayToInsert(fTime, pkOldKeys, uiNumKeys, uiInsertAt, sizeof(NiLinColorKey)))
    {
        NiLinColorKey* pkNewKeys = new NiLinColorKey[uiNumKeys + 1];

        unsigned int uiDestSize = (uiNumKeys + 1) * sizeof(NiLinColorKey);
        memcpy_s(pkNewKeys, uiDestSize, pkOldKeys, uiInsertAt * sizeof(NiLinColorKey));
        if (uiNumKeys > uiInsertAt)
        {
            uiDestSize = (uiNumKeys - uiInsertAt) * sizeof(NiLinColorKey);
            memcpy_s(&pkNewKeys[uiInsertAt + 1], uiDestSize, &pkOldKeys[uiInsertAt], uiDestSize);
        }

        NiColorA kColor = NiColorKey::GenInterpDefault(fTime, pkOldKeys, LINKEY, uiNumKeys, sizeof(NiLinColorKey));
        NiLinColorKey& kNewKey = pkNewKeys[uiInsertAt];
        kNewKey.SetTime(fTime);
        kNewKey.SetColor(kColor);
        uiNumKeys++;

        delete[] pkOldKeys;
        pkKeys = pkNewKeys;
        return true;
    }
    return false;
}