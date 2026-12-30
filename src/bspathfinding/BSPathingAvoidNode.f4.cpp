// Functions of bspathfinding/BSPathingAvoidNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x142519a90  bspathfinding/BSPathingAvoidNode.cpp:126
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

struct BSPathingAvoidNodeArray;
void BSTArrayHeapAllocator_ctor(BSPathingAvoidNodeArray* list);
void BSTArrayBase_ctor(void* base);

// A heap-allocated BSTArray with a trailing counter.  src: modding community (BSTArray)
struct BSPathingAvoidNodeArray {
    BSPathingAvoidNodeArray() {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(&iSize);
        m_uiRefCount = 0;
    }

    void* pBuffer;
    uint32_t iAllocSize;
    uint32_t unk0c;
    uint32_t iSize;
    uint32_t unk14;
    uint32_t m_uiRefCount;
    uint32_t unk1c;
};

struct ChildOwner;
void BSTArray_CopyTo_BSPathingAvoidNode(ChildOwner* owner, BSPathingAvoidNodeArray* list);

// Creates a child list and registers it with owner.
BSPathingAvoidNodeArray* BSPathingAvoidNodeArray_Clone(ChildOwner* owner) {
    void* memory = GetMemoryManager().Allocate(sizeof(BSPathingAvoidNodeArray), 0, false);
    BSPathingAvoidNodeArray* list = memory ? new (memory) BSPathingAvoidNodeArray() : 0;
    BSTArray_CopyTo_BSPathingAvoidNode(owner, list);
    return list;
}
