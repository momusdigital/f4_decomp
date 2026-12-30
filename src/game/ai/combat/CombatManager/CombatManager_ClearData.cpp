#include "f4_common.h"

class CombatManager;
class MemoryManager;
class CombatManager {
public:
    void ClearData();
};
class MemoryManager {
    friend class ::CombatManager;
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_CombatThreatMap;
extern uint64_t BSTSingletonSDMBase_pinstanceS_CombatDebugManager;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint64_t BSTSingletonSDMBase_pinstanceS_CombatDialogueManager;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_CombatPositionMap;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_CombatCoverMap;
extern int64_t BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_CombatTargetMap;
void CombatPositionMap_dtor(uint8_t *);
void CombatBlackboard_dtor(uint8_t *);
void CombatCoverMap_dtor(uint8_t *);
void CombatGroup_dtor(uint8_t *);
void BSTScatterTableBase_dtor_CombatMagicEffectData(uint8_t *);
void BSTScatterTableBase_dtor_int64(uint8_t *);
void BSTScatterTableKernel_NoOpFunctor_int64(uint8_t *, int64_t *);
void CombatTargetMap_dtor(uint8_t *);
void CombatThreatMap_dtor(uint8_t *);
void CombatPathManager_dtor(uint8_t *);

// src: PC_PDB_2019 0x1410843d0
void CombatManager::ClearData()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *this_00;
    int64_t v1;
    uint8_t *v2;
    uint8_t *this_01;
    uint16_t index2;
    int v5;
    uint32_t index;
    uint32_t *v7;
    uint32_t home_8 [2];

    for (index = 0; index < *(uint16_t *)(self + 0x1a); index++) {
        this_00 = (*(uint8_t ***)(self + 0x10))[index];
        if (this_00 != (uint8_t *)0x0) {
            CombatGroup_dtor(this_00);
            if (MemoryManager_Instance_uiinitFence != 2) {
                ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            ((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(this_00), false);
        }
    }
    for (index2 = 0; index2 < *(uint16_t *)(self + 0x1a); index2++) {
        (*(uint64_t **)(self + 0x10))[index2] = 0;
    }
    *(uint32_t *)(self + 0x1a) = 0;
    if (BSTSingletonSDMBase_pinstanceS_CombatCoverMap != (uint8_t *)0x0) {
        CombatCoverMap_dtor(BSTSingletonSDMBase_pinstanceS_CombatCoverMap);
        BSTSingletonSDMBase_pinstanceS_CombatCoverMap = (uint8_t *)0x0;
    }
    if (BSTSingletonSDMBase_pinstanceS_CombatThreatMap != (uint8_t *)0x0) {
        CombatThreatMap_dtor(BSTSingletonSDMBase_pinstanceS_CombatThreatMap);
        BSTSingletonSDMBase_pinstanceS_CombatThreatMap = (uint8_t *)0x0;
    }
    if (BSTSingletonSDMBase_pinstanceS_CombatTargetMap != (uint8_t *)0x0) {
        CombatTargetMap_dtor(BSTSingletonSDMBase_pinstanceS_CombatTargetMap);
        BSTSingletonSDMBase_pinstanceS_CombatTargetMap = (uint8_t *)0x0;
    }
    if (BSTSingletonSDMBase_pinstanceS_CombatPositionMap != (uint8_t *)0x0) {
        CombatPositionMap_dtor(BSTSingletonSDMBase_pinstanceS_CombatPositionMap);
        BSTSingletonSDMBase_pinstanceS_CombatPositionMap = (uint8_t *)0x0;
    }
    BSTSingletonSDMBase_pinstanceS_CombatDialogueManager = 0;
    if (BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager != 0) {
        BSTScatterTableBase_dtor_CombatMagicEffectData ((uint8_t *)(BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager + 0x10));
        BSTSingletonSDMBase_pinstanceS_CombatMagicEffectDataManager = 0;
    }
    BSTSingletonSDMBase_pinstanceS_CombatDebugManager = 0;
    if (BSTSingletonSDMBase_pinstanceS_CombatPathManager != (uint8_t *)0x0) {
        CombatPathManager_dtor(BSTSingletonSDMBase_pinstanceS_CombatPathManager);
        BSTSingletonSDMBase_pinstanceS_CombatPathManager = (uint8_t *)0x0;
    }
    v1 = *(int64_t *)(self + 0x20);
    v7 = *(uint32_t **)(v1 + 0x28);
    if (v7 != (uint32_t *)0x0) {
        v5 = *(int *)(v1 + 0xc);
        while (v5 != 0) {
            v5 = v5 + -1;
            if (*(int64_t *)(v7 + 4) != 0) {
                home_8[0] = *v7;
                BSTScatterTableKernel_NoOpFunctor_int64((uint8_t *)home_8, (int64_t *)(v7 + 2));
                *(uint64_t *)(v7 + 4) = 0;
            }
            v7 = v7 + 6;
        }
    }
    else {
        *(uint32_t *)(v1 + 0xc) = 0;
    }
    *(uint32_t *)(v1 + 0x10) = *(uint32_t *)(v1 + 0xc);
    *(uint32_t *)(v1 + 0x14) = *(uint32_t *)(v1 + 0xc);
    v2 = *(uint8_t **)(self + 0x20);
    if (v2 != (uint8_t *)0x0) {
        BSTScatterTableBase_dtor_int64 ((uint8_t *)((int64_t)v2 + 8));
        if (MemoryManager_Instance_uiinitFence != 2) {
            ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        ((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(v2), false);
    }
    this_01 = *(uint8_t **)(self + 0x28);
    *(uint64_t *)(self + 0x20) = 0;
    if (this_01 != (uint8_t *)0x0) {
        CombatBlackboard_dtor(this_01);
        if (MemoryManager_Instance_uiinitFence != 2) {
            ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        ((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(this_01), false);
    }
    *(uint64_t *)(self + 0x28) = 0;
    return;
}
