#include "f4_common.h"
#include "MemoryManager.h"

// src: RTTI (the vftable named in the listing)
class CombatBehaviorChargePast;

extern uint32_t MemoryManager_Instance_uiinitFence;   // MemoryManager::FlagsMemoryManager

extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* flags);   // MemoryManager::UpdateInitState
void CombatBehaviorTreeNode_ctor(void* object);

inline void* operator new(size_t, void* where) { return where; }
inline void operator delete(void*, void*) {}

template <class Behavior, class Flag>
class CombatBehaviorTreeNodeObject1
{
public:
    CombatBehaviorTreeNodeObject1() {}
    virtual void Unknown();

    uint8_t unknown[0x20];
    uint8_t flag;
};

template <class Behavior, class Flag>
void CombatBehaviorTreeNodeObject1<Behavior, Flag>::Unknown() {}

CombatBehaviorTreeNodeObject1<CombatBehaviorChargePast, bool>* CombatBehaviorTree_CreateObject_CombatBehaviorChargePast_bool(uint8_t* arData1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    CombatBehaviorTreeNodeObject1<CombatBehaviorChargePast, bool>* node =
        (CombatBehaviorTreeNodeObject1<CombatBehaviorChargePast, bool>*)
            MemoryManager_Instance_cbuffer.Allocate(sizeof(CombatBehaviorTreeNodeObject1<CombatBehaviorChargePast, bool>), 0, false);
    if (node)
    {
        CombatBehaviorTreeNode_ctor(node);
        new (node) CombatBehaviorTreeNodeObject1<CombatBehaviorChargePast, bool>();
        node->flag = *arData1;
        return node;
    }
    return node;
}
