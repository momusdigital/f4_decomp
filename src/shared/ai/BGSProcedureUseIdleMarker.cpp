// Functions of shared/ai/BGSProcedureUseIdleMarker in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include "TESForm.h"
#include "BSScrapArray.h"
#include <math.h>
#include "shared/ArrayCount.h"
#include "shared/AutoRegisterFactory.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/EntryManager.h"
#include "shared/FactoryBase.h"
#include "shared/Form.h"
#include "shared/IPackageData.h"
#include "shared/IProcedure.h"
#include "shared/IProcedureTreeExecState.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "BSFixedString.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "shared/BSPathingRequest.h"
#include "shared/IAIWorldLocation.h"
#include "TESObjectREFR.h"
#include "BSTArray_inst.h"
#include "shared/BGSPackageDataList.h"
#include "shared/IBSTCreator.h"
#include "BSTSingletonImplicit.h"
#include "BSHandleRefObject.h"
#include "AITimeStamp.h"
#include "shared/BGSProcedureParamInfo.h"
#include "MemoryManager.h"
#include "types/TESPackage.h"
#include "AIProcess.h"
#include "types/CustomActorPackageData.h"
#include "types/IPackageDataAIWorldLocationHandle.h"
#include "shared/HandleManager.h"
#include "types/ScrapHeap.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x140709450  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureUseIdleMarker_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureUseIdleMarker_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureUseIdleMarker_lambda_3917b636_operator_call

// @f4 0x1407094a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureUseIdleMarker_lambda_4b841932_operator_call {
// A record whose top flag bits give its kind.
struct Record {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};



extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

// Passes a record of kind 0x10000000 or 0x20000000 to the dispatcher's sink; always reports success.
bool BGSProcedureUseIdleMarker_lambda_4b841932_operator_call(void* unused, Record** aHandle)
{
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSProcedureUseIdleMarker_lambda_4b841932_operator_call

// @f4 0x1407094f0  shared/ai/BGSProcedureUseIdleMarker.cpp:69
namespace ns_BGSProcedureUseIdleMarker_GetNumParamsExpected {
// src: RTTI .?AVBGSProcedureUseIdleMarker@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureUseIdleMarker {
public:
    virtual uint32_t GetNumParamsExpected();  // vtable slot 17
};

// Returns the constant 1 for this class.
uint32_t BGSProcedureUseIdleMarker::GetNumParamsExpected()
{
    return 1;
}
}   // namespace ns_BGSProcedureUseIdleMarker_GetNumParamsExpected

// @f4 0x140709500  shared/ai/BGSProcedureUseIdleMarker.cpp:84
namespace ns_BGSProcedureUseIdleMarker_InitExecState {
// src: PC_PDB_2019 0x140709500
// virtual void BGSProcedureUseIdleMarker::InitExecState(BGSProcessContext& arContext) const
// (Shared/AI/BGSProcedureUseIdleMarker.cpp): when the execution state holds no valid idle marker yet, asks the
// procedure's target parameter (parameter 0) for it; fails the node when there is no target parameter.

// src: PC_PDB_2019 (BSHandleRefObject, reduced: the handle index lives above bit 11 of the count word)
class BSHandleRefObject
{
public:
    void* vtable;           // 00
    uint32_t uiRefCount;    // 08
};

// src: PC_PDB_2019 (HandleManager entry: in-use bit 26, age bits 21-25, next-free index bits 0-20)
struct HandleEntry
{
    uint32_t uiFlags;               // 00
    BSHandleRefObject* pPointer;    // 08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];     // the reference handle table

// src: PC_PDB_2019 (BSUntypedPointerHandle / ObjectRefHandle)
struct ObjectRefHandle
{
    enum
    {
        INDEX_MASK = 0x1fffff,
        AGE_MASK = 0x3e00000,
        ACTIVE_BIT = 26,
        INDEX_SHIFT = 11
    };

    ObjectRefHandle() : uiHandle(0) {}

    bool IsValid() const
    {
        uint32_t index = uiHandle & INDEX_MASK;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        if ((entry.uiFlags & (1 << ACTIVE_BIT)) && !((uiHandle ^ entry.uiFlags) & AGE_MASK))
            return (entry.pPointer->uiRefCount >> INDEX_SHIFT) == index;
        return false;
    }

    uint32_t uiHandle;
};


// src: PC_PDB_2019 (BGSProcessParams, reduced)
class TESQuest;
struct BGSProcessParams
{
    Actor* pActor;          // 00
    void* pPackageData;     // 08
    TESPackage* pPackage;   // 10
};

// Reasoned: the execution state of a use-idle-marker procedure, holding the marker it uses.
class BGSProcedureUseIdleMarkerExecState : public IProcedureTreeExecState
{
public:
    char unk08[0x18 - 0x08];
    ObjectRefHandle hIdleMarker;    // 18
};

// src: PC_PDB_2019 (BGSProcessContext)
struct BGSProcessContext
{
    void SetNodeFailed();

    BGSProcessParams& rParams;              // 00
    IProcedureTreeExecState& rExecState;    // 08
    bool bNodeDone;                         // 10
    bool bNodeSucceeded;                    // 11
    bool bSuccessCompletesPackage;          // 12
};

// src: PC_PDB_2019 (BGSProcedureBase::ParameterArray::GetParam, bound under this name)
void* PackageDataArray_GetAt(void* apArray, unsigned int auiIndex, void* apPackage);

// Reasoned: the context a target is evaluated in (the acting actor and its package data).
struct AITargetContext
{
    AITargetContext(Actor* apActor, void* apPackageData) : pActor(apActor), pPackageData(apPackageData) {}

    Actor* pActor;          // 00
    void* pPackageData;     // 08
};

// src: PC_PDB_2019 (IAITarget, reduced; IPackageData sits at +8)
class IAITargetBase
{
public:
    virtual ~IAITargetBase();
    virtual void AllocateLocation();
    virtual void GetAsPackageLocation();
    virtual void IsRefAtLocation();
    // Reasoned: the reference the target resolves to in the given context (virtual slot 4).
    virtual ObjectRefHandle GetTargetRef(const AITargetContext& arContext) const;
};

class IAITarget : public IAITargetBase, public IPackageData
{
};

// src: PC_PDB_2019 (BGSProcedureBase, reduced)
class BGSProcedureBase
{
public:
    virtual ~BGSProcedureBase();

    // src: PC_PDB_2019 (BGSProcedureBase::ParameterArray)
    struct ParameterArray
    {
        IPackageData* GetParam(unsigned int auiIndex, BGSProcessParams& arParams) const
        {
            return (IPackageData*)PackageDataArray_GetAt((void*)this, auiIndex, arParams.pPackage);
        }
        IPackageData* GetParam(unsigned int auiIndex, TESPackage* apPackage) const
        {
            return (IPackageData*)PackageDataArray_GetAt((void*)this, auiIndex, apPackage);
        }

        char unk00[0x10];
    };

    template <class T>
    T* GetParam(BGSProcessContext& arContext, unsigned int auiIndex) const
    {
        return static_cast<T*>(Params.GetParam(auiIndex, arContext.rParams.pPackage));
    }

    ParameterArray Params;  // 08
};

// src: PC_PDB_2019 (BGSProcedureUseIdleMarker)
class BGSProcedureUseIdleMarker : public BGSProcedureBase
{
public:
    virtual void InitExecState(BGSProcessContext& arContext) const;
};

void BGSProcedureUseIdleMarker::InitExecState(BGSProcessContext& arContext) const
{
    BGSProcedureUseIdleMarkerExecState& rState = static_cast<BGSProcedureUseIdleMarkerExecState&>(arContext.rExecState);
    if (!rState.hIdleMarker.IsValid()) {
        IAITarget* pTarget = GetParam<IAITarget>(arContext, 0);
        if (pTarget) {
            AITargetContext targContext(arContext.rParams.pActor, arContext.rParams.pPackageData);
            rState.hIdleMarker = pTarget->GetTargetRef(targContext);
        } else {
            arContext.SetNodeFailed();
        }
    }
}
}   // namespace ns_BGSProcedureUseIdleMarker_InitExecState

// @f4 0x1407095d0  shared/ai/BGSProcedureUseIdleMarker.cpp:115
extern "C" void* BGSProcedureBase_ParameterArray_GetParam_2(void* self, uint64_t key, void* arg);
extern "C" void BGSVisitProceduresInitActorLocation_SetInitialTarget(void* self, void* arg);

extern "C" void BGSProcedureUseIdleMarker_InitActorLocation(void* self, void* keyPtr, void* out)
{
    void* vtable = *reinterpret_cast<void**>(keyPtr);
    void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0x10);
    void* result = BGSProcedureBase_ParameterArray_GetParam_2(reinterpret_cast<uint8_t*>(self) + 8, 0, arg);
    if (result != nullptr) {
        void* obj = reinterpret_cast<uint8_t*>(result) - 8;
        if (obj != nullptr) {
            BGSVisitProceduresInitActorLocation_SetInitialTarget(out, obj);
        }
    }
}

// @f4 0x140709620  shared/ai/BGSProcedureUseIdleMarker.cpp:131
namespace ns_BGSProcedureUseIdleMarker_Process {
struct HandleObject
{
    const void* const* vtable;  // 00
    uint32_t handleAndRefCount;  // 08
};

struct HandleEntry
{
    uint32_t state;  // 00
    HandleObject* object;  // 08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// True when the handle's slot is in use, its age bits agree and the slot's object points back at it.
inline bool IsHandleValid(const uint32_t& handle)
{
    uint32_t index = handle & 0x1fffff;
    HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    uint32_t state = entry.state;
    if ((state & 0x4000000) && ((handle ^ state) & 0x3e00000) == 0)
        return (entry.object->handleAndRefCount >> 11) == index;
    return false;
}

struct BGSProcedureUseIdleMarkerExecState
{
    const void* const* vtable;  // 00
    void* unk08;  // 08
    uint32_t unk10;  // 10
    uint32_t hActorRef;  // 14
    uint32_t markerHandle;  // 18
};

struct BGSProcessContext
{
    void* rParams;  // 00
    BGSProcedureUseIdleMarkerExecState* rExecState;  // 08
    bool bNodeDone;  // 10
};

void BGSProcedureUseIdleMarkerExecState_Process(BGSProcedureUseIdleMarkerExecState* state, BGSProcessContext* context);
void BGSProcessContext_SetNodeFailed(BGSProcessContext* context);

class BGSProcedureUseIdleMarker  // src: RTTI
{
public:
    virtual ~BGSProcedureUseIdleMarker();
    virtual void Copy();
    virtual void Compare();
    virtual void Save();
    virtual void Load();
    virtual void InitItem();
    virtual void Validate();
    virtual void ValidateExecState();
    virtual void CreateExecState();
    virtual void BGSProcedureUseIdleMarker_InitExecState(BGSProcessContext* context);
    virtual void InitActorLocation();
    virtual void InitActorAnimPose();
    virtual void Process(BGSProcessContext& context);
};

// Uses the idle marker once its handle is valid (refreshing it once if needed), otherwise marks the procedure failed.
void BGSProcedureUseIdleMarker::Process(BGSProcessContext& arContext)
{
    BGSProcedureUseIdleMarkerExecState* rExecState = arContext.rExecState;
    if (IsHandleValid(rExecState->markerHandle))
    {
        BGSProcedureUseIdleMarkerExecState_Process(rExecState, &arContext);
        return;
    }
    BGSProcedureUseIdleMarker_InitExecState(&arContext);
    if (IsHandleValid(rExecState->markerHandle))
        BGSProcedureUseIdleMarkerExecState_Process(rExecState, &arContext);
    else
        BGSProcessContext_SetNodeFailed(&arContext);
}
}   // namespace ns_BGSProcedureUseIdleMarker_Process

// @f4 0x140709700  shared/ai/BGSProcedureUseIdleMarker.cpp:74
namespace ns_BGSProcedureUseIdleMarker_InitSDM {
class BGSProcedureUseIdleMarker; // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* BSFixedString_ctor_char( BSFixedString* outStr, const char* text );
extern "C" void           BSFixedString_operator_assign_2( BSFixedString* dst, const BSFixedString* src );
extern "C" void           BSFixedString_dtor( BSFixedString* str );
extern "C" void           BSCRC32_GenerateCRC_uint64( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void BSTScatterTableBase_Rehash_IProcedure( ProcedureFactoryTable* table );
extern "C" int  atexit_atonexit( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    BSFixedString_operator_assign_2( this, BSFixedString_ctor_char( &temp, text ) );
    BSFixedString_dtor( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureUseIdleMarker, IProcedure>
    ProcedureUseIdleMarkerCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes;
extern "C" uint64_t      autoRegBGSProcedureUseIdleMarker;
extern "C" uint32_t      S14_BGSProcedureUseIdleMarker;
extern "C" void          atexit_BGSProcedureUseIdleMarker_InitSDM_autoRegBGSProcedureUseIdleMarker();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedureUseIdleMarkerFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes.Assign( "UseIdleMarker" );

    if ( ( S14_BGSProcedureUseIdleMarker & 1 ) == 0 )
    {
        S14_BGSProcedureUseIdleMarker |= 1;
        void* self = new ( &autoRegBGSProcedureUseIdleMarker )
            AutoRegisterFactory<ProcedureUseIdleMarkerCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedureUseIdleMarker )
            AutoRegisterCreator<BGSProcedureUseIdleMarker, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedureUseIdleMarker_InitSDM_autoRegBGSProcedureUseIdleMarker );
    }
}
}   // namespace ns_BGSProcedureUseIdleMarker_InitSDM

// @f4 0x1407098a0  shared/ai/BGSProcedureUseIdleMarker.cpp:607
namespace ns_BGSProcedureUseIdleMarkerExecState_Init {
class BSIntrusiveRefCounted
{
public:
    virtual void DeleteThis(int aiFlags);
    volatile long uiRefCount;
};

template <class T> struct BSTSmartPointer
{
    void reset()
    {
        if (pObject)
        {
            T* pOld = pObject;
            pObject = 0;
            if (_InterlockedDecrement(&pOld->uiRefCount) == 0)
                pOld->DeleteThis(1);
        }
    }
    T* pObject;
};

struct ObjectHandle { uint32_t uiHandle; };

class BGSProcedureUseIdleMarkerExecState
{
public:
    void Init(const ObjectHandle& ahTarget, bool abSkipMovement);

    char pad0[0x10];
    bool bInitialized;
    char pad11[7];
    ObjectHandle hTarget;
    uint32_t pad1c;
    struct MarkerRef
    {
        void* pMarker;
        int32_t iIndex;
        void Clear() { iIndex = -1; pMarker = 0; }
    } kMarker;
    BSTSmartPointer<BSIntrusiveRefCounted> spIdle;
    uint32_t pad38;
    uint32_t uiState;
    bool bSkipMovement;
};

// src: PC_PDB_2019 0x1407098a0
void BGSProcedureUseIdleMarkerExecState::Init(const ObjectHandle& ahTarget, bool abSkipMovement)
{
    bInitialized = true;
    hTarget = ahTarget;
    kMarker.Clear();
    spIdle.reset();
    uiState = 0;
    bSkipMovement = abSkipMovement;
}
}   // namespace ns_BGSProcedureUseIdleMarkerExecState_Init

// @f4 0x140709910  shared/ai/BGSProcedureUseIdleMarker.cpp:639
namespace ns_BGSProcedureUseIdleMarkerExecState_dtor {
uint64_t TESObjectREFR_Events_UnregisterForPickNewIdleEvent(uint64_t);
class PathingRequest {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char BGSProcedureUseIdleMarkerExecState_vftable_BGSTypedItem[];
extern unsigned char BGSProcedureUseIdleMarkerExecState_vftable_BSTEventSink[];
extern unsigned char BSTEventSink_TESPickNewIdleEvent_vftable[];
extern unsigned char IProcedureTreeExecState_vftable[];

uint64_t BGSProcedureUseIdleMarkerExecState_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>((self + 8) - 0x8) = reinterpret_cast<uintptr_t>(BGSProcedureUseIdleMarkerExecState_vftable_BGSTypedItem);
    *reinterpret_cast<uint64_t*>((self + 8)) = reinterpret_cast<uintptr_t>(BGSProcedureUseIdleMarkerExecState_vftable_BSTEventSink);
    TESObjectREFR_Events_UnregisterForPickNewIdleEvent((self + 8));
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x30);
    if (value4 == 0) {
        *reinterpret_cast<uint64_t*>(self + 0x8) = reinterpret_cast<uintptr_t>(BSTEventSink_TESPickNewIdleEvent_vftable);
        *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(IProcedureTreeExecState_vftable);
        return reinterpret_cast<uintptr_t>(IProcedureTreeExecState_vftable);
    }
    const uint32_t atomicValue5 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value4 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue5 != 0) {
        *reinterpret_cast<uint64_t*>(self + 0x8) = reinterpret_cast<uintptr_t>(BSTEventSink_TESPickNewIdleEvent_vftable);
        *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(IProcedureTreeExecState_vftable);
        return reinterpret_cast<uintptr_t>(IProcedureTreeExecState_vftable);
    }
    reinterpret_cast<PathingRequest*>(value4)->Invoke(1);
    *reinterpret_cast<uint64_t*>(self + 0x8) = reinterpret_cast<uintptr_t>(BSTEventSink_TESPickNewIdleEvent_vftable);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(IProcedureTreeExecState_vftable);
    return reinterpret_cast<uintptr_t>(IProcedureTreeExecState_vftable);
}
}   // namespace ns_BGSProcedureUseIdleMarkerExecState_dtor

// @f4 0x140709980  shared/ai/BGSProcedureUseIdleMarker.cpp:166
namespace ns_BGSProcedureUseIdleMarkerExecState_Process {
template <uint32_t Bits, uint32_t Age>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() throw() : handle(0) {}
    uint32_t handle;
};


class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle() throw();
};

class Actor : public TESObjectREFR
{
public:
    char pad00[0x300];
    AIProcess* process;                      // 0x300
};

class BGSProcessParams
{
public:
    Actor* actor;                       // 0x00
};

class BGSProcessContext
{
public:
    BGSProcessParams* params;           // 0x00
};

class BGSProcedureUseIdleMarkerExecState;
int Actor_GetProcessLevel(Actor* actor) throw();
void BGSProcedureUseIdleMarkerExecState_ProcessHigh(BGSProcedureUseIdleMarkerExecState* self, BGSProcessContext& context);   // ProcessHigh
void BGSProcedureUseIdleMarkerExecState_ProcessLow(BGSProcedureUseIdleMarkerExecState* self, BGSProcessContext& context);   // ProcessLow

class BGSProcedureUseIdleMarkerExecState
{
public:
    char pad00[0x14];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActorRef;   // 0x14

    // src: PC_PDB_2019 0x140709980
    void Process(BGSProcessContext& arContext);
};

void BGSProcedureUseIdleMarkerExecState::Process(BGSProcessContext& arContext)
{
    Actor* actor = arContext.params->actor;
    hActorRef = actor->GetHandle();
    if (actor->process)
    {
        switch (Actor_GetProcessLevel(actor))
        {
        case 0:
        case 1:
            BGSProcedureUseIdleMarkerExecState_ProcessHigh(this, arContext);
            break;
        case 2:
        case 3:
            BGSProcedureUseIdleMarkerExecState_ProcessLow(this, arContext);
            break;
        }
    }
}
}   // namespace ns_BGSProcedureUseIdleMarkerExecState_Process

// @f4 0x140709a10  shared/ai/BGSProcedureUseIdleMarker.cpp:621
extern "C" void AIProcess_StopCurrentIdle(void* self, void* obj, uint32_t flags, uint8_t flag);
extern "C" void AIProcess_SetIdleTarget(void* self, uint32_t* value);
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;

extern "C" void BGSProcedureUseIdleMarkerExecState_CleanUp(void* self, void** objPtr)
{
    void* obj = *objPtr;
    void* handle = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x300);
    if (handle != nullptr) {
        AIProcess_StopCurrentIdle(handle, obj, 0, 1);
        uint32_t value = BSUntypedPointerHandle_21_5_hNull;
        handle = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x300);
        AIProcess_SetIdleTarget(handle, &value);
    }
}

// @f4 0x140709a60  shared/ai/BGSProcedureUseIdleMarker.cpp:679
namespace ns_BGSProcedureUseIdleMarkerExecState_RecycleChildren {
// src: RTTI .?AVBGSProcedureUseIdleMarkerExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureUseIdleMarkerExecState {
public:
    virtual void RecycleChildren();  // vtable slot 2
    virtual void InitLoadGame();  // vtable slot 8
};

// Does nothing in this class.
void BGSProcedureUseIdleMarkerExecState::RecycleChildren()
{
}
}   // namespace ns_BGSProcedureUseIdleMarkerExecState_RecycleChildren

// @f4 0x140709a70  shared/ai/BGSProcedureUseIdleMarker.cpp:649
namespace ns_BGSProcedureUseIdleMarkerExecState_ProcessEvent {
struct NiRefObject
{
    virtual void V0();
    virtual void DeleteThis();
    long m_uiRefCount;

    void Release() throw()
    {
        if (!(_InterlockedDecrement(&m_uiRefCount) & 0x3ff))
            DeleteThis();
    }
};

struct Process
{
    char pad00[0xd0];
    float delay;            // 0xd0
};

struct TESObjectREFR
{
    char pad00[0x1a];
    uint8_t cFormType;       // 0x1a
    char pad1b[0x20 - 0x1b];
    NiRefObject handle;     // 0x20
    char pad30[0xe0 - 0x30];
    Process* data_pObjectReference;     // 0xe0
};

struct RefPtr
{
    RefPtr() throw() : ptr(0) {}
    ~RefPtr() throw()
    {
        if (ptr)
            ptr->handle.Release();
    }
    TESObjectREFR* ptr;
};

bool __declspec(noalias) BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t* handle, RefPtr* out) throw();

extern "C" float real_ff7fffff;
extern "C" float AITimer_fTimer;     // current game time
extern "C" float real_bf800000;

struct TESPickNewIdleEvent
{
    TESObjectREFR* spSubject;
};

class IExecState
{
public:
    virtual void V0();
    virtual int ProcessEvent(TESPickNewIdleEvent* ev, void* __formal);
};

// src: PC_PDB_2019 0x140709a70
class BGSProcedureUseIdleMarkerExecState : public IExecState
{
public:
    virtual int ProcessEvent(TESPickNewIdleEvent* ev, void* __formal);

    uint32_t pad08;
    uint32_t markerHandle;      // 0x0c
    uint32_t actorHandle;       // 0x10
    uint32_t pad14;
    uint64_t pending;           // 0x18
    char pad20[0x10];
    float nextTime;             // 0x30
};

int BGSProcedureUseIdleMarkerExecState::ProcessEvent(TESPickNewIdleEvent* arEvt, void* __formal)
{
    RefPtr spactor;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&markerHandle, &spactor);
    TESObjectREFR* markerRef = spactor.ptr;
    if (markerRef)
    {
        if (markerRef == arEvt->spSubject)
        {
            RefPtr sptarget;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&actorHandle, &sptarget);
            float gameTime;
                    if (sptarget.ptr && nextTime > real_ff7fffff && !(nextTime - (gameTime = _mm_cvtss_f32(_mm_load_ss(&AITimer_fTimer))) > 0.0f))
            {
                TESObjectREFR* furniture = markerRef->cFormType == 0x41 ? markerRef : 0;
                if (furniture)
                {
                    float delay = sptarget.ptr->data_pObjectReference ? sptarget.ptr->data_pObjectReference->delay : 0.0f;
                    std::atomic_signal_fence(std::memory_order_seq_cst);
                    nextTime = (delay > 0.0f ? delay : real_bf800000) + gameTime;
                }
            }
            pending = 0;
        }
    }
    return Continue;
}
}   // namespace ns_BGSProcedureUseIdleMarkerExecState_ProcessEvent

// @f4 0x140709b90  shared/ai/BGSProcedureUseIdleMarker.cpp:550
namespace ns_BGSProcedureUseIdleMarkerExecState_SaveGame {

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct ObjectRefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline ObjectRefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    ObjectRefPointer ref;
    ref.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, ref.m_pointer);
    return ref;
}

// src: symbol map (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = value;
                const uint32_t size = m_size + sizeof(T);
                if (size > m_capacity)
                    ExpandBuffer(size);
                *(T*)(m_buffer + m_size) = copy;
                m_size = size;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};



// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer(const BSTSmartPointer& other) : m_pointer(other.m_pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamWrite)
class BSPathingStreamWrite
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void DoWriteNumericID();
    // src: reasoned name (slot 12, writes a pathing request smart pointer)
    virtual void WriteRequest(const BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamSaveGame); constructor and destructor are out of line
struct PathingStreamSaveGame
{
    void PathingStreamSaveGame_ctor(BGSSaveGameBuffer* buffer);                // constructor
    void PathingStreamSaveGame_dtor();                                         // destructor

    BSPathingStreamWrite& Stream() { return *reinterpret_cast<BSPathingStreamWrite*>(this); }

    void* m_vtable;                 // 00
    BGSSaveGameBuffer* m_buffer;    // 08
};




// src: PC_PDB_2019 (AITimeStamp)
struct AITimeStamp
{
    void SaveGame(BGSSaveGameBuffer* buffer) const;

    float m_time;
};

// src: RTTI (TESIdleForm)
class TESIdleForm : public TESForm
{
};

// src: PC_PDB_2019 (BSTEventSink<TESPickNewIdleEvent>)
class TESPickNewIdleEventSink
{
public:
    virtual ~TESPickNewIdleEventSink();
};

// src: PC_PDB_2019 (BGSProcedureUseIdleMarkerExecState)
class BGSProcedureUseIdleMarkerExecState : public IProcedureTreeExecState, public TESPickNewIdleEventSink
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    bool bNewPackage;                                           // 10
    ObjectRefHandle hActorRef;                                  // 14
    ObjectRefHandle hTarget;                                    // 18
    TESIdleForm* pCurrentIdle;                                  // 20
    int32_t iPackageIdleNumber;                                 // 28
    BSTSmartPointer<BSPathingRequest> spPathRequest;            // 30
    AITimeStamp AllowIdleTimer;                                 // 38
    int32_t PathingFailedCounter;                               // 3c
    bool bSkipMovement;                                         // 40
};

// src: PC_PDB_2019 0x140709b90
void BGSProcedureUseIdleMarkerExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*)
{
    apSaveGameBuffer->Write(bNewPackage);
    ObjectRefPointer target = LookupRef(hTarget);
    apSaveGameBuffer->SaveFormID(target.m_pointer, 0);
    if (target.m_pointer)
        target.m_pointer->DecRefHandle();
    apSaveGameBuffer->SaveFormID(pCurrentIdle, 0);
    apSaveGameBuffer->Write(iPackageIdleNumber);
    AllowIdleTimer.SaveGame(apSaveGameBuffer);
    PathingStreamSaveGame stream;
    stream.PathingStreamSaveGame_ctor(apSaveGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest(spPathRequest);
    stream.Stream().WriteRequest(sprequest);
    apSaveGameBuffer->Write(bSkipMovement);
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.PathingStreamSaveGame_dtor();
}
}   // namespace ns_BGSProcedureUseIdleMarkerExecState_SaveGame

// @f4 0x140709d00  shared/ai/BGSProcedureUseIdleMarker.cpp:567
namespace ns_BGSProcedureUseIdleMarkerExecState_LoadGame {
// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};



// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();
    // src: reasoned name (slot 1, the save version being loaded)
    virtual uint8_t GetVersion() const;

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    uint32_t LoadVariableSizedValue();
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
    bool LoadFormID(uint32_t& formID);
    void BGSLoadGameBuffer_LoadStringA_BSFixedString(BSFixedString& string);                     // loads a pooled string
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// stand-in: the base of IPackageDataAIWorldLocationHandle ahead of its IPackageData part
class IPackageDataAIWorldLocationHandleBase
{
public:
    virtual ~IPackageDataAIWorldLocationHandleBase();
};






// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, 16, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.pData, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.pData == key.pData) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a type name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 1a0
};


typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> AIWorldLocationFactory;


// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer() : m_pointer(0) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* pointer = other.m_pointer;
        T* old = m_pointer;
        if (pointer != old) {
            if (pointer)
                _InterlockedIncrement(&pointer->m_refCount);
            m_pointer = pointer;
            if (old && _InterlockedDecrement(&old->m_refCount) == 0)
                delete old;
        }
        return *this;
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (AITimeStamp)
struct AITimeStamp
{
    void LoadGame(BGSLoadGameBuffer* buffer);

    float m_time;
};


// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t formID);

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (TESIdleForm)
class TESIdleForm : public TESForm
{
};

// src: PC_PDB_2019 (BSTEventSink<TESPickNewIdleEvent>)
class TESPickNewIdleEventSink
{
public:
    virtual ~TESPickNewIdleEventSink();
};

// src: PC_PDB_2019 (BGSProcedureUseIdleMarkerExecState)
class BGSProcedureUseIdleMarkerExecState : public IProcedureTreeExecState, public TESPickNewIdleEventSink
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    bool bNewPackage;                                           // 10
    BSPointerHandle<TESObjectREFR> hActorRef;                   // 14
    BSPointerHandle<TESObjectREFR> hTarget;                     // 18
    TESIdleForm* pCurrentIdle;                                  // 20
    int32_t iPackageIdleNumber;                                 // 28
    BSTSmartPointer<BSPathingRequest> spPathRequest;            // 30
    AITimeStamp AllowIdleTimer;                                 // 38
    int32_t PathingFailedCounter;                               // 3c
    bool bSkipMovement;                                         // 40
};

// src: PC_PDB_2019 0x140709d00
void BGSProcedureUseIdleMarkerExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*)
{
    apLoadGameBuffer->LoadDataEndian(&bNewPackage, sizeof(bNewPackage), sizeof(bNewPackage));
    apLoadGameBuffer->LoadFormID(hTarget);
    uint32_t formID = 0;
    apLoadGameBuffer->LoadFormID(formID);
    pCurrentIdle = dynamic_cast<TESIdleForm*>(TESForm::GetFormByNumericID(formID));
    apLoadGameBuffer->LoadDataEndian(&iPackageIdleNumber, sizeof(iPackageIdleNumber), sizeof(iPackageIdleNumber));
    AllowIdleTimer.LoadGame(apLoadGameBuffer);
    PathingStreamLoadGame stream;
    stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest;
    stream.Stream().ReadRequest(sprequest);
    spPathRequest = sprequest;
    apLoadGameBuffer->LoadDataEndian(&bSkipMovement, sizeof(bSkipMovement), sizeof(bSkipMovement));
    PathingFailedCounter = 0;
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.PathingStreamLoadGame_dtor();
}
}   // namespace ns_BGSProcedureUseIdleMarkerExecState_LoadGame

// @f4 0x140709e40  shared/ai/BGSProcedureUseIdleMarker.cpp:587
namespace ns_BGSProcedureUseIdleMarkerExecState_InitLoadGame {
// src: RTTI .?AVBGSProcedureUseIdleMarkerExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureUseIdleMarkerExecState {
public:
    virtual void RecycleChildren();  // vtable slot 2
    virtual void InitLoadGame();  // vtable slot 8
};

// Does nothing in this class.
void BGSProcedureUseIdleMarkerExecState::InitLoadGame()
{
}
}   // namespace ns_BGSProcedureUseIdleMarkerExecState_InitLoadGame

// @f4 0x140709e50  shared/ai/BGSProcedureUseIdleMarker.cpp:198
namespace ns_BGSProcedureUseIdleMarkerExecState_ProcessHigh {
class Actor;
class TESObjectREFR;

template<unsigned Bits, unsigned Age> class BSUntypedPointerHandle {
public:
    unsigned value;
};
template<class T, class Base> class BSPointerHandle : public Base {
public:
    BSPointerHandle() throw() { this->value = 0; }
    BSPointerHandle(const BSPointerHandle& other) throw() { this->value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;

class TESForm {
public:
    virtual ~TESForm() throw();
    char formData[8];
    unsigned formFlags, formID;
    char formState[2];
    unsigned char formType;
    char formEnd[5];
};
class TESBoundObject : public TESForm {};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char referenceData[0xe0 - 0x30];
    TESBoundObject* pObjectReference;       // 0xe0
};

template <class T> class NiPointer {
public:
    T* ptr;
    NiPointer() throw() : ptr(0) {}
    ~NiPointer() throw() { if (ptr) ptr->DecRefCount(); }
};

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw();
};

struct BSTSmartPointerIntrusiveRefCount;
class BSIntrusiveRefCounted {
public:
    virtual void DeleteThis(unsigned int auiFlags) throw();
    long refCount;
};
class BSPathingSolution : public BSIntrusiveRefCounted {};
class PathingRequest : public BSIntrusiveRefCounted {};

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() throw() : ptr(0) {}
    ~BSTSmartPointer() throw() {
        T* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->DeleteThis(1);
    }
    void Reset() throw() {
        T* old = ptr;
        if (old) {
            ptr = 0;
            if (_InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis(1);
        }
    }
};

class AIProcess {
public:
    void SetTarget(Actor* apActor, ObjectHandle ahRef) throw();
};

class Actor : public TESObjectREFR {
public:
    char actorData[0x2d0 - 0xe8];
    unsigned uiFlags2d0;                    // 0x2d0
    char pad2d4[0x300 - 0x2d4];
    AIProcess* currentProcess;              // 0x300
};

extern bool Actor_GetCurrentPathingRequest(const Actor* self, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspRetPathingSolution) throw();
extern bool Actor_DidPathingFail(const Actor* self) throw();
extern bool Actor_IsPathing(const Actor* self) throw();
extern bool Actor_IsPathingComplete(const Actor* self) throw();

class BGSProcessContext {
public:
    struct Data { Actor* pActor; }* pData;
    void SetNodeFailed() throw();
};

class TESIdleForm;

class BGSProcedureUseIdleMarkerExecState {
public:
    void* vtbl;
    void* sinkVtbl;
    bool bNewPackage;                       // 0x10
    ObjectHandle hActorRef;                 // 0x14
    ObjectHandle hTarget;                   // 0x18
    TESIdleForm* pCurrentIdle;              // 0x20
    int iPackageIdleNumber;                 // 0x28
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spPathRequest;  // 0x30
    AITimeStamp AllowIdleTimer;             // 0x38
    int PathingFailedCounter;               // 0x3c
    bool bSkipMovement;                     // 0x40
protected:
    void ProcessHigh(BGSProcessContext& arContext);
    void UpdateAtTarget(BGSProcessContext& arContext) throw();
    void UpdateMovingToTarget(BGSProcessContext& arContext) throw();
    void StartMoving(BGSProcessContext& arContext) throw();
};

// src: PC_PDB_2019 0x140709e50
void BGSProcedureUseIdleMarkerExecState::ProcessHigh(BGSProcessContext& arContext)
{
    Actor* pActor = arContext.pData->pActor;
    pActor->uiFlags2d0 &= ~0x400000u;
    if (bNewPackage)
        bNewPackage = false;
    AIProcess* pProcess = pActor->currentProcess;
    if (!pProcess) {
        arContext.SetNodeFailed();
        return;
    }
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
    if (sptarget.ptr && sptarget.ptr->pObjectReference && sptarget.ptr->pObjectReference->formType == 0x31) {
        pProcess->SetTarget(pActor, hTarget);
        BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spactorCurrentRequest;
        Actor_GetCurrentPathingRequest(pActor, spactorCurrentRequest);
        if (spPathRequest.ptr != (void*)spactorCurrentRequest.ptr)
            spPathRequest.Reset();
        if (spPathRequest.ptr && Actor_DidPathingFail(pActor) && PathingFailedCounter < 60) {
            ++PathingFailedCounter;
            arContext.SetNodeFailed();
        } else {
            PathingFailedCounter = 0;
            if (bSkipMovement)
                UpdateAtTarget(arContext);
            else if (spPathRequest.ptr) {
                if (Actor_IsPathing(pActor))
                    UpdateMovingToTarget(arContext);
                else if (Actor_IsPathingComplete(pActor))
                    UpdateAtTarget(arContext);
                else
                    StartMoving(arContext);
            } else
                StartMoving(arContext);
        }
    } else
        arContext.SetNodeFailed();
}
}   // namespace ns_BGSProcedureUseIdleMarkerExecState_ProcessHigh

// @f4 0x14070aaa0  game/ai/AIProcess.h:1380
namespace ns_BGSProcedureUseIdleMarker_lambda_dfe311b7_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureUseIdleMarker_lambda_dfe311b7_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureUseIdleMarker_lambda_dfe311b7_operator_call

// @f4 0x14070aad0  game/ai/AIProcess.h:1395
namespace ns_BGSProcedureUseIdleMarker_lambda_6dba9fb1_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureUseIdleMarker_lambda_6dba9fb1_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureUseIdleMarker_lambda_6dba9fb1_operator_call

// @f4 0x14070aaf0  shared/ai/BGSProcedureUseIdleMarker.cpp:686
namespace ns_UnitTestBGSProcedureUseIdleMarker {
struct BSFixedString {
    const char* data;
};

struct Obj {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct Val {
    void** vtbl;
    Obj* GetObj() {
        typedef Obj* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct Entry {
    const char* key;
    Val* val;
    Entry* next;
};

extern "C" {
    extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes;
    void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, const char* key, uint32_t seed);
}

struct Table {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    Entry* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    Entry* entries;

    Entry* Find(uint32_t h, const BSFixedString& key) {
        Entry* res = 0;
        if (entries) {
            Entry* cur = &entries[h & (capacity - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key.data) {
                        res = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        return res;
    }
};

extern "C" Table* BSTSingletonImplicit_QInstance_IProcedure();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry() {
    Table* tbl = BSTSingletonImplicit_QInstance_IProcedure();
    const BSFixedString& k = BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes;
    uint32_t h;
    BSCRC32_GenerateCRC_uint64(&h, k.data, 0);
    Entry* found = tbl->Find(h, k);
    if (found && found->val) {
        Obj* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace ns_UnitTestBGSProcedureUseIdleMarker

// @f4 0x14070abb0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureUseIdleMarker_lambda_fe16c2ac_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureUseIdleMarker_lambda_fe16c2ac_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureUseIdleMarker_lambda_fe16c2ac_operator_call

// @f4 0x14070ac30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureUseIdleMarker_lambda_57df57c8_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureUseIdleMarker_lambda_57df57c8_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureUseIdleMarker_lambda_57df57c8_operator_call

// @f4 0x14070ace0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureUseIdleMarker_lambda_fdd39f85_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSProcedureUseIdleMarker_lambda_fdd39f85_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BGSProcedureUseIdleMarker_lambda_fdd39f85_operator_call

// @f4 0x14070ad30  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureUseIdleMarker_lambda_fdd39f85_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x14070adb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureUseIdleMarker_lambda_8f6aa29f_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProcedureUseIdleMarker_lambda_8f6aa29f_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureUseIdleMarker_lambda_8f6aa29f_operator_call

// @f4 0x14070add0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureUseIdleMarker_lambda_8f6aa29f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedureUseIdleMarker_lambda_8f6aa29f_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureUseIdleMarker_lambda_8f6aa29f_helper_func_cdecl

// @f4 0x14070ae20  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureUseIdleMarker_lambda_f1740ad7_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureUseIdleMarker_lambda_f1740ad7_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureUseIdleMarker_lambda_f1740ad7_operator_call

// @f4 0x14070ae60  game/ai/AIProcess.h:1453
namespace ns_BGSProcedureUseIdleMarker_lambda_dd72e9b4_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSProcedureUseIdleMarker_lambda_dd72e9b4_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureUseIdleMarker_lambda_dd72e9b4_operator_call

// @f4 0x14070aea0  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureUseIdleMarker_lambda_af51ae24_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureUseIdleMarker_lambda_af51ae24_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureUseIdleMarker_lambda_af51ae24_operator_call

// @f4 0x14070aed0  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_TESIdleForm_BGSProcedureUseIdleMarker {
class TESIdleForm : public TESForm
{
public:
	virtual ~TESIdleForm();
};

bool BGSLoadGameBuffer_LoadFormID(void* a_stream, uint32_t* a_formID);
TESForm* TESForm_GetFormByNumericID(uint32_t a_formID);

bool BGSLoadGameBuffer_LoadFormID_TESIdleForm_BGSProcedureUseIdleMarker(void* a_stream, TESIdleForm** a_spell)
{
	uint32_t formID = 0;
	bool result = BGSLoadGameBuffer_LoadFormID(a_stream, &formID);
	*a_spell = dynamic_cast<TESIdleForm*>(TESForm_GetFormByNumericID(formID));
	return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESIdleForm_BGSProcedureUseIdleMarker

// @f4 0x14070af30  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSProcedureUseIdleMarker {
class BGSProcedureUseIdleMarker;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(BSFixedString& key, IBSTCreator<IProcedure>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseIdleMarker, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureUseIdleMarker, IProcedure > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IProcedure>* creator = this;
        BSTSingletonImplicit_QInstance_IProcedure()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BGSProcedureUseIdleMarker, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseIdleMarker, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureUseIdleMarker, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseIdleMarker, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureUseIdleMarker

// @f4 0x14070af80  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGSProcedureUseIdleMarker {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_BGSProcedureUseIdleMarker;

FactoryBase* BSTSingletonImplicit_QInstance_IProcedure(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSProcedureUseIdleMarker(AutoRegisterFactory* object, void* aIdentifier) {
    object->vtable = &AutoRegisterFactory_vftable_BGSProcedureUseIdleMarker;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_IProcedure(object);
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(&base->field_08, aIdentifier, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedureUseIdleMarker

// @f4 0x14070afd0
namespace ns_BGSProcedureTyped_ctor_kProcedureUseIdleMarkerParamTypes {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureUseIdleMarkerParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureUseIdleMarkerParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray {
    ParamArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ParamArray();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParameterArray {
    ParameterArray() { bPointerMode = false; }

    ParamArray ParametersA;  // 00
    bool                 bPointerMode;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : uiFlags(0), pFlagOverrides(0) {}
    virtual ~BGSProcedureBase();

    ParameterArray  params;  // 08
    uint32_t             uiFlags;   // 28
    uint64_t             pFlagOverrides;   // 30
};

// A procedure with a fixed table of parameter types.  src: RTTI
template <class Base, const BGSProcedureParamInfo* PARAMS>
class BGSProcedureTyped : public Base {
public:
    BGSProcedureTyped();
    virtual ~BGSProcedureTyped();
};

template <class Base, const BGSProcedureParamInfo* PARAMS>
BGSProcedureTyped<Base, PARAMS>::BGSProcedureTyped()
{
}

template BGSProcedureTyped<BGSProcedureBase, kProcedureUseIdleMarkerParamTypes>::BGSProcedureTyped();
}   // namespace ns_BGSProcedureTyped_ctor_kProcedureUseIdleMarkerParamTypes

// @f4 0x14070b030  bscore/BSScrapArray.inl:48
void BSTArray_TESIdleForm_BSScrapArrayAllocator_ctor_BGSProcedureUseIdleMarker(void* apThis);

void* BSScrapArray_TESIdleForm_ctor_BGSProcedureUseIdleMarker(void* apThis)
{
	BSTArray_TESIdleForm_BSScrapArrayAllocator_ctor_BGSProcedureUseIdleMarker(apThis);
	return apThis;
}

// @f4 0x14070b050  bscore/BSTArray.inl:72
namespace ns_BSTArray_TESIdleForm_BSScrapArrayAllocator_ctor_BGSProcedureUseIdleMarker {
// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    ScrapHeap* heap;                 // 0x00
    void* data;                 // 0x08
    uint32_t capacity;          // 0x10
};

// Stand-in for the array base; its default constructor is BSTArrayBase_ctor (listed in BSTArray.h).
class ArrayBase_BSTArrayBase_ctor
{
public:
    ArrayBase_BSTArrayBase_ctor();

    uint32_t size;
};

bool BSTArrayBase_InitialReserve(ArrayBase_BSTArrayBase_ctor* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

class ScrapArray : public BSScrapArrayAllocator
{
public:
    ScrapArray(uint32_t a, uint32_t count);

    ArrayBase_BSTArrayBase_ctor base;   // 0x18
};

ScrapArray::ScrapArray(uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    if (BSTArrayBase_InitialReserve(&base, functor, aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize, 8) && aiInitialSize)
        base.size = aiInitialSize;
}
}   // namespace ns_BSTArray_TESIdleForm_BSScrapArrayAllocator_ctor_BGSProcedureUseIdleMarker

// @f4 0x14070b0f0  shared/ai/BGSProcedureUseIdleMarker.h:59
namespace ns_BGSProcedureUseIdleMarker_ctor {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureUseIdleMarker)



void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct ParameterArray
{
    ParameterArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BGSProcedureBaseUnknown28
{
    BGSProcedureBaseUnknown28() : count(0), data(0) {}

    uint32_t count;
    void* data;
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : Parameters_bPointerMode(false)
    {
    }
    virtual ~BGSProcedureBase();

    ParameterArray unknown08;
    bool Parameters_bPointerMode;
    BGSProcedureBaseUnknown28 unknown28;
};

// src: RTTI
class BGSProcedureUseIdleMarker : public BGSProcedureBase
{
public:
    BGSProcedureUseIdleMarker();
};

BGSProcedureUseIdleMarker::BGSProcedureUseIdleMarker()
{
}
}   // namespace ns_BGSProcedureUseIdleMarker_ctor

// @f4 0x14070b180
namespace ns_BSScrapArray_TESIdleForm_dtor_BGSProcedureUseIdleMarker {
struct TESIdleForm;  // TESIdleForm
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<TESIdleForm*, BSScrapArrayAllocator>
struct TESIdleFormPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_TESIdleForm_dtor_BGSProcedureUseIdleMarker();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESIdleFormPtrArrayScrap::BSScrapArray_TESIdleForm_dtor_BGSProcedureUseIdleMarker()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_TESIdleForm_dtor_BGSProcedureUseIdleMarker

// @f4 0x14070b1b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_TESIdleForm_BSScrapArrayAllocator_dtor_BGSProcedureUseIdleMarker {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_TESIdleForm_BSScrapArrayAllocator_dtor_BGSProcedureUseIdleMarker();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_TESIdleForm_BSScrapArrayAllocator_dtor_BGSProcedureUseIdleMarker()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_TESIdleForm_BSScrapArrayAllocator_dtor_BGSProcedureUseIdleMarker

// @f4 0x14070b220
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureUseIdleMarker {

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureUseIdleMarker, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureUseIdleMarker_BSTCreateFactoryManager_BSFixedString_IProcedure_256_ScalarDeletingDestructor(IBSTCreator<IProcedure>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureUseIdleMarker

// @f4 0x14070b270
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureUseIdleMarker {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Creator base for IProcedure factories: the virtual destructor releases the object when the delete flag is set.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureUseIdleMarker(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<IProcedure>;
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureUseIdleMarker

// @f4 0x14070b2c0
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureUseIdleMarkerParamTypes {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_dtor_kProcedureUseIdleMarkerParamTypes(void* apArg1, int apArg2)
{
    BGSProcedureBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureUseIdleMarkerParamTypes

// @f4 0x14070b320
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureUseIdleMarkerExecState {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSProcedureUseIdleMarkerExecState(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureUseIdleMarkerExecState

// @f4 0x14070b370
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTDerivedCreator_scalar_deleting_dtor_BGSProcedureUseIdleMarker(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedure_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}

// @f4 0x14070b3c0
namespace ns_BGSProcedureUseIdleMarker_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureUseIdleMarker, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureUseIdleMarker
{
public:
	virtual ~BGSProcedureUseIdleMarker() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureUseIdleMarker_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedureUseIdleMarker::BGSProcedureUseIdleMarker_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedureUseIdleMarker::~BGSProcedureUseIdleMarker();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedureUseIdleMarker_scalar_deleting_dtor

// @f4 0x14070b420
namespace ns_BGSProcedureUseIdleMarkerExecState_scalar_deleting_dtor {
struct BGSProcedureUseIdleMarkerExecState;
struct Object2;
struct PathingRequest;

struct BGSProcedureUseIdleMarkerExecState
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x20];
    PathingRequest* spPathRequest; // +0x30
};

struct Object2
{
    void* m0; // +0x0
};

struct PathingRequest
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char IProcedureTreeExecState_vftable[];
extern unsigned char BSTEventSink_TESPickNewIdleEvent_vftable[];
extern unsigned char BGSProcedureUseIdleMarkerExecState_vftable_BGSTypedItem[];
extern unsigned char BGSProcedureUseIdleMarkerExecState_vftable_BSTEventSink[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* TESObjectREFR_Events_UnregisterForPickNewIdleEvent(Object2*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureUseIdleMarkerExecState_scalar_deleting_dtor(BGSProcedureUseIdleMarkerExecState* apArg1, int apArg2)
{
    apArg1->m0 = BGSProcedureUseIdleMarkerExecState_vftable_BGSTypedItem;
    Object2* sub = (Object2*)&apArg1->m8;
    sub->m0 = BGSProcedureUseIdleMarkerExecState_vftable_BSTEventSink;
    TESObjectREFR_Events_UnregisterForPickNewIdleEvent(sub, apArg2);
    if (apArg1->spPathRequest != 0)
    {
        PathingRequest* value3 = apArg1->spPathRequest;
        if (_InterlockedDecrement((long*)&apArg1->spPathRequest->uiRefCount) == 0)
        {
            value3->vf0(1);
        }
    }
    apArg1->m8 = BSTEventSink_TESPickNewIdleEvent_vftable;
    apArg1->m0 = IProcedureTreeExecState_vftable;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BGSProcedureUseIdleMarkerExecState_scalar_deleting_dtor

// @f4 0x14070b4d0  bspathfinding/MovementDefines.h:279
// src: PC_PDB_2019 0x14070b4d0
float BSAngleWrap(float angle)
{
    if (angle > 3.1415927f) {
        return fmodf(angle - -3.1415927f, 6.2831855f) - 3.1415927f;
    } else if (!(angle >= -3.1415927f)) {
        return fmodf(angle - -3.1415927f, 6.2831855f) + 3.1415927f;
    }
    return angle;
}

// @f4 0x14070b5a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESIdleForm_BSScrapArrayAllocator_Clear_BGSProcedureUseIdleMarker {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_TESIdleForm_BSScrapArrayAllocator_Clear_BGSProcedureUseIdleMarker(bool enable);
};

void NiCamera::BSTArray_TESIdleForm_BSScrapArrayAllocator_Clear_BGSProcedureUseIdleMarker(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_TESIdleForm_BSScrapArrayAllocator_Clear_BGSProcedureUseIdleMarker

// @f4 0x14070b680  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSProcedureUseIdleMarker_IProcedure_Destroy(void*, IProcedure* product)
{
    delete product;
}
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x14070b6a0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_TESIdleForm_BSScrapArrayAllocator_DestructItems()
{
}

// @f4 0x14070b6b0  shared/formcomponents/BGSIdleCollection.h:100
struct BGSIdleCollection
{
    uint32_t BGSIdleCollection_GetDoOnce() const;

    uint8_t unk00[0x8];
    uint8_t unkBits : 2; // 0x08
    uint8_t flag : 1;    // bit 2
};

// Returns flag bit 2.
uint32_t BGSIdleCollection::BGSIdleCollection_GetDoOnce() const
{
    return flag;
}

// @f4 0x14070b6c0  shared/ai/BGSProcedure.h:354
namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureUseIdleMarkerParamTypes {
struct Entry18b
{
	unsigned char ucValue;
	char acPad[23];
};
extern Entry18b kProcedureUseIdleMarkerParamTypes_0_bRequired[];

unsigned char BGSProcedureTyped_GetParamRequired_kProcedureUseIdleMarkerParamTypes(void* apThis, unsigned int iparamIndex)
{
	return kProcedureUseIdleMarkerParamTypes_0_bRequired[iparamIndex].ucValue;
}
}   // namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureUseIdleMarkerParamTypes

// @f4 0x14070b6e0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_TESIdleForm_BSScrapArrayAllocator_InitialReserve_BGSProcedureUseIdleMarker {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_TESIdleForm_BSScrapArrayAllocator_InitialReserve_BGSProcedureUseIdleMarker(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_TESIdleForm_BSScrapArrayAllocator_InitialReserve_BGSProcedureUseIdleMarker(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_TESIdleForm_BSScrapArrayAllocator_InitialReserve_BGSProcedureUseIdleMarker

// @f4 0x14070b720  bscore/BSTArray.inl:1495
namespace ns_BSTArray_TESIdleForm_BSScrapArrayAllocator_InitialSetup {
extern const void* const BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveScrapArrayFor8ByteEntries(uint8_t* fields, uint32_t aiReserveSize, uint32_t aiInitialSize) {
    uint32_t capacity = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    entries->size = 0;
    const void* callback[] = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, fields};
    if (BSTArrayBase_InitialReserve(entries, callback, capacity, 0x8) && aiInitialSize) {
        entries->size = aiInitialSize;
    }
}
}   // namespace ns_BSTArray_TESIdleForm_BSScrapArrayAllocator_InitialSetup

// @f4 0x14070b790  shared/ai/BGSProcedure.h:342
extern "C" {
    extern void* kProcedureUseIdleMarkerParamTypes_2[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamName_kProcedureUseIdleMarkerParamTypes(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return kProcedureUseIdleMarkerParamTypes_2[index];
}

// @f4 0x14070b7b0  shared/ai/BGSProcedure.h:336
extern "C" {
    extern void* kProcedureUseIdleMarkerParamTypes_0_pTypeCheck[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType_kProcedureUseIdleMarkerParamTypes(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return kProcedureUseIdleMarkerParamTypes_0_pTypeCheck[index];
}

// @f4 0x14070b7d0  shared/ai/BGSProcedure.h:348
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureUseIdleMarkerParamTypes {
// BGSProcedureTyped_QExpectedParamTypeName_kProcedureUseIdleMarkerParamTypes: calls virtual function 1 of the object in entry a_index of the table kProcedureUseIdleMarkerParamTypes_0_pTypeCheck.
// src: reasoned (name unknown)
class IPackageDataTypeCheck {
public:
    virtual void Unk00();
    virtual void GetTypeName();  // 08
};

struct Entry {
    IPackageDataTypeCheck* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry kProcedureUseIdleMarkerParamTypes_0_pTypeCheck[];

struct Object {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_kProcedureUseIdleMarkerParamTypes(uint32_t a_index);
};

void Object::BGSProcedureTyped_QExpectedParamTypeName_kProcedureUseIdleMarkerParamTypes(uint32_t iparamIndex)
{
    kProcedureUseIdleMarkerParamTypes_0_pTypeCheck[iparamIndex].object->GetTypeName();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureUseIdleMarkerParamTypes

// @f4 0x14070b7f0  shared/formcomponents/BGSIdleCollection.h:105
struct Self {
    void* f000; void* f008; void* f010;
    float value;
};

// src: reasoned - field accessor at offset 0x18
float BGSIdleCollection_QTimerCheckForIdle(Self* self)
{
    return self->value;
}

// @f4 0x14070b800  shared/ai/BGSProcedure.h:313
namespace ns_BGSProcedureTyped_QType_kProcedureUseIdleMarkerParamTypes {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureUseIdleMarkerParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureUseIdleMarkerParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureUseIdleMarkerParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes;
}
}   // namespace ns_BGSProcedureTyped_QType_kProcedureUseIdleMarkerParamTypes

// @f4 0x14070b810  shared/ai/BGSTypedItem.h:46
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState;

class BGSProcedureUseIdleMarkerExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureUseIdleMarkerExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureUseIdleMarkerExecState, IProcedureTreeExecState>::QType() const
{
    return BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState;
}

// @f4 0x142a60750  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureUseIdleMarker {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureUseIdleMarker();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureUseIdleMarker() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureUseIdleMarker);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureUseIdleMarker

// @f4 0x142a60780  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureUseIdleMarker()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a60790  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureUseIdleMarker {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureUseIdleMarker();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureUseIdleMarker()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureUseIdleMarker);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureUseIdleMarker

// @f4 0x142a607a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureUseIdleMarker {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureUseIdleMarker();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureUseIdleMarker()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureUseIdleMarker);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureUseIdleMarker

// @f4 0x142a607b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureUseIdleMarker {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureUseIdleMarker();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureUseIdleMarker()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureUseIdleMarker);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureUseIdleMarker

// @f4 0x142a607c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureUseIdleMarker {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureUseIdleMarker();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureUseIdleMarker()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureUseIdleMarker);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureUseIdleMarker

// @f4 0x142a607d0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureUseIdleMarker {
struct GlobalObject;
extern GlobalObject BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureUseIdleMarker();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureUseIdleMarker()
{
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    return atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureUseIdleMarker);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureUseIdleMarker

// @f4 0x142a607f0  shared/ai/BGSProcedure.h:361
struct GlobalObject;
extern GlobalObject BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes_BGSProcedureUseIdleMarker();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes_BGSProcedureUseIdleMarker()
{
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes);
    return atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes_BGSProcedureUseIdleMarker);
}

// @f4 0x142a60810  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureUseIdleMarker {
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureUseIdleMarker();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureUseIdleMarker()
{
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureUseIdleMarker);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureUseIdleMarker

// @f4 0x142a60830  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureUseIdleMarker {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureUseIdleMarker();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureUseIdleMarker()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureUseIdleMarker);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureUseIdleMarker

// @f4 0x142a60850  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureUseIdleMarker {
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureUseIdleMarker();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureUseIdleMarker()
{
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureUseIdleMarker);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureUseIdleMarker

// @f4 0x142a60870  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureUseIdleMarker {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureUseIdleMarker();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureUseIdleMarker()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureUseIdleMarker);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureUseIdleMarker

// @f4 0x142a60890  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureUseIdleMarker {
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureUseIdleMarker();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureUseIdleMarker()
{
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureUseIdleMarker);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureUseIdleMarker

// @f4 0x142a608b0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureUseIdleMarker {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureUseIdleMarker();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureUseIdleMarker()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureUseIdleMarker);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureUseIdleMarker

// @f4 0x142a608d0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureUseIdleMarker {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureUseIdleMarker();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureUseIdleMarker()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureUseIdleMarker);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureUseIdleMarker

// @f4 0x142a608f0  shared/ai/BGSTypedItem.h:57
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureUseIdleMarker();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureUseIdleMarker()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureUseIdleMarker);
}

// @f4 0x142a60910  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureUseIdleMarker {
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureUseIdleMarker();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureUseIdleMarker()
{
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureUseIdleMarker);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureUseIdleMarker

// @f4 0x142a60930  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureUseIdleMarker {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureUseIdleMarker();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureUseIdleMarker()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureUseIdleMarker);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureUseIdleMarker

// @f4 0x142a60950  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState_BGSProcedureUseIdleMarker {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState_BGSProcedureUseIdleMarker();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState_BGSProcedureUseIdleMarker()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState_BGSProcedureUseIdleMarker);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState_BGSProcedureUseIdleMarker

// @f4 0x142a60970  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSProcedureUseIdleMarker {
extern float DEG_1_BGSProcedureUseIdleMarker;
extern float DEG_15_BGSProcedureUseIdleMarker;

// Derives one global setting from another at startup.
void init_DEG_15_BGSProcedureUseIdleMarker()
{
    DEG_15_BGSProcedureUseIdleMarker = DEG_1_BGSProcedureUseIdleMarker * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSProcedureUseIdleMarker

// @f4 0x142a60990  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSProcedureUseIdleMarker {
extern float DEG_TO_RAD_BGSProcedureUseIdleMarker;
extern float DEG_1_BGSProcedureUseIdleMarker;

void init_DEG_1_BGSProcedureUseIdleMarker()
{
    DEG_1_BGSProcedureUseIdleMarker = DEG_TO_RAD_BGSProcedureUseIdleMarker;
}
}   // namespace ns_init_DEG_1_BGSProcedureUseIdleMarker

// @f4 0x142a609b0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSProcedureUseIdleMarker[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureUseIdleMarker()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedureUseIdleMarker, 0);
}

// @f4 0x142a609c0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureUseIdleMarker {
extern float fHk2BSScaleSC_BGSProcedureUseIdleMarker;
extern float fBS2HkScaleSC_BGSProcedureUseIdleMarker;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSProcedureUseIdleMarker()
{
    fBS2HkScaleSC_BGSProcedureUseIdleMarker = 1.0f / fHk2BSScaleSC_BGSProcedureUseIdleMarker;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureUseIdleMarker

// @f4 0x142a609e0  bspathfinding/MovementDefines.h:247
extern float DEG_15_BGSProcedureUseIdleMarker;
extern float fMaxAngleToConsiderForwardC_BGSProcedureUseIdleMarker;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureUseIdleMarker()
{
    fMaxAngleToConsiderForwardC_BGSProcedureUseIdleMarker = DEG_15_BGSProcedureUseIdleMarker;
}

// @f4 0x142a60a00  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureUseIdleMarker {
extern float DEG_15_BGSProcedureUseIdleMarker;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureUseIdleMarker;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureUseIdleMarker()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureUseIdleMarker = DEG_15_BGSProcedureUseIdleMarker;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureUseIdleMarker

// @f4 0x142a60a20  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureUseIdleMarker {
extern float DEG_1_BGSProcedureUseIdleMarker;
extern float fSmallAngleS_BGSProcedureUseIdleMarker;

void init_Movement_Constants_fSmallAngleS_BGSProcedureUseIdleMarker()
{
    fSmallAngleS_BGSProcedureUseIdleMarker = DEG_1_BGSProcedureUseIdleMarker;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureUseIdleMarker

// @f4 0x142a60a40  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureUseIdleMarker {
extern float DEG_1_BGSProcedureUseIdleMarker;
extern float fSmallAngleSpeedS_BGSProcedureUseIdleMarker;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureUseIdleMarker()
{
    fSmallAngleSpeedS_BGSProcedureUseIdleMarker = DEG_1_BGSProcedureUseIdleMarker;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureUseIdleMarker

// @f4 0x142a60a60  shared/ai/BGSProcedureUseIdleMarker.cpp:65
namespace ns_init_kProcedureUseIdleMarkerParamTypes {
extern int BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef;
extern unsigned char BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable[];
extern unsigned char kProcedureUseIdleMarkerParamTypes_0_bRequired;
extern void* kProcedureUseIdleMarkerParamTypes_0_pTypeCheck;
extern void* BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
void* atexit_atonexit(void (*)());
void atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef();

void* init_kProcedureUseIdleMarkerParamTypes()
{
    if ((BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef = BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef | 1;
        BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance = BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef);
    }
    kProcedureUseIdleMarkerParamTypes_0_bRequired = 1;
    kProcedureUseIdleMarkerParamTypes_0_pTypeCheck = &BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
    return &BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
}
}   // namespace ns_init_kProcedureUseIdleMarkerParamTypes

// @f4 0x142a60ab0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureUseIdleMarker {
extern float fBS2HkScaleSC_BGSProcedureUseIdleMarker;
extern float vBS2HkScaleSC_BGSProcedureUseIdleMarker;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcedureUseIdleMarker;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcedureUseIdleMarker;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BGSProcedureUseIdleMarker()
{
    vBS2HkScaleSC_BGSProcedureUseIdleMarker = fBS2HkScaleSC_BGSProcedureUseIdleMarker;
    vBS2HkScaleSC_m128_f32_1_BGSProcedureUseIdleMarker = fBS2HkScaleSC_BGSProcedureUseIdleMarker;
    vBS2HkScaleSC_m128_f32_2_BGSProcedureUseIdleMarker = fBS2HkScaleSC_BGSProcedureUseIdleMarker;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureUseIdleMarker

// @f4 0x142a60ae0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureUseIdleMarker {
extern float fHk2BSScaleSC_BGSProcedureUseIdleMarker;
extern float vHk2BSScaleSC_BGSProcedureUseIdleMarker;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcedureUseIdleMarker;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcedureUseIdleMarker;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BGSProcedureUseIdleMarker()
{
    vHk2BSScaleSC_BGSProcedureUseIdleMarker = fHk2BSScaleSC_BGSProcedureUseIdleMarker;
    vHk2BSScaleSC_m128_f32_1_BGSProcedureUseIdleMarker = fHk2BSScaleSC_BGSProcedureUseIdleMarker;
    vHk2BSScaleSC_m128_f32_2_BGSProcedureUseIdleMarker = fHk2BSScaleSC_BGSProcedureUseIdleMarker;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureUseIdleMarker

// @f4 0x142bbbee0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureUseIdleMarker {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureUseIdleMarker

// @f4 0x142bbbf40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureUseIdleMarker {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureUseIdleMarker()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureUseIdleMarker

// @f4 0x142bbbf50
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureUseIdleMarker()
{
}

// @f4 0x142bbbf60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureUseIdleMarker {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureUseIdleMarker()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureUseIdleMarker

// @f4 0x142bbbf70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureUseIdleMarker {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureUseIdleMarker()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureUseIdleMarker

// @f4 0x142bbbf80
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureUseIdleMarker {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureUseIdleMarker() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureUseIdleMarker

// @f4 0x142bbbf90
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes_BGSProcedureUseIdleMarker {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes_BGSProcedureUseIdleMarker() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes_BGSProcedureUseIdleMarker

// @f4 0x142bbbfa0
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureUseIdleMarker {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureUseIdleMarker() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureUseIdleMarker

// @f4 0x142bbbfb0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureUseIdleMarker {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureUseIdleMarker() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureUseIdleMarker

// @f4 0x142bbbfc0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureUseIdleMarker {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureUseIdleMarker() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureUseIdleMarker

// @f4 0x142bbbfd0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureUseIdleMarker() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }

// @f4 0x142bbbfe0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureUseIdleMarker {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureUseIdleMarker() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureUseIdleMarker

// @f4 0x142bbbff0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureUseIdleMarker {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureUseIdleMarker() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureUseIdleMarker

// @f4 0x142bbc000
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureUseIdleMarker {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureUseIdleMarker() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureUseIdleMarker

// @f4 0x142bbc010
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureUseIdleMarker {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureUseIdleMarker() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureUseIdleMarker

// @f4 0x142bbc020
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureUseIdleMarker {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureUseIdleMarker() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureUseIdleMarker

// @f4 0x142bbc030
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureUseIdleMarker {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureUseIdleMarker() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureUseIdleMarker

// @f4 0x142bbc040
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState_BGSProcedureUseIdleMarker {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState_BGSProcedureUseIdleMarker() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState_BGSProcedureUseIdleMarker

// @f4 0x142bbc050
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedureUseIdleMarker;

void atexit_BGSProcedureUseIdleMarker_InitSDM_autoRegBGSProcedureUseIdleMarker()
{
    autoRegBGSProcedureUseIdleMarker = &IBSTCreator_IProcedure_vftable;
}
