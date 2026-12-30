// Functions of gamebryo/corelibs/nianimation/BSBlendTreadTransfInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <new>
#include "types/NiCloningProcess.h"

// @f4 0x141c2b610  gamebryo/corelibs/nianimation/BSBlendTreadTransfInterpolator.cpp:40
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
class NiBlendInterpolator : public NiObject {
protected:
    // NiBlendInterpolator::NiBlendInterpolator  // src: PC_PDB_2019 0x141c2aaa0
    NiBlendInterpolator();
    uint8_t pad010[0x38];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class BSBlendTreadTransfInterpolator : public NiBlendInterpolator {
public:
    BSBlendTreadTransfInterpolator() : fCurrLerp(0.0f) {}
    static NiObject* CreateObject();

    float fCurrLerp;  // src: reasoned (+0x48)
    uint32_t unk04c;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c2b610
NiObject* BSBlendTreadTransfInterpolator::CreateObject()
{
    MemoryContextScope context(0x74);
    void* memory = GetMemoryManager().Allocate(sizeof(BSBlendTreadTransfInterpolator), 0, false);
    if (memory) {
        return new (memory) BSBlendTreadTransfInterpolator;
    }
    return 0;
}

// @f4 0x141c2b6c0  gamebryo/corelibs/nianimation/BSBlendTreadTransfInterpolator.cpp:93
namespace ns_BSBlendTreadTransfInterpolator_CreateClone {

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

class NiBlendInterpolator : public NiObject {
protected:
    NiBlendInterpolator();
public:
    void CopyMembers(NiBlendInterpolator* clone, NiCloningProcess& process);
    unsigned char baseState[72-sizeof(NiObject)];
};
class BSBlendTreadTransfInterpolator : public NiBlendInterpolator {
public:
    BSBlendTreadTransfInterpolator() { fCurrLerp = 0.0f; }
    virtual ~BSBlendTreadTransfInterpolator();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    static void* operator new(size_t n) { return MemoryManager::GetSingleton()->Allocate(n,0,false); }
    float fCurrLerp;
};
static_assert(sizeof(BSBlendTreadTransfInterpolator) == 80, "class layout");
// src: PC_PDB_2019 0x141c2b6c0
NiObject* BSBlendTreadTransfInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    MemoryContext context(116);
    BSBlendTreadTransfInterpolator* clone = new BSBlendTreadTransfInterpolator;
    CopyMembers(clone,kCloning);
    clone->fCurrLerp = fCurrLerp;
    return clone;
}

}   // namespace ns_BSBlendTreadTransfInterpolator_CreateClone
