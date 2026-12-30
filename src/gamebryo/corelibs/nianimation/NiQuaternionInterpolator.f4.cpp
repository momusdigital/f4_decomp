// Functions of gamebryo/corelibs/nianimation/NiQuaternionInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "shared/NiQuaternion.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "types/NiCloningProcess.h"
#include "types/NiRotData.h"

// @f4 0x141c433a0  gamebryo/corelibs/nianimation/NiQuaternionInterpolator.cpp:234
namespace ns_NiQuaternionInterpolator_CreateClone {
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

extern const NiQuaternion NiInterpolator_INVALID_QUATERNION;


// The clone call passes three arguments to this entry point.
extern "C" void NiKeyBasedInterpolator_CopyMembers(NiKeyBasedInterpolator* source, NiKeyBasedInterpolator* clone,
    NiCloningProcess& kCloning);

class NiQuaternionInterpolator : public NiKeyBasedInterpolator
{
public:
    __forceinline __declspec(nothrow) NiQuaternionInterpolator()
        : m_kQuaternionValue(NiInterpolator_INVALID_QUATERNION), m_spQuaternionData(), m_uiLastIdx(0)
    {
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

private:
    NiQuaternion m_kQuaternionValue;
    NiPointer<NiRotData> m_spQuaternionData;
    unsigned int m_uiLastIdx;
};

static_assert(sizeof(NiQuaternionInterpolator) == 56, "layout");

// src: PC_PDB_2019 0x141c433a0
NiObject* NiQuaternionInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kAnimationController);
    NiQuaternionInterpolator* clone = new NiQuaternionInterpolator;
    NiKeyBasedInterpolator_CopyMembers(this, clone, kCloning);
    clone->m_kQuaternionValue = m_kQuaternionValue;
    clone->m_spQuaternionData = m_spQuaternionData;
    clone->m_uiLastIdx = m_uiLastIdx;
    return clone;
}
}   // namespace ns_NiQuaternionInterpolator_CreateClone

// @f4 0x141c43cf0  gamebryo/corelibs/nianimation/NiQuaternionInterpolator.cpp:183
namespace ns_NiQuaternionInterpolator_GetSequenceInterpolator {
// src: PC_PDB_2019 0x141c43cf0 (function name)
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

// src: PDB 1.10.155 (base, members, SetQuaternionData, GetSequenceInterpolator and its parameters, the local)
class NiQuaternionInterpolator : public NiKeyBasedInterpolator
{
public:
    void SetQuaternionData(NiRotData* pkQuaternionData) { m_spQuaternionData = pkQuaternionData; }

    virtual NiInterpolator* GetSequenceInterpolator(float aStartTime, float aEndTime);

private:
    uint8_t unknown018[0x10];
    NiPointer<NiRotData> m_spQuaternionData;
    unsigned int m_uiLastIdx;
};

// A copy of this interpolator for the time range from aStartTime to aEndTime, with its own copy of the rotation keys in
// that range.
NiInterpolator* NiQuaternionInterpolator::GetSequenceInterpolator(float aStartTime, float aEndTime)
{
    NiQuaternionInterpolator* sequenceInterpolator =
        static_cast<NiQuaternionInterpolator*>(NiInterpolator::GetSequenceInterpolator(aStartTime, aEndTime));
    if (m_spQuaternionData)
    {
        NiPointer<NiRotData> spnewQuaternionData;
        m_spQuaternionData->GetSequenceData(aStartTime, aEndTime, spnewQuaternionData);
        sequenceInterpolator->SetQuaternionData(spnewQuaternionData);
        sequenceInterpolator->m_uiLastIdx = 0;
    }

    return sequenceInterpolator;
}
}   // namespace ns_NiQuaternionInterpolator_GetSequenceInterpolator
