// Functions of shared/ai/BGSProcedureOrbit in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Actor.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "shared/IProcedureTreeExecState.h"
#include "shared/BGSTypedItem.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/ScrapHeap.h"
#include "TESForm.h"

// @f4 0x1406eb2d0  shared/ai/BGSProcedureOrbit.cpp:588
namespace ns_BGSProcedureOrbitExecState_InitLoadGame {
class BSIntrusiveRefCounted
{
public:
    virtual ~BSIntrusiveRefCounted();
    volatile long uiRefCount;  // +08
};

class PathingRequest : public BSIntrusiveRefCounted
{
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RM>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        T* pNew = aRhs.pObject;
        T* pOld = pObject;
        if (pNew != pOld) {
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            pObject = pNew;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* pObject;
};

// Actor::GetCurrentPathingSolution; not bound in the symbol map.
void Actor_GetCurrentPathingRequest(Actor* apActor, BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest);


class BGSLoadFormData
{
public:
    Actor* GetActor();
    void* pUnknown00;
    void* pUnknown08;
    TESForm* pUnknown10;
    void* pUnknown18;
    bool GetSkipPathRestore() const { return ((usFlags >> 5) & 1) != 0; }
    unsigned short usFlags;  // +20, bit 5 skips the path restore
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void Clone(); virtual void RecycleChildren(); virtual void IsInSameSpaceAs(); virtual void GetRefDistanceSqFrom();
    virtual void IsRefAt(); virtual void GetOrientation(); virtual void GetLocationCoord(); virtual void GetParentCell();
    virtual void GetWorldSpace(); virtual void GetOuterBoundRadius(); virtual void GetRadius(); virtual void IsMobile();
    virtual void GetPathingShouldOrientAtEnd(); virtual void GetPreferSoftPathing(); virtual void GetPathingOrientAtEndTolerance(); virtual void GetWorldLocation();
    virtual void IsSpherical(); virtual void GetAsRef(); virtual void IsValid(); virtual void IsAirborne();
    virtual void GetHeight(); virtual void SetRadius(); virtual void QType(); virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer) const;  // slot 26
};



class BGSProcedureOrbitExecState : public BGSTypedItem<BGSProcedureOrbitExecState, IProcedureTreeExecState>
{
public:
    virtual void InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    const IAIWorldLocation* pTargetLocation;                                          // +08
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spPathRequest;  // +10
    bool bInitInFlight;                                                               // +18
    bool bHasPathingRequest;                                                          // +19
};

// src: PC_PDB_2019 0x1406eb2d0
void BGSProcedureOrbitExecState::InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    if (!apLoadGameBuffer->GetSkipPathRestore() && bHasPathingRequest) {
        Actor* pActor = apLoadGameBuffer->GetActor();
        if (pActor) {
            BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> sprequest;
            Actor_GetCurrentPathingRequest(pActor, sprequest);  // Actor::GetCurrentPathingSolution (unbound)
            spPathRequest = sprequest;
        }
    }
    if (pTargetLocation)
        pTargetLocation->InitLoadGame(apLoadGameBuffer);
}
}   // namespace ns_BGSProcedureOrbitExecState_InitLoadGame

// @f4 0x1406ebd00  bssystem/bstcreatefactory.h:110
extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

struct UnkArray
{
    UnkArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct UnkList
{
    UnkList() { unk18 = false; }

    UnkArray unk00;
    bool unk18;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : uiFlags(0), pFlagOverrides(0) {}
    virtual ~BGSProcedureBase();

    UnkList unk08;
    uint32_t uiFlags;
    uint64_t pFlagOverrides;
};

class BGSProcedureOrbit : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureOrbit();
};

BGSProcedureBase* BSTDerivedCreator_BGSProcedureOrbit_IProcedure_Create()
{
    return new BGSProcedureOrbit();
}
