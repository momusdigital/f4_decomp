// Functions of shared/ai/BGSProcedureOrbit in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include <stdint.h>
#include "shared/AutoRegisterFactory.h"
#include "shared/BGSProcedureParamInfo.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/EntryManager.h"
#include "shared/FactoryBase.h"
#include "shared/Form.h"
#include "shared/IProcedure.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/BGSPackageDataList.h"
#include "shared/IBSTCreator.h"
#include "BSTSingletonImplicit.h"
#include "shared/BSPathingRequest.h"
#include "shared/IProcedureTreeExecState.h"
#include "BSFixedString.h"
#include "types/TESObjectCELL.h"
#include "AIProcess.h"
#include "types/CustomActorPackageData.h"
#include "shared/IAIWorldLocation.h"
#include "enums/BSContainer.h"
#include "enums/FLY_STATE.h"

// @f4 0x1406ea100  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSProcedureOrbit_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1406ea120  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSProcedureOrbit_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSProcedureOrbit_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x1406ea160  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSProcedureOrbit_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1406ea170  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureOrbit_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureOrbit_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureOrbit_lambda_3917b636_operator_call

// @f4 0x1406ea1c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureOrbit_lambda_4b841932_operator_call {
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
bool BGSProcedureOrbit_lambda_4b841932_operator_call(void* unused, Record** aHandle)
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
}   // namespace ns_BGSProcedureOrbit_lambda_4b841932_operator_call

// @f4 0x1406ea210  shared/ai/BGSProcedureOrbit.cpp:69
namespace ns_BGSProcedureOrbit_GetNumParamsExpected {
// src: RTTI .?AVBGSProcedureOrbit@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureOrbit {
public:
    virtual uint32_t GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureOrbit_GetContinueWhenDone();  // vtable slot 23
};

// Returns the constant 5 for this class.
uint32_t BGSProcedureOrbit::GetNumParamsExpected()
{
    return 5;
}
}   // namespace ns_BGSProcedureOrbit_GetNumParamsExpected

// @f4 0x1406ea220  shared/ai/BGSProcedureOrbit.cpp:88
namespace ns_BGSProcedureOrbit_InitExecState {
class IAIWorldLocation {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual bool IsActive();
};

struct Inner {
    uint64_t unk00;
    IAIWorldLocation* mover;
};

struct ActorPackage {
    __forceinline bool IsQueued() const {
        return ((iModifiedPackageFlag >> 13) & 1) != 0;
    }
    __forceinline uint8_t GetSlot() const {
        return slot;
    }
    uint8_t unk00[0x24];
    uint32_t iModifiedPackageFlag;
    uint8_t unk28[3];
    uint8_t slot;
};

struct Actor {
    uint8_t unk000[0x128];
    struct Equipment {
        uint16_t ActorState_GetMoveModeForMaxSpeed(uint8_t slot);
        void ActorState_DoSetMoveMode(uint16_t index);
    } equipment;
};

int32_t Actor_GetProcessLevel(Actor* actor);

struct BGSProcessParams {
    Actor* rProcessingActor;
    uint8_t unk08[0x10];
    ActorPackage* rActorPackage;
};

struct BGSProcessContext {
    BGSProcessParams* rParams;
    Inner* rExecState;
};

void BGSProcessContext_SetNodeFailed(BGSProcessContext* context);

struct BGSProcedureOrbit {
    void BGSProcedureBase_AllocateLocation(BGSProcessContext* context, void* unused, IAIWorldLocation** mover);
    void BGSProcedureOrbit_InitExecState(BGSProcessContext& context);
};

// Starts the mover if needed and queues the equipment change.
void BGSProcedureOrbit::BGSProcedureOrbit_InitExecState(BGSProcessContext& arContext) {
    Inner* inner = arContext.rExecState;
    if (inner->mover && inner->mover->IsActive()) {
        return;
    }
    BGSProcedureBase_AllocateLocation(&arContext, 0, &inner->mover);
    if (inner->mover && inner->mover->IsActive()) {
        Actor* actor = arContext.rParams->rProcessingActor;
        int32_t state = Actor_GetProcessLevel(actor);
        if (state != 2 && state != 3) {
            return;
        }
        ActorPackage* data = arContext.rParams->rActorPackage;
        if (!data->IsQueued()) {
            return;
        }
        uint16_t index = actor->equipment.ActorState_GetMoveModeForMaxSpeed(data->GetSlot());
        if (index != 0x40) {
            actor->equipment.ActorState_DoSetMoveMode(index);
        }
    } else {
        BGSProcessContext_SetNodeFailed(&arContext);
    }
}
}   // namespace ns_BGSProcedureOrbit_InitExecState

// @f4 0x1406ea300  shared/ai/BGSProcedureOrbit.cpp:142
namespace ns_BGSProcedureOrbit_InitActorLocation {
class TESWorldSpace;

enum FLY_STATE {
    FLY_STATE_NONE,
    FLY_STATE_TAKEOFF,
    FLY_STATE_CRUISING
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
    virtual void GetOrientation();
    virtual const NiPoint3 &GetLocation() const;
    virtual TESObjectCELL *GetCell() const;
    virtual TESWorldSpace *GetWorldSpace() const;
    virtual void GetOuterBoundRadius();
    virtual void GetRadius();
    virtual void IsMobile();
    virtual void GetPathingShouldOrientAtEnd();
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

struct BGSProcedureOrbitExecState {
    void *vtable;
    const IAIWorldLocation *pLocation;
    BSTSmartPointer<BSIntrusiveRefCounted> spPath;
    bool bLanded;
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
    BGSProcedureOrbitExecState *state;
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

class BGSProcedureOrbit : public BGSProcedureBase {
public:
    char pad[0x38 - 0x20];
    virtual void InitActorLocation(BGSProcessContext &arContext, BGSVisitProceduresInitActorLocation &arVisitor) const;
};

// src: PC_PDB_2019 0x1406ea300
void BGSProcedureOrbit::InitActorLocation(BGSProcessContext &arContext, BGSVisitProceduresInitActorLocation &arVisitor) const {
    if (arVisitor.bStop) {
        arVisitor.bResult = false;
        return;
    }
    BGSProcedureOrbitExecState *pState = arContext.state;
    if (!pState->pLocation || !pState->pLocation->IsValid())
        InitExecState(arContext);
    if (pState->pLocation && pState->pLocation->IsValid()) {
        Actor *pActor = arContext.package->rProcessingActor;
        const IAIWorldLocation *pLocation = pState->pLocation;
        NiPoint3 elevatedPos = pLocation->GetLocation();
        elevatedPos.z += GetFloat(arContext, 3, 1000.0f);
        pActor->SetLocationOnReference(elevatedPos);
        TESObjectCELL *pCell = pLocation->GetCell();
        TESWorldSpace *pWorld = pLocation->GetWorldSpace();
        TaskQueueInterface *pQueue = TaskQueueInterface_pInstance;
        pQueue->QueueActorSetPosition(pActor, pCell, elevatedPos, pActor->vtbl->GetHeading(pActor), false, false);
        if (pActor->vtbl->GetFlightController(pActor))
            pActor->StartFlight(FLY_STATE_CRUISING);
        else
            pState->bLanded = true;
        TESObjectREFR::MoveRefToNewSpace(pActor, pCell, pWorld);
        pState->spPath.reset();
    }
}
}   // namespace ns_BGSProcedureOrbit_InitActorLocation

// @f4 0x1406ea4c0  shared/ai/BGSProcedureOrbit.cpp:218
extern "C" {
    bool Actor_DoesFly(void* param1);
}

void BGSProcedureOrbit_InitActorAnimPose(void* self, void** arContext) {
    void* arg_rax_ptr = *arContext;
    void* arg_rbx_ptr = arContext;

    void* arg_rcx_ptr = *(void**)arg_rax_ptr;
    if (Actor_DoesFly(arg_rcx_ptr)) {
        void* arg_rax_offset8 = *(void**)((uint8_t*)arg_rbx_ptr + 8);
        ((uint8_t*)arg_rax_offset8)[0x18] = 1;
    }
}

// @f4 0x1406ea4f0  shared/ai/BGSProcedureOrbit.cpp:244
namespace ns_BGSProcedureOrbit_GetContinueWhenDone {
class BGSProcedureOrbit;

bool BGSProcedureOrbit_GetContinueWhenDone(const BGSProcedureOrbit*)
{
    return true;
}
}   // namespace ns_BGSProcedureOrbit_GetContinueWhenDone

// @f4 0x1406ea500  shared/ai/BGSProcedureOrbit.cpp:254
namespace ns_BGSProcedureOrbit_Process {
struct ActorProcess;
struct BGSProcessContext;
struct OrbitController;
class BGSProcedureOrbit;

struct OrbitControllerDispatch
{
    void (*baseMethods[19])();
    bool (*isActive)(OrbitController*);
};

struct OrbitController
{
    OrbitControllerDispatch* methods;

    bool IsActive() { return methods->isActive(this); }
};

struct Actor
{
    uint8_t actorState[0x300];
    ActorProcess* pCurrentProcess;
};

struct BGSProcessParams
{
    Actor* rProcessingActor;
};

struct OrbitState
{
    void* movementData;
    OrbitController* controller;
};

struct BGSProcessContext
{
    BGSProcessParams* rParams;
    OrbitState* rExecState;
};

struct OrbitProcedureDispatch
{
    void (*baseMethods[9])();
    void (*initialize)(BGSProcedureOrbit*, BGSProcessContext&);
};

int32_t Actor_GetProcessLevel(Actor* actor);
void BGSProcedureOrbit_ProcessHigh(BGSProcedureOrbit* procedure, BGSProcessContext& context);
void BGSProcedureOrbit_ProcessLow(BGSProcedureOrbit* procedure, BGSProcessContext& context);

class BGSProcedureOrbit
{
    OrbitProcedureDispatch* methods;

public:
    void Process(BGSProcessContext& context);
};

void BGSProcedureOrbit::Process(BGSProcessContext& arContext)
{
    Actor* actor = arContext.rParams->rProcessingActor;
    ActorProcess* process = actor->pCurrentProcess;
    OrbitController* controller = arContext.rExecState->controller;

    if (!controller || !controller->IsActive())
        methods->initialize(this, arContext);

    if (process)
    {
        switch (Actor_GetProcessLevel(actor))
        {
        case 0:
        case 1:
            BGSProcedureOrbit_ProcessHigh(this, arContext);
            break;
        case 2:
        case 3:
            BGSProcedureOrbit_ProcessLow(this, arContext);
            break;
        }
    }
}
}   // namespace ns_BGSProcedureOrbit_Process

// @f4 0x1406ea5a0  shared/ai/BGSProcedureOrbit.cpp:74
namespace ns_BGSProcedureOrbit_InitSDM {
class BGSProcedureOrbit; // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureOrbit, IProcedure>        ProcedureOrbitCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureOrbitParamTypes;
extern "C" uint64_t      autoRegBGSProcedureOrbit;
extern "C" uint32_t      S17_BGSProcedureOrbit;
extern "C" void          atexit_BGSProcedureOrbit_InitSDM_autoRegBGSProcedureOrbit();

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

void RegisterProcedureOrbitFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedureOrbitParamTypes.Assign( "Orbit" );

    if ( ( S17_BGSProcedureOrbit & 1 ) == 0 )
    {
        S17_BGSProcedureOrbit |= 1;
        void* self = new ( &autoRegBGSProcedureOrbit )
            AutoRegisterFactory<ProcedureOrbitCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedureOrbitParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedureOrbitParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedureOrbit ) AutoRegisterCreator<BGSProcedureOrbit, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedureOrbit_InitSDM_autoRegBGSProcedureOrbit );
    }
}
}   // namespace ns_BGSProcedureOrbit_InitSDM

// @f4 0x1406eab80  shared/ai/BGSProcedureOrbit.cpp:438
namespace ns_BGSProcedureOrbit_ProcessLow {
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refCount;
};
struct Handle {
  unsigned value;
  Handle(const Handle &h) : value(h.value) {}
};
class PathingRequestFly : public BSPathingRequest {
public:
  char requestData[0x140 - 0x10];
  Handle actor;
  char flightData[0x1c];
  PathingRequestFly() throw();
};
extern void *operator_new(size_t) throw();
template <class T> struct RequestPtr {
  T *ptr;
  RequestPtr() : ptr(0) {}
  RequestPtr(T *p) : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  RequestPtr(const RequestPtr &o) : ptr(o.ptr) {
    if (o.ptr)
      _InterlockedIncrement(&o.ptr->refCount);
  }
  template <class U> RequestPtr(const RequestPtr<U> &o) : ptr(o.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  operator bool() const { return ptr != 0; }
  ~RequestPtr() {
    T *old = ptr;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
  }
};
struct IMovementQueryPathingState {
  virtual void reserved();
  virtual void GetCurrentRequest(RequestPtr<BSPathingRequest> &);
  virtual void GetCurrentPath();
  virtual unsigned GoalReached(const RequestPtr<BSPathingRequest> &);
  virtual unsigned GoalFailed(const RequestPtr<BSPathingRequest> &);
};
class MovementControllerNPC {
public:
  virtual ~MovementControllerNPC();
  virtual void RegisterInterface();
  virtual void reserved2();
  virtual IMovementQueryPathingState *QueryInterface(const void *);
  long refCount;
};
extern char IMovementQueryPathingState_TypeString;
class TESWorldSpace;
class IAIWorldLocation {
public:
  virtual ~IAIWorldLocation();
  virtual void Clone();
  virtual void RecycleChildren();
  virtual void IsInSameSpaceAs();
  virtual void GetRefDistanceSqFrom();
  virtual void IsRefAt();
  virtual void GetOrientation();
  virtual const NiPoint3 &GetLocation() const;
  virtual TESObjectCELL *GetCell() const;
  virtual TESWorldSpace *GetWorldSpace() const;
};
enum FLY_STATE { FLY_STATE_CRUISING = 2 };
struct ActorMethods;
class Actor {
public:
  ActorMethods *methods;
  char referenceData[0x130 - 8];
  unsigned state;
  char actorData[0x300 - 0x134];
  AIProcess* process;
  Handle TESObjectREFR_GetHandle() throw();
  bool Actor_DoesFly() const throw();
  bool SetFlyState(FLY_STATE) throw();
  const RequestPtr<MovementControllerNPC> &QMovementControllerNPC() const throw();
  void BuildRequest(const RequestPtr<BSPathingRequest> &, const NiPoint3 &,
                     TESObjectCELL *, TESWorldSpace *, float, void *,
                     bool) throw();
  bool SetPathfindingGoal(const RequestPtr<BSPathingRequest> &) throw();
};
struct OrbitState {
  void *methods;
  IAIWorldLocation *location;
  RequestPtr<BSPathingRequest> request;
  bool startFlight;
};
class BGSProcessContext {
public:
  struct Data {
    Actor *actor;
    void *package;
    BGSPackageDataList *parameters;
  } *data;
  OrbitState *state;
  BGSPackageDataList &Data() const { return *data->parameters; }
  void SetNodeSucceeded() throw();
  void BGSProcessContext_SetNodeFailed() throw();
};
struct IPackageData {
  char header[16];
  float value;
  float GetValue() const { return value; }
};
struct ParameterArray {
  IPackageData *GetParam(unsigned, BGSPackageDataList &) const throw();
};
class BGSProcedureOrbit {
public:
  virtual ~BGSProcedureOrbit();
  virtual void Copy();
  virtual void Compare();
  virtual void Save();
  virtual void Load();
  virtual void InitItem();
  virtual void Validate();
  virtual void ValidateExecState();
  virtual void CreateExecState();
  virtual void InitExecState(BGSProcessContext &) const;
  ParameterArray Parameters;
  void ProcessLow(BGSProcessContext &) const throw();
};
extern __declspec(thread) unsigned etMemContextS;
struct ScopedMemoryTag {
  unsigned saved;
  ScopedMemoryTag() : saved(etMemContextS) { etMemContextS = 0x4a; }
  ~ScopedMemoryTag() { etMemContextS = saved; }
};
namespace BSRandom {
float Float(float, float) throw();
}

extern void *BSTSmartPointer_operator_assign_PathingRequest_BSTSmartPointerIntrusiveRefCount_BGSProcedureEscort_2(RequestPtr<BSPathingRequest> *, BSPathingRequest *) throw();

// src: PC_PDB_2019 0x1406eab80
void BGSProcedureOrbit::ProcessLow(BGSProcessContext &arContext) const
    throw() {
  Actor *actor = arContext.data->actor;
  OrbitState *state = arContext.state;
  if (!actor->process)
    return;
  InitExecState(arContext);
  if (!actor->Actor_DoesFly())
    return;
  if ((actor->state & 0x1c000) == 0x8000) {
    bool needsPath = true;
    if (state->request.ptr) {
      RequestPtr<MovementControllerNPC> controller(actor->QMovementControllerNPC());
      if (controller) {
        IMovementQueryPathingState *pathing =
            controller.ptr->QueryInterface(&IMovementQueryPathingState_TypeString);
        if (pathing) {
          RequestPtr<BSPathingRequest> current;
          pathing->GetCurrentRequest(current);
          if (current.ptr && state->request.ptr == current.ptr) {
            if (pathing->GoalReached(current) == 1) {
              needsPath = false;
              arContext.SetNodeSucceeded();
            } else
              needsPath = pathing->GoalFailed(current) == 1;
          }
        }
      }
    }
    if (!needsPath)
      return;
    ScopedMemoryTag tag;
    IPackageData *maxData = Parameters.GetParam(2, arContext.Data());
    IPackageData *minData = Parameters.GetParam(1, arContext.Data());
    float hi = maxData ? maxData->GetValue() : 3500.0f;
    float lo = minData ? minData->GetValue() : 3000.0f;
    if (lo > hi) {
      float t = hi;
      hi = lo;
      lo = t;
    }
    IAIWorldLocation *location = state->location;
    if (location) {
      const NiPoint3 &center = location->GetLocation();
      NiPoint3 centerPos = {center.x, center.y, center.z};
      float radius = BSRandom::Float(lo, hi);
      IPackageData *height = Parameters.GetParam(3, arContext.Data());
      centerPos.z += height ? height->GetValue() : 1000.0f;
      RequestPtr<PathingRequestFly> sprequest(new (operator_new(
          sizeof(PathingRequestFly))) PathingRequestFly());
      sprequest.ptr->actor = actor->TESObjectREFR_GetHandle();
      actor->BuildRequest(sprequest, centerPos, location->GetCell(),
                           location->GetWorldSpace(), radius, 0, false);
      if (actor->SetPathfindingGoal(sprequest))
        BSTSmartPointer_operator_assign_PathingRequest_BSTSmartPointerIntrusiveRefCount_BGSProcedureEscort_2(&state->request, sprequest.ptr);
    } else
      arContext.BGSProcessContext_SetNodeFailed();
  } else
    actor->SetFlyState(FLY_STATE_CRUISING);
}
}   // namespace ns_BGSProcedureOrbit_ProcessLow

// @f4 0x1406eaf80  shared/ai/BGSProcedureOrbit.cpp:430
namespace ns_BGSProcedureOrbitExecState_ctor {
struct BGSProcedureOrbitExecState
{
	void** pVtable;
	unsigned __int64 pTargetLocation;
	unsigned __int64 spPathRequest;
	unsigned short u18;
};
extern void* BGSProcedureOrbitExecState_vftable[];

BGSProcedureOrbitExecState* BGSProcedureOrbitExecState_ctor(BGSProcedureOrbitExecState* apThis)
{
	apThis->pVtable = BGSProcedureOrbitExecState_vftable;
	apThis->pTargetLocation = 0;
	apThis->spPathRequest = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace ns_BGSProcedureOrbitExecState_ctor

// @f4 0x1406eafb0  shared/ai/BGSProcedureOrbit.cpp:634
namespace ns_BGSProcedureOrbitExecState_dtor {
extern "C" void BGSProcedureOrbitExecState_RecycleChildren(void* self);
extern "C" void* BGSProcedureOrbitExecState_vftable;
extern "C" void* IProcedureTreeExecState_vftable;

struct PathingRequest {
    virtual void Release(uint32_t flags);
    volatile long refCount;
};

struct BGSProcedureOrbitExecState {
    void* vtable;
    uint64_t pTargetLocation;
    PathingRequest* spPathRequest;
};

extern "C" void BGSProcedureOrbitExecState_dtor(BGSProcedureOrbitExecState* self)
{
    self->vtable = &BGSProcedureOrbitExecState_vftable;
    BGSProcedureOrbitExecState_RecycleChildren(self);
    PathingRequest* ref = self->spPathRequest;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            ref->Release(1);
        }
    }
    self->vtable = &IProcedureTreeExecState_vftable;
}
}   // namespace ns_BGSProcedureOrbitExecState_dtor

// @f4 0x1406eb000  shared/ai/BGSProcedureOrbit.cpp:640
namespace ns_BGSProcedureOrbitExecState_RecycleChildren {
extern "C" void* BSTSingletonImplicit_QInstance_IAIWorldLocation();
extern "C" void* BSTFactoryManager_GetFactory_IAIWorldLocation(void* a, void* b);

struct BGSProcedureOrbitExecState {
    uint64_t unk00;
    IAIWorldLocation* pTargetLocation;
};

extern "C" void BGSProcedureOrbitExecState_RecycleChildren(BGSProcedureOrbitExecState* self)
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
}   // namespace ns_BGSProcedureOrbitExecState_RecycleChildren

// @f4 0x1406eb080  shared/ai/BGSProcedureOrbit.cpp:547
namespace ns_BGSProcedureOrbitExecState_SaveGame {
class CustomActorPackageData;
// addr: 0x1406eb080
// src: public symbol name, PC_PDB_2019 0x1406eb080 BGSProcedureOrbitExecState::SaveGame

class BSFixedString
{
public:
    const char* BSFixedString_QString() const;   // QString
};

class BGSSaveGameBuffer
{
public:
    void BGSSaveGameBuffer_SaveString(const char* apString, unsigned int auiLength);   // SaveString

    template <class T>
    void Put(T aValue, unsigned int auiSize)
    {
        unsigned int uiNewOffset = uiOffset + auiSize;
        if (uiNewOffset > uiSize)
            BGSSaveGameBuffer_ExpandBuffer(uiNewOffset);
        *(T*)(pBuffer + uiOffset) = aValue;
        uiOffset = uiNewOffset;
    }

    void SaveData(const void* apData, unsigned int auiSize, unsigned int auiType, unsigned int auiMeta)
    {
        if (auiSize == 1)
            Put(*(const unsigned char*)apData, auiSize);
        else
            BGSSaveGameBuffer_SaveVariableSizedValue_part(apData, auiSize, auiType, auiMeta);
    }

    void BGSSaveGameBuffer_SaveVariableSizedValue_part(const void* apData, unsigned int auiSize, unsigned int auiType, unsigned int auiMeta);   // SaveDataEndian

protected:
    void BGSSaveGameBuffer_ExpandBuffer(unsigned int auiNewSize);   // ExpandBuffer

    void* pVtbl;
    char* pBuffer;
    unsigned int uiSize;
    unsigned int uiOffset;
};

class IAIWorldLocation
{
public:
    virtual void V00(); virtual void Clone(); virtual void RecycleChildren(); virtual void IsInSameSpaceAs();
    virtual void GetRefDistanceSqFrom(); virtual void IsRefAt(); virtual void GetOrientation(); virtual void GetLocationCoord();
    virtual void GetParentCell(); virtual void GetWorldSpace(); virtual void GetOuterBoundRadius(); virtual void GetRadius();
    virtual void IsMobile(); virtual void GetPathingShouldOrientAtEnd(); virtual void GetPreferSoftPathing(); virtual void GetPathingOrientAtEndTolerance();
    virtual void GetWorldLocation(); virtual void IsSpherical(); virtual void GetAsRef(); virtual void IsValid();
    virtual void IsAirborne(); virtual void GetHeight(); virtual void SetRadius();
    virtual const BSFixedString& GetSaveTypeName() const;
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

class PathingRequest;
class BGSProcedureOrbitExecState
{
public:
    virtual void BGSProcedureOrbitExecState_SaveGame(BGSSaveGameBuffer* apSaveGameBuffer, CustomActorPackageData* __formal);

    const IAIWorldLocation* pTargetLocation;
    PathingRequest* spPathRequest;
    bool bInitInFlight;
    bool bHasPathingRequest;
};

// Writes the in-flight flag, the target location (if any) and the pathing request flag.
void BGSProcedureOrbitExecState::BGSProcedureOrbitExecState_SaveGame(BGSSaveGameBuffer* apSaveGameBuffer, CustomActorPackageData* __formal)
{
    apSaveGameBuffer->Put(bInitInFlight, sizeof(bool));
    bool bhasTargetLocation = pTargetLocation != 0;
    apSaveGameBuffer->SaveData(&bhasTargetLocation, sizeof(bool), 2, 0);
    if (bhasTargetLocation) {
        apSaveGameBuffer->BGSSaveGameBuffer_SaveString(pTargetLocation->GetSaveTypeName().BSFixedString_QString(), 0);
        pTargetLocation->SaveGame(apSaveGameBuffer);
    }
    bHasPathingRequest = spPathRequest != 0;
    apSaveGameBuffer->Put(bHasPathingRequest, sizeof(bool));
}
}   // namespace ns_BGSProcedureOrbitExecState_SaveGame

// @f4 0x1406eb180  shared/ai/BGSProcedureOrbit.cpp:565
namespace ns_BGSProcedureOrbitExecState_LoadGame {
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


// src: PC_PDB_2019 (BGSProcedureOrbitExecState)
class BGSProcedureOrbitExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pTargetLocation;            // 08
    BSTSmartPointer<BSPathingRequest> spPathRequest;    // 10
    bool bInitInFlight;                                 // 18
    bool bHasPathingRequest;                            // 19
};

// src: PC_PDB_2019 0x1406eb180
void BGSProcedureOrbitExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*)
{
    apLoadGameBuffer->LoadDataEndian(&bInitInFlight, sizeof(bInitInFlight), sizeof(bInitInFlight));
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
}   // namespace ns_BGSProcedureOrbitExecState_LoadGame

// @f4 0x1406eb3b0  shared/ai/BGSProcedureOrbit.cpp:611
namespace ns_BGSProcedureOrbitExecState_CleanUp {
// src: reasoned (a reference-counted object, deleting destructor in slot 0)
struct PathingRequest
{
    virtual void DeleteThis(uint32_t free); // slot 0

    volatile long refCount; // 0x08
};

// src: reasoned (the actor; slot 140 returns its current package data)
class Actor
{
public:
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk005();
    virtual void Unk006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk050();
    virtual void Unk051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk076();
    virtual void Unk077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk112();
    virtual void Unk113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Unk139();
    virtual void* GetPackageData(); // slot 140
};

bool Actor_DoesFly(Actor* actor);
void Actor_StartFlight(Actor* actor, int32_t mode);

// src: RTTI
class BGSProcedureOrbitExecState
{
public:
    void CleanUp(Actor** actor);

    uint8_t           unk00[0x10];
    PathingRequest* target; // 0x10
    bool              active; // 0x18
};

// Virtual slot 1: ends the orbit for a ready actor: resets it (mode 2) and drops the target.
void BGSProcedureOrbitExecState::CleanUp(Actor** arCleanUpContext)
{
    Actor* actor = *arCleanUpContext;
    if (Actor_DoesFly(actor) && active && actor->GetPackageData())
    {
        active = false;
        Actor_StartFlight(actor, FLY_STATE_CRUISING);
        PathingRequest* old = target;
        if (old)
        {
            target = NULL;
            if (_InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis(1);
        }
    }
}
}   // namespace ns_BGSProcedureOrbitExecState_CleanUp

// @f4 0x1406eb440  game/ai/AIProcess.h:1380
namespace ns_BGSProcedureOrbit_lambda_0a09e2c2_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureOrbit_lambda_0a09e2c2_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureOrbit_lambda_0a09e2c2_operator_call

// @f4 0x1406eb470  game/ai/AIProcess.h:1395
namespace ns_BGSProcedureOrbit_lambda_dc8feabd_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureOrbit_lambda_dc8feabd_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureOrbit_lambda_dc8feabd_operator_call

// @f4 0x1406eb4a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureOrbit_lambda_64031193_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureOrbit_lambda_64031193_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureOrbit_lambda_64031193_operator_call

// @f4 0x1406eb520  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureOrbit_lambda_8eaf6859_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureOrbit_lambda_8eaf6859_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureOrbit_lambda_8eaf6859_operator_call

// @f4 0x1406eb5d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureOrbit_lambda_b3da45fe_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProcedureOrbit_lambda_b3da45fe_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureOrbit_lambda_b3da45fe_operator_call

// @f4 0x1406eb5f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureOrbit_lambda_b3da45fe_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedureOrbit_lambda_b3da45fe_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureOrbit_lambda_b3da45fe_helper_func_cdecl

// @f4 0x1406eb640  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureOrbit_lambda_3f6bf5c7_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSProcedureOrbit_lambda_3f6bf5c7_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_BGSProcedureOrbit_lambda_3f6bf5c7_operator_call

// @f4 0x1406eb690  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureOrbit_lambda_3f6bf5c7_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x1406eb710  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureOrbit_lambda_4406c47f_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureOrbit_lambda_4406c47f_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureOrbit_lambda_4406c47f_operator_call

// @f4 0x1406eb750  game/ai/AIProcess.h:1453
namespace ns_BGSProcedureOrbit_lambda_2273324e_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSProcedureOrbit_lambda_2273324e_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureOrbit_lambda_2273324e_operator_call

// @f4 0x1406eb790  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureOrbit_lambda_627ec0b8_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureOrbit_lambda_627ec0b8_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureOrbit_lambda_627ec0b8_operator_call

// @f4 0x1406eb800  bssystem/BSTSmartPointer.h:224
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** BSTSmartPointer_operator_assign_PathingRequestFlyOrbit(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pNew)
		_InterlockedIncrement(&pNew->iRefCount);
	*apThis = pNew;
	if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
		pOld->Dtor(1);
	return apThis;
}

// @f4 0x1406eb840  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSProcedureOrbit {
class BGSProcedureOrbit;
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
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureOrbit, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureOrbit, IProcedure > {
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
class AutoRegisterCreator<BGSProcedureOrbit, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureOrbit, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureOrbit, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureOrbit, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureOrbit

// @f4 0x1406eb890  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGSProcedureOrbit {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_BGSProcedureOrbit;

FactoryBase* BSTSingletonImplicit_QInstance_IProcedure(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSProcedureOrbit(AutoRegisterFactory* object, void* aIdentifier) {
    object->vtable = &AutoRegisterFactory_vftable_BGSProcedureOrbit;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_IProcedure(object);
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(&base->field_08, aIdentifier, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedureOrbit

// @f4 0x1406eb8e0
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureOrbitParamTypes_ctor {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureOrbitParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureOrbitParamTypes[];  // src: RTTI (the template argument)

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

template BGSProcedureTyped<BGSProcedureBase, kProcedureOrbitParamTypes>::BGSProcedureTyped();
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureOrbitParamTypes_ctor

// @f4 0x1406eb970  shared/ai/BGSProcedureOrbit.h:50
namespace ns_BGSProcedureOrbit_ctor {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureOrbit)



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
class BGSProcedureOrbit : public BGSProcedureBase
{
public:
    BGSProcedureOrbit();
};

BGSProcedureOrbit::BGSProcedureOrbit()
{
}
}   // namespace ns_BGSProcedureOrbit_ctor

// @f4 0x1406eba60
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureOrbit {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureOrbit(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureOrbit

// @f4 0x1406ebab0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureOrbit {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureOrbit(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureOrbit

// @f4 0x1406ebb00
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureOrbitParamTypes {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_dtor_kProcedureOrbitParamTypes(void* apArg1, int apArg2)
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
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureOrbitParamTypes

// @f4 0x1406ebb60
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureOrbitExecState {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSProcedureOrbitExecState(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureOrbitExecState

// @f4 0x1406ebbb0
namespace ns_BSTDerivedCreator_BGSProcedureOrbit_IProcedure_scalar_deleting_dtor {

// Interface for factory creators producing objects of type T.
template <class T>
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
//   BSTDerivedCreator<BGSProcedureOrbit, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureOrbit_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureOrbit_IProcedure_scalar_deleting_dtor

// @f4 0x1406ebc00
namespace ns_BGSProcedureOrbit_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureOrbit, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureOrbit
{
public:
	virtual ~BGSProcedureOrbit() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureOrbit_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedureOrbit::BGSProcedureOrbit_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedureOrbit::~BGSProcedureOrbit();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedureOrbit_scalar_deleting_dtor

// @f4 0x1406ebc60
namespace ns_BGSProcedureOrbitExecState_scalar_deleting_dtor {
struct OrbitTarget;
struct PathingRequest;
typedef void (*DeleteOrbitData)(PathingRequest*, uint32_t);

struct SharedOrbitDispatch
{
    DeleteOrbitData destroy;
};

struct PathingRequest
{
    const SharedOrbitDispatch* dispatchTable;
    volatile long references;
};

struct BGSProcedureOrbitExecState
{
    const void* dispatchTable;
    OrbitTarget* pTargetLocation;
    PathingRequest* spPathRequest;
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const BGSProcedureOrbitExecState_vftable[];
extern const void* const IProcedureTreeExecState_vftable[];
void BGSProcedureOrbitExecState_RecycleChildren(BGSProcedureOrbitExecState* state);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

BGSProcedureOrbitExecState* BGSProcedureOrbitExecState_scalar_deleting_dtor(BGSProcedureOrbitExecState* state, uint32_t flags)
{
    state->dispatchTable = BGSProcedureOrbitExecState_vftable;
    BGSProcedureOrbitExecState_RecycleChildren(state);
    PathingRequest* shared = state->spPathRequest;
    if (shared && !_InterlockedDecrement(&shared->references))
        shared->dispatchTable->destroy(shared, 1);

    state->dispatchTable = IProcedureTreeExecState_vftable;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, state, false);
    }
    return state;
}
}   // namespace ns_BGSProcedureOrbitExecState_scalar_deleting_dtor

// @f4 0x1406ebda0  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSProcedureOrbit_IProcedure_Destroy(void*, IProcedure* product)
{
    delete product;
}
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406ebdc0  shared/ai/BGSProcedure.h:354
extern const BGSProcedureParamInfo kProcedureOrbitParamTypes_2[];

uint8_t BGSProcedureTyped_GetParamRequired_kProcedureOrbitParamTypes(const void*, uint32_t index)
{
    return kProcedureOrbitParamTypes_2[index].type;
}

// @f4 0x1406ebde0  shared/ai/BGSProcedure.h:342
namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureOrbitParamTypes {
extern const BGSProcedureParamInfo kProcedureOrbitParamTypes_2[];

const char* BGSProcedureTyped_QExpectedParamName_kProcedureOrbitParamTypes(const void*, uint32_t iparamIndex)
{
    return kProcedureOrbitParamTypes_2[iparamIndex].name;
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureOrbitParamTypes

// @f4 0x1406ebe00  shared/ai/BGSProcedure.h:336
extern "C" {
    extern void* kProcedureOrbitParamTypes_0_pTypeCheck[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType_kProcedureOrbitParamTypes(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return kProcedureOrbitParamTypes_0_pTypeCheck[index];
}

// @f4 0x1406ebe20  shared/ai/BGSProcedure.h:348
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureOrbitParamTypes {
// BGSProcedureTyped_QExpectedParamTypeName_kProcedureOrbitParamTypes: calls virtual function 1 of the object in entry a_index of the table kProcedureOrbitParamTypes_0_pTypeCheck.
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

extern Entry kProcedureOrbitParamTypes_0_pTypeCheck[];

struct Object {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_kProcedureOrbitParamTypes(uint32_t a_index);
};

void Object::BGSProcedureTyped_QExpectedParamTypeName_kProcedureOrbitParamTypes(uint32_t iparamIndex)
{
    kProcedureOrbitParamTypes_0_pTypeCheck[iparamIndex].object->GetTypeName();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureOrbitParamTypes

// @f4 0x1406ebe40  shared/ai/BGSProcedure.h:313
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureOrbitParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureOrbitParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureOrbitParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureOrbitParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureOrbitParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureOrbitParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureOrbitParamTypes_QType

// @f4 0x1406ebe50  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_QType {
class BSFixedString;
extern BSFixedString BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_TypeName;

class BGSProcedureOrbitExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureOrbitExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureOrbitExecState, IProcedureTreeExecState>::QType() const
{
    return BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_QType

// @f4 0x1406ebe60  shared/ai/BGSProcedure.h:314
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureOrbitParamTypes_QTypeS {
// Returns the address of the static data object bound at this address.
extern "C" const char BGSProcedureTyped_ProcedureTypeName_kProcedureOrbitParamTypes;

const char* BGSProcedureTyped_BGSProcedureBase_kProcedureOrbitParamTypes_QTypeS()
{
    return &BGSProcedureTyped_ProcedureTypeName_kProcedureOrbitParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureOrbitParamTypes_QTypeS

// @f4 0x1406ebe70  bssystem/BSTSmartPointer.h:428
struct PathingRequestFlyOrbit
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long uiRefCount;
};

void BSTSmartPointerIntrusiveRefCount_PathingRequestFlyOrbit_Release(PathingRequestFlyOrbit* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0)
		apObject->Dtor(1);
}

// @f4 0x142a5d8e0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureOrbit {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureOrbit();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureOrbit() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureOrbit);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureOrbit

// @f4 0x142a5d910  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureOrbit()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a5d920  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureOrbit();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureOrbit()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureOrbit);
}

// @f4 0x142a5d930  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureOrbit {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureOrbit();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureOrbit()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureOrbit);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureOrbit

// @f4 0x142a5d940  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureOrbit {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureOrbit();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureOrbit()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureOrbit);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureOrbit

// @f4 0x142a5d950  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureOrbit {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureOrbit();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureOrbit()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureOrbit);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureOrbit

// @f4 0x142a5d960  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureOrbit {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureOrbit();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureOrbit()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureOrbit);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureOrbit

// @f4 0x142a5d980  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureOrbitParamTypes_BGSProcedureOrbit {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureOrbitParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureOrbitParamTypes_BGSProcedureOrbit();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureOrbitParamTypes_BGSProcedureOrbit()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureOrbitParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureOrbitParamTypes_BGSProcedureOrbit);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureOrbitParamTypes_BGSProcedureOrbit

// @f4 0x142a5d9a0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureOrbit {
extern unsigned char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureOrbit();

void init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureOrbit()
{
    BSFixedString_ctor(BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureOrbit);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureOrbit

// @f4 0x142a5d9c0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureOrbit {
extern unsigned char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureOrbit();

void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureOrbit()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureOrbit);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureOrbit

// @f4 0x142a5d9e0  shared/ai/BGSTypedItem.h:57
extern unsigned char BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_TypeName();

void init_BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_TypeName()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_TypeName);
}

// @f4 0x142a5da00  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureOrbit {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeProcedure[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureOrbit();

void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureOrbit()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureOrbit);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureOrbit

// @f4 0x142a5da20  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureOrbit {
extern unsigned char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureOrbit();

void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureOrbit()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureOrbit);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureOrbit

// @f4 0x142a5da40  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureOrbit {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureOrbit();

void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureOrbit()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureOrbit);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureOrbit

// @f4 0x142a5da60  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureOrbit {
extern unsigned char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureOrbit();

void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureOrbit()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureOrbit);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureOrbit

// @f4 0x142a5da80  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureOrbit {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureOrbit();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureOrbit()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureOrbit);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureOrbit

// @f4 0x142a5daa0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureOrbit {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureOrbit();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureOrbit()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureOrbit);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureOrbit

// @f4 0x142a5dac0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureOrbit {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureOrbit();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureOrbit()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureOrbit);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureOrbit

// @f4 0x142a5dae0  shared/ai/BGSTypedItem.h:57
extern unsigned char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureOrbit();

void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureOrbit()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureOrbit);
}

// @f4 0x142a5db00  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureOrbit {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureOrbit();

void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureOrbit()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureOrbit);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureOrbit

// @f4 0x142a5db20  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSProcedureOrbit {
extern float DEG_1_BGSProcedureOrbit;
extern float real_41700000;
extern float DEG_15_BGSProcedureOrbit;

void init_DEG_15_BGSProcedureOrbit()
{
	DEG_15_BGSProcedureOrbit = real_41700000 * DEG_1_BGSProcedureOrbit;
}
}   // namespace ns_init_DEG_15_BGSProcedureOrbit

// @f4 0x142a5db40  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSProcedureOrbit {
extern float DEG_TO_RAD_BGSProcedureOrbit;
extern float DEG_1_BGSProcedureOrbit;

void init_DEG_1_BGSProcedureOrbit()
{
    DEG_1_BGSProcedureOrbit = DEG_TO_RAD_BGSProcedureOrbit;
}
}   // namespace ns_init_DEG_1_BGSProcedureOrbit

// @f4 0x142a5db60  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSProcedureOrbit[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureOrbit()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedureOrbit, 0);
}

// @f4 0x142a5db70  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureOrbit {
extern float fHk2BSScaleSC_BGSProcedureOrbit;
extern float fBS2HkScaleSC_BGSProcedureOrbit;

float init_bhkConvert_fBS2HkScaleSC_BGSProcedureOrbit()
{
    fBS2HkScaleSC_BGSProcedureOrbit = 1.0f / fHk2BSScaleSC_BGSProcedureOrbit;
    return 1.0f / fHk2BSScaleSC_BGSProcedureOrbit;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureOrbit

// @f4 0x142a5db90  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureOrbit {
extern float DEG_15_BGSProcedureOrbit;
extern float fMaxAngleToConsiderForwardC_BGSProcedureOrbit;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureOrbit()
{
    fMaxAngleToConsiderForwardC_BGSProcedureOrbit = DEG_15_BGSProcedureOrbit;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureOrbit

// @f4 0x142a5dbb0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureOrbit {
extern float DEG_15_BGSProcedureOrbit;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureOrbit;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureOrbit()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureOrbit = DEG_15_BGSProcedureOrbit;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureOrbit

// @f4 0x142a5dbd0  bspathfinding/MovementDefines.h:205
extern float DEG_1_BGSProcedureOrbit;
extern float fSmallAngleS_BGSProcedureOrbit;

void init_Movement_Constants_fSmallAngleS_BGSProcedureOrbit()
{
    fSmallAngleS_BGSProcedureOrbit = DEG_1_BGSProcedureOrbit;
}

// @f4 0x142a5dbf0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureOrbit {
extern float DEG_1_BGSProcedureOrbit;
extern float fSmallAngleSpeedS_BGSProcedureOrbit;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureOrbit()
{
    fSmallAngleSpeedS_BGSProcedureOrbit = DEG_1_BGSProcedureOrbit;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureOrbit

// @f4 0x142a5dc10  shared/ai/BGSProcedureOrbit.cpp:61
namespace ns_init_kProcedureOrbitParamTypes {
extern const char* kProcedureOrbitParamTypes_1_pParamName;
extern const char* kProcedureOrbitParamTypes_2_pParamName;
extern const char* kProcedureOrbitParamTypes_3_pParamName;
extern const char* kProcedureOrbitParamTypes_4_pParamName;
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat;
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation;
extern unsigned char BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable[];
extern unsigned char BGSPackageDataTypeCheck_vftable_BGSPackageDataLocation[];
extern unsigned char kProcedureOrbitParamTypes_0_bRequired;
extern unsigned char kProcedureOrbitParamTypes_1_bRequired;
extern unsigned char kProcedureOrbitParamTypes_2_bRequired;
extern unsigned char kProcedureOrbitParamTypes_3_bRequired;
extern unsigned char kProcedureOrbitParamTypes_4_bRequired;
extern void* kProcedureOrbitParamTypes_0_pTypeCheck;
extern void* kProcedureOrbitParamTypes_1_pTypeCheck;
extern void* kProcedureOrbitParamTypes_2_pTypeCheck;
extern void* kProcedureOrbitParamTypes_3_pTypeCheck;
extern void* kProcedureOrbitParamTypes_4_pTypeCheck;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
void* atexit_atonexit(void (*)());
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat();
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation();

void init_kProcedureOrbitParamTypes()
{
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation | 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation = BGSPackageDataTypeCheck_vftable_BGSPackageDataLocation;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation);
    }
    kProcedureOrbitParamTypes_0_bRequired = 1;
    kProcedureOrbitParamTypes_0_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
    kProcedureOrbitParamTypes_1_pParamName = "InnerRadius";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat = BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureOrbitParamTypes_1_bRequired = 1;
    kProcedureOrbitParamTypes_1_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureOrbitParamTypes_2_pParamName = "OuterRadius";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat = BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureOrbitParamTypes_2_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureOrbitParamTypes_2_bRequired = 1;
    kProcedureOrbitParamTypes_3_pParamName = "Height";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat = BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureOrbitParamTypes_3_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureOrbitParamTypes_3_bRequired = 1;
    kProcedureOrbitParamTypes_4_pParamName = "RotateClockwise";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat = BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureOrbitParamTypes_4_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureOrbitParamTypes_4_bRequired = 0;
}
}   // namespace ns_init_kProcedureOrbitParamTypes

// @f4 0x142a5dd80  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureOrbit {
extern float fBS2HkScaleSC_BGSProcedureOrbit;
extern float vBS2HkScaleSC_BGSProcedureOrbit;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcedureOrbit;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcedureOrbit;

void init_bhkConvert_vBS2HkScaleSC_BGSProcedureOrbit()
{
	vBS2HkScaleSC_BGSProcedureOrbit = fBS2HkScaleSC_BGSProcedureOrbit;
	vBS2HkScaleSC_m128_f32_1_BGSProcedureOrbit = fBS2HkScaleSC_BGSProcedureOrbit;
	vBS2HkScaleSC_m128_f32_2_BGSProcedureOrbit = fBS2HkScaleSC_BGSProcedureOrbit;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureOrbit

// @f4 0x142a5ddb0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureOrbit {
extern float fHk2BSScaleSC_BGSProcedureOrbit;
extern float vHk2BSScaleSC_BGSProcedureOrbit;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcedureOrbit;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcedureOrbit;

void init_bhkConvert_vHk2BSScaleSC_BGSProcedureOrbit()
{
	vHk2BSScaleSC_BGSProcedureOrbit = fHk2BSScaleSC_BGSProcedureOrbit;
	vHk2BSScaleSC_m128_f32_1_BGSProcedureOrbit = fHk2BSScaleSC_BGSProcedureOrbit;
	vHk2BSScaleSC_m128_f32_2_BGSProcedureOrbit = fHk2BSScaleSC_BGSProcedureOrbit;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureOrbit

// @f4 0x142bbb010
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

// @f4 0x142bbb070
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureOrbit {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureOrbit()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureOrbit

// @f4 0x142bbb080
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureOrbit {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureOrbit()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureOrbit

// @f4 0x142bbb090
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureOrbit()
{
}

// @f4 0x142bbb0a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureOrbit {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureOrbit()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureOrbit

// @f4 0x142bbb0b0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureOrbit {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureOrbit() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureOrbit

// @f4 0x142bbb0c0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureOrbitParamTypes_BGSProcedureOrbit {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureOrbitParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureOrbitParamTypes_BGSProcedureOrbit() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureOrbitParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureOrbitParamTypes_BGSProcedureOrbit

// @f4 0x142bbb0d0
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureOrbit {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureOrbit() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureOrbit

// @f4 0x142bbb0e0
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureOrbit {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureOrbit() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureOrbit

// @f4 0x142bbb0f0
namespace ns_atexit_BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_TypeName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_TypeName() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_TypeName

// @f4 0x142bbb100
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureOrbit {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureOrbit() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureOrbit

// @f4 0x142bbb110
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureOrbit() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }

// @f4 0x142bbb120
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureOrbit {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureOrbit() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureOrbit

// @f4 0x142bbb130
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureOrbit {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureOrbit() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureOrbit

// @f4 0x142bbb140
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureOrbit {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureOrbit() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureOrbit

// @f4 0x142bbb150
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureOrbit {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureOrbit() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureOrbit

// @f4 0x142bbb160
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureOrbit {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureOrbit() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureOrbit

// @f4 0x142bbb170
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureOrbit {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureOrbit() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureOrbit

// @f4 0x142bbb180
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureOrbit {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureOrbit() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureOrbit

// @f4 0x142bbb190
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedureOrbit;

void atexit_BGSProcedureOrbit_InitSDM_autoRegBGSProcedureOrbit()
{
    autoRegBGSProcedureOrbit = &IBSTCreator_IProcedure_vftable;
}
