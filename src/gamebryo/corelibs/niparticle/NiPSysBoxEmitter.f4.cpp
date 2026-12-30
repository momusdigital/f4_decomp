// Functions of gamebryo/corelibs/niparticle/NiPSysBoxEmitter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <new>
#include "MemoryManager.h"
#include "NiObject.h"
#include "types/NiCloningProcess.h"

// @f4 0x141c6c990  gamebryo/corelibs/niparticle/NiPSysBoxEmitter.cpp:63
namespace ns_NiPSysBoxEmitter_CreateClone {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


enum MEM_CONTEXT : int { kParticle = 0x3e };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previousContext; }
private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};


class NiPSysVolumeEmitter : public NiObject
{
protected:
    __declspec(nothrow) NiPSysVolumeEmitter();

public:
    void CopyMembers(NiPSysVolumeEmitter* clone, NiCloningProcess& kCloning);

protected:
    char emitterData[104];
};

class NiPSysBoxEmitter : public NiPSysVolumeEmitter
{
public:
    NiPSysBoxEmitter() : m_fEmitterWidth(0.0f), m_fEmitterHeight(0.0f), m_fEmitterDepth(0.0f) {}
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    float m_fEmitterWidth;
    float m_fEmitterHeight;
    float m_fEmitterDepth;
};

// src: PC_PDB_2019 0x141c6c990
NiObject* NiPSysBoxEmitter::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kParticle);
    NiPSysBoxEmitter* clone = new NiPSysBoxEmitter;
    CopyMembers(clone, kCloning);
    clone->m_fEmitterWidth = m_fEmitterWidth;
    clone->m_fEmitterHeight = m_fEmitterHeight;
    clone->m_fEmitterDepth = m_fEmitterDepth;
    return clone;
}
}   // namespace ns_NiPSysBoxEmitter_CreateClone

// @f4 0x141c6cc60  gamebryo/corelibs/niparticle/NiPSysBoxEmitter.cpp:85
namespace ns_NiPSysBoxEmitter_CreateObject {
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


// src: RTTI
class NiPSysVolumeEmitter : public NiObject {
protected:
    // NiPSysVolumeEmitter::NiPSysVolumeEmitter  // src: PC_PDB_2019 0x141c7f930
    NiPSysVolumeEmitter();
    uint8_t pad010[0x68];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class NiPSysBoxEmitter : public NiPSysVolumeEmitter {
public:
    NiPSysBoxEmitter() : m_fEmitterWidth(0), m_fEmitterHeight(0), m_fEmitterDepth(0.0f) {}
    static NiObject* CreateObject();

    uint32_t m_fEmitterWidth;  // src: reasoned (+0x78)
    uint32_t m_fEmitterHeight;  // src: reasoned (+0x7c)
    float m_fEmitterDepth;  // src: reasoned (+0x80)
    uint32_t unk084;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c6cc60
NiObject* NiPSysBoxEmitter::CreateObject()
{
    MemoryContextScope context(0x3E);
    void* memory = GetMemoryManager().Allocate(sizeof(NiPSysBoxEmitter), 0, false);
    if (memory) {
        return new (memory) NiPSysBoxEmitter;
    }
    return 0;
}
}   // namespace ns_NiPSysBoxEmitter_CreateObject
