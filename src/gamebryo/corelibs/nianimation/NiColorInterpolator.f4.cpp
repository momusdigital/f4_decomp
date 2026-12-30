// Functions of gamebryo/corelibs/nianimation/NiColorInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "shared/NiColorA.h"
#include "types/NiCloningProcess.h"
#include "types/NiColorData.h"

// @f4 0x141c1ebe0  gamebryo/corelibs/nianimation/NiColorInterpolator.cpp:226
namespace ns_NiColorInterpolator_CreateClone {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern "C" long _InterlockedIncrement(volatile long* addend);
extern "C" long _InterlockedDecrement(volatile long* addend);


enum MEM_CONTEXT : int
{
    kAnimationController = 0x74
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


extern const NiColorA NiInterpolator_INVALID_COLORA;


// The clone call passes three arguments to this entry point.
extern "C" void NiKeyBasedInterpolator_CopyMembers(NiKeyBasedInterpolator* source, NiKeyBasedInterpolator* clone,
    NiCloningProcess& kCloning);

class NiColorInterpolator : public NiKeyBasedInterpolator
{
public:
    __forceinline __declspec(nothrow) NiColorInterpolator()
        : m_kColorValue(NiInterpolator_INVALID_COLORA), m_spColorData(), m_uiLastIdx(0)
    {
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

private:
    NiColorA m_kColorValue;
    NiPointer<NiColorData> m_spColorData;
    unsigned int m_uiLastIdx;
};

static_assert(sizeof(NiColorInterpolator) == 56, "layout");

// src: PC_PDB_2019 0x141c1ebe0
NiObject* NiColorInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kAnimationController);
    NiColorInterpolator* clone = new NiColorInterpolator;
    NiKeyBasedInterpolator_CopyMembers(this, clone, kCloning);
    clone->m_kColorValue = m_kColorValue;
    clone->m_spColorData = m_spColorData;
    clone->m_uiLastIdx = m_uiLastIdx;
    return clone;
}
}   // namespace ns_NiColorInterpolator_CreateClone

// @f4 0x141c1f530  gamebryo/corelibs/nianimation/NiColorInterpolator.cpp:178
namespace ns_NiColorInterpolator_GetSequenceInterpolator {
// src: PC_PDB_2019 0x141c1f530 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, layouts)




// src: PDB 1.10.155 (members, the virtual destructor, GetSequenceInterpolator and its parameters)
class NiInterpolator
{
public:
    virtual ~NiInterpolator();
    virtual NiInterpolator* GetSequenceInterpolator(float aStartTime, float aEndTime);

protected:
    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (base)
class NiKeyBasedInterpolator : public NiInterpolator
{
};

// src: PDB 1.10.155 (base, members, SetColorData, GetSequenceInterpolator and its parameters, the local)
class NiColorInterpolator : public NiKeyBasedInterpolator
{
public:
    void SetColorData(NiColorData* pkColorData) { m_spColorData = pkColorData; }

    virtual NiInterpolator* GetSequenceInterpolator(float aStartTime, float aEndTime);

private:
    uint8_t unknown018[0x10];
    NiPointer<NiColorData> m_spColorData;
    unsigned int m_uiLastIdx;
};

// A copy of this interpolator for the time range from aStartTime to aEndTime, with its own copy of the colour keys in
// that range.
NiInterpolator* NiColorInterpolator::GetSequenceInterpolator(float aStartTime, float aEndTime)
{
    NiColorInterpolator* sequenceInterpolator =
        static_cast<NiColorInterpolator*>(NiInterpolator::GetSequenceInterpolator(aStartTime, aEndTime));
    if (m_spColorData && sequenceInterpolator)
    {
        NiPointer<NiColorData> spnewColorData;
        m_spColorData->GetSequenceData(aStartTime, aEndTime, spnewColorData);
        sequenceInterpolator->SetColorData(spnewColorData);
        sequenceInterpolator->m_uiLastIdx = 0;
    }

    return sequenceInterpolator;
}
}   // namespace ns_NiColorInterpolator_GetSequenceInterpolator
