// Functions of shared/ai/BGSProcedureHover in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include <new>
#include "BSTArray.h"
#include "shared/AutoRegisterFactory.h"
#include "shared/BGSProcedureParamInfo.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/FactoryBase.h"
#include "shared/Form.h"
#include "shared/IProcedure.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "BSFixedString.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/BGSPackageDataList.h"
#include "shared/IBSTCreator.h"
#include "BSTSingletonImplicit.h"
#include "shared/BSPathingRequest.h"
#include "shared/IProcedureTreeExecState.h"
#include "MemoryManager.h"
#include "types/TESObjectCELL.h"
#include "AIProcess.h"
#include "Actor.h"
#include "enums/BSContainer.h"
#include "enums/FLY_STATE.h"

// @f4 0x1406e5060  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSProcedureHover_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1406e5080  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSProcedureHover_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSProcedureHover_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x1406e50c0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSProcedureHover_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1406e50d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureHover_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureHover_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureHover_lambda_3917b636_operator_call

// @f4 0x1406e5120  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureHover_lambda_4b841932_operator_call {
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
bool BGSProcedureHover_lambda_4b841932_operator_call(void* unused, Record** aHandle)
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
}   // namespace ns_BGSProcedureHover_lambda_4b841932_operator_call

// @f4 0x1406e5170  shared/ai/BGSProcedureHover.cpp:83
namespace ns_BGSProcedureHover_GetNumParamsExpected {
// src: RTTI .?AVBGSProcedureHover@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureHover {
public:
    virtual uint32_t GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureHover_GetContinueWhenDone();  // vtable slot 23
};

// Returns the constant 2 for this class.
uint32_t BGSProcedureHover::GetNumParamsExpected()
{
    return 2;
}
}   // namespace ns_BGSProcedureHover_GetNumParamsExpected

// @f4 0x1406e5180  shared/ai/BGSProcedureHover.cpp:102
namespace ns_BGSProcedureHover_InitExecState {
class BGSProcedureHover;
extern "C" void BGSProcedureBase_AllocateLocation(void* self, void* a, uint32_t b, void* c);
extern "C" void BGSProcessContext_SetNodeFailed(void* self);

struct BGSProcessContext {
    uint8_t unk00[8];
    void* rExecState;
};

extern "C" void BGSProcedureHover_InitExecState(void* self, BGSProcessContext* arContext)
{
    void* rdi = arContext->rExecState;
    void* rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 8);
    if (rcx != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(rcx);
        if (reinterpret_cast<bool(*)(void*)>(vtbl[0x13])(rcx)) {
            return;
        }
    }
    BGSProcedureBase_AllocateLocation(self, arContext, 0, reinterpret_cast<uint8_t*>(rdi) + 8);
    rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 8);
    if (rcx != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(rcx);
        if (reinterpret_cast<bool(*)(void*)>(vtbl[0x13])(rcx)) {
            return;
        }
    }
    BGSProcessContext_SetNodeFailed(arContext);
}
}   // namespace ns_BGSProcedureHover_InitExecState

// @f4 0x1406e5200  shared/ai/BGSProcedureHover.cpp:130
namespace ns_BGSProcedureHover_InitActorLocation {
class TESWorldSpace;

enum FLY_STATE {
    FLY_STATE_NONE,
    FLY_STATE_TAKEOFF,
    FLY_STATE_CRUISING,
    FLY_STATE_HOVERING
};

class Actor;
struct ActorVtbl {
    void *pad0[0x460 / 8];
    void *(*GetFlightController)(Actor *);
    void *pad1[(0x638 - 0x468) / 8];
    float (*GetHeading)(const Actor *);
};

class TESObjectREFR {
public:
    void SetLocationOnReference(const NiPoint3 &arPoint);
    static void MoveRefToNewSpace(TESObjectREFR *apRef, TESObjectCELL *apInterior, TESWorldSpace *apWorld);
};
class Actor : public TESObjectREFR {
public:
    ActorVtbl *vtbl;
    void StartFlight(FLY_STATE aeState);
};

class TaskQueueInterface {
public:
    void QueueActorSetPosition(Actor *apActor, TESObjectCELL *apCell, const NiPoint3 &aLocation, float afHeading, bool abUpdatePitchRoll, bool aUpdate3dPosition);
};
extern TaskQueueInterface *TaskQueueInterface_pInstance;

class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
    virtual void Clone();
    virtual void RecycleChildren();
    virtual void IsInSameSpaceAs();
    virtual void GetRefDistanceSqFrom();
    virtual void IsRefAt();
    virtual float GetAngle() const;
    virtual const NiPoint3 &GetLocation() const;
    virtual TESObjectCELL *GetCell() const;
    virtual TESWorldSpace *GetWorldSpace() const;
    virtual void GetOuterBoundRadius();
    virtual void GetRadius();
    virtual void IsMobile();
    virtual bool HasAngle() const;
    virtual void GetPreferSoftPathing();
    virtual void GetPathingOrientAtEndTolerance();
    virtual void GetWorldLocation();
    virtual void IsSpherical();
    virtual void GetAsRef();
    virtual bool IsValid() const;
};

class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();
    long uiRefCount;
};

template <class T> class BSTSmartPointer {
public:
    T *pObject;
    void reset() {
        T *pOld = pObject;
        if (pOld) {
            pObject = 0;
            if (_InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
    }
};

class IPackageData {
public:
    virtual ~IPackageData();
    unsigned char flags;
};
class BGSPackageDataFloat : public IPackageData {
public:
    float fData;
};

struct BGSProcedureHoverExecState {
    void *vtable;
    const IAIWorldLocation *pLocation;
    BSTSmartPointer<BSIntrusiveRefCounted> spPath;
};

class TESQuest;
struct BGSProcessParams {
    Actor *rProcessingActor;
    TESQuest* pQuest;
    BGSPackageDataList *PackageData;
};
class BGSProcessContext {
public:
    BGSProcessParams *package;
    BGSProcedureHoverExecState *state;
    BGSPackageDataList &Data() const { return *package->PackageData; }
};

class BGSVisitProceduresInitActorLocation {
public:
    char pad[0x1f];
    bool bStop;
    bool bResult;
};

class BGSProcedureBase {
public:
    struct ParameterArray {
        void *entries;
        unsigned capacity;
        unsigned size;
        bool bPointerMode;
        IPackageData *GetParam(unsigned aiIndex, BGSPackageDataList &aPackageDataList) const;
    };
    virtual ~BGSProcedureBase();
    virtual void Copy();
    virtual void Compare();
    virtual void Save();
    virtual void Load();
    virtual void InitItem();
    virtual void Validate();
    virtual void ValidateExecState();
    virtual void CreateExecState();
    virtual void InitExecState(BGSProcessContext &arContext) const;
    ParameterArray Parameters;
    float GetFloat(const BGSProcessContext &arContext, unsigned aiIndex, float afDefault) const {
        BGSPackageDataFloat *pParam = static_cast<BGSPackageDataFloat *>(Parameters.GetParam(aiIndex, arContext.Data()));
        return pParam ? pParam->fData : afDefault;
    }
};

class BGSProcedureHover : public BGSProcedureBase {
public:
    char pad[0x38 - 0x20];
    virtual void InitActorLocation(BGSProcessContext &arContext, BGSVisitProceduresInitActorLocation &arVisitor) const;
};

// src: PC_PDB_2019 0x1406e5200
void BGSProcedureHover::InitActorLocation(BGSProcessContext &arContext, BGSVisitProceduresInitActorLocation &arVisitor) const {
    if (arVisitor.bStop) {
        arVisitor.bResult = false;
        return;
    }
    BGSProcedureHoverExecState *pState = arContext.state;
    if (!pState->pLocation || !pState->pLocation->IsValid())
        InitExecState(arContext);
    if (pState->pLocation && pState->pLocation->IsValid()) {
        Actor *pActor = arContext.package->rProcessingActor;
        const IAIWorldLocation *pLocation = pState->pLocation;
        NiPoint3 elevatedPos = pLocation->GetLocation();
        elevatedPos.z += GetFloat(arContext, 1, 0.0f);
        pActor->SetLocationOnReference(elevatedPos);
        TESObjectCELL *pCell = pLocation->GetCell();
        TESWorldSpace *pWorld = pLocation->GetWorldSpace();
        float fHeading = pLocation->HasAngle() ? pLocation->GetAngle() : pActor->vtbl->GetHeading(pActor);
        TaskQueueInterface_pInstance->QueueActorSetPosition(pActor, pCell, elevatedPos, fHeading, false, false);
        pActor->StartFlight(FLY_STATE_HOVERING);
        TESObjectREFR::MoveRefToNewSpace(pActor, pCell, pWorld);
        pState->spPath.reset();
    }
}
}   // namespace ns_BGSProcedureHover_InitActorLocation

// @f4 0x1406e53c0  shared/ai/BGSProcedureHover.cpp:200
uint64_t Actor_DoesFly(uint64_t);
uint64_t Actor_StartFlight(uint64_t, uint32_t);
class DispatchInterface_66 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t BGSProcedureHover_InitActorAnimPose(uint64_t self, uint64_t arContext)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arContext);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t callResult1 = Actor_DoesFly(value2);
    if (static_cast<uint8_t>(callResult1) == 0) {
        return callResult1;
    }
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value2 + 0x130);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arContext + 0x8);
    if ((value4 & 0x1c000) != 0xc000) {
        const uint64_t callResult2 = Actor_StartFlight(value2, FLY_STATE_CRUISING);
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value5 + 0x10);
        if (value7 == 0) {
            return callResult2;
        }
        *reinterpret_cast<uint64_t*>(value5 + 0x10) = 0;
        const uint32_t atomicValue9 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value7 + 0x8)->fetch_sub(1) - 1);
        if (atomicValue9 != 0) {
            return callResult2;
        }
        const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value7);
        const uint64_t callResult3 = reinterpret_cast<DispatchInterface_66*>(value7)->Invoke(1);
        return callResult3;
    }
    const uint64_t callResult2 = Actor_StartFlight(value2, FLY_STATE_HOVERING);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value5 + 0x10);
    if (value7 == 0) {
        return callResult2;
    }
    *reinterpret_cast<uint64_t*>(value5 + 0x10) = 0;
    const uint32_t atomicValue9 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value7 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue9 != 0) {
        return callResult2;
    }
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value7);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_66*>(value7)->Invoke(1);
    return callResult3;
}

// @f4 0x1406e5440  shared/ai/BGSProcedureHover.cpp:238
namespace ns_BGSProcedureHover_GetContinueWhenDone {
class BGSProcedureHover;

bool BGSProcedureHover_GetContinueWhenDone(const BGSProcedureHover*)
{
    return true;
}
}   // namespace ns_BGSProcedureHover_GetContinueWhenDone

// @f4 0x1406e5450  shared/ai/BGSProcedureHover.cpp:248
namespace ns_BGSProcedureHover_Process {
// The target object, with the state word far into it.

// A helper object exposing a virtual test.
struct Helper
{
    void** vtable;            // 0x00
};

// The parameter pair.
struct BGSProcessContext
{
    Actor** rParams;          // 0x00
    struct Holder* rExecState;    // 0x08
    unsigned char pad10[0x10];
};

struct Holder
{
    unsigned char pad08[8];
    Helper* helper;           // 0x08
};

// The procedure object.
struct BGSProcedureHover
{
    void** vtable;            // 0x00
};

typedef bool (*HelperTest)(Helper* helper);
typedef void (*SelfSlot)(BGSProcedureHover* self, BGSProcessContext* param);

extern "C" int32_t Actor_GetProcessLevel(Actor* object);
extern "C" void BGSProcessContext_SetNodeFailed(BGSProcessContext* param);
extern "C" void BGSProcedureHover_ProcessHigh(BGSProcedureHover* self, BGSProcessContext* param);
extern "C" void BGSProcedureHover_ProcessLow(BGSProcedureHover* self, BGSProcessContext* param);

// Runs the hover procedure for the current state.
extern "C" void BGSProcedureHover_Process(BGSProcedureHover* self, BGSProcessContext* arContext)
{
    Actor* object = *arContext->rParams;
    Holder* holder = arContext->rExecState;
    void* state = object->pCurrentProcess;
    Helper* helper = holder->helper;
    if (helper == 0 || !((HelperTest)helper->vtable[19])(helper))
        ((SelfSlot)self->vtable[9])(self, arContext);

    helper = holder->helper;
    if (helper == 0 || !((HelperTest)helper->vtable[19])(helper))
    {
        BGSProcessContext_SetNodeFailed(arContext);
        return;
    }

    if (state == 0)
        return;

    int32_t value = Actor_GetProcessLevel(object);
    if (value < 0)
        return;
    if (value > 1)
    {
        if (value <= 3)
            BGSProcedureHover_ProcessLow(self, arContext);
    }
    else
    {
        BGSProcedureHover_ProcessHigh(self, arContext);
    }
}
}   // namespace ns_BGSProcedureHover_Process

// @f4 0x1406e5520  shared/ai/BGSProcedureHover.cpp:88
namespace ns_BGSProcedureHover_InitSDM {
class BGSProcedureHover; // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureHover, IProcedure>        ProcedureHoverCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureHoverParamTypes;
extern "C" uint64_t      autoRegBGSProcedureHover;
extern "C" uint32_t      S17_BGSProcedureHover;
extern "C" void          atexit_BGSProcedureHover_InitSDM_autoRegBGSProcedureHover();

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

void RegisterProcedureHoverFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedureHoverParamTypes.Assign( "Hover" );

    if ( ( S17_BGSProcedureHover & 1 ) == 0 )
    {
        S17_BGSProcedureHover |= 1;
        void* self = new ( &autoRegBGSProcedureHover )
            AutoRegisterFactory<ProcedureHoverCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedureHoverParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedureHoverParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedureHover ) AutoRegisterCreator<BGSProcedureHover, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedureHover_InitSDM_autoRegBGSProcedureHover );
    }
}
}   // namespace ns_BGSProcedureHover_InitSDM

// @f4 0x1406e5f60  shared/ai/BGSProcedureHover.cpp:415
namespace ns_BGSProcedureHoverExecState_ctor {
struct BGSProcedureHoverExecState
{
	void** pVtable;
	unsigned __int64 pTargetLocation;
	unsigned __int64 spPathRequest;
	unsigned char bHasPathingRequest;
};
extern void* BGSProcedureHoverExecState_vftable[];

BGSProcedureHoverExecState* BGSProcedureHoverExecState_ctor(BGSProcedureHoverExecState* apThis)
{
	apThis->pVtable = BGSProcedureHoverExecState_vftable;
	apThis->pTargetLocation = 0;
	apThis->spPathRequest = 0;
	apThis->bHasPathingRequest = 0;
	return apThis;
}
}   // namespace ns_BGSProcedureHoverExecState_ctor

// @f4 0x1406e5f90  shared/ai/BGSProcedureHover.cpp:596
namespace ns_BGSProcedureHoverExecState_dtor {
struct PathingRequest {
    virtual void* Destroy(uint32_t flags) throw();
    volatile long refCount;
    int pad;
};

struct IProcedureTreeExecState {
    virtual ~IProcedureTreeExecState() throw() {}
};

struct BGSProcedureHoverExecState : IProcedureTreeExecState {
    char pad[8];
    PathingRequest* ref;

    void BGSProcedureHoverExecState_RecycleChildren() throw();
    virtual ~BGSProcedureHoverExecState() throw();
};

BGSProcedureHoverExecState::~BGSProcedureHoverExecState() throw() {
    BGSProcedureHoverExecState_RecycleChildren();
    PathingRequest* r = ref;
    if (r && _InterlockedDecrement((long*)&r->refCount) == 0)
        r->Destroy(1);
}
}   // namespace ns_BGSProcedureHoverExecState_dtor

// @f4 0x1406e5fe0  shared/ai/BGSProcedureHover.cpp:589
namespace ns_BGSProcedureHoverExecState_CleanUp {
// src: RTTI .?AVBGSProcedureHoverExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureHoverExecState {
public:
    virtual void CleanUp();  // vtable slot 1
};

// Does nothing in this class.
void BGSProcedureHoverExecState::CleanUp()
{
}
}   // namespace ns_BGSProcedureHoverExecState_CleanUp

// @f4 0x1406e5ff0  shared/ai/BGSProcedureHover.cpp:602
namespace ns_BGSProcedureHoverExecState_RecycleChildren {
extern "C" void* BSTSingletonImplicit_QInstance_IAIWorldLocation();
extern "C" void* BSTFactoryManager_GetFactory_IAIWorldLocation(void* a, void* b);

class IAIWorldLocation;
struct BGSProcedureHoverExecState {
    uint64_t unk00;
    IAIWorldLocation* pTargetLocation;
};

extern "C" void BGSProcedureHoverExecState_RecycleChildren(BGSProcedureHoverExecState* self)
{
    void* p = self->pTargetLocation;
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(p);
        typedef void* (*FnB8)(void*);
        void* r = reinterpret_cast<FnB8>(vtable[0x17])(p);
        void* a = BSTSingletonImplicit_QInstance_IAIWorldLocation();
        void* b = BSTFactoryManager_GetFactory_IAIWorldLocation(a, r);
        if (b != nullptr) {
            void** vt = *reinterpret_cast<void***>(b);
            typedef void (*Fn10)(void*, void*);
            reinterpret_cast<Fn10>(vt[2])(b, p);
        }
        self->pTargetLocation = nullptr;
    } else {
        self->pTargetLocation = nullptr;
    }
}
}   // namespace ns_BGSProcedureHoverExecState_RecycleChildren

// @f4 0x1406e6070  shared/ai/BGSProcedureHover.cpp:527
namespace ns_BGSProcedureHoverExecState_SaveGame {
class BGSSaveFormBuffer;
class CustomActorPackageData;
class PathingRequest;
class BSTSmartPointerIntrusiveRefCount;

// src: RTTI
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    // src: PC_PDB_2019 0x140d09b30
    void SaveString(const char* text, unsigned int flags);

    // src: reasoned names for the growable save buffer
    unsigned char* pBuffer;
    unsigned int uiCapacity;
    unsigned int uiPosition;

    void SaveData(const unsigned char* pData, unsigned int uiSize, unsigned int uiFlags)
    {
        if (uiSize != 1 || uiFlags != 0)
        {
            SaveDataToBuffer(pData, uiSize, uiFlags, false);
            return;
        }
        const unsigned char cData = *pData;
        unsigned int uiEnd = uiPosition + 1;
        if (uiEnd > uiCapacity)
            ExpandBuffer(uiEnd);
        pBuffer[uiPosition] = cData;
        uiPosition = uiEnd;
    }

protected:
    // src: PC_PDB_2019 0x140d0a090
    void SaveDataToBuffer(const void* data, unsigned int size, unsigned int flags, bool useEndian);

    // src: PC_PDB_2019 0x140d0a110
    void ExpandBuffer(unsigned int requiredSize);
};

// src: PC_PDB_2019 0x1406e6070
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    using BGSSaveGameBuffer::ExpandBuffer;
};

// src: RTTI
class IAIWorldLocation
{
    // src: reasoned names for unidentified virtual entries preceding serialization
    virtual ~IAIWorldLocation();
    virtual void UnidentifiedVirtual01();
    virtual void UnidentifiedVirtual02();
    virtual void UnidentifiedVirtual03();
    virtual void UnidentifiedVirtual04();
    virtual void UnidentifiedVirtual05();
    virtual void UnidentifiedVirtual06();
    virtual void UnidentifiedVirtual07();
    virtual void UnidentifiedVirtual08();
    virtual void UnidentifiedVirtual09();
    virtual void UnidentifiedVirtual10();
    virtual void UnidentifiedVirtual11();
    virtual void UnidentifiedVirtual12();
    virtual void UnidentifiedVirtual13();
    virtual void UnidentifiedVirtual14();
    virtual void UnidentifiedVirtual15();
    virtual void UnidentifiedVirtual16();
    virtual void UnidentifiedVirtual17();
    virtual void UnidentifiedVirtual18();
    virtual void UnidentifiedVirtual19();
    virtual void UnidentifiedVirtual20();
    virtual void UnidentifiedVirtual21();
    virtual void UnidentifiedVirtual22();

public:
    // src: reasoned name for the serialized location type identifier
    virtual const BSFixedString& GetTypeName() const;
    // src: PC_PDB_2019 0x140009460
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
};

// src: PC_PDB_2019 0x1406e6070
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* pObject; // src: reasoned name for the stored pointer
};

// src: PC_PDB_2019 0x1406e6070
class BGSProcedureHoverExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*);

private:
    const IAIWorldLocation* pTargetLocation;
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spPathRequest;
    bool bHasPathingRequest;
};

// src: PC_PDB_2019 0x1406e6070
void BGSProcedureHoverExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*)
{
    bool bhasTargetLocation = pTargetLocation != 0;
    apSaveGameBuffer->SaveData(reinterpret_cast<const unsigned char*>(&bhasTargetLocation),
                               sizeof(bhasTargetLocation), 0);

    if (bhasTargetLocation)
    {
        apSaveGameBuffer->SaveString(pTargetLocation->GetTypeName().QString(), 0);
        pTargetLocation->SaveGame(apSaveGameBuffer);
    }

    const bool bHasRequest = spPathRequest.pObject != 0;
    bHasPathingRequest = bHasRequest;

    unsigned int uiEnd = apSaveGameBuffer->uiPosition + sizeof(bHasRequest);
    if (uiEnd > apSaveGameBuffer->uiCapacity)
        apSaveGameBuffer->ExpandBuffer(uiEnd);
    memcpy(apSaveGameBuffer->pBuffer + apSaveGameBuffer->uiPosition, &bHasRequest, sizeof(bHasRequest));
    apSaveGameBuffer->uiPosition = uiEnd;
}
}   // namespace ns_BGSProcedureHoverExecState_SaveGame

// @f4 0x1406e6140  shared/ai/BGSProcedureHover.cpp:544
namespace ns_BGSProcedureHoverExecState_LoadGame {
// src: symbol map (BSFixedString); constructor and destructor are out of line
class BSFixedString
{
public:
    void BSFixedString_ctor();       // constructor (empty string)
    void BSFixedString_dtor();       // destructor

    const char* m_data;
};

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    void LoadStringA(BSFixedString& string);                     // loads a pooled string
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

class CustomActorPackageData;

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void Clone();
    virtual void RecycleChildren();
    virtual void IsInSameSpaceAs();
    virtual void GetRefDistanceSqFrom();
    virtual void IsRefAt();
    virtual void GetOrientation();
    virtual void GetLocationCoord();
    virtual void GetParentCell();
    virtual void GetWorldSpace();
    virtual void GetOuterBoundRadius();
    virtual void GetRadius();
    virtual void IsMobile();
    virtual void GetPathingShouldOrientAtEnd();
    virtual void GetPreferSoftPathing();
    virtual void GetPathingOrientAtEndTolerance();
    virtual void GetWorldLocation();
    virtual void IsSpherical();
    virtual void GetAsRef();
    virtual void IsValid();
    virtual void IsAirborne();
    virtual void GetHeight();
    virtual void SetRadius();
    virtual void QType();
    virtual void SaveGame();
    // src: reasoned name (slot 25, reads the location back)
    virtual void LoadGame(BGSLoadFormBuffer* buffer);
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
        BSCRC32::GenerateCRC(hash, (uint64_t)key.m_data, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.m_data == key.m_data) {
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
    void reset()
    {
        T* pointer = m_pointer;
        if (pointer) {
            m_pointer = 0;
            if (_InterlockedDecrement(&pointer->m_refCount) == 0)
                delete pointer;
        }
    }

    T* m_pointer;
};


// src: PC_PDB_2019 (BGSProcedureHoverExecState)
class BGSProcedureHoverExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pTargetLocation;            // 08
    BSTSmartPointer<BSPathingRequest> spPathRequest;    // 10
    bool bHasPathingRequest;                            // 18
};

// src: PC_PDB_2019 0x1406e6140
void BGSProcedureHoverExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*)
{
    bool bhasTargetLocation;
    apLoadGameBuffer->LoadDataEndian(&bhasTargetLocation, sizeof(bhasTargetLocation), sizeof(bhasTargetLocation));
    if (bhasTargetLocation) {
        BSFixedString string;
        string.BSFixedString_ctor();
        apLoadGameBuffer->LoadStringA(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pTargetLocation = location;
        string.BSFixedString_dtor();
    }
    apLoadGameBuffer->LoadDataEndian(&bHasPathingRequest, sizeof(bHasPathingRequest), sizeof(bHasPathingRequest));
    spPathRequest.reset();
}
}   // namespace ns_BGSProcedureHoverExecState_LoadGame

// @f4 0x1406e6370  game/ai/AIProcess.h:1380
namespace ns_BGSProcedureHover_lambda_12e4df1f_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureHover_lambda_12e4df1f_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureHover_lambda_12e4df1f_operator_call

// @f4 0x1406e63a0  game/ai/AIProcess.h:1395
namespace ns_BGSProcedureHover_lambda_bf8a5578_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureHover_lambda_bf8a5578_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureHover_lambda_bf8a5578_operator_call

// @f4 0x1406e63c0  shared/ai/BGSProcedureHover.cpp:53
namespace ns_UpdateActorSpeed {
struct Actor;
struct ActorProcess;
struct AnimationState;

struct ActorPackage
{
    unsigned char animationState[0x24];
    uint32_t iModifiedPackageFlag;
    unsigned char blendState[3];
    uint8_t ucPreferredSpeed;

    bool HasActiveSlot() const { return (static_cast<uint8_t>(iModifiedPackageFlag >> 13) & 1) != 0; }
};

ActorPackage* AIProcess_GetActorPackageThatIsRunning(ActorProcess* process);
uint16_t ActorState_GetMoveModeForMaxSpeed(AnimationState* animation, uint8_t slot);
void AIProcess_SetActorsAnimation(ActorProcess* process, Actor* actor, uint32_t state, bool refresh);

struct Actor
{
    unsigned char referenceState[0x128];
    unsigned char animationState[0x1d8];
    ActorProcess* process;

    void UpdateActorSpeed();
};

void Actor::UpdateActorSpeed()
{
    ActorProcess* currentProcess = process;
    if (currentProcess)
    {
        ActorPackage* animation = AIProcess_GetActorPackageThatIsRunning(currentProcess);
        const uint32_t state = animation && animation->HasActiveSlot()
            ? ActorState_GetMoveModeForMaxSpeed(reinterpret_cast<AnimationState*>(animationState), animation->ucPreferredSpeed)
            : 0x41;
        AIProcess_SetActorsAnimation(currentProcess, this, state, true);
    }
}
}   // namespace ns_UpdateActorSpeed

// @f4 0x1406e6440  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureHover_lambda_4942424a_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureHover_lambda_4942424a_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureHover_lambda_4942424a_operator_call

// @f4 0x1406e64c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureHover_lambda_fb6d0ce5_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureHover_lambda_fb6d0ce5_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureHover_lambda_fb6d0ce5_operator_call

// @f4 0x1406e6570  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureHover_lambda_4d3dcacd_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProcedureHover_lambda_4d3dcacd_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureHover_lambda_4d3dcacd_operator_call

// @f4 0x1406e6590  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureHover_lambda_4d3dcacd_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedureHover_lambda_4d3dcacd_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureHover_lambda_4d3dcacd_helper_func_cdecl

// @f4 0x1406e65e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureHover_lambda_01623603_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureHover_lambda_01623603_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSProcedureHover_lambda_01623603_operator_call

// @f4 0x1406e6630  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureHover_lambda_01623603_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureHover_lambda_01623603_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSProcedureHover_lambda_01623603_helper_func_cdecl

// @f4 0x1406e66b0  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureHover_lambda_98ec8053_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureHover_lambda_98ec8053_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureHover_lambda_98ec8053_operator_call

// @f4 0x1406e66f0  game/ai/AIProcess.h:1453
namespace ns_BGSProcedureHover_lambda_59a2f945_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSProcedureHover_lambda_59a2f945_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureHover_lambda_59a2f945_operator_call

// @f4 0x1406e6730  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureHover_lambda_69c2e783_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureHover_lambda_69c2e783_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureHover_lambda_69c2e783_operator_call

// @f4 0x1406e6780  bssystem/BSTSmartPointer.h:224
namespace ns_BSTSmartPointer_operator_assign_PathingRequestFlyHover {
struct PathingRequest
{
	virtual void* Dtor(unsigned int auiFlags);
	long uiRefCount;
};

PathingRequest** BSTSmartPointer_operator_assign_PathingRequestFlyHover(PathingRequest** apThis, PathingRequest* const* aRhs)
{
	PathingRequest* pNew = *aRhs;
	PathingRequest* pOld = *apThis;
	if (pNew)
		_InterlockedIncrement(&pNew->uiRefCount);
	*apThis = pNew;
	if (pOld && !_InterlockedDecrement(&pOld->uiRefCount))
		pOld->Dtor(1);
	return apThis;
}
}   // namespace ns_BSTSmartPointer_operator_assign_PathingRequestFlyHover

// @f4 0x1406e67c0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSProcedureHover {
class BGSProcedureHover;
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
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHover, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureHover, IProcedure > {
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
class AutoRegisterCreator<BGSProcedureHover, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHover, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureHover, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHover, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureHover

// @f4 0x1406e6810  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGSProcedureHover {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_BGSProcedureHover;

FactoryBase* BSTSingletonImplicit_QInstance_IProcedure(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSProcedureHover(AutoRegisterFactory* object, void* aIdentifier) {
    object->vtable = &AutoRegisterFactory_vftable_BGSProcedureHover;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_IProcedure(object);
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(&base->field_08, aIdentifier, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedureHover

// @f4 0x1406e6860
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureHoverParamTypes_ctor {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureHoverParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureHoverParamTypes[];  // src: RTTI (the template argument)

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

template BGSProcedureTyped<BGSProcedureBase, kProcedureHoverParamTypes>::BGSProcedureTyped();
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureHoverParamTypes_ctor

// @f4 0x1406e68f0  shared/ai/BGSProcedureHover.h:50
namespace ns_BGSProcedureHover_ctor {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureHover)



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
class BGSProcedureHover : public BGSProcedureBase
{
public:
    BGSProcedureHover();
};

BGSProcedureHover::BGSProcedureHover()
{
}
}   // namespace ns_BGSProcedureHover_ctor

// @f4 0x1406e6a20
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureHover {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureHover(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureHover

// @f4 0x1406e6a70
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureHover {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureHover(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureHover

// @f4 0x1406e6ac0
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureHoverParamTypes {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_dtor_kProcedureHoverParamTypes(void* apArg1, int apArg2)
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
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureHoverParamTypes

// @f4 0x1406e6b20
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureHoverExecState {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSProcedureHoverExecState(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureHoverExecState

// @f4 0x1406e6b70
namespace ns_BSTDerivedCreator_BGSProcedureHover_IProcedure_scalar_deleting_dtor {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}


// Factory creator interface (RTTI name IBSTCreator<T>).
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// BSTDerivedCreator<BGSProcedureHover, IProcedure> (RTTI name).
class ProcedureHoverCreator : public IBSTCreator<IProcedure>
{
public:
    ProcedureHoverCreator* BSTDerivedCreator_BGSProcedureHover_IProcedure_scalar_deleting_dtor(uint32_t flags);
};

// Deleting destructor: tears down to the creator interface and frees the object when asked to.
ProcedureHoverCreator* ProcedureHoverCreator::BSTDerivedCreator_BGSProcedureHover_IProcedure_scalar_deleting_dtor(uint32_t flags)
{
    this->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureHover_IProcedure_scalar_deleting_dtor

// @f4 0x1406e6bc0
namespace ns_BGSProcedureHover_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureHover, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureHover
{
public:
	virtual ~BGSProcedureHover() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureHover_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedureHover::BGSProcedureHover_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedureHover::~BGSProcedureHover();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedureHover_scalar_deleting_dtor

// @f4 0x1406e6c20
namespace ns_BGSProcedureHoverExecState_scalar_deleting_dtor {
struct BGSProcedureHoverExecState;
struct PathingRequest;

struct BGSProcedureHoverExecState
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    PathingRequest* spPathRequest; // +0x10
};

struct PathingRequest
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char IProcedureTreeExecState_vftable[];
extern unsigned char BGSProcedureHoverExecState_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BGSProcedureHoverExecState_RecycleChildren(BGSProcedureHoverExecState*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureHoverExecState_scalar_deleting_dtor(BGSProcedureHoverExecState* apArg1, int apArg2)
{
    apArg1->m0 = BGSProcedureHoverExecState_vftable;
    BGSProcedureHoverExecState_RecycleChildren(apArg1, apArg2);
    if (apArg1->spPathRequest != 0)
    {
        PathingRequest* value2 = apArg1->spPathRequest;
        if (_InterlockedDecrement((long*)&apArg1->spPathRequest->uiRefCount) == 0)
        {
            value2->vf0(1);
        }
    }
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
}   // namespace ns_BGSProcedureHoverExecState_scalar_deleting_dtor

// @f4 0x1406e6d60  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSProcedureHover_IProcedure_Destroy(void*, IProcedure* product)
{
    delete product;
}
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406e6d80  shared/ai/BGSProcedure.h:354
namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureHoverParamTypes {
extern const BGSProcedureParamInfo kProcedureHoverParamTypes_2[];

uint8_t BGSProcedureTyped_GetParamRequired_kProcedureHoverParamTypes(const void*, uint32_t iparamIndex)
{
    return kProcedureHoverParamTypes_2[iparamIndex].type;
}
}   // namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureHoverParamTypes

// @f4 0x1406e6da0  bspathfinding/IMovementState.h:113
namespace ns_IMovementState_IsHovering {
struct IMovementState;

struct IMovementState
{
    virtual void vf0();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual void DoGetCurrentMaxSpeeds();
    virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength();
    virtual void DoGetMovementHeight();
    virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight();
    virtual void DoGetPathingRadius();
    virtual void DoMakeDefaultMovementParameters();
    virtual void DoGetDefaultMovementParameters();
    virtual void DoGetFlightAngleGain();
    virtual void DoGetCharacterState();
    virtual void DoGetUseVelocityObstacles();
    virtual void DoGetCollisionFilter();
    virtual void DoCanRotate();
    virtual void DoUpdatePathingRequest();
    virtual void DoGetFaceTargetSource();
    virtual void DoGetFaceTargetAllowRoll();
    virtual void DoShouldDecelerateToStop();
    virtual void DoGetMaxAngles();
    virtual void DoGetLookingLocation();
    virtual void DoGetSprinting();
    virtual void DoIsHovering();
    void IsHovering();
};


void IMovementState::IsHovering()
{
    DoIsHovering();
}
}   // namespace ns_IMovementState_IsHovering

// @f4 0x1406e6db0  shared/ai/BGSProcedure.h:342
namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureHoverParamTypes {
extern const BGSProcedureParamInfo kProcedureHoverParamTypes_2[];

const char* BGSProcedureTyped_QExpectedParamName_kProcedureHoverParamTypes(const void*, uint32_t iparamIndex)
{
    return kProcedureHoverParamTypes_2[iparamIndex].name;
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureHoverParamTypes

// @f4 0x1406e6dd0  shared/ai/BGSProcedure.h:336
extern "C" {
    extern void* kProcedureHoverParamTypes_0_pTypeCheck[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType_kProcedureHoverParamTypes(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return kProcedureHoverParamTypes_0_pTypeCheck[index];
}

// @f4 0x1406e6df0  shared/ai/BGSProcedure.h:348
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureHoverParamTypes {
// BGSProcedureTyped_QExpectedParamTypeName_kProcedureHoverParamTypes: calls virtual function 1 of the object in entry a_index of the table kProcedureHoverParamTypes_0_pTypeCheck.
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

extern Entry kProcedureHoverParamTypes_0_pTypeCheck[];

struct Object {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_kProcedureHoverParamTypes(uint32_t a_index);
};

void Object::BGSProcedureTyped_QExpectedParamTypeName_kProcedureHoverParamTypes(uint32_t iparamIndex)
{
    kProcedureHoverParamTypes_0_pTypeCheck[iparamIndex].object->GetTypeName();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureHoverParamTypes

// @f4 0x1406e6e10  shared/ai/BGSProcedure.h:313
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureHoverParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureHoverParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureHoverParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureHoverParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureHoverParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureHoverParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureHoverParamTypes_QType

// @f4 0x1406e6e20  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_QType {
class BSFixedString;
extern BSFixedString BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_TypeName;

class BGSProcedureHoverExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureHoverExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureHoverExecState, IProcedureTreeExecState>::QType() const
{
    return BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_QType

// @f4 0x1406e6e30  shared/ai/BGSProcedure.h:314
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureHoverParamTypes_QTypeS {
// Returns the address of the static data object bound at this address.
extern "C" const char BGSProcedureTyped_ProcedureTypeName_kProcedureHoverParamTypes;

const char* BGSProcedureTyped_BGSProcedureBase_kProcedureHoverParamTypes_QTypeS()
{
    return &BGSProcedureTyped_ProcedureTypeName_kProcedureHoverParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureHoverParamTypes_QTypeS

// @f4 0x1406e6e40  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_PathingRequestFlyHover_Release {
struct PathingRequestFlyHover
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long uiRefCount;
};

void BSTSmartPointerIntrusiveRefCount_PathingRequestFlyHover_Release(PathingRequestFlyHover* apPtr)
{
	if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
		apPtr->Dtor(1);
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_PathingRequestFlyHover_Release

// @f4 0x1406e6e60  bspathfinding/BSPathingRequest.h:260
namespace ns_BSPathingRequest_SetFaceTarget {
struct BSPathingRequest;

struct BSPathingRequest
{
    uint8_t pad0[0x48];
    unsigned char m48; // +0x48
    void SetFaceTarget();
};

void BSPathingGoal_SetFaceTarget(void*);

void BSPathingRequest::SetFaceTarget()
{
    BSPathingGoal_SetFaceTarget(&m48);
}
}   // namespace ns_BSPathingRequest_SetFaceTarget

// @f4 0x142a5cb70  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureHover {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureHover();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureHover() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureHover);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureHover

// @f4 0x142a5cba0  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureHover(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a5cbb0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureHover {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureHover;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureHover(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureHover);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureHover

// @f4 0x142a5cbc0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureHover {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureHover;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureHover(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureHover);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureHover

// @f4 0x142a5cbd0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureHover {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureHover();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureHover()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureHover);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureHover

// @f4 0x142a5cbe0  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureHover;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureHover(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureHover);
}

// @f4 0x142a5cbf0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureHover {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureHover();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureHover()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureHover);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureHover

// @f4 0x142a5cc10  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureHoverParamTypes_BGSProcedureHover {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureHoverParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureHoverParamTypes_BGSProcedureHover();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureHoverParamTypes_BGSProcedureHover()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureHoverParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureHoverParamTypes_BGSProcedureHover);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureHoverParamTypes_BGSProcedureHover

// @f4 0x142a5cc30  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureHover {
extern unsigned char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureHover();

void init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureHover()
{
    BSFixedString_ctor(BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureHover);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureHover

// @f4 0x142a5cc50  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureHover {
extern unsigned char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureHover();

void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureHover()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureHover);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureHover

// @f4 0x142a5cc70  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_TypeName {
extern unsigned char BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_TypeName();

void init_BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_TypeName()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_TypeName);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_TypeName

// @f4 0x142a5cc90  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureHover {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeProcedure[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureHover();

void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureHover()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureHover);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureHover

// @f4 0x142a5ccb0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureHover {
extern unsigned char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureHover();

void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureHover()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureHover);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureHover

// @f4 0x142a5ccd0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureHover {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureHover();

void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureHover()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureHover);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureHover

// @f4 0x142a5ccf0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureHover {
extern unsigned char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureHover();

void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureHover()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureHover);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureHover

// @f4 0x142a5cd10  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureHover {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureHover();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureHover()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureHover);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureHover

// @f4 0x142a5cd30  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureHover {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureHover();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureHover()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureHover);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureHover

// @f4 0x142a5cd50  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureHover {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureHover();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureHover()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureHover);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureHover

// @f4 0x142a5cd70  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureHover {
extern unsigned char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureHover();

void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureHover()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureHover);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureHover

// @f4 0x142a5cd90  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureHover {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureHover();

void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureHover()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureHover);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureHover

// @f4 0x142a5cdb0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSProcedureHover {
extern float DEG_1_BGSProcedureHover;
extern float real_41700000;
extern float DEG_15_BGSProcedureHover;

void init_DEG_15_BGSProcedureHover()
{
	DEG_15_BGSProcedureHover = real_41700000 * DEG_1_BGSProcedureHover;
}
}   // namespace ns_init_DEG_15_BGSProcedureHover

// @f4 0x142a5cdd0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BGSProcedureHover;
extern float DEG_1_BGSProcedureHover;

void init_DEG_1_BGSProcedureHover()
{
    DEG_1_BGSProcedureHover = DEG_TO_RAD_BGSProcedureHover;
}

// @f4 0x142a5cdf0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSProcedureHover[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureHover()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedureHover, 0);
}

// @f4 0x142a5ce00  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureHover {
extern float fHk2BSScaleSC_BGSProcedureHover;
extern float fBS2HkScaleSC_BGSProcedureHover;

float init_bhkConvert_fBS2HkScaleSC_BGSProcedureHover()
{
    fBS2HkScaleSC_BGSProcedureHover = 1.0f / fHk2BSScaleSC_BGSProcedureHover;
    return 1.0f / fHk2BSScaleSC_BGSProcedureHover;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureHover

// @f4 0x142a5ce20  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureHover {
extern float DEG_15_BGSProcedureHover;
extern float fMaxAngleToConsiderForwardC_BGSProcedureHover;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureHover()
{
    fMaxAngleToConsiderForwardC_BGSProcedureHover = DEG_15_BGSProcedureHover;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureHover

// @f4 0x142a5ce40  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureHover {
extern float DEG_15_BGSProcedureHover;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureHover;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureHover()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureHover = DEG_15_BGSProcedureHover;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureHover

// @f4 0x142a5ce60  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureHover {
extern float DEG_1_BGSProcedureHover;
extern float fSmallAngleS_BGSProcedureHover;

void init_Movement_Constants_fSmallAngleS_BGSProcedureHover()
{
    fSmallAngleS_BGSProcedureHover = DEG_1_BGSProcedureHover;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureHover

// @f4 0x142a5ce80  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureHover {
extern float DEG_1_BGSProcedureHover;
extern float fSmallAngleSpeedS_BGSProcedureHover;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureHover()
{
    fSmallAngleSpeedS_BGSProcedureHover = DEG_1_BGSProcedureHover;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureHover

// @f4 0x142a5cea0  shared/ai/BGSProcedureHover.cpp:78
namespace ns_init_kProcedureHoverParamTypes {
extern const char* kProcedureHoverParamTypes_1_pParamName;
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat;
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation;
extern unsigned char BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable[];
extern unsigned char BGSPackageDataTypeCheck_vftable_BGSPackageDataLocation[];
extern unsigned char kProcedureHoverParamTypes_0_bRequired;
extern unsigned char kProcedureHoverParamTypes_1_bRequired;
extern void* kProcedureHoverParamTypes_0_pTypeCheck;
extern void* kProcedureHoverParamTypes_1_pTypeCheck;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
void* atexit_atonexit(void (*)());
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat();
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation();

void* init_kProcedureHoverParamTypes()
{
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation | 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation = BGSPackageDataTypeCheck_vftable_BGSPackageDataLocation;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation);
    }
    kProcedureHoverParamTypes_0_bRequired = 1;
    kProcedureHoverParamTypes_0_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
    kProcedureHoverParamTypes_1_pParamName = "Height";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat | 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat = BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureHoverParamTypes_1_bRequired = 1;
    kProcedureHoverParamTypes_1_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    return &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
}
}   // namespace ns_init_kProcedureHoverParamTypes

// @f4 0x142a5cf40  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureHover {
extern float fBS2HkScaleSC_BGSProcedureHover;
extern float vBS2HkScaleSC_BGSProcedureHover;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcedureHover;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcedureHover;

void init_bhkConvert_vBS2HkScaleSC_BGSProcedureHover()
{
    const float value = fBS2HkScaleSC_BGSProcedureHover;
    vBS2HkScaleSC_BGSProcedureHover = value;
    vBS2HkScaleSC_m128_f32_1_BGSProcedureHover = value;
    vBS2HkScaleSC_m128_f32_2_BGSProcedureHover = value;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureHover

// @f4 0x142a5cf70  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureHover {
extern float fHk2BSScaleSC_BGSProcedureHover;
extern float vHk2BSScaleSC_BGSProcedureHover;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcedureHover;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcedureHover;

void init_bhkConvert_vHk2BSScaleSC_BGSProcedureHover()
{
	vHk2BSScaleSC_BGSProcedureHover = fHk2BSScaleSC_BGSProcedureHover;
	vHk2BSScaleSC_m128_f32_1_BGSProcedureHover = fHk2BSScaleSC_BGSProcedureHover;
	vHk2BSScaleSC_m128_f32_2_BGSProcedureHover = fHk2BSScaleSC_BGSProcedureHover;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureHover

// @f4 0x142bbab20
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bbab80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureHover {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureHover()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureHover

// @f4 0x142bbab90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureHover {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureHover()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureHover

// @f4 0x142bbaba0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureHover {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureHover()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureHover

// @f4 0x142bbabb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureHover {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureHover()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureHover

// @f4 0x142bbabc0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureHover {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureHover() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureHover

// @f4 0x142bbabd0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureHoverParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureHoverParamTypes_BGSProcedureHover() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureHoverParamTypes); }

// @f4 0x142bbabe0
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureHover {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureHover() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureHover

// @f4 0x142bbabf0
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureHover {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureHover() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureHover

// @f4 0x142bbac00
namespace ns_atexit_BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_TypeName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_TypeName() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_TypeName

// @f4 0x142bbac10
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureHover {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureHover() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureHover

// @f4 0x142bbac20
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureHover {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureHover() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureHover

// @f4 0x142bbac30
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureHover {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureHover() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureHover

// @f4 0x142bbac40
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureHover {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureHover() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureHover

// @f4 0x142bbac50
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureHover {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureHover() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureHover

// @f4 0x142bbac60
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureHover {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureHover() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureHover

// @f4 0x142bbac70
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureHover {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureHover() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureHover

// @f4 0x142bbac80
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureHover {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureHover() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureHover

// @f4 0x142bbac90
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureHover {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureHover() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureHover

// @f4 0x142bbaca0
namespace ns_atexit_BGSProcedureHover_InitSDM_autoRegBGSProcedureHover {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedureHover;

void atexit_BGSProcedureHover_InitSDM_autoRegBGSProcedureHover()
{
    autoRegBGSProcedureHover = &IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_atexit_BGSProcedureHover_InitSDM_autoRegBGSProcedureHover
