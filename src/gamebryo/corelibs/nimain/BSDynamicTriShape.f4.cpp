// Functions of gamebryo/corelibs/nimain/BSDynamicTriShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"

// @f4 0x141bc31a0  gamebryo/corelibs/nimain/BSDynamicTriShape.cpp:304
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

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects.  src: RTTI
// src: RTTI
class BSDynamicTriShape : public NiObject {
public:
    // BSDynamicTriShape::BSDynamicTriShape  // src: modding community (Buffout 4 PDB)
    BSDynamicTriShape* BSDynamicTriShape_ctor();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* BSDynamicTriShape::CreateObject()
{
    MemoryContextScope context(59);
    void* memory = GetMemoryManager().Allocate(0x1B0, 0x10, true);  // sizeof(BSDynamicTriShape)
    if (memory) {
        return static_cast<BSDynamicTriShape*>(memory)->BSDynamicTriShape_ctor();
    }
    return 0;
}
