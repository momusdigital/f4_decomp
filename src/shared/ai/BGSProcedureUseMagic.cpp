// Functions of shared/ai/BGSProcedureUseMagic in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <math.h>
#include <new>
#include "Actor.h"
#include <stdint.h>
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "BSSpinLock.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/Form.h"
#include "shared/IPackageData.h"
#include "shared/IProcedure.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "shared/ReadWriteLock.h"
#include "BSFixedString.h"
#include "shared/IProcedureTreeExecState.h"
#include "shared/BGSTypedItem.h"
#include "BSTEventSink.h"
#include "shared/IAIWorldLocation.h"
#include "BSPointerHandle.h"
#include "shared/BSPathingRequest.h"
#include "BSTArray_inst.h"
#include "shared/BGSPackageDataList.h"
#include "shared/IBSTCreator.h"
#include "shared/BSPathingStreamRead.h"
#include "AITimeStamp.h"
#include "fields/BGSProcedureUseMagicExecState.h"
#include "types/CustomActorPackageData.h"
#include "types/IPackageDataAIWorldLocationHandle.h"
#include "AIProcess.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x14070b820  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSProcedureUseMagic_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x14070b840  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSProcedureUseMagic_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSProcedureUseMagic_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x14070b880  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSProcedureUseMagic_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x14070b890  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureUseMagic_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureUseMagic_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureUseMagic_lambda_3917b636_operator_call

// @f4 0x14070b8e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureUseMagic_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureUseMagic_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSProcedureUseMagic_lambda_4b841932_operator_call

// @f4 0x14070b930  shared/ai/BGSProcedureUseMagic.cpp:136
namespace ns_BGSProcedureUseMagic_GetNumParamsExpected {
// src: RTTI .?AVBGSProcedureUseMagic@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureUseMagic {
public:
    virtual uint32_t GetNumParamsExpected();  // vtable slot 17
};

// Returns the constant 11 for this class.
uint32_t BGSProcedureUseMagic::GetNumParamsExpected()
{
    return 11;
}
}   // namespace ns_BGSProcedureUseMagic_GetNumParamsExpected

// @f4 0x14070b940  shared/ai/BGSProcedureUseMagic.cpp:191
namespace ns_BGSProcedureUseMagic_InitExecState {
class BGSProcedureUseMagic;

// The procedure's target as checked here: virtual slot 19 (vtable offset 0x98) says whether it is still usable.
class IAIWorldLocation {
public:
    virtual void Unk00();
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
    virtual bool IsUsable();  // 19
};

// What runs a procedure: the actor at +0x00 and the package data at +0x10.
class TESQuest;
struct BGSProcessParams {
    Actor* rProcessingActor;   // 00
    TESQuest* pQuest;    // 08
    void* PackageData;  // 10
};

// The use-magic procedure's running state.
struct UseMagicExecState {
    char unk00[0x10];                   // 00
    uint32_t unk10;                     // 10
    uint32_t unk14;                     // 14
    char unk18[0x08];                   // 18
    IAIWorldLocation* target;   // 20
    char unk28[0x10];                   // 28
    void* unk38;                        // 38
    char unk40[0x10];                   // 40
    uint16_t castCount;                 // 50
    char unk52[0x06];                   // 52
    uint32_t unk58;                     // 58
};

// The procedure's execution context.
struct BGSProcessContext {
    BGSProcessParams* rParams;  // 00
    UseMagicExecState* rExecState;       // 08
};

// An integer package data entry (its value at +0x10).
struct UseMagicPackageInt {
    char unk00[0x10];  // 00
    int32_t value;     // 10
};

UseMagicPackageInt* BGSProcedureBase_ParameterArray_GetParam_2(void* data, uint32_t index, void* package);  // a package data entry
// Finds a target for the procedure.
void BGSProcedureBase_AllocateLocation(BGSProcedureUseMagic* procedure, BGSProcessContext* context, uint32_t kind,
                   IAIWorldLocation** target);
int32_t BSRandom_Int_2(int32_t low, int32_t high);   // a random integer in [low, high]
void BGSProcessContext_SetNodeFailed(BGSProcessContext* context);  // ends the procedure

// src: RTTI .?AVBGSProcedureUseMagic@@, virtual function slot 9; the real name is not known yet.
// Starts a use-magic run when there is no usable target: resets the state, picks how many times to cast from the
// package's minimum/maximum entries (8 and 9, at least 1), finds a target and ends the procedure when there is none.
void BGSProcedureUseMagic_InitExecState(BGSProcedureUseMagic* procedure, BGSProcessContext* arContext)
{
    if (!*reinterpret_cast<void**>(reinterpret_cast<char*>(arContext->rParams->rProcessingActor) + 0x300)) {
        return;
    }
    UseMagicExecState* state = arContext->rExecState;
    if (state->target && state->target->IsUsable()) {
        return;
    }
    state->unk10 = 3;
    state->unk14 = 2;
    state->unk38 = NULL;
    state->unk58 = 0;
    void* package = arContext->rParams->PackageData;
    UseMagicPackageInt* minimum = BGSProcedureBase_ParameterArray_GetParam_2(reinterpret_cast<char*>(procedure) + 8, 8, package);
    UseMagicPackageInt* maximum = BGSProcedureBase_ParameterArray_GetParam_2(reinterpret_cast<char*>(procedure) + 8, 9, package);
    int32_t high = maximum->value;
    int32_t low = minimum->value;
    if (low > high) {
        const int32_t swap = high;
        high = low;
        low = swap;
    }
    if (high < 1) {
        high = 1;
    }
    if (low < 1) {
        low = 1;
    }
    const int32_t count = BSRandom_Int_2(low, high);
    state->castCount = static_cast<uint16_t>(count < 1 ? 1 : count);
    BGSProcedureBase_AllocateLocation(procedure, arContext, 0, &state->target);
    if (!state->target || !state->target->IsUsable()) {
        BGSProcessContext_SetNodeFailed(arContext);
    }
}
}   // namespace ns_BGSProcedureUseMagic_InitExecState

// @f4 0x14070ba70  shared/ai/BGSProcedureUseMagic.cpp:252
namespace ns_BGSProcedureUseMagic_InitActorLocation {
class IAIWorldLocation
{
public:
    virtual void unk00();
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
    virtual bool IsValid();
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    IAIWorldLocation* target;
};

struct BGSProcessContext
{
    uint64_t rParams;
    Holder* rExecState;
};

class BGSProcedureUseMagic
{
public:
    virtual void unk00();
    virtual void Copy();
    virtual void Compare();
    virtual void Save();
    virtual void Load();
    virtual void InitItem();
    virtual void Validate();
    virtual void ValidateExecState();
    virtual void CreateExecState();
    virtual void InitExecState(void* arg);
};

void BGSVisitProceduresInitActorLocation_SetInitialLocation(void* context, IAIWorldLocation* target);

void BGSProcedureUseMagic_InitActorLocation(BGSProcedureUseMagic* source, BGSProcessContext* arContext, void* arVisitor)
{
    Holder* holder = arContext->rExecState;
    if (holder->target == 0 || !holder->target->IsValid())
    {
        source->InitExecState(arContext);
        if (holder->target == 0 || !holder->target->IsValid())
            return;
    }
    BGSVisitProceduresInitActorLocation_SetInitialLocation(arVisitor, holder->target);
}
}   // namespace ns_BGSProcedureUseMagic_InitActorLocation

// @f4 0x14070baf0  shared/ai/BGSProcedureUseMagic.cpp:156
extern "C" int Actor_GetProcessLevel(void* self);
extern "C" void BGSProcedureUseMagic_ProcessLow(void* self, void* arg);
extern "C" void BGSProcedureUseMagic_ProcessHigh(void* self, void* arg);

extern "C" void BGSProcedureUseMagic_Process(void* self, void* arg)
{
    void* vtable = *reinterpret_cast<void**>(arg);
    void* obj = *reinterpret_cast<void**>(vtable);
    if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x300) == nullptr) {
        return;
    }
    int result = Actor_GetProcessLevel(obj);
    if (result != 0) {
        uint32_t v = static_cast<uint32_t>(result) - 1;
        if (v <= 2) {
            BGSProcedureUseMagic_ProcessLow(self, arg);
        }
        return;
    }
    BGSProcedureUseMagic_ProcessHigh(self, arg);
}

// @f4 0x14070bb60  shared/ai/BGSProcedureUseMagic.cpp:143
namespace ns_BGSProcedureUseMagic_InitSDM {
class BGSProcedureUseMagic; // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureUseMagic, IProcedure>     ProcedureUseMagicCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureUseMagicParamTypes;
extern "C" uint64_t      autoRegBGSProcedureUseMagic;
extern "C" uint32_t      S14_BGSProcedureUseMagic;
extern "C" void          atexit_BGSProcedureUseMagic_InitSDM_autoRegBGSProcedureUseMagic();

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

void RegisterProcedureUseMagicFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedureUseMagicParamTypes.Assign( "UseMagic" );

    if ( ( S14_BGSProcedureUseMagic & 1 ) == 0 )
    {
        S14_BGSProcedureUseMagic |= 1;
        void* self = new ( &autoRegBGSProcedureUseMagic )
            AutoRegisterFactory<ProcedureUseMagicCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedureUseMagicParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedureUseMagicParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedureUseMagic ) AutoRegisterCreator<BGSProcedureUseMagic, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedureUseMagic_InitSDM_autoRegBGSProcedureUseMagic );
    }
}
}   // namespace ns_BGSProcedureUseMagic_InitSDM

// @f4 0x14070cc60  shared/ai/BGSProcedureUseMagic.cpp:921
namespace ns_BGSProcedureUseMagic_ProcessLow {
class BSFixedString {
public:
  const char *data;
};

namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}

class IAIWorldLocation {
public:
  virtual void v0();
  virtual void Clone();
  virtual void RecycleChildren();
  virtual bool IsInSameSpaceAs(Actor *apActor);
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
  virtual bool IsValid();
};

class BGSProcessContext;

class BGSProcedureTravelExecState {
public:
  void Init(const IAIWorldLocation *apDestination);
  void Process(BGSProcessContext &arContext, bool abRideHorse);
};


struct ExecStateCreator {
  virtual void dummy();
  virtual IProcedureTreeExecState *Create();
};

template <class T> struct Entry {
  const char *key;
  T *value;
  Entry *next;
};
template <class T, unsigned N> struct FactoryManager {
  char pad0[0xc];
  unsigned capacity;
  char pad10[8];
  Entry<T> *sentinel;
  Entry<T> local[N];
  Entry<T> *entries;

  __forceinline Entry<T> *Find(const BSFixedString &name) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, (unsigned __int64)name.data, 0);
    Entry<T> *found = 0;
    if (entries) {
      Entry<T> *e = entries + (hash & (capacity - 1));
      if (e && e->next) {
        do {
          if (e->key == name.data) {
            found = e;
            break;
          }
          e = e->next;
          if (!e)
            break;
        } while (e != sentinel);
      }
    }
    return found;
  }
};
extern FactoryManager<ExecStateCreator, 256> &BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
extern BSFixedString BGSTypedItem_TypeName_BGSProcedureTravelExecState;

class BGSProcedureUseMagicExecState {
public:
  void *vtbl;
  void *sink;
  char pad[0x10];
  IAIWorldLocation *pLocation;
  char pad28[8];
  BGSProcedureTravelExecState *pTravelExecState;
};

class BGSProcessContext {
public:
  struct Data {
    Actor *pActor;
  } *pData;
  BGSProcedureUseMagicExecState *pExecState;
  void SetNodeFailed();
};

class BGSProcedureUseMagic {
public:
  virtual void v0();
  virtual void Copy();
  virtual void Compare();
  virtual void Save();
  virtual void Load();
  virtual void InitItem();
  virtual void Validate();
  virtual void ValidateExecState();
  virtual void CreateExecState();
  virtual void InitExecState(BGSProcessContext &arContext);
protected:
  void ProcessLow(BGSProcessContext &arContext) const;
};

// src: PC_PDB_2019 0x14070cc60
void BGSProcedureUseMagic::ProcessLow(BGSProcessContext &arContext) const {
  Actor *pActor = arContext.pData->pActor;
  if (!pActor->pCurrentProcess)
    return;
  BGSProcedureUseMagicExecState *pState = arContext.pExecState;
  IAIWorldLocation *pLocation = pState->pLocation;
  if (!pLocation || !pLocation->IsValid()) {
    const_cast<BGSProcedureUseMagic *>(this)->InitExecState(arContext);
    pLocation = pState->pLocation;
  }
  if (pLocation && pLocation->IsValid()) {
    if (!pLocation->IsInSameSpaceAs(pActor)) {
      if (!pState->pTravelExecState) {
        IProcedureTreeExecState *state = 0;
        Entry<ExecStateCreator> *it = BSTSingletonImplicit_QInstance_IProcedureTreeExecState().Find(BGSTypedItem_TypeName_BGSProcedureTravelExecState);
        if (it && it->value)
          state = it->value->Create();
        pState->pTravelExecState = static_cast<BGSProcedureTravelExecState *>(static_cast<void *>(state));
        pState->pTravelExecState->Init(pLocation);
      }
      if (pState->pTravelExecState)
        pState->pTravelExecState->Process(arContext, false);
    }
  } else {
    arContext.SetNodeFailed();
  }
}
}   // namespace ns_BGSProcedureUseMagic_ProcessLow

// @f4 0x14070cdd0  shared/ai/BGSProcedureUseMagic.cpp:984
namespace ns_BGSProcedureUseMagicExecState_ctor {
struct TESSpellCastEvent;
class BGSProcedureTravelExecState;
class MagicItem;
extern unsigned int BSUntypedPointerHandle_21_5_hNull;
template<unsigned IndexBits,unsigned AgeBits> class BSUntypedPointerHandle {
public:unsigned int uiHandle;BSUntypedPointerHandle():uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
};
namespace MagicSystem {enum CastingSource {};}
extern "C" void TESObjectREFR_Events_RegisterForSpellCast(BSTEventSink<TESSpellCastEvent>* sink);
class BGSProcedureUseMagicExecState:public BGSTypedItem<BGSProcedureUseMagicExecState,IProcedureTreeExecState>,public BSTEventSink<TESSpellCastEvent> {
public:
    enum USEMAGIC_MOVEMENT_STATE {};
    enum USEMAGIC_CASTING_STATE {};
    enum USEMAGIC_FAILURE_REASON {};
    USEMAGIC_MOVEMENT_STATE eMovementState;
    USEMAGIC_CASTING_STATE eCastingState;
    USEMAGIC_FAILURE_REASON eCastFailureInfo;
    const IAIWorldLocation* pLocation;
    const IAIWorldLocation* pTargetLocation;
    BGSProcedureTravelExecState* pTravelExecState;
    MagicItem* pMagic;
    unsigned int uiSpellType;
    BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hCaster,hTarget;
    MagicSystem::CastingSource eCastingSource;
    short sSpellsToCast;
    float fTimer,fMaxRange;
    BGSProcedureUseMagicExecState();
    virtual ~BGSProcedureUseMagicExecState();
};
// src: PC_PDB_2019 0x14070cdd0
BGSProcedureUseMagicExecState::BGSProcedureUseMagicExecState()
    :eMovementState(static_cast<USEMAGIC_MOVEMENT_STATE>(3)),eCastingState(static_cast<USEMAGIC_CASTING_STATE>(2)),eCastFailureInfo(static_cast<USEMAGIC_FAILURE_REASON>(0)),
    pLocation(0),pTargetLocation(0),pTravelExecState(0),pMagic(0),uiSpellType(0),eCastingSource(static_cast<MagicSystem::CastingSource>(1)),sSpellsToCast(0),fTimer(0),fMaxRange(0) {
    TESObjectREFR_Events_RegisterForSpellCast(this);
}
}   // namespace ns_BGSProcedureUseMagicExecState_ctor

// @f4 0x14070ce50  shared/ai/BGSProcedureUseMagic.cpp:991
namespace ns_BGSProcedureUseMagicExecState_dtor {
extern const void* BGSProcedureUseMagicExecState_vftable_BGSTypedItem[];
extern const void* BGSProcedureUseMagicExecState_vftable_BSTEventSink[];
extern const void* BSTEventSink_TESSpellCastEvent_vftable[];
extern const void* IProcedureTreeExecState_vftable[];

struct SpellCastSink
{
    const void* dispatch;
};

struct BGSProcedureUseMagicExecState
{
    const void* dispatch;
    SpellCastSink spellCastSink;

    void BGSProcedureUseMagicExecState_dtor();
};

void BGSProcedureUseMagicExecState_RecycleChildren(BGSProcedureUseMagicExecState* state);
void TESObjectREFR_Events_UnregisterForSpellCast(SpellCastSink* sink);

void BGSProcedureUseMagicExecState::BGSProcedureUseMagicExecState_dtor()
{
    dispatch = BGSProcedureUseMagicExecState_vftable_BGSTypedItem;
    spellCastSink.dispatch = BGSProcedureUseMagicExecState_vftable_BSTEventSink;
    BGSProcedureUseMagicExecState_RecycleChildren(this);
    TESObjectREFR_Events_UnregisterForSpellCast(&spellCastSink);
    spellCastSink.dispatch = BSTEventSink_TESSpellCastEvent_vftable;
    dispatch = IProcedureTreeExecState_vftable;
}
}   // namespace ns_BGSProcedureUseMagicExecState_dtor

// @f4 0x14070ceb0  shared/ai/BGSProcedureUseMagic.cpp:1001
namespace ns_BGSProcedureUseMagicExecState_ProcessEvent {
// src: RTTI (BGSProcedureUseMagicExecState). Virtual slot 1, an event handler: resolves the procedure's target
// handle (+0x3c); when the event is about that target and the procedure's spell (+0x30, id at +0x14) and the
// state is 6 (casting), one cast is used up (+0x48) and the state becomes 5. Always continues (returns 0).

// src: modding community (BSHandleRefObject: reference count in the low 10 bits)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefHandle() throw()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;   // 08
};

// src: RTTI (TESObjectREFR : TESForm, BSHandleRefObject, ...)
struct TESObjectREFR
{
    char formPart[0x20];
    NiRefObject handleRefObject;   // 20
};

// src: Gamebryo (NiPointer<T>), with the reference's handle count
struct RefPtr
{
    RefPtr() : object(0) {}
    ~RefPtr() throw()
    {
        if (object)
            object->handleRefObject.DecRefHandle();
    }

    TESObjectREFR* object;
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t* handle, RefPtr& out) throw();   // look up a reference by handle

struct MagicItem
{
    char unk00[0x14];
    uint32_t id;   // 14
};

struct TESSpellCastEvent
{
    TESObjectREFR* hCaster;   // 00
    uint32_t uiSpellFormID;                 // 08
};

// src: RTTI (BGSProcedureUseMagicExecState)
class BGSProcedureUseMagicExecState
{
public:
    virtual ~BGSProcedureUseMagicExecState();
    virtual int ProcessEvent(const TESSpellCastEvent& event, void* source);   // slot 1

    char unk08[0x0c - 0x08];
    int32_t state;                 // 0c
    char unk10[0x30 - 0x10];
    MagicItem* spell;     // 30
    char unk38[0x3c - 0x38];
    uint32_t targetHandle;         // 3c
    char unk40[0x48 - 0x40];
    int16_t castsLeft;             // 48
};

int BGSProcedureUseMagicExecState::ProcessEvent(const TESSpellCastEvent& arEvt, void* source)
{
    RefPtr spcaster;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&targetHandle, spcaster);
    if (spcaster.object) {
        if (spell && spcaster.object == arEvt.hCaster && arEvt.uiSpellFormID == spell->id && state == 6) {
            --castsLeft;
            state = 5;
        }
    }
    return Continue;
}
}   // namespace ns_BGSProcedureUseMagicExecState_ProcessEvent

// @f4 0x14070cf40  shared/ai/BGSProcedureUseMagic.cpp:1021
namespace ns_BGSProcedureUseMagicExecState_CleanUp {
struct ActorStuff;

struct MagicCaster {
	virtual void v0();
	virtual void Update();
	virtual void CastSpellImmediate();
	virtual void FindTouchTarget();
	virtual void RequestCastImpl();
	virtual void StartChargeImpl();
	virtual void StartReadyImpl();
	virtual void StartCastImpl();
	virtual void FinishCastImpl();
	virtual void InterruptCastImpl();
	virtual void SpellCast();
	virtual void CheckCast();
	virtual void GetCasterStatsObject();
	virtual void GetCasterAsActor();
	virtual void GetCasterObjectReference();
	virtual void GetMagicNode();
	virtual void ClearMagicNode();
	virtual void SetCurrentSpellImpl();
	virtual void SelectSpellImpl();
	virtual void DeselectSpellImpl();
	virtual void SetSkipCheckCast();
	virtual void SetCastingTimerForCharge();
	virtual void GetCastingSource();
	virtual void GetIsDualCasting();
	virtual void SetDualCasting(void* p);
};

struct Process {
	uint8_t pad[0x300];
	void* high;
};

struct Actor : MagicCaster {
	uint8_t pad[0x130 - sizeof(void*)];
	uint32_t flags;
	uint8_t pad2[0x300 - 0x134];
	AIProcess* pCurrentProcess;
};

class MagicItem;
struct BGSProcedureUseMagicExecState {
	virtual void v0();
	uint8_t pad[0x38 - 8];
	MagicItem* pMagic;
	uint8_t pad2[0x4c - 0x40];
	uint32_t eCastingSource;
	void BGSProcedureUseMagicExecState_CleanUp(Actor** pActor);
};

void Actor_ClearLookAtTarget(Actor* a);
void Actor_SetLooking(Actor* a, float f);
MagicCaster* Actor_GetMagicCasterAt(Actor* a, uint32_t idx);
void MagicCaster_InterruptCast(MagicCaster* r, int z);
void AIProcess_ClearProcedureHeadTrackTarget(void* h, Actor* a, bool b);
void AIProcess_SetAlwaysHit(void* h, int z);
void AIProcess_SetDoNoDamage(void* h, int z);
void AIProcess_SetDetectAlert(void* h, int z);
void AIProcess_SetProcedureDoesEquip(void* h, int z);

void BGSProcedureUseMagicExecState::BGSProcedureUseMagicExecState_CleanUp(Actor** arContext)
{
	Actor* actor = *arContext;
	Actor_ClearLookAtTarget(actor);
	Actor_SetLooking(actor, 0.0f);
	actor->flags &= 0xbfffffff;
	if (pMagic) {
		MagicCaster* r = Actor_GetMagicCasterAt(actor, eCastingSource);
		if (r) {
			MagicCaster_InterruptCast(r, 0);
			r->SetDualCasting(0);
		}
	}
	void* h = actor->pCurrentProcess;
	if (h) {
		AIProcess_ClearProcedureHeadTrackTarget(h, actor, true);
		AIProcess_SetAlwaysHit(h, 0);
		AIProcess_SetDoNoDamage(h, 0);
		AIProcess_SetDetectAlert(h, 0);
		AIProcess_SetProcedureDoesEquip(h, 0);
	}
}
}   // namespace ns_BGSProcedureUseMagicExecState_CleanUp

// @f4 0x14070d000  shared/ai/BGSProcedureUseMagic.cpp:1165
namespace ns_BGSProcedureUseMagicExecState_RecycleChildren {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t);
typedef void (*StoredCallback4)(uint64_t, uint64_t);
typedef uint64_t (*StoredCallback5)(uint64_t);
typedef void (*StoredCallback6)(uint64_t, uint64_t);
uint64_t BSTSingletonImplicit_QInstance_IAIWorldLocation();
uint64_t BSTFactoryManager_GetFactory_IAIWorldLocation(uint64_t, uint64_t);
uint64_t BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
uint64_t BSTFactoryManager_GetFactory_IProcedureTreeExecState(uint64_t, uint64_t);

void BGSProcedureUseMagicExecState_RecycleChildren(int64_t self)

{

  int64_t *value1;

  uint64_t value2;

  uint64_t value3;

  int64_t *value4;

  value1 = *(int64_t * *)&((fields::BGSProcedureUseMagicExecState *)self)->pLocation;

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0xb8)))((uint64_t)(value1));

    value3 = BSTSingletonImplicit_QInstance_IAIWorldLocation();

    value4 = (int64_t *)BSTFactoryManager_GetFactory_IAIWorldLocation((uint64_t)(value3),(uint64_t)(value2));

    if (value4 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback2*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));

    }

  }

  value1 = *(int64_t * *)&((fields::BGSProcedureUseMagicExecState *)self)->pTargetLocation;

  *(uint64_t *)&((fields::BGSProcedureUseMagicExecState *)self)->pLocation = 0;

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback3*>((*value1 + 0xb8)))((uint64_t)(value1));

    value3 = BSTSingletonImplicit_QInstance_IAIWorldLocation();

    value4 = (int64_t *)BSTFactoryManager_GetFactory_IAIWorldLocation((uint64_t)(value3),(uint64_t)(value2));

    if (value4 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback4*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));

    }

  }

  value1 = *(int64_t * *)&((fields::BGSProcedureUseMagicExecState *)self)->pTravelExecState;

  *(uint64_t *)&((fields::BGSProcedureUseMagicExecState *)self)->pTargetLocation = 0;

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback5*>((*value1 + 0x28)))((uint64_t)(value1));

    value3 = BSTSingletonImplicit_QInstance_IProcedureTreeExecState();

    value4 = (int64_t *)BSTFactoryManager_GetFactory_IProcedureTreeExecState((uint64_t)(value3),(uint64_t)(value2));

    if (value4 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback6*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));

    }

  }

  *(uint64_t *)&((fields::BGSProcedureUseMagicExecState *)self)->pTravelExecState = 0;

  return;

}
}   // namespace ns_BGSProcedureUseMagicExecState_RecycleChildren

// @f4 0x14070d0f0  shared/ai/BGSProcedureUseMagic.cpp:1063
namespace ns_BGSProcedureUseMagicExecState_SaveGame {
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
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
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



// src: RTTI (PathingRequest)
class PathingRequest : public BSPathingRequest
{
};


// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer(const BSTSmartPointer& other) : m_pointer(other.m_pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_uiRefCount);
    }

    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U>& other) : m_pointer(other.m_pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_uiRefCount);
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

// src: symbol map (BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator>)
class ObjectRefHandleArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ObjectRefHandle& operator[](uint32_t index) const { return static_cast<ObjectRefHandle*>(data)[index]; }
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

class BGSProcedureTravelExecState : public IProcedureTreeExecState
{
};

// src: RTTI (MagicItem)
class MagicItem : public TESForm
{
};

// src: PC_PDB_2019 (BSTEventSink<TESSpellCastEvent>)
class TESSpellCastEventSink
{
public:
    virtual ~TESSpellCastEventSink();
};

// src: PC_PDB_2019 (BGSProcedureUseMagicExecState)
class BGSProcedureUseMagicExecState : public IProcedureTreeExecState, public TESSpellCastEventSink
{
public:
    enum USEMAGIC_MOVEMENT_STATE { };
    enum USEMAGIC_CASTING_STATE { };
    enum USEMAGIC_FAILURE_REASON { };
    enum CastingSource { };

    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    // src: reasoned name (saves the form ID of the reference behind a handle)
    static void SaveRef(BGSSaveFormBuffer* buffer, const ObjectRefHandle& handle)
    {
        ObjectRefPointer ref = LookupRef(handle);
        buffer->SaveFormID(ref.m_pointer, 0);
        if (ref.m_pointer)
            ref.m_pointer->DecRefCount();
    }

    USEMAGIC_MOVEMENT_STATE eMovementState;                 // 10
    USEMAGIC_CASTING_STATE eCastingState;                   // 14
    USEMAGIC_FAILURE_REASON eCastFailureInfo;               // 18
    const IAIWorldLocation* pLocation;                      // 20
    const IAIWorldLocation* pTargetLocation;                // 28
    BGSProcedureTravelExecState* pTravelExecState;          // 30
    MagicItem* pMagic;                                      // 38
    uint32_t uiSpellType;                                   // 40
    ObjectRefHandle hCaster;                                // 44
    ObjectRefHandle hTarget;                                // 48
    CastingSource eCastingSource;                           // 4c
    int16_t sSpellsToCast;                                  // 50
    float fTimer;                                           // 54
    float fMaxRange;                                        // 58
};

// src: PC_PDB_2019 0x14070d0f0
void BGSProcedureUseMagicExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData)
{
    bool bhasLocation = pLocation != 0;
    apSaveGameBuffer->Write(bhasLocation);
    if (bhasLocation) {
        apSaveGameBuffer->SaveString(pLocation->GetSaveTypeName().QString(), 0);
        pLocation->SaveGame(apSaveGameBuffer);
    }
    bool bhasTargetLocation = pTargetLocation != 0;
    apSaveGameBuffer->Write(bhasTargetLocation);
    if (bhasTargetLocation) {
        apSaveGameBuffer->SaveString(pTargetLocation->GetSaveTypeName().QString(), 0);
        pTargetLocation->SaveGame(apSaveGameBuffer);
    }
    bool btravelExecState = pTravelExecState != 0;
    apSaveGameBuffer->Write(btravelExecState);
    if (btravelExecState)
        pTravelExecState->SaveGame(apSaveGameBuffer, apCustomData);
    apSaveGameBuffer->SaveFormID(pMagic, 0);
    apSaveGameBuffer->Write(uiSpellType);
    apSaveGameBuffer->SaveDataEndian(&eCastFailureInfo, sizeof(eCastFailureInfo), sizeof(eCastFailureInfo), 0);
    SaveRef(apSaveGameBuffer, hCaster);
    SaveRef(apSaveGameBuffer, hTarget);
    apSaveGameBuffer->Write(sSpellsToCast);
    apSaveGameBuffer->Write(fTimer);
    apSaveGameBuffer->SaveDataEndian(&eMovementState, sizeof(eMovementState), sizeof(eMovementState), 0);
    apSaveGameBuffer->SaveDataEndian(&eCastingState, sizeof(eCastingState), sizeof(eCastingState), 0);
    apSaveGameBuffer->SaveDataEndian(&eCastingSource, sizeof(eCastingSource), sizeof(eCastingSource), 0);
}
}   // namespace ns_BGSProcedureUseMagicExecState_SaveGame

// @f4 0x14070d3e0  shared/ai/BGSProcedureUseMagic.cpp:1103
namespace ns_BGSProcedureUseMagicExecState_LoadGame {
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
    void LoadStringA(BSFixedString& string);                     // loads a pooled string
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



// src: PC_PDB_2019 (CustomActorPackageData)
class CustomActorPackageData
{
public:
    void* m_vtable;                     // 00 (ActorPackageData)
    BGSPackageDataList PackageData;     // 08
    IProcedureTreeExecState* pProcedureExecState;          // 20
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

// src: symbol map (BSTSingletonImplicit<T>::QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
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


// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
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
    virtual void SaveGame();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);   // slot 7
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> ProcedureTreeExecStateFactory;

extern const BSFixedString BGSTypedItem_TypeName_BGSProcedureTravelExecState;      // type name of the travel exec state

// src: RTTI (BGSProcedureTravelExecState)
class BGSProcedureTravelExecState : public IProcedureTreeExecState
{
};

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t formID);

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (MagicItem)
class MagicItem : public TESForm
{
};

// src: PC_PDB_2019 (BSTEventSink<TESSpellCastEvent>)
class TESSpellCastEventSink
{
public:
    virtual ~TESSpellCastEventSink();
};

// src: reasoned name (reads a form ID and looks the form up)
template <class T>
inline T* LoadForm(BGSLoadGameBuffer* buffer)
{
    uint32_t formID = 0;
    buffer->LoadFormID(formID);
    return dynamic_cast<T*>(TESForm::GetFormByNumericID(formID));
}

namespace MagicSystem
{
    // src: PC_PDB_2019 (MagicSystem::CastingSource)
    enum CastingSource
    {
        CS_LEFT_HAND,
    };
}

// src: PC_PDB_2019 (BGSProcedureUseMagicExecState)
class BGSProcedureUseMagicExecState : public IProcedureTreeExecState, public TESSpellCastEventSink
{
public:
    // src: PC_PDB_2019 (BGSProcedureUseMagicExecState::USEMAGIC_MOVEMENT_STATE)
    enum USEMAGIC_MOVEMENT_STATE
    {
        USEMAGIC_MOVEMENT_NONE,
    };
    // src: PC_PDB_2019 (BGSProcedureUseMagicExecState::USEMAGIC_CASTING_STATE)
    enum USEMAGIC_CASTING_STATE
    {
        USEMAGIC_CASTING_NONE,
    };
    // src: PC_PDB_2019 (BGSProcedureUseMagicExecState::USEMAGIC_FAILURE_REASON)
    enum USEMAGIC_FAILURE_REASON
    {
        USEMAGIC_FAILURE_NONE,
    };

    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    USEMAGIC_MOVEMENT_STATE eMovementState;                 // 10
    USEMAGIC_CASTING_STATE eCastingState;                   // 14
    USEMAGIC_FAILURE_REASON eCastFailureInfo;               // 18
    const IAIWorldLocation* pLocation;                      // 20
    const IAIWorldLocation* pTargetLocation;                // 28
    BGSProcedureTravelExecState* pTravelExecState;          // 30
    MagicItem* pMagic;                                      // 38
    uint32_t uiSpellType;                                   // 40
    BSPointerHandle<TESObjectREFR> hCaster;                 // 44
    BSPointerHandle<TESObjectREFR> hTarget;                 // 48
    MagicSystem::CastingSource eCastingSource;              // 4c
    int16_t sSpellsToCast;                                  // 50
    float fTimer;                                           // 54
    float fMaxRange;                                        // 58
};

// src: PC_PDB_2019 0x14070d3e0
void BGSProcedureUseMagicExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData)
{
    bool bhasLocation;
    apLoadGameBuffer->LoadDataEndian(&bhasLocation, sizeof(bhasLocation), sizeof(bhasLocation));
    if (bhasLocation) {
        BSFixedString string;
        string.BSFixedString_ctor();
        apLoadGameBuffer->LoadStringA(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pLocation = location;
        string.BSFixedString_dtor();
    }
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
    bool btravelExecState;
    apLoadGameBuffer->LoadDataEndian(&btravelExecState, sizeof(btravelExecState), sizeof(btravelExecState));
    if (btravelExecState) {
        IProcedureTreeExecState* state = 0;
        IBSTCreator<IProcedureTreeExecState>* creator = BSTSingletonImplicit<ProcedureTreeExecStateFactory>::QInstance().GetCreator(BGSTypedItem_TypeName_BGSProcedureTravelExecState);
        if (creator)
            state = creator->Create();
        pTravelExecState = static_cast<BGSProcedureTravelExecState*>(state);
        pTravelExecState->LoadGame(apLoadGameBuffer, apCustomData);
    }
    pMagic = LoadForm<MagicItem>(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&uiSpellType, sizeof(uiSpellType), sizeof(uiSpellType));
    apLoadGameBuffer->LoadDataEndian(&eCastFailureInfo, sizeof(eCastFailureInfo), sizeof(eCastFailureInfo));
    apLoadGameBuffer->LoadFormID(hCaster);
    apLoadGameBuffer->LoadFormID(hTarget);
    apLoadGameBuffer->LoadDataEndian(&sSpellsToCast, sizeof(sSpellsToCast), sizeof(sSpellsToCast));
    apLoadGameBuffer->LoadDataEndian(&fTimer, sizeof(fTimer), sizeof(fTimer));
    apLoadGameBuffer->LoadDataEndian(&eMovementState, sizeof(eMovementState), sizeof(eMovementState));
    apLoadGameBuffer->LoadDataEndian(&eCastingState, sizeof(eCastingState), sizeof(eCastingState));
    apLoadGameBuffer->LoadDataEndian(&eCastingSource, sizeof(eCastingSource), sizeof(eCastingSource));
}
}   // namespace ns_BGSProcedureUseMagicExecState_LoadGame

// @f4 0x14070d740  shared/ai/BGSProcedureUseMagic.cpp:1151
struct Cls {
    uint8_t unk00[0x20];
    void* ptr20;
    void* ptr28;
};

extern "C" void BGSProcedureUseMagicExecState_InitLoadGame(Cls* self, void* arg)
{
    void* p = self->ptr20;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, void*)>(vt[0x1a])(p, arg);
    }
    void* q = self->ptr28;
    if (q != nullptr) {
        void** vt = *reinterpret_cast<void***>(q);
        reinterpret_cast<void(*)(void*, void*)>(vt[0x1a])(q, arg);
    }
}

// @f4 0x14070d7a0  game/ai/AIProcess.h:1380
namespace ns_BGSProcedureUseMagic_lambda_17cffbbd_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* object);

int BGSProcedureUseMagic_lambda_17cffbbd_operator_call(void** object) {
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*object);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureUseMagic_lambda_17cffbbd_operator_call

// @f4 0x14070d7d0  game/ai/AIProcess.h:1395
namespace ns_BGSProcedureUseMagic_lambda_150b65a1_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureUseMagic_lambda_150b65a1_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureUseMagic_lambda_150b65a1_operator_call

// @f4 0x14070d820  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int BGSProcedureUseMagic_lambda_11e89701_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x14070d850  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSProcedureUseMagic_lambda_11e89701_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x14070da50  shared/ai/BGSProcedureUseMagic.cpp:1179
namespace ns_UnitTestBGSProcedureUseMagic {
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
    extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureUseMagicParamTypes;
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
    const BSFixedString& k = BGSProcedureTyped_ProcedureTypeName_kProcedureUseMagicParamTypes;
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
}   // namespace ns_UnitTestBGSProcedureUseMagic

// @f4 0x14070db10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureUseMagic_lambda_1b3996f3_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureUseMagic_lambda_1b3996f3_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureUseMagic_lambda_1b3996f3_operator_call

// @f4 0x14070db90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureUseMagic_lambda_70fcc996_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureUseMagic_lambda_70fcc996_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureUseMagic_lambda_70fcc996_operator_call

// @f4 0x14070dc10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureUseMagic_lambda_ffdc6cd4_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureUseMagic_lambda_ffdc6cd4_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureUseMagic_lambda_ffdc6cd4_operator_call

// @f4 0x14070dcc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureUseMagic_lambda_d0411e15_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProcedureUseMagic_lambda_d0411e15_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureUseMagic_lambda_d0411e15_operator_call

// @f4 0x14070dce0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureUseMagic_lambda_d0411e15_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedureUseMagic_lambda_d0411e15_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureUseMagic_lambda_d0411e15_helper_func_cdecl

// @f4 0x14070dd10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureUseMagic_lambda_990a531e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureUseMagic_lambda_990a531e_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSProcedureUseMagic_lambda_990a531e_operator_call

// @f4 0x14070dd60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureUseMagic_lambda_990a531e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureUseMagic_lambda_990a531e_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSProcedureUseMagic_lambda_990a531e_helper_func_cdecl

// @f4 0x14070dde0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureUseMagic_lambda_24b9299a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureUseMagic_lambda_24b9299a_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcedureUseMagic_lambda_24b9299a_operator_call

// @f4 0x14070de30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureUseMagic_lambda_24b9299a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureUseMagic_lambda_24b9299a_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcedureUseMagic_lambda_24b9299a_helper_func_cdecl

// @f4 0x14070deb0  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureUseMagic_lambda_51d412c5_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureUseMagic_lambda_51d412c5_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureUseMagic_lambda_51d412c5_operator_call

// @f4 0x14070def0  game/ai/AIProcess.h:1453
namespace ns_BGSProcedureUseMagic_lambda_e9235cfd_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSProcedureUseMagic_lambda_e9235cfd_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureUseMagic_lambda_e9235cfd_operator_call

// @f4 0x14070e080  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureUseMagic_lambda_2d018915_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureUseMagic_lambda_2d018915_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureUseMagic_lambda_2d018915_operator_call

// @f4 0x14070e120  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_b6486154 {
struct Procedure;
struct Actor;
struct ProcedureContext;

struct ProcedureVisitor
{
    Actor* actor;
    ProcedureContext* context;
};

struct ProcedureList
{
    Procedure** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    Procedure** Iterator(uint32_t index, uint32_t entryCount) const
    {
        Procedure** iterator = 0;
        if (entryCount)
        {
            iterator = entries + index;
        }
        return iterator;
    }
};

uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_4f5e9e35_lambda_e66c4802(Procedure* procedure, Actor* actor, ProcedureContext* context);

uint32_t BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_b6486154(const ProcedureList* procedures, const ProcedureVisitor* functor)
{
    uint32_t status = 1;
    const uint32_t count = procedures->count;
    Procedure** current = procedures->Iterator(0, count);
    Procedure** end = procedures->Iterator(count, count);
    for (; current != end; ++current)
    {
        status = BGSEquipSlot_ForEachBaseSlot_lambda_4f5e9e35_lambda_e66c4802(*current, functor->actor, functor->context);
        if (status != 1)
        {
            break;
        }
    }
    return status;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_b6486154

// @f4 0x14070e1b0  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_GetObjectbyPackObjTypeFunctor {
// A 16-byte element of the visited array.
struct VisitedPair {
    void* first;
    void* second;
};

struct VisitedPairArray {
    BSTArrayHeapAllocator items;
    BSTArrayBase itemCount;

    struct Iterator {
        VisitedPair* current;
        Iterator(VisitedPair* at) : current(at) {}
        bool operator!=(const Iterator& other) const { return current != other.current; }
        void operator++() { ++current; }
        VisitedPair* operator*() const { return current; }
    };

    Iterator begin() { return Iterator(itemCount.size == 0 ? 0 : static_cast<VisitedPair*>(items.data)); }
    Iterator end()
    {
        return Iterator(itemCount.size == 0 ? 0 : static_cast<VisitedPair*>(items.data) + itemCount.size);
    }
};

int GetObjectbyPackObjTypeFunctor_operator_call(void* visitor, VisitedPair* item);

// src: reasoned name (passes each element to the visitor; stops at the first result other than continue)
int BSTArray_ForEach_GetObjectbyPackObjTypeFunctor(VisitedPairArray* array, void* functor)
{
    int result = 1;
    for (VisitedPairArray::Iterator it = array->begin(), end = array->end(); it != end; ++it) {
        result = GetObjectbyPackObjTypeFunctor_operator_call(functor, *it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_GetObjectbyPackObjTypeFunctor

// @f4 0x14070e220  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_GetObjectbyPackObjTypeFunctor {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_GetObjectbyPackObjTypeFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_GetObjectbyPackObjTypeFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_GetObjectbyPackObjTypeFunctor on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_GetObjectbyPackObjTypeFunctor(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_GetObjectbyPackObjTypeFunctor(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_GetObjectbyPackObjTypeFunctor

// @f4 0x14070e270  shared/tesforms/character/BGSEquipSlot.h:126
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_4f5e9e35_lambda_e66c4802 {
struct BGSEquipSlot;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    BGSEquipSlot** begin() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data); }
    BGSEquipSlot** end() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data) + base.size; }
};

struct BGSEquipSlot {
    void* field_00[4];
    ItemArray ParentSlotA;
    uint32_t uiFlags;
    uint32_t field_3c;
    Key* pConditionActorValue;

    bool IsNotFlagged() const { return ((~(uiFlags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_4f5e9e35_lambda_e66c4802(BGSEquipSlot* list, void* arCheckSlotFunctor, Key** arFunctor)
{
    if (list->ParentSlotA.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (BGSEquipSlot* item : list->ParentSlotA) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_4f5e9e35_lambda_e66c4802(item, arCheckSlotFunctor, arFunctor);
                if (result != 1)
                    break;
            }
            return result;
        }
        return BSContainer::Continue;
    }
    return list->pConditionActorValue != *reinterpret_cast<Key**>(*arFunctor);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_4f5e9e35_lambda_e66c4802

// @f4 0x14070e340  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_53eb7f7a {
struct Stack {
    uint8_t field_00[0x20];
    uint32_t uiCount;
};

class TESBoundObject;
struct BGSInventoryItem {
    TESBoundObject* pObject;
    Stack* spStackData;
};

struct ContainerObject {
    uint32_t i_count;
    uint32_t field_04;
    TESBoundObject* pObj;
};

struct TESContainer {
    uint64_t field_00;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

struct Holder {
    BGSInventoryItem* target;
    void* owner;
};

uint32_t GetObjectbyPackObjTypeFunctor_operator_call(void* owner, BGSInventoryItem* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(ContainerObject* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        BGSInventoryItem* target = holder->target;
        uint32_t count = record->i_count;
        target->pObject = record->pObj;
        if (target->spStackData)
            target->spStackData->uiCount = count < 1 ? 1 : count;
        result = GetObjectbyPackObjTypeFunctor_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_53eb7f7a(TESContainer* list, Holder* arFunc)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->uiNumContainerObjects; ++index) {
        result = ApplyRecord(list->pContainerObjectsA[index], arFunc);
        if (result != 1)
            index = list->uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_53eb7f7a

// @f4 0x14070e550  shared/tesforms/world/BGSLoadedReferenceCollection.h:59
namespace ns_LoadedReferenceMap_ForEachRef_lambda_3dd6173c {
class LockedKeyCollection;
class KeyTable;

void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTScatterTableBase_ForEachImpl_lambda_fcf1201d(KeyTable* table, const uintptr_t* key);

// src: reasoned name from protecting the key-table operation with a read lock.
void AccessLockedKeyTable(LockedKeyCollection* collection, uintptr_t arFunctor)
{
    BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(collection);
    BSReadWriteLock_LockForRead(lock);

    const uintptr_t requestedKey = arFunctor;
    KeyTable* table = reinterpret_cast<KeyTable*>(reinterpret_cast<unsigned char*>(collection) + 0x10);
    BSTScatterTableBase_ForEachImpl_lambda_fcf1201d(table, &requestedKey);

    if (lock) {
        BSReadWriteLock_UnlockRead(lock);
    }
}
}   // namespace ns_LoadedReferenceMap_ForEachRef_lambda_3dd6173c

// @f4 0x14070e590  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_MagicItem {
// BGSLoadGameBuffer_LoadFormID_MagicItem: reads a form ID from the save stream and resolves it to a MagicItem (null when
// the form is missing or not a MagicItem). Returns whether the read succeeded.

class MagicItem : public TESForm
{
};

class LoadStream;

bool BGSLoadGameBuffer_LoadFormID(LoadStream* a_stream, unsigned int* a_formID);
TESForm* TESForm_GetFormByNumericID(unsigned int a_formID);

bool BGSLoadGameBuffer_LoadFormID_MagicItem(LoadStream* a_stream, MagicItem** a_item)
{
    unsigned int formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(a_stream, &formID);
    *a_item = dynamic_cast<MagicItem*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_MagicItem

// @f4 0x14070e5f0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSProcedureUseMagic {
class BGSProcedureUseMagic;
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
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseMagic, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureUseMagic, IProcedure > {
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
class AutoRegisterCreator<BGSProcedureUseMagic, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseMagic, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureUseMagic, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseMagic, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureUseMagic

// @f4 0x14070e640  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGSProcedureUseMagic {
// The constructor of the factory that registers the BGSProcedureUseMagic creator with the procedure factory
// manager under its name (class names from RTTI).

class BGSProcedureUseMagic;

template <class Derived, class Base>
struct BSTDerivedCreator  // src: RTTI
{
    virtual Base* Create() const;
};

class CreatorTable
{
public:
    void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(const BSFixedString& name, const void* const& creator);  // inserts name -> creator
};

template <class Key, class Base, int Size>
class BSTCreateFactoryManager  // src: RTTI
{
public:
    void* unknown000;
    CreatorTable creators;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;

ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();  // the manager singleton

template <class Creator, class Manager>
class AutoRegisterFactory : public Creator  // src: RTTI
{
public:
    AutoRegisterFactory(const BSFixedString& name);
};

template <>
AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseMagic, IProcedure>, ProcedureFactoryManager>::AutoRegisterFactory(
    const BSFixedString& name)
{
    BSTSingletonImplicit_QInstance_IProcedure()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(name, this);
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedureUseMagic

// @f4 0x14070e690
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureUseMagicParamTypes_ctor {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureUseMagicParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureUseMagicParamTypes[];  // src: RTTI (the template argument)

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

template BGSProcedureTyped<BGSProcedureBase, kProcedureUseMagicParamTypes>::BGSProcedureTyped();
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureUseMagicParamTypes_ctor

// @f4 0x14070e710  shared/ai/BGSProcedureUseMagic.h:66
namespace ns_BGSProcedureUseMagic_ctor {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureUseMagic)

struct BGSProcedureParamInfo
{
    const char* name;
    uint32_t type;
};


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
class BGSProcedureUseMagic : public BGSProcedureBase
{
public:
    BGSProcedureUseMagic();
};

BGSProcedureUseMagic::BGSProcedureUseMagic()
{
}
}   // namespace ns_BGSProcedureUseMagic_ctor

// @f4 0x14070e7f0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureUseMagic {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureUseMagic(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureUseMagic

// @f4 0x14070e840
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureUseMagic {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureUseMagic(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureUseMagic

// @f4 0x14070e890
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureUseMagicParamTypes {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_dtor_kProcedureUseMagicParamTypes(void* apArg1, int apArg2)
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
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureUseMagicParamTypes

// @f4 0x14070e8f0
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureUseMagicExecState {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSProcedureUseMagicExecState(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureUseMagicExecState

// @f4 0x14070e940
namespace ns_BSTDerivedCreator_BGSProcedureUseMagic_IProcedure_scalar_deleting_dtor {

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
//   BSTDerivedCreator<BGSProcedureUseMagic, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureUseMagic_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_BGSProcedureUseMagic_IProcedure_scalar_deleting_dtor

// @f4 0x14070e990
namespace ns_BSTEventSink_TESSpellCastEvent_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_TESSpellCastEvent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_TESSpellCastEvent_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_TESSpellCastEvent_vftable;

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
}   // namespace ns_BSTEventSink_TESSpellCastEvent_scalar_deleting_dtor

// @f4 0x14070e9e0
namespace ns_BGSProcedureUseMagic_scalar_deleting_dtor {
class BGSProcedureUseMagic;
void BGSProcedureBase_dtor(BGSProcedureUseMagic* procedure);   // base procedure destructor

// src: RTTI BGSProcedureUseMagic
class BGSProcedureUseMagic {
public:
    virtual ~BGSProcedureUseMagic() { BGSProcedureBase_dtor(this); }
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (BGSProcedureUseMagic vtable slot 0, the scalar deleting destructor)
BGSProcedureUseMagic* BGSProcedureUseMagic_ScalarDeletingDestructor(BGSProcedureUseMagic* procedure, uint32_t flags)
{
    procedure->BGSProcedureUseMagic::~BGSProcedureUseMagic();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, procedure, 0);
    }
    return procedure;
}
}   // namespace ns_BGSProcedureUseMagic_scalar_deleting_dtor

// @f4 0x14070ea40
namespace ns_BGSProcedureUseMagicExecState_scalar_deleting_dtor {
struct BGSProcedureUseMagicExecState;

struct BGSProcedureUseMagicExecState
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char IProcedureTreeExecState_vftable[];
extern unsigned char BSTEventSink_TESSpellCastEvent_vftable[];
extern unsigned char BGSProcedureUseMagicExecState_vftable_BGSTypedItem[];
extern unsigned char BGSProcedureUseMagicExecState_vftable_BSTEventSink[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* TESObjectREFR_Events_UnregisterForSpellCast(void*);
void* BGSProcedureUseMagicExecState_RecycleChildren(BGSProcedureUseMagicExecState*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureUseMagicExecState_scalar_deleting_dtor(BGSProcedureUseMagicExecState* apArg1, int apArg2)
{
    apArg1->m0 = BGSProcedureUseMagicExecState_vftable_BGSTypedItem;
    apArg1->m8 = BGSProcedureUseMagicExecState_vftable_BSTEventSink;
    BGSProcedureUseMagicExecState_RecycleChildren(apArg1, apArg2);
    TESObjectREFR_Events_UnregisterForSpellCast(&apArg1->m8);
    apArg1->m8 = BSTEventSink_TESSpellCastEvent_vftable;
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
}   // namespace ns_BGSProcedureUseMagicExecState_scalar_deleting_dtor

// @f4 0x14070eb80  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSProcedureUseMagic_IProcedure_Destroy(void*, IProcedure* product)
{
    delete product;
}
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x14070eba0  game/ai/Actor.h:2183
namespace ns_Actor_GetMagicCaster_BGSEquipSlot {
uint64_t Actor_GetMagicCastingSource_BGSEquipSlot();
typedef uint64_t (*HelperCallback_2b)(uint64_t, uint32_t);

void Actor_GetMagicCaster(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t callResult1 = Actor_GetMagicCastingSource_BGSEquipSlot();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x3e0);
    reinterpret_cast<HelperCallback_2b>(value3)(self, static_cast<uint32_t>(callResult1));
    return;
}
}   // namespace ns_Actor_GetMagicCaster_BGSEquipSlot

// @f4 0x14070ebd0  shared/ai/BGSProcedure.h:354
struct Entry18b
{
	unsigned char ucValue;
	char acPad[23];
};
extern Entry18b kProcedureUseMagicParamTypes_0_bRequired[];

unsigned char BGSProcedureTyped_GetParamRequired_kProcedureUseMagicParamTypes(void* apThis, unsigned int auiIndex)
{
	return kProcedureUseMagicParamTypes_0_bRequired[auiIndex].ucValue;
}

// @f4 0x14070ebf0  shared/ai/BGSProcedure.h:342
extern "C" {
    extern void* kProcedureUseMagicParamTypes_2[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamName_kProcedureUseMagicParamTypes(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return kProcedureUseMagicParamTypes_2[index];
}

// @f4 0x14070ec10  shared/ai/BGSProcedure.h:336
extern "C" {
    extern void* kProcedureUseMagicParamTypes_0_pTypeCheck[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType_kProcedureUseMagicParamTypes(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return kProcedureUseMagicParamTypes_0_pTypeCheck[index];
}

// @f4 0x14070ec30  shared/ai/BGSProcedure.h:348
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureUseMagicParamTypes {
// BGSProcedureTyped_QExpectedParamTypeName_kProcedureUseMagicParamTypes: calls virtual function 1 of the object in entry a_index of the table kProcedureUseMagicParamTypes_0_pTypeCheck.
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

extern Entry kProcedureUseMagicParamTypes_0_pTypeCheck[];

struct Object {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_kProcedureUseMagicParamTypes(uint32_t a_index);
};

void Object::BGSProcedureTyped_QExpectedParamTypeName_kProcedureUseMagicParamTypes(uint32_t iparamIndex)
{
    kProcedureUseMagicParamTypes_0_pTypeCheck[iparamIndex].object->GetTypeName();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureUseMagicParamTypes

// @f4 0x14070ec50  shared/ai/Package.h:608
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* GetObjectbyPackObjTypeFunctor_QFoundObj(UnkObject* self) {
    return self->unk08;
}

// @f4 0x14070ec60  game/magic/MagicCaster.h:186
namespace ns_MagicCaster_QIsCasting {
// MagicCaster_QIsCasting: whether the pointer at +0x28 is set.
// src: reasoned (name unknown)
class MagicItem;
struct MagicCaster {
    uint64_t unk00;  // 00
    uint64_t hSounds_pBuffer;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    MagicItem*    pCurrentSpell;  // 28

    bool MagicCaster_QIsCasting();
};

bool MagicCaster::MagicCaster_QIsCasting()
{
    return pCurrentSpell != 0;
}
}   // namespace ns_MagicCaster_QIsCasting

// @f4 0x14070ec70  game/magic/MagicCaster.h:127
struct MagicCaster
{
    uint8_t unk00[0x30];
    uint32_t eState; // 0x30
    uint32_t QMagicCasterState() const;
};

// Returns the 32-bit field at offset 0x30.
uint32_t MagicCaster::QMagicCasterState() const
{
    return eState;
}

// @f4 0x14070ec80  shared/tesforms/character/BGSEquipSlot.h:99
namespace ns_BGSEquipSlot_QParent {
// BGSEquipSlot_QParent: returns entry a_index of the pointer array whose data is at +0x20.
// src: reasoned (name unknown)
struct BGSEquipSlot {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    void**   ParentSlotA_pBuffer;  // 20

    void* BGSEquipSlot_QParent(uint32_t a_index);
};

void* BGSEquipSlot::BGSEquipSlot_QParent(uint32_t auiIndex)
{
    return ParentSlotA_pBuffer[auiIndex];
}
}   // namespace ns_BGSEquipSlot_QParent

// @f4 0x14070ec90  shared/ai/BGSProcedure.h:313
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureUseMagicParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureUseMagicParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureUseMagicParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureUseMagicParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureUseMagicParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureUseMagicParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureUseMagicParamTypes_QType

// @f4 0x14070eca0  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_BGSProcedureUseMagicExecState_IProcedureTreeExecState_QType {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_BGSProcedureUseMagicExecState;

class BGSProcedureUseMagicExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureUseMagicExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureUseMagicExecState, IProcedureTreeExecState>::QType() const
{
    return BGSTypedItem_TypeName_BGSProcedureUseMagicExecState;
}
}   // namespace ns_BGSTypedItem_BGSProcedureUseMagicExecState_IProcedureTreeExecState_QType

// @f4 0x14070ecb0  shared/ai/BGSProcedure.h:314
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureUseMagicParamTypes_QTypeS {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureUseMagicParamTypes[];

void* BGSProcedureTyped_BGSProcedureBase_kProcedureUseMagicParamTypes_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureUseMagicParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureUseMagicParamTypes_QTypeS

// @f4 0x142a60b10  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureUseMagic {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureUseMagic();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureUseMagic() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureUseMagic);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureUseMagic

// @f4 0x142a60b40  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureUseMagic()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a60b50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureUseMagic {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureUseMagic();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureUseMagic()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureUseMagic);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureUseMagic

// @f4 0x142a60b60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureUseMagic {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureUseMagic();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureUseMagic()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureUseMagic);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureUseMagic

// @f4 0x142a60b70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureUseMagic {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureUseMagic();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureUseMagic()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureUseMagic);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureUseMagic

// @f4 0x142a60b80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureUseMagic {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureUseMagic();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureUseMagic()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureUseMagic);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureUseMagic

// @f4 0x142a60b90  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureUseMagic {
struct GlobalObject;
extern GlobalObject BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureUseMagic();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureUseMagic()
{
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    return atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureUseMagic);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureUseMagic

// @f4 0x142a60bb0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureUseMagic {
struct GlobalObject;
extern GlobalObject BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureUseMagic();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureUseMagic()
{
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes);
    return atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureUseMagic);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureUseMagic

// @f4 0x142a60bd0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureUseMagicParamTypes_BGSProcedureUseMagic {
struct GlobalObject;
extern GlobalObject BGSProcedureTyped_ProcedureTypeName_kProcedureUseMagicParamTypes;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseMagicParamTypes_BGSProcedureUseMagic();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSProcedureTyped_ProcedureTypeName_kProcedureUseMagicParamTypes_BGSProcedureUseMagic()
{
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureUseMagicParamTypes);
    return atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseMagicParamTypes_BGSProcedureUseMagic);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureUseMagicParamTypes_BGSProcedureUseMagic

// @f4 0x142a60bf0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureUseMagic {
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureUseMagic();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureUseMagic()
{
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureUseMagic);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureUseMagic

// @f4 0x142a60c10  shared/ai/BGSTypedItem.h:57
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTravelExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureUseMagic();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureUseMagic()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTravelExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureUseMagic);
}

// @f4 0x142a60c30  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureUseMagic {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureUseMagic();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureUseMagic()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureUseMagic);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureUseMagic

// @f4 0x142a60c50  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureUseMagic {
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureUseMagic();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureUseMagic()
{
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureUseMagic);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureUseMagic

// @f4 0x142a60c70  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureUseMagic {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureUseMagic();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureUseMagic()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureUseMagic);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureUseMagic

// @f4 0x142a60c90  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureUseMagic {
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureUseMagic();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureUseMagic()
{
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureUseMagic);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureUseMagic

// @f4 0x142a60cb0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureUseMagic {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureUseMagic();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureUseMagic()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureUseMagic);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureUseMagic

// @f4 0x142a60cd0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureUseMagic {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureUseMagic();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureUseMagic()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureUseMagic);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureUseMagic

// @f4 0x142a60cf0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureUseMagic {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureUseMagic();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureUseMagic()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureUseMagic);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureUseMagic

// @f4 0x142a60d10  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureUseMagic {
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureUseMagic();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureUseMagic()
{
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureUseMagic);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureUseMagic

// @f4 0x142a60d30  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureUseMagic {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureUseMagic();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureUseMagic()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureUseMagic);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureUseMagic

// @f4 0x142a60d50  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureUseMagicExecState_BGSProcedureUseMagic {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureUseMagicExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureUseMagicExecState_BGSProcedureUseMagic();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureUseMagicExecState_BGSProcedureUseMagic()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureUseMagicExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureUseMagicExecState_BGSProcedureUseMagic);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureUseMagicExecState_BGSProcedureUseMagic

// @f4 0x142a60d70  bsmain/BSAttachTechniques.h:86
namespace ns_init_BSAttachTechniques_AttachTechniqueM_BGSProcedureUseMagic {
void atexit_BSAttachTechniques_AttachTechniqueM_BGSProcedureUseMagic();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSAttachTechniques_AttachTechniqueM_BGSProcedureUseMagic()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_BGSProcedureUseMagic);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_BGSProcedureUseMagic

// @f4 0x142a60d80  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSProcedureUseMagic {
extern float DEG_1_BGSProcedureUseMagic;
extern float DEG_15_BGSProcedureUseMagic;

// Derives one global setting from another at startup.
void init_DEG_15_BGSProcedureUseMagic()
{
    DEG_15_BGSProcedureUseMagic = DEG_1_BGSProcedureUseMagic * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSProcedureUseMagic

// @f4 0x142a60da0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSProcedureUseMagic {
extern float DEG_TO_RAD_BGSProcedureUseMagic;
extern float DEG_1_BGSProcedureUseMagic;

void init_DEG_1_BGSProcedureUseMagic()
{
    DEG_1_BGSProcedureUseMagic = DEG_TO_RAD_BGSProcedureUseMagic;
}
}   // namespace ns_init_DEG_1_BGSProcedureUseMagic

// @f4 0x142a60dc0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSProcedureUseMagic[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureUseMagic()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedureUseMagic, 0);
}

// @f4 0x142a60dd0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureUseMagic {
extern float fHk2BSScaleSC_BGSProcedureUseMagic;
extern float fBS2HkScaleSC_BGSProcedureUseMagic;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSProcedureUseMagic()
{
    fBS2HkScaleSC_BGSProcedureUseMagic = 1.0f / fHk2BSScaleSC_BGSProcedureUseMagic;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureUseMagic

// @f4 0x142a60df0  bspathfinding/MovementDefines.h:247
extern float DEG_15_BGSProcedureUseMagic;
extern float fMaxAngleToConsiderForwardC_BGSProcedureUseMagic;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureUseMagic()
{
    fMaxAngleToConsiderForwardC_BGSProcedureUseMagic = DEG_15_BGSProcedureUseMagic;
}

// @f4 0x142a60e10  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureUseMagic {
extern float DEG_15_BGSProcedureUseMagic;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureUseMagic;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureUseMagic()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureUseMagic = DEG_15_BGSProcedureUseMagic;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureUseMagic

// @f4 0x142a60e30  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureUseMagic {
extern float DEG_1_BGSProcedureUseMagic;
extern float fSmallAngleS_BGSProcedureUseMagic;

void init_Movement_Constants_fSmallAngleS_BGSProcedureUseMagic()
{
    fSmallAngleS_BGSProcedureUseMagic = DEG_1_BGSProcedureUseMagic;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureUseMagic

// @f4 0x142a60e50  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureUseMagic {
extern float DEG_1_BGSProcedureUseMagic;
extern float fSmallAngleSpeedS_BGSProcedureUseMagic;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureUseMagic()
{
    fSmallAngleSpeedS_BGSProcedureUseMagic = DEG_1_BGSProcedureUseMagic;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureUseMagic

// @f4 0x142a60e70  shared/ai/BGSProcedureUseMagic.cpp:115
namespace ns_init_kProcedureUseMagicParamTypes {
class BGSPackageDataBool;
class BGSPackageDataFloat;
class BGSPackageDataInt;
class BGSPackageDataLocation;
class BGSPackageDataRef;
class BGSPackageDataTargetSelector;
class IAITarget;
class IPackageDataAIWorldLocationHandle;

class PackageTypeInfo;
class IPackageDataTypeCheck {
public:
    virtual ~IPackageDataTypeCheck();
    virtual const PackageTypeInfo* GetInputType() const = 0;
    virtual const PackageTypeInfo* GetStorageType() const = 0;
};

template<class Input, class Storage>
class BGSPackageDataTypeCheck : public IPackageDataTypeCheck {
public:
    virtual const PackageTypeInfo* GetInputType() const;
    virtual const PackageTypeInfo* GetStorageType() const;
};

struct PackageParameter {
    const char* name;
    const IPackageDataTypeCheck* checker;
    bool required;
};

extern int atexit_atonexit(void (*cleanup)());
extern PackageParameter kProcedureUseMagicParamTypes_2[];

typedef BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataLocation> LocationTypeCheck;
extern LocationTypeCheck BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
extern unsigned BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation;
extern void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation();

typedef BGSPackageDataTypeCheck<BGSPackageDataTargetSelector, BGSPackageDataTargetSelector> TargetSelectorTypeCheck;
extern TargetSelectorTypeCheck BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector;
extern unsigned BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTargetSelector;
extern void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector();

typedef BGSPackageDataTypeCheck<IAITarget, BGSPackageDataRef> RefTypeCheck;
extern RefTypeCheck BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
extern unsigned BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef;
extern void atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef();

typedef BGSPackageDataTypeCheck<BGSPackageDataBool, BGSPackageDataBool> BoolTypeCheck;
extern BoolTypeCheck BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
extern unsigned BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool;
extern void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool();

typedef BGSPackageDataTypeCheck<BGSPackageDataFloat, BGSPackageDataFloat> FloatTypeCheck;
extern FloatTypeCheck BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
extern unsigned BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat;
extern void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat();

typedef BGSPackageDataTypeCheck<BGSPackageDataInt, BGSPackageDataInt> IntTypeCheck;
extern IntTypeCheck BGSPackageDataTypeCheck_Instance_BGSPackageDataInt;
extern unsigned BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataInt;
extern void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataInt();

void init_kProcedureUseMagicParamTypes()
{
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation) LocationTypeCheck;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation);
    }
    kProcedureUseMagicParamTypes_2[0].checker = &BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
    kProcedureUseMagicParamTypes_2[0].required = true;

    kProcedureUseMagicParamTypes_2[1].name = "Spell";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTargetSelector & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTargetSelector |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector) TargetSelectorTypeCheck;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector);
    }
    kProcedureUseMagicParamTypes_2[1].checker = &BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector;
    kProcedureUseMagicParamTypes_2[1].required = true;

    kProcedureUseMagicParamTypes_2[2].name = "Target";
    if (!(BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef |= 1;
        new (&BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance) RefTypeCheck;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef);
    }
    kProcedureUseMagicParamTypes_2[2].checker = &BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
    kProcedureUseMagicParamTypes_2[2].required = true;

    kProcedureUseMagicParamTypes_2[3].name = "HoldWhenBlocked";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataBool) BoolTypeCheck;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureUseMagicParamTypes_2[3].checker = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureUseMagicParamTypes_2[3].required = true;

    kProcedureUseMagicParamTypes_2[4].name = "CastTimeMin";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat) FloatTypeCheck;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureUseMagicParamTypes_2[4].checker = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureUseMagicParamTypes_2[4].required = true;

    kProcedureUseMagicParamTypes_2[5].name = "CastTimeMax";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat) FloatTypeCheck;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureUseMagicParamTypes_2[5].checker = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureUseMagicParamTypes_2[5].required = true;

    kProcedureUseMagicParamTypes_2[6].name = "CooldownTimeMin";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat) FloatTypeCheck;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureUseMagicParamTypes_2[6].checker = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureUseMagicParamTypes_2[6].required = true;

    kProcedureUseMagicParamTypes_2[7].name = "CooldownTimeMax";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat) FloatTypeCheck;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureUseMagicParamTypes_2[7].checker = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureUseMagicParamTypes_2[7].required = true;

    kProcedureUseMagicParamTypes_2[8].name = "NumToCastMin";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataInt & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataInt |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataInt) IntTypeCheck;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataInt);
    }
    kProcedureUseMagicParamTypes_2[8].checker = &BGSPackageDataTypeCheck_Instance_BGSPackageDataInt;
    kProcedureUseMagicParamTypes_2[8].required = true;

    kProcedureUseMagicParamTypes_2[9].name = "NumToCastMax";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataInt & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataInt |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataInt) IntTypeCheck;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataInt);
    }
    kProcedureUseMagicParamTypes_2[9].checker = &BGSPackageDataTypeCheck_Instance_BGSPackageDataInt;
    kProcedureUseMagicParamTypes_2[9].required = true;

    kProcedureUseMagicParamTypes_2[10].name = "DualCast";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataBool) BoolTypeCheck;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureUseMagicParamTypes_2[10].checker = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureUseMagicParamTypes_2[10].required = false;
}
}   // namespace ns_init_kProcedureUseMagicParamTypes

// @f4 0x142a611c0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureUseMagic {
extern float fBS2HkScaleSC_BGSProcedureUseMagic;
extern float vBS2HkScaleSC_BGSProcedureUseMagic;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcedureUseMagic;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcedureUseMagic;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BGSProcedureUseMagic()
{
    vBS2HkScaleSC_BGSProcedureUseMagic = fBS2HkScaleSC_BGSProcedureUseMagic;
    vBS2HkScaleSC_m128_f32_1_BGSProcedureUseMagic = fBS2HkScaleSC_BGSProcedureUseMagic;
    vBS2HkScaleSC_m128_f32_2_BGSProcedureUseMagic = fBS2HkScaleSC_BGSProcedureUseMagic;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureUseMagic

// @f4 0x142a611f0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureUseMagic {
extern float fHk2BSScaleSC_BGSProcedureUseMagic;
extern float vHk2BSScaleSC_BGSProcedureUseMagic;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcedureUseMagic;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcedureUseMagic;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BGSProcedureUseMagic()
{
    vHk2BSScaleSC_BGSProcedureUseMagic = fHk2BSScaleSC_BGSProcedureUseMagic;
    vHk2BSScaleSC_m128_f32_1_BGSProcedureUseMagic = fHk2BSScaleSC_BGSProcedureUseMagic;
    vHk2BSScaleSC_m128_f32_2_BGSProcedureUseMagic = fHk2BSScaleSC_BGSProcedureUseMagic;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureUseMagic

// @f4 0x142bbc060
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

// @f4 0x142bbc0c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureUseMagic {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureUseMagic()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureUseMagic

// @f4 0x142bbc0d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureUseMagic {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureUseMagic()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureUseMagic

// @f4 0x142bbc0e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureUseMagic {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureUseMagic()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureUseMagic

// @f4 0x142bbc0f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureUseMagic {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureUseMagic()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureUseMagic

// @f4 0x142bbc100
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureUseMagic {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureUseMagic() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureUseMagic

// @f4 0x142bbc110
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureUseMagic {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureUseMagic() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureUseMagic

// @f4 0x142bbc120
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseMagicParamTypes_BGSProcedureUseMagic {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureUseMagicParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseMagicParamTypes_BGSProcedureUseMagic() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureUseMagicParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseMagicParamTypes_BGSProcedureUseMagic

// @f4 0x142bbc130
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureUseMagic {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureUseMagic() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureUseMagic

// @f4 0x142bbc140
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureUseMagic {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTravelExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureUseMagic() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTravelExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureUseMagic

// @f4 0x142bbc150
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureUseMagic() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }

// @f4 0x142bbc160
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureUseMagic {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureUseMagic() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureUseMagic

// @f4 0x142bbc170
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureUseMagic {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureUseMagic() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureUseMagic

// @f4 0x142bbc180
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureUseMagic {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureUseMagic() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureUseMagic

// @f4 0x142bbc190
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureUseMagic {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureUseMagic() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureUseMagic

// @f4 0x142bbc1a0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureUseMagic {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureUseMagic() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureUseMagic

// @f4 0x142bbc1b0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureUseMagic {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureUseMagic() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureUseMagic

// @f4 0x142bbc1c0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureUseMagic {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureUseMagic() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureUseMagic

// @f4 0x142bbc1d0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureUseMagic {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureUseMagic() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureUseMagic

// @f4 0x142bbc1e0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureUseMagicExecState_BGSProcedureUseMagic {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureUseMagicExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureUseMagicExecState_BGSProcedureUseMagic() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureUseMagicExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureUseMagicExecState_BGSProcedureUseMagic

// @f4 0x142bbc1f0
namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_BGSProcedureUseMagic {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_BGSProcedureUseMagic;
void BSTScatterTableBase_dtor_BSAttachTechniques(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_BGSProcedureUseMagic() { BSTScatterTableBase_dtor_BSAttachTechniques(&AttachTechniqueM_at_8_BGSProcedureUseMagic); }
}   // namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_BGSProcedureUseMagic

// @f4 0x142bbc200
namespace ns_atexit_BGSProcedureUseMagic_InitSDM_autoRegBGSProcedureUseMagic {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedureUseMagic;

void atexit_BGSProcedureUseMagic_InitSDM_autoRegBGSProcedureUseMagic()
{
    autoRegBGSProcedureUseMagic = &IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_atexit_BGSProcedureUseMagic_InitSDM_autoRegBGSProcedureUseMagic
