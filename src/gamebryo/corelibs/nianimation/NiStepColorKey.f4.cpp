// Functions of gamebryo/corelibs/nianimation/NiStepColorKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>

// @f4 0x141c50840  gamebryo/corelibs/nianimation/NiStepColorKey.cpp:46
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

class NiColorA
{
public:
    float m_fR; float m_fG; float m_fB; float m_fAlpha;
    NiColorA() : m_fR(0.0f), m_fG(0.0f), m_fB(0.0f), m_fAlpha(0.0f) {}
};

class NiColorKey : public NiAnimationKey
{
public:
    NiColorA m_Color;
    NiColorKey() : NiAnimationKey(), m_Color() {}
};

class NiStepColorKey : public NiColorKey
{
public:
    // no user-provided ctor: implicit default ctor calls base
    static void* operator new[](size_t uiSize)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate(uiSize, 0, false);
    }

protected:
    // src: PC_PDB_2019 0x141c50840
    static NiAnimationKey* CreateArray(unsigned int uiNumKeys);
};

NiAnimationKey* NiStepColorKey::CreateArray(unsigned int uiNumKeys)
{
    return new NiStepColorKey[uiNumKeys];
}
