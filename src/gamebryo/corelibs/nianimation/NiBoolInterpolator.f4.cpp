// Functions of gamebryo/corelibs/nianimation/NiBoolInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPointer.h"
#include "types/NiCloningProcess.h"
#include "types/NiBoolData.h"

// @f4 0x141c33d60  gamebryo/corelibs/nianimation/NiBoolInterpolator.cpp:230
namespace ns_NiBoolInterpolator_CreateClone {
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for the allocations made while it is in scope.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};



class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
};


class NiInterpolator : public NiObject
{
public:
    float m_fLastTime;
    uint32_t m_uiPad14;
};

class NiKeyBasedInterpolator : public NiInterpolator
{
protected:
    NiKeyBasedInterpolator();
public:
    // NiKeyBasedInterpolator::CopyMembers (folded with LinkObject at this address)
    void NiKeyBasedInterpolator_CopyMembers(NiKeyBasedInterpolator* apDest, NiCloningProcess& arCloning);
};

extern const bool NiInterpolator_INVALID_BOOL;

class NiBoolInterpolator : public NiKeyBasedInterpolator
{
public:
    NiBoolInterpolator() : m_bBoolValue(NiInterpolator_INVALID_BOOL), m_spBoolData(0), m_uiLastIdx(0) {}
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    void CopyMembers(NiBoolInterpolator* apDest, NiCloningProcess& arCloning)
    {
        NiKeyBasedInterpolator_CopyMembers(apDest, arCloning);
        apDest->m_bBoolValue = m_bBoolValue;
        apDest->m_spBoolData = m_spBoolData;
        apDest->m_uiLastIdx = m_uiLastIdx;
    }
    bool m_bBoolValue;
    NiPointer<NiBoolData> m_spBoolData;
    unsigned int m_uiLastIdx;
};

// src: PC_PDB_2019 0x141c33d60
NiObject* NiBoolInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    MemoryContextScope kContext(0x74);
    NiBoolInterpolator* pkClone = new NiBoolInterpolator;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}
}   // namespace ns_NiBoolInterpolator_CreateClone
