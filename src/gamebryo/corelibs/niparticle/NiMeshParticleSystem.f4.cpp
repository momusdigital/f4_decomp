// Functions of gamebryo/corelibs/niparticle/NiMeshParticleSystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <new>

// @f4 0x141c613c0  gamebryo/corelibs/niparticle/NiMeshParticleSystem.cpp:222
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(MemoryManager* manager, uint32_t* state);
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

// The base of Gamebryo's streamable objects: a vtable and a reference count.  src: RTTI
// src: RTTI
class NiParticleSystem : public NiObject {
protected:
    // NiParticleSystem::NiParticleSystem  // src: PC_PDB_2019 0x141c57f20
    NiParticleSystem();
    uint8_t pad010[0x190];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class NiMeshParticleSystem : public NiParticleSystem {
public:
    NiMeshParticleSystem() : m_fTime(0.0f), m_bUpdateControllers(1) {}
    static NiObject* CreateObject();

    float m_fTime;  // src: reasoned (+0x1a0)
    uint8_t m_bUpdateControllers;  // src: reasoned (+0x1a4)
    uint8_t unk1a5;  // src: reasoned (not set by the constructor)
    uint8_t unk1a6;  // src: reasoned (not set by the constructor)
    uint8_t unk1a7;  // src: reasoned (not set by the constructor)
    uint64_t unk1a8;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c613c0
NiObject* NiMeshParticleSystem::CreateObject()
{
    MemoryContextScope context(0x3E);
    void* memory = GetMemoryManager().Allocate(sizeof(NiMeshParticleSystem), 0x10, true);
    if (memory) {
        return new (memory) NiMeshParticleSystem;
    }
    return 0;
}
