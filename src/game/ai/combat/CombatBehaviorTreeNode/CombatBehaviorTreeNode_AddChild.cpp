#include "f4_common.h"
#include "MemoryManager.h"

// The engine's heap.  src: modding community (MemoryManager)
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

inline void* operator new[](size_t size) {
    return GetMemoryManager().Allocate(size, 0, false);
}

struct CombatBehaviorTreeNode;

struct PackageNode {
    uint64_t unk00;
    uint64_t unk08;
    CombatBehaviorTreeNode* group;
};

struct CombatBehaviorTreeNode {
    void CombatBehaviorTreeNode_AddChild(PackageNode* node);

    uint8_t unk00[0x18];
    PackageNode** pChildArray;
    uint32_t uiChildCount;
};

// Starts the group with node as its only member.
void CombatBehaviorTreeNode::CombatBehaviorTreeNode_AddChild(PackageNode* apChild) {
    uint32_t count = 1;
    uiChildCount = count;
    pChildArray = new PackageNode*[count];
    pChildArray[0] = apChild;
    apChild->group = this;
}
