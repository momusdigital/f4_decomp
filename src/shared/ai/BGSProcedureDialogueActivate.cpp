// Functions of shared/ai/BGSProcedureDialogueActivate in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <new>
#include <stdint.h>
#include <atomic>
#include <intrin.h>
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/ActorHandle.h"
#include "shared/BGSProcedureParamInfo.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/Form.h"
#include "shared/IProcedure.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "AIProcess.h"
#include "shared/BGSPackageDataList.h"
#include "shared/BSPathingRequest.h"
#include "MemoryManager.h"
#include "fields/BGSProcedureDialogueActivateExecState.h"
#include "types/TESPackage.h"
#include "types/BGSProcedureDialogueExecState.h"
#include "types/IPackageDataAIWorldLocationHandle.h"
#include "enums/BSContainer.h"

// @f4 0x1406c9460  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSProcedureDialogueActivate_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1406c9480  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSProcedureDialogueActivate_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSProcedureDialogueActivate_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x1406c94c0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSProcedureDialogueActivate_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1406c94d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureDialogueActivate_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureDialogueActivate_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureDialogueActivate_lambda_3917b636_operator_call

// @f4 0x1406c9520  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureDialogueActivate_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BGSProcedureDialogueActivate_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSProcedureDialogueActivate_lambda_4b841932_operator_call

// @f4 0x1406c9570  shared/ai/BGSProcedureDialogueActivate.cpp:81
namespace ns_BGSProcedureDialogueActivate_GetNumParamsExpected {
// src: RTTI .?AVBGSProcedureDialogueActivate@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureDialogueActivate {
public:
    virtual uint32_t GetNumParamsExpected();  // vtable slot 17
};

// Returns the constant 3 for this class.
uint32_t BGSProcedureDialogueActivate::GetNumParamsExpected()
{
    return 3;
}
}   // namespace ns_BGSProcedureDialogueActivate_GetNumParamsExpected

// @f4 0x1406c9580  shared/ai/BGSProcedureDialogueActivate.cpp:101
namespace ns_BGSProcedureDialogueActivate_InitExecState {
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(etMemContextS) {
    etMemContextS = id;
  }
  ~MemoryContext() throw() { etMemContextS = previous; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
extern const unsigned BSUntypedPointerHandle_21_5_hNull;
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_21_5_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  IsValid(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle) {
    const unsigned int iIndex = aHandle.iBits & 0x1fffff;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    bool bValid = false;
    if ((rEntry.iHandleEntryBits & 0x4000000) &&
        (rEntry.iHandleEntryBits & 0x3e00000) == (aHandle.iBits & 0x3e00000))
      bValid = (rEntry.spPointer.m_pObject->m_uiRefCount >> 11) == iIndex;
    return bValid;
  }
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefrHandles;

class Actor;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
class Actor : public TESObjectREFR {
public:
  char refAndActorState[0x300 - 0x30];
  AIProcess *pCurrentProcess;
  ActorHandle GetActorHandle() throw();
};
struct TargetContext {
  Actor *actor;
  TESPackage *package;
  TargetContext(Actor &actor, TESPackage *package)
      : actor(&actor), package(package) {}
};
class IAITarget {
public:
  virtual void TargetMethod0();
  virtual void TargetMethod1();
  virtual void TargetMethod2();
  virtual void TargetMethod3();
  virtual ObjectHandle GetTarget(const TargetContext &) throw();
};
class IPackageData {
public:
  virtual ~IPackageData();
  unsigned char flags;
  bool Boolean() const { return ((flags >> 1) & 1) != 0; }
};
class TargetData : public IAITarget, public IPackageData {};

class IAIWorldLocation {
public:
  struct Methods {
    void *slots[19];
    bool (*IsValid)(const IAIWorldLocation *);
  } *methods;
  bool IsValid() const throw() { return methods->IsValid(this); }
};

class BGSAIWorldLocationRefRadius : public IAIWorldLocation {
public:
  static BGSAIWorldLocationRefRadius *
  Allocate(const NiPointer<TESObjectREFR> &aspRef, float afRadius) throw();
};

class BGSAIWorldLocationFactory {
public:
  static void DestroySafe(const IAIWorldLocation *) throw();
};
class BSPathingRequest;
class BGSProcedureDialogueActivateExecState {
public:
  virtual ~BGSProcedureDialogueActivateExecState();
  const IAIWorldLocation *pWaitLocation;
  const IAIWorldLocation *pTargetTriggerLocation;
  BSPathingRequest* spPathRequest;
  ActorHandle hActorToSpeakTo;
  float fEventWaitTimer;
  unsigned __int64 TopicSelection;
  BGSProcedureDialogueExecState* pDialogueExecState;
  bool bHeadTrackTarget;
  ActorHandle GetActorToSpeakTo() const { return hActorToSpeakTo; }
};
struct BGSProcessParams {
  Actor *actor;
  TESPackage *package;
  BGSPackageDataList *PackageData;
};
class BGSProcessContext {
public:
  BGSProcessParams *package;
  BGSProcedureDialogueActivateExecState *state;
  BGSPackageDataList &Data() const { return *package->PackageData; }
};
class BGSProcedureBase {
public:
  struct ParameterArray {
    void *entries;
    unsigned capacity;
    unsigned size;
    bool bPointerMode;
    IPackageData *GetParam(unsigned, BGSPackageDataList &) const throw();
  };
  virtual ~BGSProcedureBase();
  ParameterArray Parameters;
  IPackageDataAIWorldLocationHandle *
  AllocateLocation(BGSProcessContext &, unsigned,
                   const IAIWorldLocation *&) const throw();
  bool GetBool(const BGSProcessContext &context, unsigned index) const {
    IPackageData *pParam = Parameters.GetParam(index, context.Data());
    return pParam ? pParam->Boolean() : true;
  }
};

class BGSProcedureDialogueActivate : public BGSProcedureBase {
public:
  virtual void InitExecState(BGSProcessContext &arContext) const throw();
};
// src: PC_PDB_2019 0x1406c9580
void BGSProcedureDialogueActivate::InitExecState(
    BGSProcessContext &arContext) const throw() {
  Actor *actor = arContext.package->actor;
  if (!actor->pCurrentProcess)
    return;
  BGSProcedureDialogueActivateExecState *state = arContext.state;
  if (BSPointerHandleManagerInterface<Actor, HandleManager>::IsValid(
          state->GetActorToSpeakTo()))
    return;
  TargetData *target =
      static_cast<TargetData *>(Parameters.GetParam(0, arContext.Data()));
  TargetContext targContext(*actor, arContext.package->package);
  ObjectHandle htarget =
      target ? ObjectHandle(target->GetTarget(targContext)) : ObjectHandle();
  NiPointer<TESObjectREFR> sptarget;
  RefrHandles::GetSmartPointer(htarget, sptarget);
  if (sptarget) {
    Actor *targetActor = sptarget.m_pObject->cFormType == 0x41
                             ? static_cast<Actor *>(sptarget.m_pObject)
                             : 0;
    if (targetActor)
      state->hActorToSpeakTo = targetActor->GetActorHandle();
    if (!state->pWaitLocation || !state->pWaitLocation->IsValid()) {
      AllocateLocation(arContext, 1, state->pWaitLocation);
      if (!state->pWaitLocation || !state->pWaitLocation->IsValid()) {
        MemoryContext context(0x70);
        BGSAIWorldLocationFactory::DestroySafe(state->pWaitLocation);
        state->pWaitLocation =
            BGSAIWorldLocationRefRadius::Allocate(sptarget, 128.0f);
      }
    }
    state->bHeadTrackTarget = GetBool(arContext, 2);
  }
}
}   // namespace ns_BGSProcedureDialogueActivate_InitExecState

// @f4 0x1406c97c0  shared/ai/BGSProcedureDialogueActivate.cpp:159
namespace ns_BGSProcedureDialogueActivate_InitActorLocation {
extern "C" void BGSVisitProceduresInitActorLocation_SetInitialLocation(void* self, void* ptr);

struct VTable {
    uint64_t unk_field_1[9];
    void* (__fastcall* func48)(void* self);
};

struct BGSProcedureDialogueActivate {
    VTable* vtable;
};

struct Inner {
    uint64_t unk_field_2;
    void* ptr;
};

struct BGSProcessContext {
    uint64_t rParams;
    Inner* rExecState;
};

extern "C" void BGSProcedureDialogueActivate_InitActorLocation(BGSProcedureDialogueActivate* self, BGSProcessContext& arContext, void* arVisitor)
{
    Inner* inner = arContext.rExecState;
    if (inner->ptr == nullptr) {
        self->vtable->func48(self);
    }
    void* ptr = inner->ptr;
    if (ptr != nullptr) {
        BGSVisitProceduresInitActorLocation_SetInitialLocation(arVisitor, ptr);
    }
}
}   // namespace ns_BGSProcedureDialogueActivate_InitActorLocation

// @f4 0x1406c99d0  shared/ai/BGSProcedureDialogueActivate.cpp:88
namespace ns_BGSProcedureDialogueActivate_InitSDM {
class BGSProcedureDialogueActivate; // src: RTTI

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

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256>     ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureDialogueActivate, IProcedure> ProcedureDialogueActivateCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes;
extern "C" uint64_t      autoRegBGSProcedureDialogueActivate;
extern "C" uint32_t      S14_BGSProcedureDialogueActivate;
extern "C" void          atexit_BGSProcedureDialogueActivate_InitSDM_autoRegBGSProcedureDialogueActivate();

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

void RegisterProcedureDialogueActivateFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes.Assign( "DialogueActivate" );

    if ( ( S14_BGSProcedureDialogueActivate & 1 ) == 0 )
    {
        S14_BGSProcedureDialogueActivate |= 1;
        void* self = new ( &autoRegBGSProcedureDialogueActivate )
            AutoRegisterFactory<ProcedureDialogueActivateCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedureDialogueActivate )
            AutoRegisterCreator<BGSProcedureDialogueActivate, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedureDialogueActivate_InitSDM_autoRegBGSProcedureDialogueActivate );
    }
}
}   // namespace ns_BGSProcedureDialogueActivate_InitSDM

// @f4 0x1406c9b00  shared/ai/BGSProcedureDialogueActivate.cpp:242
namespace ns_BGSProcedureDialogueActivateExecState_ctor {
extern uint8_t BGSProcedureDialogueActivateExecState_vftable[];
void BGSTopicSubtypeUnion_ctor(uint64_t);

uint64_t * BGSProcedureDialogueActivateExecState_ctor(uint64_t *self)

{
  *self = (uint64_t)BGSProcedureDialogueActivateExecState_vftable;
  self[1] = 0;
  self[2] = 0;
  self[3] = 0;
  *(uint32_t *)(self + 4) = 0;
  *(uint32_t *)&((fields::BGSProcedureDialogueActivateExecState *)self)->fEventWaitTimer = 0xbf800000;
  BGSTopicSubtypeUnion_ctor((uint64_t)(self + 5));
  self[6] = 0;
  *(uint16_t *)(self + 7) = 0;
  *(uint8_t *)&((fields::BGSProcedureDialogueActivateExecState *)self)->bScenePlaying = 0;
  return self;
}
}   // namespace ns_BGSProcedureDialogueActivateExecState_ctor

// @f4 0x1406c9c60  shared/ai/BGSProcedureDialogueActivate.cpp:678
namespace ns_BGSProcedureDialogueActivateExecState_dtor {
uint64_t BGSProcedureDialogueActivateExecState_RecycleChildren();
uint64_t BGSTopicSubtypeUnion_dtor(uint64_t);
class BSPathingRequest {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char BGSProcedureDialogueActivateExecState_vftable[];
extern unsigned char IProcedureTreeExecState_vftable[];

uint64_t BGSProcedureDialogueActivateExecState_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BGSProcedureDialogueActivateExecState_vftable);
    BGSProcedureDialogueActivateExecState_RecycleChildren();
    BGSTopicSubtypeUnion_dtor(self + 0x28);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    if (value4 == 0) {
        *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(IProcedureTreeExecState_vftable);
        return reinterpret_cast<uintptr_t>(IProcedureTreeExecState_vftable);
    }
    const uint32_t atomicValue5 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value4 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue5 != 0) {
        *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(IProcedureTreeExecState_vftable);
        return reinterpret_cast<uintptr_t>(IProcedureTreeExecState_vftable);
    }
    reinterpret_cast<BSPathingRequest*>(value4)->Invoke(1);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(IProcedureTreeExecState_vftable);
    return reinterpret_cast<uintptr_t>(IProcedureTreeExecState_vftable);
}
}   // namespace ns_BGSProcedureDialogueActivateExecState_dtor

// @f4 0x1406c9e10  shared/ai/BGSProcedureDialogueActivate.cpp:814
namespace ns_BGSProcedureDialogueActivateExecState_CleanUp {
// src: RTTI .?AVBGSProcedureDialogueActivateExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureDialogueActivateExecState {
public:
    virtual void CleanUp();  // vtable slot 1
};

// Does nothing in this class.
void BGSProcedureDialogueActivateExecState::CleanUp()
{
}
}   // namespace ns_BGSProcedureDialogueActivateExecState_CleanUp

// @f4 0x1406c9e20  shared/ai/BGSProcedureDialogueActivate.cpp:250
extern "C" int Actor_GetProcessLevel(void* self);
extern "C" void BGSProcedureDialogueActivateExecState_ProcessLow(void* self, void* arg);
extern "C" void BGSProcedureDialogueActivateExecState_ProcessHigh(void* self, void* arg);

extern "C" void BGSProcedureDialogueActivateExecState_Process(void* self, void* arg)
{
    void* vtable = *reinterpret_cast<void**>(arg);
    void* obj = *reinterpret_cast<void**>(vtable);
    int result = Actor_GetProcessLevel(obj);
    if (result < 0) {
        return;
    }
    if (result > 1) {
        if (result > 3) {
            return;
        }
        BGSProcedureDialogueActivateExecState_ProcessLow(self, arg);
        return;
    }
    BGSProcedureDialogueActivateExecState_ProcessHigh(self, arg);
}

// @f4 0x1406c9e80  shared/ai/BGSProcedureDialogueActivate.cpp:689
namespace ns_BGSProcedureDialogueActivateExecState_SaveGame {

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

// src: RTTI (Actor)
class Actor : public TESForm, public BSHandleRefObject
{
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, actor.m_pointer);
    return actor;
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

class CustomActorPackageData;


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
    // src: reasoned name (slot 23, the type name saved before the location)
    virtual const BSFixedString& GetSaveTypeName() const;
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;       // slot 24
};

// src: PC_PDB_2019 (BGSTopicSubtypeUnion)
class BGSTopicSubtypeUnion
{
public:
    void SaveGame(BGSSaveFormBuffer* buffer);

    uint8_t pad00[0x8];
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void CleanUp();
    virtual void RecycleChildren();
    virtual void GetDialogueTopicSelection();
    virtual void GetHoldPositionLocation();
    virtual void QType();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);   // slot 6
};

class BGSProcedureDialogueExecState : public IProcedureTreeExecState
{
};

// src: PC_PDB_2019 (BGSProcedureDialogueActivateExecState)
class BGSProcedureDialogueActivateExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pWaitLocation;                  // 08
    const IAIWorldLocation* pTargetTriggerLocation;         // 10
    BSTSmartPointer<BSPathingRequest> spPathRequest;        // 18
    ActorHandle hActorToSpeakTo;                            // 20
    float fEventWaitTimer;                                  // 24
    BGSTopicSubtypeUnion TopicSelection;                    // 28
    BGSProcedureDialogueExecState* pDialogueExecState;      // 30
    bool bHeadTrackTarget;                                  // 38
    bool bSceneRequested;                                   // 39
    bool bScenePlaying;                                     // 3a
};

// src: PC_PDB_2019 0x1406c9e80
void BGSProcedureDialogueActivateExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData)
{
    bool bhasWaitLocation = pWaitLocation != 0;
    bool bhasTargetTriggerLocation = pTargetTriggerLocation != 0;
    bool bhasDialogueExecState = pDialogueExecState != 0;
    apSaveGameBuffer->Write(bhasWaitLocation);
    if (bhasWaitLocation) {
        apSaveGameBuffer->SaveString(pWaitLocation->GetSaveTypeName().QString(), 0);
        pWaitLocation->SaveGame(apSaveGameBuffer);
    }
    apSaveGameBuffer->Write(bhasTargetTriggerLocation);
    if (bhasTargetTriggerLocation) {
        apSaveGameBuffer->SaveString(pTargetTriggerLocation->GetSaveTypeName().QString(), 0);
        pTargetTriggerLocation->SaveGame(apSaveGameBuffer);
    }
    ActorPointer actor = LookupActor(hActorToSpeakTo);
    apSaveGameBuffer->SaveFormID(actor.m_pointer, 0);
    if (actor.m_pointer)
        actor.m_pointer->DecRefHandle();
    TopicSelection.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(bhasDialogueExecState);
    if (bhasDialogueExecState)
        pDialogueExecState->SaveGame(apSaveGameBuffer, apCustomData);
    apSaveGameBuffer->Write(bHeadTrackTarget);
    PathingStreamSaveGame stream;
    stream.PathingStreamSaveGame_ctor(apSaveGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest(spPathRequest);
    stream.Stream().WriteRequest(sprequest);
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.PathingStreamSaveGame_dtor();
}
}   // namespace ns_BGSProcedureDialogueActivateExecState_SaveGame

// @f4 0x1406ca410  shared/ai/BGSProcedureDialogueActivate.cpp:775
struct BGSProcedureDialogueActivateExecState_InitLoadGame_Sub {
    void* vtable;
};

struct BGSProcedureDialogueActivateExecState_InitLoadGame_Obj {
    uint64_t unk00;
    BGSProcedureDialogueActivateExecState_InitLoadGame_Sub* unk08;
    BGSProcedureDialogueActivateExecState_InitLoadGame_Sub* unk10;
};

extern "C" void BGSProcedureDialogueActivateExecState_InitLoadGame(BGSProcedureDialogueActivateExecState_InitLoadGame_Obj* self, void* arg)
{
    BGSProcedureDialogueActivateExecState_InitLoadGame_Sub* a = self->unk08;
    if (a != nullptr) {
        void** vt = *reinterpret_cast<void***>(a);
        reinterpret_cast<void(*)(BGSProcedureDialogueActivateExecState_InitLoadGame_Sub*)>(vt[0x1A])(a);
    }
    BGSProcedureDialogueActivateExecState_InitLoadGame_Sub* b = self->unk10;
    if (b != nullptr) {
        void** vt = *reinterpret_cast<void***>(b);
        reinterpret_cast<void(*)(BGSProcedureDialogueActivateExecState_InitLoadGame_Sub*, void*)>(vt[0x1A])(b, arg);
    }
}

// @f4 0x1406caf10  game/ai/AIProcess.h:1380
namespace ns_BGSProcedureDialogueActivate_lambda_4fc2d153_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureDialogueActivate_lambda_4fc2d153_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureDialogueActivate_lambda_4fc2d153_operator_call

// @f4 0x1406caf40  game/ai/AIProcess.h:1395
namespace ns_BGSProcedureDialogueActivate_lambda_6583f6ab_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureDialogueActivate_lambda_6583f6ab_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureDialogueActivate_lambda_6583f6ab_operator_call

// @f4 0x1406caf60  shared/ai/BGSProcedureDialogueActivate.cpp:822
namespace ns_UnitTestBGSProcedureDialogueActivate {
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
    extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes;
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
    const BSFixedString& k = BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes;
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
}   // namespace ns_UnitTestBGSProcedureDialogueActivate

// @f4 0x1406cb020  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureDialogueActivate_lambda_91fb3ca8_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureDialogueActivate_lambda_91fb3ca8_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureDialogueActivate_lambda_91fb3ca8_operator_call

// @f4 0x1406cb0a0  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureDialogueActivate_lambda_2d5e5648_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x1406cb150  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureDialogueActivate_lambda_40ae85dd_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool BGSProcedureDialogueActivate_lambda_40ae85dd_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSProcedureDialogueActivate_lambda_40ae85dd_operator_call

// @f4 0x1406cb1a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureDialogueActivate_lambda_40ae85dd_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureDialogueActivate_lambda_40ae85dd_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcedureDialogueActivate_lambda_40ae85dd_helper_func_cdecl

// @f4 0x1406cb220  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureDialogueActivate_lambda_51631390_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProcedureDialogueActivate_lambda_51631390_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureDialogueActivate_lambda_51631390_operator_call

// @f4 0x1406cb240  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureDialogueActivate_lambda_51631390_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedureDialogueActivate_lambda_51631390_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureDialogueActivate_lambda_51631390_helper_func_cdecl

// @f4 0x1406cb290  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureDialogueActivate_lambda_0464432c_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureDialogueActivate_lambda_0464432c_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureDialogueActivate_lambda_0464432c_operator_call

// @f4 0x1406cb2d0  game/ai/AIProcess.h:1453
namespace ns_BGSProcedureDialogueActivate_lambda_59cf8b06_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSProcedureDialogueActivate_lambda_59cf8b06_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureDialogueActivate_lambda_59cf8b06_operator_call

// @f4 0x1406cb310  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureDialogueActivate_lambda_f2c7aff5_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureDialogueActivate_lambda_f2c7aff5_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureDialogueActivate_lambda_f2c7aff5_operator_call

// @f4 0x1406cb360  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSProcedureDialogueActivate {
class BGSProcedureDialogueActivate;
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
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivate, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureDialogueActivate, IProcedure > {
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
class AutoRegisterCreator<BGSProcedureDialogueActivate, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivate, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureDialogueActivate, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivate, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureDialogueActivate

// @f4 0x1406cb3b0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGSProcedureDialogueActivate {
extern const unsigned char AutoRegisterFactory_vftable_BGSProcedureDialogueActivate[];

struct AutoRegisterFactory // src: PDB 1.10.155
{
    const void* vftable; // src: PDB 1.10.155
};

struct BSTFactoryManager // src: PDB 1.10.155
{
    char padding[8];
    void* factories; // src: PDB 1.10.155 (scatter table)
};

extern BSTFactoryManager* BSTSingletonImplicit_QInstance_IProcedure(); // src: PDB 1.10.155 (QInstance)
extern void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* aTable, const void* aIdentifier, const void** aCreator); // src: PDB 1.10.155 (SetAtImpl)

// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivate,IProcedure>,...>::AutoRegisterFactory  // src: PDB 1.10.155
AutoRegisterFactory* AutoRegisterFactory_ctor_BGSProcedureDialogueActivate(AutoRegisterFactory* aThis, const void* aIdentifier)
{
    aThis->vftable = AutoRegisterFactory_vftable_BGSProcedureDialogueActivate;
    const void* registered = aThis;
    BSTFactoryManager* manager = BSTSingletonImplicit_QInstance_IProcedure();
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(&manager->factories, aIdentifier, &registered);
    return aThis;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedureDialogueActivate

// @f4 0x1406cb410
namespace ns_BGSProcedureTyped_ctor_kProcedureDialogueActivateParamTypes {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureDialogueActivateParamTypes[];  // src: RTTI (the template argument)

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

template BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes>::BGSProcedureTyped();
}   // namespace ns_BGSProcedureTyped_ctor_kProcedureDialogueActivateParamTypes

// @f4 0x1406cb4a0  shared/ai/BGSProcedureDialogueActivate.h:54
namespace ns_BGSProcedureDialogueActivate_ctor {
struct ProcedureCondition;
struct ConditionArrayStorage
{
    ProcedureCondition* entries;
    uint32_t capacity;
    uint32_t count;
};

ConditionArrayStorage* BSTArrayHeapAllocator_ctor(ConditionArrayStorage* storage);
uint32_t* BSTArrayBase_ctor(uint32_t* count);

struct ConditionArray
{
    ConditionArrayStorage storage;
    uint32_t count;
};

struct ParameterArray
{
    ConditionArray array;
    bool bPointerMode;

    ParameterArray()
    {
        BSTArrayHeapAllocator_ctor(&array.storage);
        BSTArrayBase_ctor(&array.count);
        bPointerMode = false;
    }
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : procedureFlags(0), parent(0) {}

    virtual void Execute();

    ParameterArray conditions;
    uint32_t procedureFlags;
    BGSProcedureBase* parent;
};

class BGSProcedureDialogueActivate : public BGSProcedureBase
{
public:
    BGSProcedureDialogueActivate() {}
    BGSProcedureDialogueActivate* BGSProcedureDialogueActivate_ctor();
};

BGSProcedureDialogueActivate* BGSProcedureDialogueActivate::BGSProcedureDialogueActivate_ctor()
{
    this->BGSProcedureDialogueActivate::BGSProcedureDialogueActivate();
    return this;
}
}   // namespace ns_BGSProcedureDialogueActivate_ctor

// @f4 0x1406cb560
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureDialogueActivate {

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
//   AutoRegisterCreator<BGSProcedureDialogueActivate, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureDialogueActivate_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureDialogueActivate

// @f4 0x1406cb5b0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureDialogueActivate {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureDialogueActivate(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureDialogueActivate

// @f4 0x1406cb600
namespace ns_BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSPackageDataLocation {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IPackageDataTypeCheck_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSPackageDataLocation(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IPackageDataTypeCheck_vftable;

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
}   // namespace ns_BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSPackageDataLocation

// @f4 0x1406cb650
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureDialogueActivateParamTypes {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_dtor_kProcedureDialogueActivateParamTypes(void* apArg1, int apArg2)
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
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureDialogueActivateParamTypes

// @f4 0x1406cb6b0
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSProcedureDialogueActivateExecState(PolymorphicObject* object, uint32_t flags)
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

// @f4 0x1406cb700
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSProcedureDialogueActivate {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

template <class Product>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* BSTDerivedCreator_scalar_deleting_dtor_BGSProcedureDialogueActivate(uint32_t deletionFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deletionFlags & 1)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
        }
        return this;
    }
};

template class IBSTCreator<IProcedure>;
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSProcedureDialogueActivate

// @f4 0x1406cb750
namespace ns_BGSProcedureDialogueActivate_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureDialogueActivate, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureDialogueActivate
{
public:
	virtual ~BGSProcedureDialogueActivate() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureDialogueActivate_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedureDialogueActivate::BGSProcedureDialogueActivate_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedureDialogueActivate::~BGSProcedureDialogueActivate();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedureDialogueActivate_scalar_deleting_dtor

// @f4 0x1406cb7b0
namespace ns_BGSProcedureDialogueActivateExecState_scalar_deleting_dtor {
struct BGSProcedureDialogueActivateExecState;
struct BSPathingRequest;

struct BGSProcedureDialogueActivateExecState
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    BSPathingRequest* spPathRequest; // +0x18
    uint8_t pad20[0x8];
    unsigned char m28; // +0x28
};

struct BSPathingRequest
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char IProcedureTreeExecState_vftable[];
extern unsigned char BGSProcedureDialogueActivateExecState_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BGSTopicSubtypeUnion_dtor(void*);
void* BGSProcedureDialogueActivateExecState_RecycleChildren(BGSProcedureDialogueActivateExecState*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureDialogueActivateExecState_scalar_deleting_dtor(BGSProcedureDialogueActivateExecState* apArg1, int apArg2)
{
    apArg1->m0 = BGSProcedureDialogueActivateExecState_vftable;
    BGSProcedureDialogueActivateExecState_RecycleChildren(apArg1, apArg2);
    BGSTopicSubtypeUnion_dtor(&apArg1->m28);
    if (apArg1->spPathRequest != 0)
    {
        BSPathingRequest* value3 = apArg1->spPathRequest;
        if (_InterlockedDecrement((long*)&apArg1->spPathRequest->uiRefCount) == 0)
        {
            value3->vf0(1);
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
}   // namespace ns_BGSProcedureDialogueActivateExecState_scalar_deleting_dtor

// @f4 0x1406cb8e0  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSProcedureDialogueActivate_IProcedure_Destroy(void*, IProcedure* product)
{
    delete product;
}
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406cb900  shared/ai/IPackageData.h:148
// src: reasoned name

extern unsigned char kPackageDataLocationTypeName[];

void* BGSPackageDataTypeCheck_GetDefaultTypeName_BGSPackageDataLocation()
{
    return kPackageDataLocationTypeName;
}

// @f4 0x1406cb910  shared/ai/BGSProcedureDialogueActivate.h:89
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

void* BGSProcedureDialogueActivateExecState_GetDialogueTopicSelection(UnkObject* self) {
    return &self->unk28;
}

// @f4 0x1406cb920  shared/ai/Package.h:164
namespace ns_TESPackage_GetDialogueWait {
struct TESPackage
{
    unsigned __int64 unk00;
    unsigned __int64 SourceFiles;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned int PackData_iPackFlags;
    unsigned char GetDialogueWait() const;
};
unsigned char TESPackage::GetDialogueWait() const
{
    unsigned char bits = static_cast<unsigned char>(PackData_iPackFlags >> 5);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_TESPackage_GetDialogueWait

// @f4 0x1406cb930  shared/ai/BGSProcedure.h:354
namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureDialogueActivateParamTypes {
extern const BGSProcedureParamInfo kProcedureDialogueActivateParamTypes_2[];

uint8_t BGSProcedureTyped_GetParamRequired_kProcedureDialogueActivateParamTypes(const void*, uint32_t iparamIndex)
{
    return kProcedureDialogueActivateParamTypes_2[iparamIndex].type;
}
}   // namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureDialogueActivateParamTypes

// @f4 0x1406cb950  shared/ai/IPackageData.h:143
namespace ns_BGSPackageDataTypeCheck_GetTypeName_BGSPackageDataLocation {
extern int IAIWorldLocationHandle_QTypeS_local_static_guard;
extern unsigned char IAIWorldLocationHandle_QTypeS_str[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_IAIWorldLocationHandle_QTypeS_str();

void* BGSPackageDataTypeCheck_GetTypeName_BGSPackageDataLocation()
{
    if ((IAIWorldLocationHandle_QTypeS_local_static_guard & 1) == 0)
    {
        IAIWorldLocationHandle_QTypeS_local_static_guard = IAIWorldLocationHandle_QTypeS_local_static_guard | 1;
        BSFixedString_ctor_char(IAIWorldLocationHandle_QTypeS_str, "Location");
        atexit_atonexit(atexit_IAIWorldLocationHandle_QTypeS_str);
    }
    return IAIWorldLocationHandle_QTypeS_str;
}
}   // namespace ns_BGSPackageDataTypeCheck_GetTypeName_BGSPackageDataLocation

// @f4 0x1406cb9b0  shared/ai/BGSProcedure.h:342
namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureDialogueActivateParamTypes {
extern const BGSProcedureParamInfo kProcedureDialogueActivateParamTypes_2[];

const char* BGSProcedureTyped_QExpectedParamName_kProcedureDialogueActivateParamTypes(const void*, uint32_t iparamIndex)
{
    return kProcedureDialogueActivateParamTypes_2[iparamIndex].name;
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureDialogueActivateParamTypes

// @f4 0x1406cb9d0  shared/ai/BGSProcedure.h:336
extern "C" {
    extern void* kProcedureDialogueActivateParamTypes_0_pTypeCheck[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType_kProcedureDialogueActivateParamTypes(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return kProcedureDialogueActivateParamTypes_0_pTypeCheck[index];
}

// @f4 0x1406cb9f0  shared/ai/BGSProcedure.h:348
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureDialogueActivateParamTypes {
// BGSProcedureTyped_QExpectedParamTypeName_kProcedureDialogueActivateParamTypes: calls virtual function 1 of the object in entry a_index of the table kProcedureDialogueActivateParamTypes_0_pTypeCheck.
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

extern Entry kProcedureDialogueActivateParamTypes_0_pTypeCheck[];

struct Object {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_kProcedureDialogueActivateParamTypes(uint32_t a_index);
};

void Object::BGSProcedureTyped_QExpectedParamTypeName_kProcedureDialogueActivateParamTypes(uint32_t iparamIndex)
{
    kProcedureDialogueActivateParamTypes_0_pTypeCheck[iparamIndex].object->GetTypeName();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureDialogueActivateParamTypes

// @f4 0x1406cba10  bscore/bstsingleton.h:200
namespace ns_BSTSingletonSDM_QInstance_BGSAIOperationsMeter {
extern void* BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter;

void* BSTSingletonSDM_QInstance_BGSAIOperationsMeter()
{
    return BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter;
}
}   // namespace ns_BSTSingletonSDM_QInstance_BGSAIOperationsMeter

// @f4 0x1406cba20  bscore/bstsingleton.h:138
extern void* BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter;

void* BSTSingletonSDMBase_QInstance_BGSAIOperationsMeter()
{
    return BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter;
}

// @f4 0x1406cba30  shared/ai/IPackageData.h:153
namespace ns_BGSPackageDataTypeCheck_QInstanceS_BGSPackageDataLocation {
extern "C" void* BGSPackageDataTypeCheck_vftable_BGSPackageDataLocation;
extern "C" void* atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
extern "C" uint32_t BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation;
extern "C" void* BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
extern "C" void atexit_atonexit(void* self);

extern "C" void* BGSPackageDataTypeCheck_QInstanceS_BGSPackageDataLocation()
{
    uint32_t flags = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation;
    if ((flags & 1) == 0) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation = flags | 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation = &BGSPackageDataTypeCheck_vftable_BGSPackageDataLocation;
        atexit_atonexit(&atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation);
    }
    return &BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
}
}   // namespace ns_BGSPackageDataTypeCheck_QInstanceS_BGSPackageDataLocation

// @f4 0x1406cba70  shared/ai/BGSProcedure.h:313
namespace ns_BGSProcedureTyped_QType_kProcedureDialogueActivateParamTypes {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureDialogueActivateParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes;
}
}   // namespace ns_BGSProcedureTyped_QType_kProcedureDialogueActivateParamTypes

// @f4 0x1406cba80  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_QType_BGSProcedureDialogueActivateExecState {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState;

class BGSProcedureDialogueActivateExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState>::QType() const
{
    return BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState;
}
}   // namespace ns_BGSTypedItem_QType_BGSProcedureDialogueActivateExecState

// @f4 0x1406cba90  shared/ai/BGSProcedure.h:314
namespace ns_BGSProcedureTyped_QTypeS_kProcedureDialogueActivateParamTypes {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes[];

void* BGSProcedureTyped_QTypeS_kProcedureDialogueActivateParamTypes()
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes;
}
}   // namespace ns_BGSProcedureTyped_QTypeS_kProcedureDialogueActivateParamTypes

// @f4 0x1406cbaa0  shared/ai/IAIWorldLocation.h:136
namespace ns_IAIWorldLocationHandle_QTypeS {
extern int IAIWorldLocationHandle_QTypeS_local_static_guard;
extern unsigned char IAIWorldLocationHandle_QTypeS_str[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_IAIWorldLocationHandle_QTypeS_str();

void* IAIWorldLocationHandle_QTypeS()
{
    if ((IAIWorldLocationHandle_QTypeS_local_static_guard & 1) == 0)
    {
        IAIWorldLocationHandle_QTypeS_local_static_guard = IAIWorldLocationHandle_QTypeS_local_static_guard | 1;
        BSFixedString_ctor_char(IAIWorldLocationHandle_QTypeS_str, "Location");
        atexit_atonexit(atexit_IAIWorldLocationHandle_QTypeS_str);
    }
    return IAIWorldLocationHandle_QTypeS_str;
}
}   // namespace ns_IAIWorldLocationHandle_QTypeS

// @f4 0x142a58ba0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureDialogueActivate {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureDialogueActivate();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureDialogueActivate() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureDialogueActivate);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureDialogueActivate

// @f4 0x142a58bd0  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureDialogueActivate(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a58be0  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureDialogueActivate;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureDialogueActivate(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureDialogueActivate);
}

// @f4 0x142a58bf0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureDialogueActivate {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureDialogueActivate;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureDialogueActivate(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureDialogueActivate);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureDialogueActivate

// @f4 0x142a58c00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureDialogueActivate {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureDialogueActivate;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureDialogueActivate(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureDialogueActivate);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureDialogueActivate

// @f4 0x142a58c10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureDialogueActivate {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureDialogueActivate;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureDialogueActivate(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureDialogueActivate);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureDialogueActivate

// @f4 0x142a58c20  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes_BGSProcedureDialogueActivate {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes_BGSProcedureDialogueActivate();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes_BGSProcedureDialogueActivate() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes_BGSProcedureDialogueActivate);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes_BGSProcedureDialogueActivate

// @f4 0x142a58c40  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes_BGSProcedureDialogueActivate {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes_BGSProcedureDialogueActivate();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes_BGSProcedureDialogueActivate() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes_BGSProcedureDialogueActivate);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes_BGSProcedureDialogueActivate

// @f4 0x142a58c60  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureDialogueActivate {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureDialogueActivate();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureDialogueActivate() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureDialogueActivate);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureDialogueActivate

// @f4 0x142a58c80  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureDialogueActivate {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureDialogueActivate();
extern uint64_t BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureDialogueActivate() {
    BSFixedString_ctor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureDialogueActivate);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureDialogueActivate

// @f4 0x142a58ca0  shared/ai/BGSTypedItem.h:57
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState_BGSProcedureDialogueActivate();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState_BGSProcedureDialogueActivate() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState_BGSProcedureDialogueActivate);
}

// @f4 0x142a58cc0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureDialogueExecState_BGSProcedureDialogueActivate {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureDialogueExecState_BGSProcedureDialogueActivate();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureDialogueExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureDialogueExecState_BGSProcedureDialogueActivate() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureDialogueExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureDialogueExecState_BGSProcedureDialogueActivate);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureDialogueExecState_BGSProcedureDialogueActivate

// @f4 0x142a58ce0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureDialogueActivate {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureDialogueActivate();
extern uint64_t BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureDialogueActivate() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureDialogueActivate);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureDialogueActivate

// @f4 0x142a58d00  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureDialogueActivate {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureDialogueActivate();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeProcedure;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureDialogueActivate() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureDialogueActivate);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureDialogueActivate

// @f4 0x142a58d20  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate();
extern uint64_t BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate

// @f4 0x142a58d40  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureDialogueActivate {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureDialogueActivate();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureDialogueActivate() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureDialogueActivate);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureDialogueActivate

// @f4 0x142a58d60  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate();
extern uint64_t BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate

// @f4 0x142a58d80  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureDialogueActivate {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureDialogueActivate();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureDialogueActivate() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureDialogueActivate);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureDialogueActivate

// @f4 0x142a58da0  shared/ai/BGSTypedItem.h:57
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureDialogueActivate();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureDialogueActivate() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureDialogueActivate);
}

// @f4 0x142a58dc0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureDialogueActivate {
// One of a table of startup thunks: each builds its global helper object and
// then hands the associated table entry to the shared check routine.

extern uint32_t BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
extern uint32_t atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureDialogueActivate;

void BSFixedString_ctor(void* helper);
int atexit_atonexit(void* entry);

int init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureDialogueActivate() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    return atexit_atonexit(&atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureDialogueActivate);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureDialogueActivate

// @f4 0x142a58de0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate();
extern uint64_t BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate

// @f4 0x142a58e00  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureDialogueActivate {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureDialogueActivate();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureDialogueActivate() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureDialogueActivate);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureDialogueActivate

// @f4 0x142a58e20  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSProcedureDialogueActivate {
extern float DEG_1_BGSProcedureDialogueActivate;
extern float real_41700000;
extern float DEG_15_BGSProcedureDialogueActivate;

void init_DEG_15_BGSProcedureDialogueActivate()
{
	DEG_15_BGSProcedureDialogueActivate = real_41700000 * DEG_1_BGSProcedureDialogueActivate;
}
}   // namespace ns_init_DEG_15_BGSProcedureDialogueActivate

// @f4 0x142a58e40  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSProcedureDialogueActivate {
extern float DEG_TO_RAD_BGSProcedureDialogueActivate;
extern float DEG_1_BGSProcedureDialogueActivate;

void init_DEG_1_BGSProcedureDialogueActivate()
{
    DEG_1_BGSProcedureDialogueActivate = DEG_TO_RAD_BGSProcedureDialogueActivate;
}
}   // namespace ns_init_DEG_1_BGSProcedureDialogueActivate

// @f4 0x142a58e60  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSProcedureDialogueActivate[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureDialogueActivate()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedureDialogueActivate, 0);
}

// @f4 0x142a58e70  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureDialogueActivate {
extern float fHk2BSScaleSC_BGSProcedureDialogueActivate;
extern float fBS2HkScaleSC_BGSProcedureDialogueActivate;

float init_bhkConvert_fBS2HkScaleSC_BGSProcedureDialogueActivate()
{
    fBS2HkScaleSC_BGSProcedureDialogueActivate = 1.0f / fHk2BSScaleSC_BGSProcedureDialogueActivate;
    return 1.0f / fHk2BSScaleSC_BGSProcedureDialogueActivate;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureDialogueActivate

// @f4 0x142a58e90  bspathfinding/MovementDefines.h:247
extern float DEG_15_BGSProcedureDialogueActivate;
extern float fMaxAngleToConsiderForwardC_BGSProcedureDialogueActivate;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureDialogueActivate()
{
    fMaxAngleToConsiderForwardC_BGSProcedureDialogueActivate = DEG_15_BGSProcedureDialogueActivate;
}

// @f4 0x142a58eb0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureDialogueActivate {
extern float DEG_15_BGSProcedureDialogueActivate;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureDialogueActivate;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureDialogueActivate()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureDialogueActivate = DEG_15_BGSProcedureDialogueActivate;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureDialogueActivate

// @f4 0x142a58ed0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureDialogueActivate {
extern float DEG_1_BGSProcedureDialogueActivate;
extern float fSmallAngleS_BGSProcedureDialogueActivate;

void init_Movement_Constants_fSmallAngleS_BGSProcedureDialogueActivate()
{
    fSmallAngleS_BGSProcedureDialogueActivate = DEG_1_BGSProcedureDialogueActivate;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureDialogueActivate

// @f4 0x142a58ef0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureDialogueActivate {
extern float DEG_1_BGSProcedureDialogueActivate;
extern float fSmallAngleSpeedS_BGSProcedureDialogueActivate;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureDialogueActivate()
{
    fSmallAngleSpeedS_BGSProcedureDialogueActivate = DEG_1_BGSProcedureDialogueActivate;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureDialogueActivate

// @f4 0x142a58f10  shared/ai/BGSProcedureDialogueActivate.cpp:74
namespace ns_init_kProcedureDialogueActivateParamTypes {
// init_kProcedureDialogueActivateParamTypes: static initialiser for a package procedure's parameter table: three entries
// ("Location", "LookAtTarget" and an unnamed bool), each pointing at its shared type-check object,
// which is built on first use and destroyed at exit.

class IAITarget;
class BGSPackageDataRef;
class IPackageDataAIWorldLocationHandle;
class BGSPackageDataLocation;
class BGSPackageDataBool;

template <class Interface, class Data>
class BGSPackageDataTypeCheck
{
public:
    virtual bool Check(void* a_data);
};

struct ParamEntry
{
    void* typeCheck;
    bool required;
    const char* name;
};

extern uint32_t BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef;
extern uint32_t BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation;
extern uint32_t BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool;
extern BGSPackageDataTypeCheck<IAITarget, BGSPackageDataRef> BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
extern BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataLocation> BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
extern BGSPackageDataTypeCheck<BGSPackageDataBool, BGSPackageDataBool> BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
extern ParamEntry kProcedureDialogueActivateParamTypes_0_pTypeCheck;
extern ParamEntry kProcedureDialogueActivateParamTypes_1_pTypeCheck;
extern ParamEntry kProcedureDialogueActivateParamTypes_2_pTypeCheck;

void atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef_address();
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation();
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool_address();
int atexit_atonexit(void (*a_function)());

void init_kProcedureDialogueActivateParamTypes()
{
    if (!(BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef |= 1;
        new (&BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance) BGSPackageDataTypeCheck<IAITarget, BGSPackageDataRef>;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef_address);
    }
    kProcedureDialogueActivateParamTypes_0_pTypeCheck.required = true;
    kProcedureDialogueActivateParamTypes_0_pTypeCheck.typeCheck = &BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
    kProcedureDialogueActivateParamTypes_0_pTypeCheck.name = "Location";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation) BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataLocation>;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation);
    }
    kProcedureDialogueActivateParamTypes_1_pTypeCheck.required = true;
    kProcedureDialogueActivateParamTypes_1_pTypeCheck.typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
    kProcedureDialogueActivateParamTypes_1_pTypeCheck.name = "LookAtTarget";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataBool) BGSPackageDataTypeCheck<BGSPackageDataBool, BGSPackageDataBool>;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool_address);
    }
    kProcedureDialogueActivateParamTypes_2_pTypeCheck.required = true;
    kProcedureDialogueActivateParamTypes_2_pTypeCheck.typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
}
}   // namespace ns_init_kProcedureDialogueActivateParamTypes

// @f4 0x142a59000  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureDialogueActivate {
extern float fBS2HkScaleSC_BGSProcedureDialogueActivate;
extern float vBS2HkScaleSC_BGSProcedureDialogueActivate;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcedureDialogueActivate;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcedureDialogueActivate;

void init_bhkConvert_vBS2HkScaleSC_BGSProcedureDialogueActivate()
{
	vBS2HkScaleSC_BGSProcedureDialogueActivate = fBS2HkScaleSC_BGSProcedureDialogueActivate;
	vBS2HkScaleSC_m128_f32_1_BGSProcedureDialogueActivate = fBS2HkScaleSC_BGSProcedureDialogueActivate;
	vBS2HkScaleSC_m128_f32_2_BGSProcedureDialogueActivate = fBS2HkScaleSC_BGSProcedureDialogueActivate;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureDialogueActivate

// @f4 0x142a59030  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureDialogueActivate {
extern float fHk2BSScaleSC_BGSProcedureDialogueActivate;
extern float vHk2BSScaleSC_BGSProcedureDialogueActivate;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcedureDialogueActivate;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcedureDialogueActivate;

void init_bhkConvert_vHk2BSScaleSC_BGSProcedureDialogueActivate()
{
	vHk2BSScaleSC_BGSProcedureDialogueActivate = fHk2BSScaleSC_BGSProcedureDialogueActivate;
	vHk2BSScaleSC_m128_f32_1_BGSProcedureDialogueActivate = fHk2BSScaleSC_BGSProcedureDialogueActivate;
	vHk2BSScaleSC_m128_f32_2_BGSProcedureDialogueActivate = fHk2BSScaleSC_BGSProcedureDialogueActivate;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureDialogueActivate

// @f4 0x142bb96c0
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

// @f4 0x142bb9720
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureDialogueActivate {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureDialogueActivate()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureDialogueActivate

// @f4 0x142bb9730
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureDialogueActivate()
{
}

// @f4 0x142bb9740
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureDialogueActivate {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureDialogueActivate()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureDialogueActivate

// @f4 0x142bb9750
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureDialogueActivate {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureDialogueActivate()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureDialogueActivate

// @f4 0x142bb9760
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes_BGSProcedureDialogueActivate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes_BGSProcedureDialogueActivate() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes_BGSProcedureDialogueActivate

// @f4 0x142bb9770
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes_BGSProcedureDialogueActivate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes_BGSProcedureDialogueActivate() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes_BGSProcedureDialogueActivate

// @f4 0x142bb9780
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureDialogueActivate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureDialogueActivate() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureDialogueActivate

// @f4 0x142bb9790
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureDialogueActivate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureDialogueActivate() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureDialogueActivate

// @f4 0x142bb97a0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState_BGSProcedureDialogueActivate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState_BGSProcedureDialogueActivate() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState_BGSProcedureDialogueActivate

// @f4 0x142bb97b0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureDialogueExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureDialogueExecState_BGSProcedureDialogueActivate() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureDialogueExecState); }

// @f4 0x142bb97c0
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureDialogueActivate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureDialogueActivate() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureDialogueActivate

// @f4 0x142bb97d0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureDialogueActivate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureDialogueActivate() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureDialogueActivate

// @f4 0x142bb97e0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate

// @f4 0x142bb97f0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureDialogueActivate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureDialogueActivate() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureDialogueActivate

// @f4 0x142bb9800
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate

// @f4 0x142bb9810
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureDialogueActivate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureDialogueActivate() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureDialogueActivate

// @f4 0x142bb9820
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureDialogueActivate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureDialogueActivate() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureDialogueActivate

// @f4 0x142bb9830
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureDialogueActivate() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }

// @f4 0x142bb9840
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate

// @f4 0x142bb9850
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureDialogueActivate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureDialogueActivate() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureDialogueActivate

// @f4 0x142bb9860
namespace ns_atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IPackageDataTypeCheck_vftable;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;

void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation()
{
    BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation = &IPackageDataTypeCheck_vftable;
}
}   // namespace ns_atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation

// @f4 0x142bb9870
namespace ns_atexit_BGSProcedureDialogueActivate_InitSDM_autoRegBGSProcedureDialogueActivate {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedureDialogueActivate;

void atexit_BGSProcedureDialogueActivate_InitSDM_autoRegBGSProcedureDialogueActivate()
{
    autoRegBGSProcedureDialogueActivate = &IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_atexit_BGSProcedureDialogueActivate_InitSDM_autoRegBGSProcedureDialogueActivate

// @f4 0x142bb9880
namespace ns_atexit_IAIWorldLocationHandle_QTypeS_str {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IAIWorldLocationHandle_QTypeS_str;
void BSFixedString_dtor(void *object);

void atexit_IAIWorldLocationHandle_QTypeS_str() { BSFixedString_dtor(&IAIWorldLocationHandle_QTypeS_str); }
}   // namespace ns_atexit_IAIWorldLocationHandle_QTypeS_str
