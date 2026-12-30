// Functions of gamebryo/corelibs/nimain/NiParticleMeshes in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141bd41f0  gamebryo/corelibs/nimain/NiParticleMeshes.cpp:140
namespace ns_NiParticleMeshes_CreateObject {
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
// src: RTTI
class NiParticles : public NiObject {
protected:
    // NiParticles::NiParticles  // src: PC_PDB_2019 0x141bb7200
    NiParticles();
    uint8_t pad010[0x160];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class NiParticleMeshes : public NiParticles {
public:
    NiParticleMeshes() : m_bUpdateControllers(1) { m_fTime = 0.0f; }
    static NiObject* CreateObject();

    float m_fTime;  // src: reasoned (+0x170)
    uint8_t m_bUpdateControllers;  // src: reasoned (+0x174)
    uint8_t unk175;  // src: reasoned (not set by the constructor)
    uint8_t unk176;  // src: reasoned (not set by the constructor)
    uint8_t unk177;  // src: reasoned (not set by the constructor)
    uint64_t unk178;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141bd41f0
NiObject* NiParticleMeshes::CreateObject()
{
    MemoryContextScope context(0x3B);
    void* memory = GetMemoryManager().Allocate(sizeof(NiParticleMeshes), 0x10, true);
    if (memory) {
        return new (memory) NiParticleMeshes;
    }
    return 0;
}
}   // namespace ns_NiParticleMeshes_CreateObject
