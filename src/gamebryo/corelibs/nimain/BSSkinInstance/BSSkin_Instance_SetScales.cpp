#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>

void* __cdecl operator new[](size_t auiSize);

// src: PC_PDB_2019 0x141bb3790
class MemoryManager
{
public:
    void Deallocate(void* apMemory, bool abAligned);
    static MemoryManager& GetSingleton();
protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}


class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A& operator=(const NiPoint3A& p) { _mm_store_ps(&x, _mm_load_ps(&p.x)); return *this; }
    float w;
    static void operator delete[](void* p) { MemoryManager::GetSingleton().Deallocate(p, false); }
};

namespace BSSkin {

class Instance
{
public:
    void SetScales(const NiPoint3A* apScaleA, unsigned int auiSize);
    char pad00[0x38];
    unsigned int uiBoneTransCount;   // +0x38 (BoneTransA size)
    char pad3c[0x14];
    NiPoint3A* pScaleA;              // +0x50
};

void Instance::SetScales(const NiPoint3A* apScaleA, unsigned int auiSize)
{
    if (apScaleA)
    {
        if (auiSize == uiBoneTransCount)
        {
            if (!pScaleA)
                pScaleA = new NiPoint3A[uiBoneTransCount];
            for (unsigned int i = 0; i < uiBoneTransCount; ++i)
                pScaleA[i] = apScaleA[i];
        }
    }
    else if (pScaleA)
    {
        delete[] pScaleA;
        pScaleA = 0;
    }
}

}
