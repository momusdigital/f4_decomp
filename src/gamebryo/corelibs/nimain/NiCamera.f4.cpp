// Functions of gamebryo/corelibs/nimain/NiCamera in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "MemoryManager.h"

// @f4 0x141babb70  gamebryo/corelibs/nimain/NiCamera.cpp:859
namespace ns_NiCamera_CreateClone {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


enum MEM_CONTEXT : int
{
    kCamera = 0x3b
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiCloningProcess;

class NiCamera : public NiObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 16, true);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, true);
    }

    __declspec(nothrow) NiCamera();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(NiCamera* clone, NiCloningProcess& kCloning);

private:
    char cameraData[0x190];
};

// src: PC_PDB_2019 0x141babb70
NiObject* NiCamera::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kCamera);
    NiCamera* clone = new NiCamera;
    CopyMembers(clone, kCloning);
    return clone;
}
}   // namespace ns_NiCamera_CreateClone

// @f4 0x141bac360  gamebryo/corelibs/nimain/NiCamera.cpp:880
namespace ns_NiCamera_CreateObject {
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
class NiCamera : public NiObject {
public:
    // NiCamera::NiCamera  // src: modding community (Buffout 4 PDB)
    NiCamera* NiCamera_ctor();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* NiCamera::CreateObject()
{
    MemoryContextScope context(59);
    void* memory = GetMemoryManager().Allocate(0x1A0, 0x10, true);  // sizeof(NiCamera)
    if (memory) {
        return static_cast<NiCamera*>(memory)->NiCamera_ctor();
    }
    return 0;
}
}   // namespace ns_NiCamera_CreateObject
