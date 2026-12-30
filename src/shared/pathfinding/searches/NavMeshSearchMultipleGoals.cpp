// Functions of shared/pathfinding/searches/NavMeshSearchMultipleGoals in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>

// @f4 0x14078cd80  shared/pathfinding/searches/NavMeshSearchMultipleGoals.cpp:21
// Stand-in for the search base class; its constructor is BSNavmeshSearch_ctor.
class NavMeshSearchBase_BSNavmeshSearch_ctor
{
public:
    NavMeshSearchBase_BSNavmeshSearch_ctor() throw();
    virtual ~NavMeshSearchBase_BSNavmeshSearch_ctor();

    char pad08[0x1b8 - 8];
};

// Stand-in for an embedded member; its constructor is BSTArrayBase_ctor.
class GoalSet_BSTArrayBase_ctor
{
public:
    GoalSet_BSTArrayBase_ctor() throw();

    void* data;
};

// src: RTTI (class name)
class ScrapHeap;
class NavMeshSearchMultipleGoals : public NavMeshSearchBase_BSNavmeshSearch_ctor
{
public:
    NavMeshSearchMultipleGoals() throw();

    ScrapHeap* GoalNodeKeys_pScrapHeap;                 // 0x1b8
    void* GoalNodeKeys_pBuffer;                 // 0x1c0
    uint32_t GoalNodeKeys_uiAllocSize;              // 0x1c8
    GoalSet_BSTArrayBase_ctor goals;    // 0x1d0
    int32_t iFirstGoalNodeFound;               // 0x1d8
};

NavMeshSearchMultipleGoals::NavMeshSearchMultipleGoals() throw()
    : GoalNodeKeys_pScrapHeap(0), GoalNodeKeys_pBuffer(0), GoalNodeKeys_uiAllocSize(0)
{
    iFirstGoalNodeFound = -1;
}

// @f4 0x14078d2d0  shared/pathfinding/searches/NavMeshSearchMultipleGoals.cpp:97
// The lookup key.  src: reasoned name
struct Key {
    uint8_t m_pad000[0x40];
    uint64_t m_uField40;   // +0x40
};

// The search state.  src: RTTI (NavMeshSearchMultipleGoals)
struct Self {
    uint8_t m_pad000[0x1c0];
    uint32_t* m_pField1c0;   // +0x1c0
    uint8_t m_pad1c8[8];
    uint32_t m_uField1d0;    // +0x1d0
    uint8_t m_pad1d4[4];
    uint32_t m_uField1d8;    // +0x1d8
};

// Finds the key in the id array and records its index.  src: reasoned name
bool NavMeshSearchMultipleGoals_IsGoalNode(Self* self, Key* apNode)
{
    bool found = false;

    for (uint32_t i = 0; i < self->m_uField1d0; i++)
    {
        if (found)
            break;

        if (apNode->m_uField40 == self->m_pField1c0[i])
        {
            self->m_uField1d8 = i;
            found = true;
        }
    }

    return found;
}

// @f4 0x14078d320
extern "C" {
extern const void* const NavMeshSearchMultipleGoals_vftable[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void __fastcall BSScrapArrayAllocator_Deallocate(void* alloc);
void __fastcall BSTArrayBase_dtor(void* base);
void __fastcall BSNavmeshSearch_dtor(void* self);
void __fastcall MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void __fastcall MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
}

struct ScrapArr {
    void* allocator;
    void* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;

    __forceinline ~ScrapArr() {
        if (data) {
            BSScrapArrayAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(&size);
    }
};

struct LocalNavMeshSearchMultipleGoals {
    const void* vftable;
    uint8_t pad08[0x1b0];
    ScrapArr arr;

    void* ScalarDtor(uint32_t flags);
};

// Destroys NavMeshSearchMultipleGoals array and optionally deallocates the instance.
// src: PC_PDB_2019 0x14078d320
void* LocalNavMeshSearchMultipleGoals::ScalarDtor(uint32_t flags) {
    vftable = NavMeshSearchMultipleGoals_vftable;
    arr.~ScrapArr();
    BSNavmeshSearch_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
