// Functions of shared/ai/BGSProcedureStayAway in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "shared/BGSTypedItem.h"
#include "shared/IProcedureTreeExecState.h"

// @f4 0x140027a80  shared/ai/BGSProcedureStayAway.cpp:246
namespace ns_BGSProcedureStayAwayExecState_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);
// BSTArrayBase::InitialReserve  // src: PC_PDB_2019 (bound name)
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);
// A BSTArray on the heap with room reserved for some items.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct ReservedArray {
    explicit ReservedArray(uint32_t reserve)
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        BSTArrayBase_InitialReserve(&base, functor, reserve, sizeof(T));
    }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A request for a path.  src: PC_PDB_2019 (class name)
class BSPathingRequest;
// A counted pointer to an object with its own count.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(0) {}
    ~BSTSmartPointer();
    T* pointer;
};

// The state of a stay-away procedure: the distances to keep and the references to avoid.  src: PC_PDB_2019 (class
// name, field names)
class BGSProcedureStayAwayExecState : public BGSTypedItem<BGSProcedureStayAwayExecState, IProcedureTreeExecState> {
public:
    // src: PC_PDB_2019 (bound name)
    BGSProcedureStayAwayExecState();
    virtual ~BGSProcedureStayAwayExecState();
    BSTSmartPointer<BSPathingRequest> spRequest;
    float fStayAwayDist;
    float fDestinationRadius;
    float fAvoidNodeRadius;
    // Handles (BSPointerHandle<TESObjectREFR>) of the references to avoid.  src: PC_PDB_2019 (field name)
    ReservedArray<uint32_t> AvoidRefsA;
    bool bQuiet;
    bool bFaceTarget;
};

BGSProcedureStayAwayExecState::BGSProcedureStayAwayExecState()
    : fStayAwayDist(512.0f), fDestinationRadius(256.0f), fAvoidNodeRadius(256.0f), AvoidRefsA(4), bQuiet(false),
      bFaceTarget(false)
{
}
}   // namespace ns_BGSProcedureStayAwayExecState_ctor

// @f4 0x140027b20  shared/ai/BGSProcedureStayAway.cpp:251
namespace ns_BGSProcedureStayAwayExecState_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

template <class T>
class BSTArray
{
public:
    ~BSTArray()
    {
        Clear();
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    void Clear()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSIntrusiveRefCounted
{
public:
    virtual ~BSIntrusiveRefCounted();

    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    volatile long uiRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pTemp = pObject;
        if (pTemp)
        {
            if (pTemp->DecRef() == 0)
                delete pTemp;
        }
    }

    T* pObject;
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState() {}
};

struct ObjectRefHandle;

class BGSProcedureStayAwayExecState : public BGSTypedItem<BGSProcedureStayAwayExecState, IProcedureTreeExecState>
{
public:
    virtual ~BGSProcedureStayAwayExecState();

    BSTSmartPointer<BSPathingRequest> spRequest;
    float fStayAwayDist;
    float fDestinationRadius;
    float fAvoidNodeRadius;
    BSTArray<ObjectRefHandle> AvoidRefsA;
    bool bQuiet;
    bool bFaceTarget;
};

// src: PC_PDB_2019 0x140027b20
BGSProcedureStayAwayExecState::~BGSProcedureStayAwayExecState()
{
    AvoidRefsA.Clear();
}
}   // namespace ns_BGSProcedureStayAwayExecState_dtor

// @f4 0x1400298d0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSProcedureStayAway_IProcedure_Create {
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

struct ParameterArray
{
    ParameterArray() { bPointerMode = false; }

    UnkArray ParametersA;
    bool bPointerMode;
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

    ParameterArray unk08;
    uint32_t uiFlags;
    uint64_t pFlagOverrides;
};

class BGSProcedureStayAway : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureStayAway();
};

BGSProcedureBase* BSTDerivedCreator_BGSProcedureStayAway_IProcedure_Create()
{
    return new BGSProcedureStayAway();
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureStayAway_IProcedure_Create
