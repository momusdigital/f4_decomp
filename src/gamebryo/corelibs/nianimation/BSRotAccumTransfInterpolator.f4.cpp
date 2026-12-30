// Functions of gamebryo/corelibs/nianimation/BSRotAccumTransfInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stddef.h>
#include <new>
#include "NiPointer.h"
#include "shared/NiQuaternion.h"
#include "types/NiCloningProcess.h"

// @f4 0x141c49400  gamebryo/corelibs/nianimation/BSRotAccumTransfInterpolator.cpp:120
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
// MemoryManager::UpdateInitState (protected static in the game)
void MemoryManager_UpdateInitState(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// Sets the thread's memory context for the allocations made while it is in scope.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};


class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    long m_uiRefCount;
};


class NiObject : public NiRefObject
{
public:
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
};


extern const NiQuaternion NiQuaternion_IDENTITY;   // NiQuaternion::IDENTITY

// the transform data a NiTransformInterpolator starts from (named as in the shared symbol map)
struct NiRefData;

class NiTransformInterpolator : public NiObject
{
public:
    NiTransformInterpolator(NiRefData* apData);
    void CopyMembers(NiTransformInterpolator* apDest, NiCloningProcess& arCloning);
    char cUnk10[0x38];
};

class BSRotAccumTransfInterpolator : public NiTransformInterpolator
{
public:
    BSRotAccumTransfInterpolator() : NiTransformInterpolator(0), m_kRotation(NiQuaternion_IDENTITY) {}
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    void CopyMembers(BSRotAccumTransfInterpolator* apDest, NiCloningProcess& arCloning)
    {
        NiTransformInterpolator::CopyMembers(apDest, arCloning);
        apDest->m_kRotation = m_kRotation;
    }
    NiQuaternion m_kRotation;
};

// src: PC_PDB_2019 0x141c49400
NiObject* BSRotAccumTransfInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    MemoryContextScope kContext(0x74);
    BSRotAccumTransfInterpolator* pkClone = new BSRotAccumTransfInterpolator;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}
