// Functions of gamebryo/corelibs/nimain/NiFloatExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <new>
#include <stddef.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include "types/NiCloningProcess.h"

// @f4 0x141bd1270  gamebryo/corelibs/nimain/NiFloatExtraData.cpp:25
namespace ns_NiFloatExtraData_CreateClone {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


enum MEM_CONTEXT : int
{
    kExtraData = 0x3c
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


class NiExtraData : public NiObject
{
public:
    __declspec(nothrow) NiExtraData();
    void CopyMembers(NiExtraData* clone, NiCloningProcess& kCloning);

private:
    char extraData[8];
};

class NiFloatExtraData : public NiExtraData
{
public:
    NiFloatExtraData() : m_fValue(0.0f) {}
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    float m_fValue;
};

// src: PC_PDB_2019 0x141bd1270
NiObject* NiFloatExtraData::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kExtraData);
    NiFloatExtraData* clone = new NiFloatExtraData;
    CopyMembers(clone, kCloning);
    clone->m_fValue = m_fValue;
    return clone;
}
}   // namespace ns_NiFloatExtraData_CreateClone

// @f4 0x141bd1460  gamebryo/corelibs/nimain/NiFloatExtraData.cpp:39
namespace ns_NiFloatExtraData_CreateObject {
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


// src: RTTI
class NiExtraData : public NiObject {
public:
    // NiExtraData::NiExtraData  // src: PC_PDB_2019 0x141b965e0
    NiExtraData();
    uint8_t pad010[0x8];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class NiFloatExtraData : public NiExtraData {
public:
    NiFloatExtraData() : m_fValue(0.0f) {}
    static NiObject* CreateObject();

    float m_fValue;  // src: reasoned (+0x18)
    uint32_t unk01c;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141bd1460
NiObject* NiFloatExtraData::CreateObject()
{
    MemoryContextScope context(0x3C);
    void* memory = GetMemoryManager().MemoryManager_Allocate(sizeof(NiFloatExtraData), 0, false);
    if (memory) {
        return new (memory) NiFloatExtraData;
    }
    return 0;
}
}   // namespace ns_NiFloatExtraData_CreateObject
