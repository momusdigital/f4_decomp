// Functions of gamebryo/corelibs/nianimation/NiFloatInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "types/NiCloningProcess.h"
#include "types/NiFloatData.h"

// @f4 0x141c1dad0  gamebryo/corelibs/nianimation/NiFloatInterpolator.cpp:226
namespace ns_NiFloatInterpolator_CreateClone {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern const float NiInterpolator_INVALID_FLOAT;
extern "C" long _InterlockedIncrement(volatile long* addend);
extern "C" long _InterlockedDecrement(volatile long* addend);


enum MEM_CONTEXT : int
{
    kFloatInterpolator = 0x74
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



class NiKeyBasedInterpolator : public NiObject
{
protected:
    __declspec(nothrow) NiKeyBasedInterpolator();

private:
    unsigned char m_padding[24 - 16];
};


// The clone call passes three arguments to this entry point.
extern "C" void NiKeyBasedInterpolator_CopyMembers(NiKeyBasedInterpolator* source, NiKeyBasedInterpolator* clone,
    NiCloningProcess& kCloning);

class NiFloatInterpolator : public NiKeyBasedInterpolator
{
public:
    __forceinline __declspec(nothrow) NiFloatInterpolator()
        : m_fFloatValue(NiInterpolator_INVALID_FLOAT), m_spFloatData(), m_uiLastIdx(0)
    {
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

private:
    float m_fFloatValue;
    NiPointer<NiFloatData> m_spFloatData;
    unsigned int m_uiLastIdx;
};

static_assert(sizeof(NiFloatInterpolator) == 48, "layout");

// src: PC_PDB_2019 0x141c1dad0
NiObject* NiFloatInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kFloatInterpolator);
    NiFloatInterpolator* clone = new NiFloatInterpolator;
    NiKeyBasedInterpolator_CopyMembers(this, clone, kCloning);
    clone->m_fFloatValue = m_fFloatValue;
    clone->m_spFloatData = m_spFloatData;
    clone->m_uiLastIdx = m_uiLastIdx;
    return clone;
}
}   // namespace ns_NiFloatInterpolator_CreateClone
