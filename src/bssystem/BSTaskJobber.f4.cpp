// Functions of bssystem/BSTaskJobber in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "types/BSTaskJobber.h"
#include "types/MemoryManager.h"

// @f4 0x141b60c80  bssystem/BSTaskJobber.cpp:81

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;

uint64_t BSJobs_JobList_ctor(uint8_t *, uint8_t *, uint8_t, uint32_t, uint32_t, uint32_t, bool, uint8_t *, bool);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x141b60c80
bool BSTaskJobber::Initialize(BSFixedString const & arName0, BSFixedString const & arName1, unsigned char aPrioritiy, unsigned int aNumThreads, bool abFavorSecondaryIfAvailable)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&arName0;
    uint8_t * a2 = (uint8_t *)&arName1;
    uint8_t *v2;
    uint64_t v3;
    uint64_t v4;
    bool v6;

    v6 = MemoryManager_Instance_uiinitFence != 2;
    MemoryContextScope ctx0(4);
    if (v6) {
        MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    v2 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(8, 0, false)));
    v4 = 0;
    v3 = v4;
    *(uint64_t *)(self + 8) = (v2 != (uint8_t *)0x0 ? BSJobs_JobList_ctor(v2,a1,aPrioritiy,aNumThreads,*(uint32_t *)(self + 0x38),0,false,(uint8_t *)0x0 ,abFavorSecondaryIfAvailable) : v3);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    v2 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(8, 0, false)));
    *(uint64_t *)(self + 0x10) = (v2 != (uint8_t *)0x0 ? BSJobs_JobList_ctor(v2,a2,aPrioritiy,aNumThreads,*(uint32_t *)(self + 0x38),0,false,(uint8_t *)0x0 ,abFavorSecondaryIfAvailable) : v4);
    return true;
}
