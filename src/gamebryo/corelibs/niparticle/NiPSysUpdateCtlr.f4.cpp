// Functions of gamebryo/corelibs/niparticle/NiPSysUpdateCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <intrin.h>
#include <new>
#include "types/NiCloningProcess.h"

// @f4 0x141c67540  gamebryo/corelibs/niparticle/NiPSysUpdateCtlr.cpp:109
namespace ns_NiPSysUpdateCtlr_CreateClone {
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned int alignment, bool alignmentRequired);

    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
protected:
    static void UpdateInitState(char*, unsigned int*);
};


extern __declspec(thread) unsigned int etMemContextS;
class MemoryContext {
public:
    explicit MemoryContext(unsigned int current) : previous(etMemContextS) { etMemContextS = current; }
    ~MemoryContext() { etMemContextS = previous; }
private:
    unsigned int previous;
};

class NiTimeController : public NiObject {
public:
    NiTimeController();
public:
    void CopyMembers(NiTimeController* clone, NiCloningProcess& process);
    unsigned char beforeTime[12];
    float lowKeyTime, highKeyTime;
    unsigned char rest[36];
};
class NiPSysUpdateCtlr : public NiTimeController {
public:
    NiPSysUpdateCtlr() { lowKeyTime = 0.0f; highKeyTime = 0.0f; }
    virtual ~NiPSysUpdateCtlr();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    static void* operator new(size_t n) { return MemoryManager::GetSingleton()->Allocate(n,0,false); }

};
static_assert(sizeof(NiPSysUpdateCtlr) == 72, "class layout");
// src: PC_PDB_2019 0x141c67540
NiObject* NiPSysUpdateCtlr::CreateClone(NiCloningProcess& kCloning)
{
    MemoryContext context(62);
    NiPSysUpdateCtlr* clone = new NiPSysUpdateCtlr;
    CopyMembers(clone,kCloning);
    return clone;
}
}   // namespace ns_NiPSysUpdateCtlr_CreateClone

// @f4 0x141c67670  gamebryo/corelibs/niparticle/NiPSysUpdateCtlr.cpp:121
namespace ns_NiPSysUpdateCtlr_CreateObject {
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
class NiTimeController : public NiObject {
public:
    // NiTimeController::NiTimeController  // src: PC_PDB_2019 0x141ba68d0
    NiTimeController();
    uint8_t pad010[0x8];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class NiPSysUpdateCtlr : public NiTimeController {
public:
    NiPSysUpdateCtlr() : m_fLoKeyTime(0), m_fHiKeyTime(0.0f) {}
    static NiObject* CreateObject();

    uint32_t m_fPhase;  // src: reasoned (not set by the constructor)
    uint32_t m_fLoKeyTime;  // src: reasoned (+0x1c)
    float m_fHiKeyTime;  // src: reasoned (+0x20)
    uint32_t m_fStartTime;  // src: reasoned (not set by the constructor)
    uint64_t unk028;  // src: reasoned (not set by the constructor)
    uint64_t unk030;  // src: reasoned (not set by the constructor)
    uint64_t m_pkTarget;  // src: reasoned (not set by the constructor)
    uint64_t m_spNext_m_pObject;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c67670
NiObject* NiPSysUpdateCtlr::CreateObject()
{
    MemoryContextScope context(0x3E);
    void* memory = GetMemoryManager().MemoryManager_Allocate(sizeof(NiPSysUpdateCtlr), 0, false);
    if (memory) {
        return new (memory) NiPSysUpdateCtlr;
    }
    return 0;
}
}   // namespace ns_NiPSysUpdateCtlr_CreateObject
