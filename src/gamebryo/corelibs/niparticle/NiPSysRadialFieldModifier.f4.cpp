// Functions of gamebryo/corelibs/niparticle/NiPSysRadialFieldModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <new>
#include "types/NiCloningProcess.h"

// @f4 0x141c770c0  gamebryo/corelibs/niparticle/NiPSysRadialFieldModifier.cpp:211
namespace ns_NiPSysRadialFieldModifier_CreateClone {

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

class NiPSysFieldModifier : public NiObject {
protected:
    NiPSysFieldModifier();
public:
    void CopyMembers(NiPSysFieldModifier* clone, NiCloningProcess& process);
    unsigned char baseState[80-sizeof(NiObject)];
};
class NiPSysRadialFieldModifier : public NiPSysFieldModifier {
public:
    NiPSysRadialFieldModifier() { m_fRadialType = 0.0f; }
    virtual ~NiPSysRadialFieldModifier();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    static void* operator new(size_t n) { return MemoryManager::GetSingleton()->Allocate(n,0,false); }
    float m_fRadialType;
};
static_assert(sizeof(NiPSysRadialFieldModifier) == 88, "class layout");
// src: PC_PDB_2019 0x141c770c0
NiObject* NiPSysRadialFieldModifier::CreateClone(NiCloningProcess& kCloning)
{
    MemoryContext context(62);
    NiPSysRadialFieldModifier* clone = new NiPSysRadialFieldModifier;
    CopyMembers(clone,kCloning);
    return clone;
}

}   // namespace ns_NiPSysRadialFieldModifier_CreateClone

// @f4 0x141c77280  gamebryo/corelibs/niparticle/NiPSysRadialFieldModifier.cpp:247
namespace ns_NiPSysRadialFieldModifier_CreateObject {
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
class NiPSysFieldModifier : public NiObject {
protected:
    // NiPSysFieldModifier::NiPSysFieldModifier  // src: PC_PDB_2019 0x141c80760
    NiPSysFieldModifier();
    uint8_t pad010[0x40];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class NiPSysRadialFieldModifier : public NiPSysFieldModifier {
public:
    NiPSysRadialFieldModifier() : m_fRadialType(0.0f) {}
    static NiObject* CreateObject();

    float m_fRadialType;  // src: reasoned (+0x50)
    uint32_t unk054;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c77280
NiObject* NiPSysRadialFieldModifier::CreateObject()
{
    MemoryContextScope context(0x3E);
    void* memory = GetMemoryManager().MemoryManager_Allocate(sizeof(NiPSysRadialFieldModifier), 0, false);
    if (memory) {
        return new (memory) NiPSysRadialFieldModifier;
    }
    return 0;
}
}   // namespace ns_NiPSysRadialFieldModifier_CreateObject
