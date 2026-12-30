// Functions of gamebryo/corelibs/nianimation/NiPoint3Interpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "types/NiCloningProcess.h"
#include "types/NiPosData.h"

// @f4 0x141c428b0  gamebryo/corelibs/nianimation/NiPoint3Interpolator.cpp:230
namespace ns_NiPoint3Interpolator_CreateClone {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern float NiInterpolator_INVALID_POINT3;
extern float NiInterpolator_INVALID_POINT3_y;
extern float NiInterpolator_INVALID_POINT3_z;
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

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    bool DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        return count != 0;
    }

private:
    volatile long m_uiRefCount;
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


template <class T>
class NiPointer
{
public:
    NiPointer() {}
    NiPointer(T* ptr) : m_ptr(ptr) {}

    void AssignFrom(const NiPointer& other)
    {
        T* old = m_ptr;
        T* fresh = other.m_ptr;
        if (old != fresh)
        {
            if (fresh)
                fresh->IncRefCount();
            m_ptr = fresh;
            if (old && !old->DecRefCount())
                old->DeleteThis();
        }
    }

private:
    T* m_ptr;
};

class NiKeyBasedInterpolator : public NiObject
{
protected:
    __declspec(nothrow) NiKeyBasedInterpolator();

private:
    unsigned char m_padding[24 - 16];
};


class NiPosData : public NiObject
{
};

// The clone call passes three arguments to this entry point.
extern "C" void NiKeyBasedInterpolator_CopyMembers(NiKeyBasedInterpolator* source, NiKeyBasedInterpolator* clone,
    NiCloningProcess& kCloning);

class NiPoint3Interpolator : public NiKeyBasedInterpolator
{
public:
    __forceinline __declspec(nothrow) NiPoint3Interpolator() : NiKeyBasedInterpolator()
    {
        m_kPoint3Value.x = NiInterpolator_INVALID_POINT3;
        m_kPoint3Value.y = NiInterpolator_INVALID_POINT3_y;
        m_kPoint3Value.z = NiInterpolator_INVALID_POINT3_z;
        m_spPoint3Data = nullptr;
        (&m_uiLastIdx)[0] = 0;
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

private:
    NiPoint3 m_kPoint3Value;
    NiPointer<NiPosData> m_spPoint3Data;
    unsigned int m_uiLastIdx;
};

static_assert(sizeof(NiPoint3Interpolator) == 56, "layout");

// src: PC_PDB_2019 0x141c428b0
NiObject* NiPoint3Interpolator::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kAnimationController);
    NiPoint3Interpolator* clone = new NiPoint3Interpolator;
    NiKeyBasedInterpolator_CopyMembers(this, clone, kCloning);
    clone->m_kPoint3Value = m_kPoint3Value;
    clone->m_spPoint3Data.AssignFrom(m_spPoint3Data);
    clone->m_uiLastIdx = m_uiLastIdx;
    return clone;
}
}   // namespace ns_NiPoint3Interpolator_CreateClone

// @f4 0x141c43170  gamebryo/corelibs/nianimation/NiPoint3Interpolator.cpp:179
namespace ns_NiPoint3Interpolator_GetSequenceInterpolator {
// src: PC_PDB_2019 0x141c43170 (function name)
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

// src: PDB 1.10.155 (base, members, SetPoint3Data, GetSequenceInterpolator and its parameters, the local)
class NiPoint3Interpolator : public NiKeyBasedInterpolator
{
public:
    void SetPoint3Data(NiPosData* pkPoint3Data) { m_spPoint3Data = pkPoint3Data; }

    virtual NiInterpolator* GetSequenceInterpolator(float aStartTime, float aEndTime);

private:
    uint8_t unknown018[0x10];
    NiPointer<NiPosData> m_spPoint3Data;
    unsigned int m_uiLastIdx;
};

// A copy of this interpolator for the time range from aStartTime to aEndTime, with its own copy of the position keys in
// that range.
NiInterpolator* NiPoint3Interpolator::GetSequenceInterpolator(float aStartTime, float aEndTime)
{
    NiPoint3Interpolator* sequenceInterpolator =
        static_cast<NiPoint3Interpolator*>(NiInterpolator::GetSequenceInterpolator(aStartTime, aEndTime));
    if (m_spPoint3Data && sequenceInterpolator)
    {
        NiPointer<NiPosData> spnewPoint3Data;
        m_spPoint3Data->GetSequenceData(aStartTime, aEndTime, spnewPoint3Data);
        sequenceInterpolator->SetPoint3Data(spnewPoint3Data);
        sequenceInterpolator->m_uiLastIdx = 0;
    }

    return sequenceInterpolator;
}
}   // namespace ns_NiPoint3Interpolator_GetSequenceInterpolator
