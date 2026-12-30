// Functions of gamebryo/corelibs/nianimation/NiBlendFloatInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x141c250d0  gamebryo/corelibs/nianimation/NiBlendFloatInterpolator.cpp:141
namespace ns_NiBlendFloatInterpolator_CreateClone {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern float NiInterpolator_INVALID_FLOAT;


enum MEM_CONTEXT : int
{
    kBlendInterpolator = 0x74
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

    static void operator delete(void* memory);
};

class NiCloningProcess;

class NiBlendInterpolator : public NiObject
{
public:
    void CopyMembers(NiBlendInterpolator* clone, NiCloningProcess& kCloning);

protected:
    __declspec(nothrow) NiBlendInterpolator();

    unsigned char m_padding[72 - 16];
};

class NiBlendFloatInterpolator : public NiBlendInterpolator
{
public:
    NiBlendFloatInterpolator() : m_fFloatValue(NiInterpolator_INVALID_FLOAT) {}

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

private:
    float m_fFloatValue;
    unsigned char m_padding[4];
};

static_assert(sizeof(NiBlendFloatInterpolator) == 80, "layout");

// src: PC_PDB_2019 0x141c250d0
NiObject* NiBlendFloatInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kBlendInterpolator);
    NiBlendFloatInterpolator* clone = new NiBlendFloatInterpolator;
    NiBlendInterpolator::CopyMembers(clone, kCloning);
    clone->m_fFloatValue = m_fFloatValue;
    return clone;
}
}   // namespace ns_NiBlendFloatInterpolator_CreateClone

// @f4 0x141c252f0  gamebryo/corelibs/nianimation/NiBlendFloatInterpolator.cpp:155
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) int32_t etMemContextS;
extern float NiInterpolator_INVALID_FLOAT;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

class NiObject
{
public:
    virtual ~NiObject();
};

class NiBlendInterpolator : public NiObject
{
protected:
    NiBlendInterpolator();
    uint64_t blendState[8];
};

class NiBlendFloatInterpolator : public NiBlendInterpolator
{
public:
    static NiObject* CreateObject();
    virtual ~NiBlendFloatInterpolator();

private:
    NiBlendFloatInterpolator() : value(NiInterpolator_INVALID_FLOAT) {}
    float value;
};

// Preserve the allocation context across construction.
struct AllocationScope
{
    int32_t previous;
    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

// src: RTTI and factory signature
NiObject* NiBlendFloatInterpolator::CreateObject()
{
    AllocationScope scope;
    scope.Enter(0x74);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiBlendFloatInterpolator), 0, false);
    NiObject* result = memory ? new (memory) NiBlendFloatInterpolator : 0;
    scope.Leave();
    return result;
}
