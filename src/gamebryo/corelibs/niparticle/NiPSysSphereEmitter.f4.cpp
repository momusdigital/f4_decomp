// Functions of gamebryo/corelibs/niparticle/NiPSysSphereEmitter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <new>

// @f4 0x141c79410  gamebryo/corelibs/niparticle/NiPSysSphereEmitter.cpp:71
namespace ns_NiPSysSphereEmitter_CreateClone {
// src: checked FO4 clone template; target RTTI identifies NiPSysSphereEmitter. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
struct Clone;struct Ctor_NiPSysVolumeEmitter_ctor{virtual ~Ctor_NiPSysVolumeEmitter_ctor();void* f8;void* f10;void* f18;void* f20;void* f28;void* f30;void* f38;void* f40;void* f48;void* f50;void* f58;void* f60;void* f68;void* f70;Ctor_NiPSysVolumeEmitter_ctor();void NiPSysVolumeEmitter_CopyMembers(Ctor_NiPSysVolumeEmitter_ctor*,Clone*);};struct NiPSysSphereEmitter:Ctor_NiPSysVolumeEmitter_ctor{float radius;NiPSysSphereEmitter():radius(0){}virtual ~NiPSysSphereEmitter();NiPSysSphereEmitter* CreateClone(Clone&);};NiPSysSphereEmitter* NiPSysSphereEmitter::CreateClone(Clone& kCloning){Tag tag(0x3e);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void* memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(NiPSysSphereEmitter),0,false);NiPSysSphereEmitter* result=memory?new(memory)NiPSysSphereEmitter:0;NiPSysVolumeEmitter_CopyMembers(result,&kCloning);result->radius=radius;return result;}
}   // namespace ns_NiPSysSphereEmitter_CreateClone

// @f4 0x141c79630  gamebryo/corelibs/niparticle/NiPSysSphereEmitter.cpp:91
namespace ns_NiPSysSphereEmitter_CreateObject {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: PC_PDB_2019 0x141b0efd0
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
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
class NiPSysVolumeEmitter : public NiObject {
protected:
    // NiPSysVolumeEmitter::NiPSysVolumeEmitter  // src: PC_PDB_2019 0x141c7f930
    NiPSysVolumeEmitter();
    uint8_t pad010[0x68];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class NiPSysSphereEmitter : public NiPSysVolumeEmitter {
public:
    NiPSysSphereEmitter() : m_fEmitterRadius(0.0f) {}
    static NiObject* CreateObject();

    float m_fEmitterRadius;  // src: reasoned (+0x78)
    uint32_t unk07c;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c79630
NiObject* NiPSysSphereEmitter::CreateObject()
{
    MemoryContextScope context(0x3E);
    void* memory = GetMemoryManager().MemoryManager_Allocate(sizeof(NiPSysSphereEmitter), 0, false);
    if (memory) {
        return new (memory) NiPSysSphereEmitter;
    }
    return 0;
}
}   // namespace ns_NiPSysSphereEmitter_CreateObject
