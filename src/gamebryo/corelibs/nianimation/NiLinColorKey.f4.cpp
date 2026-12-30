// Functions of gamebryo/corelibs/nianimation/NiLinColorKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>

// @f4 0x141c4e620  gamebryo/corelibs/nianimation/NiLinColorKey.cpp:46

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, unsigned int*) throw();

struct NiColorA
{
    float r, g, b, a;
    NiColorA() throw() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}
};

struct NiAnimationKey { float m_fTime; NiAnimationKey() throw() : m_fTime(-1.0f) {} };

class NiLinColorKey : public NiAnimationKey
{
public:
    NiColorA m_kColor;
    NiLinColorKey() throw() {}
    ~NiLinColorKey() throw() {}

    static void* operator new[](size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }

    static NiAnimationKey* CreateArray(unsigned int uiNumKeys) throw();
};

// src: PC_PDB_2019 0x141c4e620
NiAnimationKey* NiLinColorKey::CreateArray(unsigned int uiNumKeys) throw()
{
    return new NiLinColorKey[uiNumKeys];
}
