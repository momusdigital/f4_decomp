// Functions of bspathfinding/MovementMessageWarpToMultiple in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"

// @f4 0x142536580  bssystem/bstcreatefactory.h:110
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// A message to a moving actor.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class MovementMessage {
public:
    MovementMessage() : type(0) {}
    virtual ~MovementMessage();

    uint32_t type;
};

// Tells a moving actor to warp along several points.  src: RTTI (vtable name); layout src: reasoned
class MovementMessageWarpToMultiple : public MovementMessage {
public:
    MovementMessageWarpToMultiple()
    {
    }
    ~MovementMessageWarpToMultiple();

    BSTArray points;
};

// Allocates and constructs a new MovementMessageWarpToMultiple.  src: modding community (Buffout 4 PDB)
template <>
MovementMessage* BSTDerivedCreator<MovementMessageWarpToMultiple, MovementMessage>::Create()
{
    void* memory = GetMemoryManager().Allocate(0x28, 0, false);  // sizeof(MovementMessageWarpToMultiple)
    return memory ? new (memory) MovementMessageWarpToMultiple : 0;
}
