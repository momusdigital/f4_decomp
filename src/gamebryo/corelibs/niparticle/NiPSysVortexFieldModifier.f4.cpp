// Functions of gamebryo/corelibs/niparticle/NiPSysVortexFieldModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141c7bd40  gamebryo/corelibs/niparticle/NiPSysVortexFieldModifier.cpp:238
// The thread's current memory context.
extern __declspec(thread) uint32_t etMemContextS;

// MemoryManager::GetSingleton's storage and its initialization fence.
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(uint64_t auiSize, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
    }

    float x;
    float y;
    float z;
};

// NiPoint3::UNIT_X
extern const NiPoint3 NiPoint3_ZERO;

class NiMemObject
{
public:
    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);
};

class NiRefObject : public NiMemObject
{
public:
    virtual ~NiRefObject();

    uint32_t m_uiRefCount;
};

class NiObject : public NiRefObject
{
};

class NiPSysFieldModifier : public NiObject
{
protected:
    NiPSysFieldModifier();

    char pad10[0x40];
};

class NiPSysVortexFieldModifier : public NiPSysFieldModifier
{
public:
    static NiObject* CreateObject();

protected:
    NiPSysVortexFieldModifier() : m_kDirection(NiPoint3_ZERO) {}

    NiPoint3 m_kDirection;
};

// Sets the thread's memory context for its lifetime.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

// src: PC_PDB_2019 0x141c7bd40
NiObject* NiPSysVortexFieldModifier::CreateObject()
{
    MemoryContextScope kContext(0x3e);
    return new NiPSysVortexFieldModifier;
}
