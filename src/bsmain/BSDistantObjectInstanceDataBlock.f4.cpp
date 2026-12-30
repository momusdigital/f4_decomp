// Functions of bsmain/BSDistantObjectInstanceDataBlock in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// @f4 0x141d02700  bsmain/BSDistantObjectInstanceDataBlock.cpp:27
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

extern volatile long NiRefObject_ms_uiObjects;

// A reference-counted object.  src: modding community (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }

    volatile long refCount;
};

// src: RTTI
class BSDistantObjectInstanceDataBlock : public NiRefObject {
public:
    virtual ~BSDistantObjectInstanceDataBlock();

    void* instances;
    void* transforms;
};

BSDistantObjectInstanceDataBlock::~BSDistantObjectInstanceDataBlock() {
    void* oldInstances = instances;
    GetMemoryManager().Deallocate(oldInstances, false);
    void* oldTransforms = transforms;
    GetMemoryManager().Deallocate(oldTransforms, false);
}

// @f4 0x141d02c40  bsmain/BSDistantObjectInstanceDataBlock.cpp:85
namespace ns_BSDistantObjectInstanceDataBlock_CreateObject {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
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

// The base of Gamebryo's streamable objects: a vtable and a reference count.  src: RTTI
class NiObject {
public:
    virtual ~NiObject();
protected:
    // NiObject::NiObject  // src: PC_PDB_2019 0x141b94ee0
    NiObject();
    uint32_t refCount;
};

// src: RTTI
class BSDistantObjectInstanceDataBlock : public NiObject {
public:
    BSDistantObjectInstanceDataBlock() : pData(0), pIDs(0), field020(0) {}
    static NiObject* CreateObject();

    void* pData;  // src: reasoned (+0x10)
    void* pIDs;  // src: reasoned (+0x18)
    void* field020;  // src: reasoned (+0x20)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141d02c40
NiObject* BSDistantObjectInstanceDataBlock::CreateObject()
{
    MemoryContextScope context(0x3B);
    void* memory = GetMemoryManager().Allocate(sizeof(BSDistantObjectInstanceDataBlock), 0, false);
    if (memory) {
        return new (memory) BSDistantObjectInstanceDataBlock;
    }
    return 0;
}
}   // namespace ns_BSDistantObjectInstanceDataBlock_CreateObject
