#include "f4_common.h"

class MemoryManager;
namespace BSMTAManager { void InitSDM(); }
class MemoryManager {
    friend void ::BSMTAManager::InitSDM();
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint64_t BSMTAManager_pJobList;
extern uint8_t JobListNameC_BSMTAManager;
extern uint8_t BSMTAManager_RegisterObjectTasksA;
extern uint32_t BSMTAManager_RegisterObjectTasksA_iAllocSize;
extern uint8_t BSMTAManager_RegisterObjectTasksA_iSize;
extern uint8_t BSMTAManager_CalculateBoneMatricesTasksA;
extern uint32_t BSMTAManager_CalculateBoneMatricesTasksA_iAllocSize;
extern uint8_t BSMTAManager_CalculateBoneMatricesTasksA_iSize;
extern __declspec(thread) uint32_t etMemContextS;

bool BSTArrayBase_SetAllocSize(uint8_t *, uint8_t *, uint32_t, uint32_t, uint32_t);
uint64_t BSJobs_JobList_ctor(uint8_t *, uint8_t *, uint8_t, uint32_t, uint32_t, uint32_t, bool, uint8_t *, bool);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x142860640
void BSMTAManager::InitSDM()
{
    uint8_t *self;
    bool v3;
    struct { uint8_t **f0; uint64_t *f1; } m_s18;

    v3 = MemoryManager_Instance_uiinitFence != 2;
    MemoryContextScope ctx0(0x1e);
    if (v3) {
        ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    self = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(8, 0, false)));
    if (self != (uint8_t *)0x0) {
        BSMTAManager_pJobList = BSJobs_JobList_ctor(self,(uint8_t *)&JobListNameC_BSMTAManager,'\x01',3,3,1,false,(uint8_t *)0x0,false);
    }
    else {
        BSMTAManager_pJobList = 0;
    }
    m_s18.f0 = (uint8_t **)(&BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable);
    m_s18.f1 = (uint64_t *)(&BSMTAManager_RegisterObjectTasksA);
    BSTArrayBase_SetAllocSize((uint8_t *)&BSMTAManager_RegisterObjectTasksA_iSize,(uint8_t *)&m_s18.f0,BSMTAManager_RegisterObjectTasksA_iAllocSize,0x1000, 0x38);
    m_s18.f1 = (uint64_t *)(&BSMTAManager_CalculateBoneMatricesTasksA);
    m_s18.f0 = (uint8_t **)(&BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable);
    BSTArrayBase_SetAllocSize((uint8_t *)&BSMTAManager_CalculateBoneMatricesTasksA_iSize,(uint8_t *)&m_s18.f0,BSMTAManager_CalculateBoneMatricesTasksA_iAllocSize,0x200,8);
    return;
}
