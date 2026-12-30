#include "f4_common.h"

extern "C" {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

__int64 MemoryManager_Allocate(__int64, __int64, int, int);  // MemoryManager::Allocate
void MemoryManager_Deallocate(__int64, __int64, int);         // MemoryManager::Deallocate
void MemoryManager_UpdateInitState(__int64, __int64);              // MemoryManager::UpdateInitState
}

inline void* operator new[](size_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState((__int64)MemoryManager_Instance_cbuffer, (__int64)&MemoryManager_Instance_uiinitFence);
    return (void*)MemoryManager_Allocate((__int64)MemoryManager_Instance_cbuffer, count, 0, 0);
}

struct TESQuest;        // src: PDB 1.10.155
struct TESQuestTarget;  // src: PDB 1.10.155

struct BGSQuestObjective  // src: PDB 1.10.155
{
    char strDisplayText[8];
    TESQuest* pOwnerQuest;
    TESQuestTarget** pTargetsA;
    unsigned int uiNumTargets;
    unsigned short usIndex;
    bool bInitialized;
    char cState;
    unsigned int uiFlags;

    void AddTarget(TESQuestTarget* apTarget);  // src: PC_PDB_2019 0x140577550
};

void BGSQuestObjective::AddTarget(TESQuestTarget* apTarget)
{
    if (apTarget == nullptr)
        return;

    TESQuestTarget** newTargets = new TESQuestTarget*[uiNumTargets + 1];

    for (unsigned int i = 0; i < uiNumTargets; ++i)
        newTargets[i] = pTargetsA[i];
    newTargets[uiNumTargets] = apTarget;
    ++uiNumTargets;

    TESQuestTarget** oldTargets = pTargetsA;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState((__int64)MemoryManager_Instance_cbuffer, (__int64)&MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate((__int64)MemoryManager_Instance_cbuffer, (__int64)oldTargets, 0);
    pTargetsA = newTargets;
}
