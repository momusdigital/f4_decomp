// Functions of shared/ai/BGSProcedureFlee in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include <cstdint>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/AutoRegisterFactory.h"
#include "shared/BGSProcedureParamInfo.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/FactoryBase.h"
#include "shared/FixedString.h"
#include "shared/Form.h"
#include "shared/IPackageData.h"
#include "shared/IProcedure.h"
#include "shared/IProcedureTreeExecState.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "shared/HandleManager.h"
#include "shared/BGSPackageDataList.h"
#include "AIProcess.h"
#include "shared/BSPathingRequest.h"
#include "shared/IBSTCreator.h"
#include "AITimeStamp.h"
#include "NiAVObject.h"
#include "types/IPackageDataAIWorldLocationHandle.h"
#include "types/CustomActorPackageData.h"
#include "types/TESObjectCELL.h"
#include "shared/IAIWorldLocation.h"
#include "types/BGSProcedureTravelExecState.h"
#include "types/BGSProcedureFleeExecState.h"
#include "types/BSPathingCell.h"
#include "BSPathingLocation.h"
#include "enums/BSContainer.h"
#include "enums/DIALOGUE_SUBTYPE.h"
#include "enums/DIALOGUE_TYPE.h"

// @f4 0x1406d3c10  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSProcedureFlee_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1406d3c30  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSProcedureFlee_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSProcedureFlee_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x1406d3c70  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSProcedureFlee_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1406d3c80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureFlee_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureFlee_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureFlee_lambda_3917b636_operator_call

// @f4 0x1406d3cd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureFlee_lambda_4b841932_operator_call {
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
bool BGSProcedureFlee_lambda_4b841932_operator_call(void* unused, Record** aHandle)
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
}   // namespace ns_BGSProcedureFlee_lambda_4b841932_operator_call

// @f4 0x1406d3d20  shared/ai/BGSProcedureFlee.cpp:106
namespace ns_BGSProcedureFlee_GetNumParamsExpected {
// src: RTTI .?AVBGSProcedureFlee@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureFlee {
public:
    virtual uint32_t GetNumParamsExpected();  // vtable slot 17
};

// Returns the constant 11 for this class.
uint32_t BGSProcedureFlee::GetNumParamsExpected()
{
    return 11;
}
}   // namespace ns_BGSProcedureFlee_GetNumParamsExpected

// @f4 0x1406d3d30  shared/ai/BGSProcedureFlee.cpp:129
namespace ns_BGSProcedureFlee_Process {
struct AIProcess
{
    void AIProcess_SetFleeing(bool enabled);
};

struct Actor
{
    uint8_t actorState[0x300];
    AIProcess* process;

    uint32_t GetProcessLevel();
};

struct PackageData;

struct ProcedureFlag
{
    void* dispatch;
    uint8_t flags;

    bool IsEnabled() const { return (flags & 2) ? true : false; }
};

struct ProcedureArgumentList
{
    ProcedureFlag* BGSProcedureBase_ParameterArray_GetParam_2(uint32_t index, PackageData* package);
};

class TESQuest;
struct BGSProcessParams
{
    Actor* rProcessingActor;
    TESQuest* pQuest;
    PackageData* package;
};

struct BGSProcessContext
{
    BGSProcessParams* rParams;
};

struct Procedure
{
    void* dispatch;
    ProcedureArgumentList arguments;

    void BGSProcedureFlee_ProcessHigh(BGSProcessContext& context);
    void BGSProcedureFlee_ProcessLow(BGSProcessContext& context);
    void BGSProcedureFlee_Process(BGSProcessContext& context);
};

void Procedure::BGSProcedureFlee_Process(BGSProcessContext& arContext)
{
    BGSProcessParams* subject = arContext.rParams;
    Actor* actor = subject->rProcessingActor;
    AIProcess* process = actor->process;
    if (process)
    {
        ProcedureFlag* setting = arguments.BGSProcedureBase_ParameterArray_GetParam_2(9, subject->package);
        process->AIProcess_SetFleeing(setting ? setting->IsEnabled() : true);
        switch (actor->GetProcessLevel())
        {
        case 0:
            BGSProcedureFlee_ProcessHigh(arContext);
            break;
        case 1:
        case 2:
        case 3:
            BGSProcedureFlee_ProcessLow(arContext);
            break;
        }
    }
}
}   // namespace ns_BGSProcedureFlee_Process

// @f4 0x1406d3dd0  shared/ai/BGSProcedureFlee.cpp:113
namespace ns_BGSProcedureFlee_InitSDM {
class BGSProcedureFlee; // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureFlee, IProcedure>         ProcedureFleeCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureFleeParamTypes;
extern "C" uint64_t      autoRegBGSProcedureFlee;
extern "C" uint32_t      S17_BGSProcedureFlee;
extern "C" void          atexit_BGSProcedureFlee_InitSDM_autoRegBGSProcedureFlee();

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

void RegisterProcedureFleeFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedureFleeParamTypes.Assign( "Flee" );

    if ( ( S17_BGSProcedureFlee & 1 ) == 0 )
    {
        S17_BGSProcedureFlee |= 1;
        void* self = new ( &autoRegBGSProcedureFlee )
            AutoRegisterFactory<ProcedureFleeCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedureFleeParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedureFleeParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedureFlee ) AutoRegisterCreator<BGSProcedureFlee, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedureFlee_InitSDM_autoRegBGSProcedureFlee );
    }
}
}   // namespace ns_BGSProcedureFlee_InitSDM

// @f4 0x1406d3f00  shared/ai/BGSProcedureFlee.cpp:162
namespace ns_BGSProcedureFlee_UpdateExecState {
class pdateExecState;
class TESPackage;
class ObjectListIterInterface;

template <unsigned Bits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &other) { this->value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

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
  virtual ObjectHandle GetTarget(const TargetContext &);
  virtual void TargetMethod5();
  virtual void TargetMethod6();
  virtual void TargetMethod7();
  virtual void TargetMethod8();
  virtual void TargetMethod9();
  virtual void TargetMethod10();
  virtual ObjectListIterInterface *GetObjectList();
};
class ObjectListItem : public IAITarget {
public:
  char itemData[40];
};
template <class T> class BSTArrayIterator {
public:
  T *current;
};
template <class T> class BSTArrayConstIterator {
public:
  const T *current;
};
class ObjectListIterInterface {
public:
  BSTArrayIterator<ObjectListItem> Begin();
  BSTArrayConstIterator<ObjectListItem> End() const;
};

class IPackageData {
public:
  virtual ~IPackageData();
  unsigned char flags;
  bool Boolean() const { return ((flags >> 1) & 1) != 0; }
};
class TargetData : public IAITarget, public IPackageData {};
class FloatData : public IPackageData {
public:
  float value;
};

class IAIWorldLocation {
public:
  virtual ~IAIWorldLocation();
  virtual void LocationMethod1();
  virtual void LocationMethod2();
  virtual void LocationMethod3();
  virtual void LocationMethod4();
  virtual void LocationMethod5();
  virtual void LocationMethod6();
  virtual void LocationMethod7();
  virtual void LocationMethod8();
  virtual void LocationMethod9();
  virtual void LocationMethod10();
  virtual void LocationMethod11();
  virtual void LocationMethod12();
  virtual void LocationMethod13();
  virtual void LocationMethod14();
  virtual void LocationMethod15();
  virtual void LocationMethod16();
  virtual void LocationMethod17();
  virtual ObjectHandle GetReference() const;
  virtual bool IsValid() const;
  virtual void LocationMethod20();
  virtual void LocationMethod21();
  virtual void SetRadius(float);
  virtual const BSFixedString &GetTypeName() const;
};
struct LocationCreator {
  virtual ~LocationCreator();
  virtual IAIWorldLocation *Create() const;
  virtual void Destroy(const IAIWorldLocation *) const;
};
extern void *BSTSingletonImplicit_QInstance_IAIWorldLocation();
extern const LocationCreator *BSTFactoryManager_GetFactory_IAIWorldLocation(void *, const BSFixedString &);
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> CreateHandle(T *);
};
class BGSProcedureFleeExecState {
public:
  void *typeInfo;
  const IAIWorldLocation *pLocation;
  class BGSProcedureTravelExecState *pTravelExecState;
  class BSPathingRequest *spRequest;
  NiPoint3 pFleePoint;
  float fFleeDist, fFleeDestinationRadius, fAvoidNodeRadius, fDialogueTimer,
      fMaxDistRemaining;
  struct AvoidList : BSTArrayHeapAllocator, BSTArrayBase {
  } AvoidRefsA;
  ObjectHandle hTeleportDoor, hRefFleeTo;
  bool bFleeSucceeded, bUseDynamicGoalLocation, bForgetDeadThreats, bQuiet,
      bFaceFleeTarget;

protected:
  void AddAvoidedRef(ObjectHandle ahRef);
  friend class BGSProcedureFlee;
};

struct BGSProcessParams {
  Actor *rProcessingActor;
  TESPackage *package;
  BGSPackageDataList *PackageData;
};
class BGSProcessContext {
public:
  BGSProcessParams *package;
  BGSProcedureFleeExecState *state;
  BGSPackageDataList &Data() const { return *package->PackageData; }
};
class BGSProcedureBase {
public:
  struct ParameterArray {
    BSTArrayHeapAllocator storage;
    BSTArrayBase count;
    bool bPointerMode;
    IPackageData *BGSProcedureBase_ParameterArray_GetParam_2(unsigned, BGSPackageDataList &) const;
  };
  virtual ~BGSProcedureBase();
  ParameterArray Parameters;
  class IPackageDataAIWorldLocationHandle *
  AllocateLocation(BGSProcessContext &, unsigned,
                   const IAIWorldLocation *&) const;
};

extern const float fAIDistanceRadiusMinLocation_uValue_str, fFleeDistanceExterior_uValue_str;

class BGSProcedureFlee : public BGSProcedureBase {
  IPackageData *Param(const BGSProcessContext &context, unsigned index) const {
    return Parameters.BGSProcedureBase_ParameterArray_GetParam_2(index, context.Data());
  }

  float GetFloat(const BGSProcessContext &context, unsigned index,
                 float fallback) const {
    FloatData *param = static_cast<FloatData *>(Param(context, index));
    return param ? param->value : fallback;
  }
  bool GetBool(const BGSProcessContext &context, unsigned index) const {
    IPackageData *pParam = Param(context, index);
    return pParam ? pParam->Boolean() : false;
  }

protected:
  void UpdateExecState(BGSProcessContext &arContext) const;
};

// src: PC_PDB_2019 0x1406d3f00
void BGSProcedureFlee::UpdateExecState(BGSProcessContext &arContext) const {
  BGSProcedureFleeExecState *pState = arContext.state;
  Actor &rProcessingActor = *arContext.package->rProcessingActor;
  BGSPackageDataList &data = *arContext.package->PackageData;
  if (pState->AvoidRefsA.size == 0) {
    TargetData *pTarget =
        static_cast<TargetData *>(Parameters.BGSProcedureBase_ParameterArray_GetParam_2(0, data));
    if (pTarget) {
      TargetContext targContext(rProcessingActor, arContext.package->package);
      ObjectListIterInterface *pList = pTarget->GetObjectList();
      if (pList) {
        BSTArrayIterator<ObjectListItem> iter = pList->Begin();
        BSTArrayConstIterator<ObjectListItem> end = pList->End();
        for (; iter.current != end.current; ++iter.current)
          pState->AddAvoidedRef(iter.current->GetTarget(targContext));
      } else {
        pState->AddAvoidedRef(pTarget->GetTarget(targContext));
      }
    }
  }
  const float minimumRadius = fAIDistanceRadiusMinLocation_uValue_str;
  pState->fFleeDestinationRadius = GetFloat(arContext, 3, minimumRadius);
  pState->fAvoidNodeRadius = GetFloat(arContext, 4, minimumRadius);
  pState->fFleeDist = GetFloat(arContext, 5, fFleeDistanceExterior_uValue_str);
  pState->bUseDynamicGoalLocation = GetBool(arContext, 2);
  pState->bForgetDeadThreats = GetBool(arContext, 7);
  pState->bQuiet = GetBool(arContext, 8);
  pState->bFaceFleeTarget = GetBool(arContext, 10);
  pState->fFleeDestinationRadius =
      pState->fFleeDestinationRadius > minimumRadius
          ? pState->fFleeDestinationRadius
          : minimumRadius;
  if (pState->bUseDynamicGoalLocation) {
    const IAIWorldLocation *location = pState->pLocation;
    if (location) {
      const BSFixedString &name = location->GetTypeName();
      const LocationCreator *factory = BSTFactoryManager_GetFactory_IAIWorldLocation(BSTSingletonImplicit_QInstance_IAIWorldLocation(), name);
      if (factory)
        factory->Destroy(location);
    }
    pState->pLocation = 0;
  } else if (!pState->pLocation || !pState->pLocation->IsValid()) {
    AllocateLocation(arContext, 1, pState->pLocation);
    if (pState->pLocation && pState->pLocation->IsValid())
      pState->hRefFleeTo = pState->pLocation->GetReference();
    else {
      pState->bUseDynamicGoalLocation = true;
      ObjectHandle cleared =
          BSPointerHandleManagerInterface<TESObjectREFR,
                                          HandleManager>::CreateHandle(0);
      pState->hRefFleeTo = cleared;
    }
  }
}
}   // namespace ns_BGSProcedureFlee_UpdateExecState

// @f4 0x1406d4220  shared/ai/BGSProcedureFlee.cpp:237
namespace ns_BGSProcedureFlee_ProcessHigh {
class BSFixedString {
public:
  const char *data;
};
extern void BSCRC32_GenerateCRC_uint64(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue) throw();

class BGSProcessContext;

class BGSPackageDataBool : public IPackageData {
public:
  unsigned char bUnused : 1;
  bool bData : 1;
};

class RefrStub {
public:
  virtual void refr00();
  virtual void refr01();
  virtual void refr02();
  virtual void refr03();
  virtual void refr04();
  virtual void refr05();
  virtual void refr06();
  virtual void refr07();
  virtual void refr08();
  virtual void refr09();
  virtual void refr0a();
  virtual void refr0b();
  virtual void refr0c();
  virtual void refr0d();
  virtual void refr0e();
  virtual void refr0f();
  virtual void refr10();
  virtual void refr11();
  virtual void refr12();
  virtual void refr13();
  virtual void refr14();
  virtual void refr15();
  virtual void refr16();
  virtual void refr17();
  virtual void refr18();
  virtual void refr19();
  virtual void refr1a();
  virtual void refr1b();
  virtual void refr1c();
  virtual void refr1d();
  virtual void refr1e();
  virtual void refr1f();
  virtual void refr20();
  virtual void refr21();
  virtual void refr22();
  virtual void refr23();
  virtual void refr24();
  virtual void refr25();
  virtual void refr26();
  virtual void refr27();
  virtual void refr28();
  virtual void refr29();
  virtual void refr2a();
  virtual void refr2b();
  virtual void refr2c();
  virtual void refr2d();
  virtual void refr2e();
  virtual void refr2f();
  virtual void refr30();
  virtual void refr31();
  virtual void refr32();
  virtual void refr33();
  virtual void refr34();
  virtual void refr35();
  virtual void refr36();
  virtual void refr37();
  virtual void refr38();
  virtual void refr39();
  virtual void refr3a();
  virtual void refr3b();
  virtual void refr3c();
  virtual void refr3d();
  virtual void refr3e();
  virtual void refr3f();
  virtual void refr40();
  virtual void refr41();
  virtual void refr42();
  virtual void refr43();
  virtual void refr44();
  virtual void refr45();
  virtual void refr46();
  virtual void refr47();
  virtual void refr48();
  virtual void refr49();
  virtual void refr4a();
  virtual void refr4b();
  virtual void refr4c();
  virtual void refr4d();
  virtual void refr4e();
  virtual void refr4f();
  virtual void refr50();
  virtual void refr51();
  virtual void refr52();
  virtual void refr53();
  virtual void refr54();
  virtual void refr55();
  virtual void refr56();
  virtual void refr57();
  virtual void refr58();
  virtual void refr59();
  virtual void refr5a();
  virtual void refr5b();
  virtual void refr5c();
  virtual void refr5d();
  virtual void refr5e();
  virtual void refr5f();
  virtual void refr60();
  virtual void refr61();
  virtual void refr62();
  virtual void refr63();
  virtual void refr64();
  virtual void refr65();
  virtual void refr66();
  virtual void refr67();
  virtual void refr68();
  virtual void refr69();
  virtual void refr6a();
  virtual void refr6b();
  virtual void refr6c();
  virtual void refr6d();
  virtual void refr6e();
  virtual void refr6f();
  virtual void refr70();
  virtual void refr71();
  virtual void refr72();
  virtual void refr73();
  virtual void refr74();
  virtual void refr75();
  virtual void refr76();
  virtual void refr77();
  virtual void refr78();
  virtual void refr79();
  virtual void refr7a();
  virtual void refr7b();
  virtual void refr7c();
  virtual void refr7d();
  virtual void refr7e();
  virtual void refr7f();
  virtual void refr80();
  virtual void refr81();
  virtual void refr82();
  virtual void refr83();
  virtual void refr84();
  virtual void refr85();
  virtual void refr86();
  virtual void refr87();
  virtual void refr88();
  virtual void refr89();
  virtual void refr8a();
  virtual void refr8b();
  virtual void refr8c();
  virtual void refr8d();
  virtual void refr8e();
  virtual void refr8f();
  virtual void refr90();
  virtual void refr91();
  virtual void refr92();
  virtual void refr93();
  virtual void refr94();
  virtual void refr95();
  virtual void refr96();
  virtual void refr97();
  virtual void refr98();
  virtual void refr99();
  virtual void refr9a();
  virtual void refr9b();
  virtual void refr9c();
  virtual void refr9d();
  virtual void refr9e();
  virtual void refr9f();
  virtual void refra0();
  virtual void refra1();
  virtual void refra2();
  virtual void refra3();
  virtual void refra4();
  virtual void refra5();
  virtual void refra6();
  virtual void refra7();
  virtual void refra8();
  virtual void refra9();
  virtual void refraa();
  virtual void refrab();
  virtual void refrac();
  virtual void refrad();
  virtual void refrae();
  virtual void refraf();
  virtual void refrb0();
  virtual void refrb1();
  virtual void refrb2();
  virtual void refrb3();
  virtual void refrb4();
  virtual void refrb5();
  virtual void refrb6();
  virtual void refrb7();
  virtual void refrb8();
  virtual void refrb9();
  virtual void refrba();
  virtual void refrbb();
  virtual void refrbc();
  virtual void refrbd();
  virtual void refrbe();
  virtual void refrbf();
  virtual void refrc0();
  virtual void refrc1();
  virtual void refrc2();
  virtual void refrc3();
  virtual void refrc4();
  virtual void refrc5();
  virtual void refrc6();
  virtual void refrc7();
  virtual void refrc8();
  virtual void refrc9();
  virtual void refrca();
  virtual void refrcb();
  virtual void refrcc();
  virtual void refrcd();
  virtual void refrce();
  virtual void refrcf();
  virtual void refrd0();
  virtual void refrd1();
  virtual void refrd2();
  virtual void refrd3();
  virtual void refrd4();
  virtual void refrd5();
  virtual void refrd6();
  virtual void refrd7();
  virtual void refrd8();
  virtual void refrd9();
  virtual void refrda();
  virtual void refrdb();
  virtual void refrdc();
  virtual void refrdd();
  virtual void refrde();
  virtual void refrdf();
  virtual void refre0();
  virtual void refre1();
  virtual void refre2();
  virtual void refre3();
  virtual void refre4();
  virtual void refre5();
  virtual void refre6();
  virtual void refre7();
  virtual void refre8();
  virtual void refre9();
  virtual void refrea();
  virtual void refreb();
  virtual void refrec();
  virtual void refred();
  virtual void refree();
  virtual void refref();
  virtual void refrf0();
  virtual void refrf1();
  virtual void refrf2();
  virtual void refrf3();
  virtual void refrf4();
  virtual void refrf5();
  virtual void refrf6();
  virtual void refrf7();
  virtual void refrf8();
  virtual void InitiateGetUpPackage() throw();
  char refrData[0x120];
};
class ActorState {
public:
  virtual void state00();
  virtual void state01();
  virtual void state02();
  virtual void state03();
  virtual void state04();
  virtual void state05();
  virtual void state06();
  virtual void state07();
  virtual void state08();
  virtual void state09();
  virtual void state0a();
  virtual void state0b();
  virtual void state0c();
  virtual void state0d();
  virtual void state0e();
  virtual void state0f();
  virtual void state10();
  virtual void state11();
  virtual void state12();
  virtual void state13();
  virtual void state14();
  virtual void state15();
  virtual void state16();
  virtual void state17();
  virtual void state18();
  virtual void state19();
  virtual void state1a();
  virtual void state1b();
  virtual void state1c();
  virtual void state1d();
  virtual void state1e();
  virtual void state1f();
  virtual void state20();
  virtual void state21();
  virtual void state22();
  virtual void state23();
  virtual unsigned int DoGetSitSleepState() const throw();
  char stateData[8];
};
class Actor : public RefrStub, public ActorState {
public:
  bool IsInSittingSleepingState(bool abIncludeMount) throw();
  char actorData[0x1c8];
  AIProcess *currentProcess;
};

class IAIWorldLocation {
public:
  virtual void loc00();
  virtual void loc01();
  virtual void loc02();
  virtual bool IsAt(Actor *apActor) const throw();
  virtual void loc04();
  virtual void loc05();
  virtual void loc06();
  virtual void loc07();
  virtual void loc08();
  virtual void loc09();
  virtual void loc0a();
  virtual void loc0b();
  virtual void loc0c();
  virtual void loc0d();
  virtual void loc0e();
  virtual void loc0f();
  virtual void loc10();
  virtual void loc11();
  virtual void loc12();
  virtual bool IsValid() const throw();
};

class BGSProcedureTravelExecState : public IProcedureTreeExecState {
public:
  void Init(const IAIWorldLocation *apDestination) throw();
  void Process(BGSProcessContext &arContext, bool abRideHorse) throw();
};
class BGSProcedureFleeExecState : public IProcedureTreeExecState {
public:
  void ProcessHigh(BGSProcessContext &arContext, bool abRideHorse) throw();
  IAIWorldLocation *pFleeLocation;
  BGSProcedureTravelExecState *pTravelExecState;
};

struct IBSTCreator {
  virtual ~IBSTCreator();
  virtual IProcedureTreeExecState *Create() throw();
};
struct FactoryEntry {
  const char *key;
  IBSTCreator *value;
  FactoryEntry *next;
};
struct BSTFactoryManager {
  char pad0[0xc];
  unsigned capacity;
  char pad10[8];
  FactoryEntry *sentinel;
  FactoryEntry local[256];
  FactoryEntry *entries;

  __forceinline FactoryEntry *Find(const BSFixedString &name) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, (unsigned __int64)name.data, 0);
    FactoryEntry *found = 0;
    if (entries) {
      FactoryEntry *e = entries + (hash & (capacity - 1));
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
extern BSTFactoryManager &BSTSingletonImplicit_QInstance_IProcedureTreeExecState() throw();
extern BSFixedString BGSTypedItem_TypeName_BGSProcedureTravelExecState;

class TESQuest;
struct BGSProcessParams {
  Actor *rProcessingActor;
  TESQuest* pQuest;
  BGSPackageDataList *PackageData;
};
class BGSProcessContext {
public:
  BGSPackageDataList &GetDataList() const { return *pData->PackageData; }
  BGSProcessParams *pData;
  IProcedureTreeExecState *pExecState;
};

class BGSProcedureBase {
public:
  class ParameterArray {
  public:
    IPackageData *BGSProcedureBase_ParameterArray_GetParam_2(unsigned int aiIndex, BGSPackageDataList &aPackageDataList) const throw();
    void *pTypes;
  };
  virtual ~BGSProcedureBase();
  ParameterArray Params;
};
class BGSProcedureFlee : public BGSProcedureBase {
protected:
  void UpdateExecState(BGSProcessContext &arContext) const throw();
  void ProcessHigh(BGSProcessContext &arContext) const;
};

// src: PC_PDB_2019 0x1406d4220
void BGSProcedureFlee::ProcessHigh(BGSProcessContext &arContext) const {
  Actor *pactor = arContext.pData->rProcessingActor;
  if (pactor->currentProcess) {
    BGSProcedureFleeExecState *pexecState = static_cast<BGSProcedureFleeExecState *>(arContext.pExecState);
    UpdateExecState(arContext);
    unsigned int eSitSleepState = pactor->DoGetSitSleepState();
    if (pactor->IsInSittingSleepingState(false)) {
      pactor->InitiateGetUpPackage();
    } else if (pexecState->pFleeLocation && pexecState->pFleeLocation->IsValid() && !pexecState->pFleeLocation->IsAt(pactor)) {
      if (!pexecState->pTravelExecState) {
        IProcedureTreeExecState *pstate = 0;
        FactoryEntry *pentry = BSTSingletonImplicit_QInstance_IProcedureTreeExecState().Find(BGSTypedItem_TypeName_BGSProcedureTravelExecState);
        if (pentry && pentry->value)
          pstate = pentry->value->Create();
        BGSProcedureTravelExecState *ptravel = static_cast<BGSProcedureTravelExecState *>(pstate);
        pexecState->pTravelExecState = ptravel;
        ptravel->Init(pexecState->pFleeLocation);
      }
      if (pexecState->pTravelExecState) {
        BGSPackageDataBool *pparam = static_cast<BGSPackageDataBool *>(Params.BGSProcedureBase_ParameterArray_GetParam_2(6, arContext.GetDataList()));
        bool bRideHorse = pparam ? pparam->bData : false;
        pexecState->pTravelExecState->Process(arContext, bRideHorse);
      }
    } else if (!eSitSleepState) {
      BGSPackageDataBool *pparam = static_cast<BGSPackageDataBool *>(Params.BGSProcedureBase_ParameterArray_GetParam_2(6, arContext.GetDataList()));
      bool bRideHorse = pparam ? pparam->bData : false;
      pexecState->ProcessHigh(arContext, bRideHorse);
    }
  }
}
}   // namespace ns_BGSProcedureFlee_ProcessHigh

// @f4 0x1406d43f0  shared/ai/BGSProcedureFlee.cpp:471
namespace ns_BGSProcedureFlee_ProcessLow {
class BGSProcedureFlee;

// A procedure object made by a factory.
class D43F0Object;

// A factory filed in the registry: slot 1 makes an object.
class D43F0Factory {
public:
    virtual void Unk00();
    virtual D43F0Object* Create();  // 1
};

// One registry entry (24 bytes): its key, factory and chain link.
struct D43F0Entry {
    const void* key;            // 00
    D43F0Factory* factory;      // 08
    D43F0Entry* next;           // 10
};

// The procedure handler registry.
struct D43F0Registry {
    char unk0000[0x0C];          // 0000
    uint32_t capacity;           // 000C
    char unk0010[0x08];          // 0010
    D43F0Entry* sentinel;        // 0018
    char unk0020[0x1800];        // 0020
    D43F0Entry* entries;         // 1820
};

// A pooled type name.
struct D43F0Name {
    void* data;
};

// The procedure's target: slot 5 says whether an actor rules it out, slot 19 whether it is usable.
class IAIWorldLocation {
public:
    virtual void Unk00();
    virtual void Clone();
    virtual void RecycleChildren();
    virtual void IsInSameSpaceAs();
    virtual void GetRefDistanceSqFrom();
    virtual bool Excludes(Actor* actor);  // 5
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
    virtual bool IsUsable();              // 19
};

// What runs the procedure: the actor at +0x00 and the package at +0x10.
class TESQuest;
struct BGSProcessParams {
    Actor* rProcessingActor;     // 00
    TESQuest* pQuest;      // 08
    void* PackageData;    // 10
};

// The procedure's running state: its target, the procedure object and a timer part.
struct D43F0State {
    char unk00[0x08];           // 00
    IAIWorldLocation* target;        // 08
    D43F0Object* object;        // 10
    char timer[0x08];           // 18
};

// The procedure's execution context.
struct BGSProcessContext {
    BGSProcessParams* rParams;    // 00
    D43F0State* rExecState;    // 08
};

// A package data entry: flags at +0x08 (bit 1).
struct D43F0PackageData {
    char unk00[0x08];   // 00
    uint8_t flags;      // 08
};

extern D43F0Name BGSTypedItem_TypeName_BGSProcedureTravelExecState;  // the registered procedure type name

void BGSProcedureFlee_UpdateExecState(void* procedure, BGSProcessContext* context);                          // updates the procedure
void BGSProcessContext_SetNodeSucceeded(BGSProcessContext* context);                                           // finishes the procedure
D43F0Registry* BSTSingletonImplicit_QInstance_IProcedureTreeExecState();                                                      // the handler registry
void BSCRC32_GenerateCRC_uint64(uint32_t* result, const void* key, uint32_t seed);               // hashes a key
void BGSProcedureTravelExecState_Init(D43F0Object* object, IAIWorldLocation* target);                       // sets the object's target
D43F0PackageData* BGSProcedureBase_ParameterArray_GetParam_2(void* data, uint32_t index, void* package);          // a package data entry, or NULL
void BGSProcedureTravelExecState_Process(D43F0Object* object, BGSProcessContext* context, bool flag);           // runs the object
void Actor_GetCurrentPathingRequest(Actor* actor, void* timer);                                       // updates the actor's timer

// The registry entry filed under a key, or NULL.
__forceinline D43F0Entry* D43F0Find(D43F0Registry* registry, const D43F0Name& key)
{
    D43F0Entry* found = NULL;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key.data, 0);
    D43F0Entry* entries = registry->entries;
    if (entries) {
        D43F0Entry* entry = &entries[hash & (registry->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key.data) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != registry->sentinel);
        }
    }
    return found;
}

// Makes an object through the factory registered under a name, or returns NULL.
__forceinline D43F0Object* D43F0Make(const D43F0Name& name)
{
    D43F0Object* object = NULL;
    D43F0Entry* entry = D43F0Find(BSTSingletonImplicit_QInstance_IProcedureTreeExecState(), name);
    if (entry && entry->factory) {
        object = entry->factory->Create();
    }
    return object;
}

// The actor's +0x300 part.
inline void* D43F0ActorPart(Actor* actor)
{
    return *reinterpret_cast<void**>(reinterpret_cast<char*>(actor) + 0x300);
}

// src: reasoned name (a procedure update step; the real name is not known yet).
// For an actor with its +0x300 part: updates the procedure, then finishes it when the target is missing, unusable or
// rules the actor out; otherwise makes the procedure object on first use (aimed at the target), runs it with the
// package's flag (data entry 6, bit 1) and updates the actor's timer.
void BGSProcedureFlee_ProcessLow(void* procedure, BGSProcessContext* arContext)
{
    Actor* actor = arContext->rParams->rProcessingActor;
    if (!D43F0ActorPart(actor)) {
        return;
    }
    D43F0State* state = arContext->rExecState;
    BGSProcedureFlee_UpdateExecState(procedure, arContext);
    if (!state->target || !state->target->IsUsable() || state->target->Excludes(actor)) {
        BGSProcessContext_SetNodeSucceeded(arContext);
        return;
    }
    if (!state->object) {
        state->object = D43F0Make(BGSTypedItem_TypeName_BGSProcedureTravelExecState);
        BGSProcedureTravelExecState_Init(state->object, state->target);
        if (!state->object) {
            return;
        }
    }
    void* package = arContext->rParams->PackageData;
    D43F0PackageData* data = BGSProcedureBase_ParameterArray_GetParam_2(static_cast<char*>(procedure) + 8, 6, package);
    const bool flag = data ? (data->flags >> 1) & 1 : false;
    BGSProcedureTravelExecState_Process(state->object, arContext, flag);
    Actor_GetCurrentPathingRequest(actor, state->timer);
}
}   // namespace ns_BGSProcedureFlee_ProcessLow

// @f4 0x1406d4580  shared/ai/BGSProcedureFlee.cpp:531
namespace ns_BGSProcedureFleeExecState_ctor {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> HeapAllocatorFunctor;

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t count, uint32_t itemSize);

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern const void* const BGSProcedureFleeExecState_vftable[];

// The engine's heap-backed array of handles.  src: reasoned name
class HandleArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;    // 0x10

    inline explicit HandleArray(uint32_t count)
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(&base);
        HeapAllocatorFunctor allocator(this);
        BSTArrayBase_InitialReserve(&base, allocator, count, sizeof(uint32_t));
    }
};

// Where the actor starts running from.  src: reasoned name
struct InitialPosition {
    float x;
    float y;
    float z;

    inline InitialPosition() : x(NiPoint3_ZERO), y(NiPoint3_ZERO_y), z(NiPoint3_ZERO_z) {}
};

// How far the flee attempt has got.  src: reasoned name
struct FleeStatus {
    uint32_t flags;
    bool finished;

    inline FleeStatus() : flags(0x100), finished(false) {}
};

// The execution state of the flee procedure.  src: RTTI (vtable)
class IAIWorldLocation;
class BGSProcedureTravelExecState;
class BSPathingRequest;
class BGSProcedureFleeExecState {
public:
    const void* dispatch;                 // 0x00
    IAIWorldLocation* path;                           // 0x08
    BGSProcedureTravelExecState* target;                         // 0x10
    BSPathingRequest* controller;                     // 0x18
    InitialPosition initialPosition;      // 0x20
    float maximumDistance;                // 0x2C
    float minimumDistance;                // 0x30
    float searchDistance;                 // 0x34
    float elapsedTime;                    // 0x38
    uint32_t attemptCount;                // 0x3C
    HandleArray candidates;               // 0x40
    uint32_t threat;                      // 0x58
    uint32_t destination;                 // 0x5C
    FleeStatus status;                    // 0x60
};

BGSProcedureFleeExecState* BGSProcedureFleeExecState_ctor(BGSProcedureFleeExecState* state)
{
    state->dispatch = BGSProcedureFleeExecState_vftable;
    state->path = 0;
    state->target = 0;
    state->controller = 0;
    state->initialPosition.InitialPosition::InitialPosition();
    state->maximumDistance = 512.0f;
    state->minimumDistance = 256.0f;
    state->searchDistance = 256.0f;
    state->elapsedTime = 0.0f;
    state->attemptCount = 0;
    state->candidates.HandleArray::HandleArray(4);
    state->threat = BSUntypedPointerHandle_21_5_hNull;
    state->destination = BSUntypedPointerHandle_21_5_hNull;
    state->status.FleeStatus::FleeStatus();
    return state;
}
}   // namespace ns_BGSProcedureFleeExecState_ctor

// @f4 0x1406d4660  shared/ai/BGSProcedureFlee.cpp:536
namespace ns_BGSProcedureFleeExecState_dtor {
uint64_t BGSProcedureFleeExecState_RecycleChildren();
uint64_t BSTArrayBase_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_dtor(uint64_t);
class BSPathingRequest {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t BSTArrayHeapAllocator_Deallocate(uint64_t);

extern unsigned char BGSProcedureFleeExecState_vftable[];
extern unsigned char IProcedureTreeExecState_vftable[];

uint64_t BGSProcedureFleeExecState_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BGSProcedureFleeExecState_vftable);
    BGSProcedureFleeExecState_RecycleChildren();
    const uint64_t value281 = *reinterpret_cast<const uint64_t*>(self + 0x40);
    if (!(value281 == 0)) {
        BSTArrayHeapAllocator_Deallocate(self + 0x40);
        *reinterpret_cast<uint32_t*>(self + 0x50) = 0;
    }
    BSTArrayBase_dtor(self + 0x50);
    BSTArrayHeapAllocator_dtor(self + 0x40);
    const uint64_t value691 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    if (!(value691 == 0)) {
        const uint32_t atomicValue781 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value691 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue781 != 0)) {
            const uint64_t value841 = *reinterpret_cast<const uint64_t*>(value691);
            reinterpret_cast<BSPathingRequest*>(value691)->Invoke(1);
        }
    }
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(IProcedureTreeExecState_vftable);
    return reinterpret_cast<uintptr_t>(IProcedureTreeExecState_vftable);
}
}   // namespace ns_BGSProcedureFleeExecState_dtor

// @f4 0x1406d4e40  shared/ai/BGSProcedureFlee.cpp:1185
namespace ns_BGSProcedureFleeExecState_RecycleChildren {
struct BGSProcedureFleeExecState;
struct IAIWorldLocation;
struct Object3;
struct BGSProcedureTravelExecState;
struct Object5;

class MyArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void clear()
    {
        if (data != 0)
        {
            Deallocate();
            size = 0;
        }
    }
};

class BSPathingRequest;
struct BGSProcedureFleeExecState
{
    void* m0;
    IAIWorldLocation* pLocation;
    BGSProcedureTravelExecState* pTravelExecState;
    BSPathingRequest* spRequest;
    float pFleePoint_x;
    float pFleePoint_y;
    float pFleePoint_z;
    float fFleeDist;
    float fFleeDestinationRadius;
    float fAvoidNodeRadius;
    float fDialogueTimer;
    float fMaxDistRemaining;
    MyArray AvoidRefsA;
    int hTeleportDoor;
    int hRefFleeTo;
};

struct IAIWorldLocation
{
    virtual void vf0();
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
    virtual void* QType();
};

struct Object3
{
    virtual void vf0();
    virtual void Create();
    virtual void Destroy(void*);
};

struct BGSProcedureTravelExecState
{
    virtual void vf0();
    virtual void CleanUp();
    virtual void RecycleChildren();
    virtual void GetDialogueTopicSelection();
    virtual void GetHoldPositionLocation();
    virtual void* QType();
};

struct Object5
{
    virtual void vf0();
    virtual void Create();
    virtual void Destroy(void*);
};

extern int BSUntypedPointerHandle_21_5_hNull;
Object3* BSTFactoryManager_GetFactory_IAIWorldLocation(void*, void*);
void* BSTSingletonImplicit_QInstance_IAIWorldLocation();
Object5* BSTFactoryManager_GetFactory_IProcedureTreeExecState(void*, void*);
void* BSTSingletonImplicit_QInstance_IProcedureTreeExecState();

void BGSProcedureFleeExecState_RecycleChildren(BGSProcedureFleeExecState* apArg1)
{
    if (apArg1->pLocation != 0)
    {
        void* value = apArg1->pLocation;
        void* result = apArg1->pLocation->QType();
        void* result2 = BSTSingletonImplicit_QInstance_IAIWorldLocation();
        Object3* result3 = (Object3*)(BSTFactoryManager_GetFactory_IAIWorldLocation(result2, result));
        if (result3 != 0)
        {
            result3->Destroy(value);
        }
    }
    if (apArg1->pTravelExecState != 0)
    {
        void* pTravelExecState2 = apArg1->pTravelExecState;
        void* result5 = apArg1->pTravelExecState->QType();
        void* result6 = BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
        Object5* result7 = (Object5*)(BSTFactoryManager_GetFactory_IProcedureTreeExecState(result6, result5));
        if (result7 != 0)
        {
            result7->Destroy(pTravelExecState2);
        }
    }
    apArg1->pLocation = 0;
    apArg1->pTravelExecState = 0;
    apArg1->hTeleportDoor = BSUntypedPointerHandle_21_5_hNull;
    apArg1->hRefFleeTo = BSUntypedPointerHandle_21_5_hNull;
    apArg1->AvoidRefsA.clear();
}
}   // namespace ns_BGSProcedureFleeExecState_RecycleChildren

// @f4 0x1406d4f10  shared/ai/BGSProcedureFlee.cpp:1163
namespace ns_BGSProcedureFleeExecState_CleanUp {

void AIProcess_StopCurrentIdle(void* item, Actor* container, int index, bool flag);
void AIProcess_SetFleeing(void* item, int index);

void BGSProcedureFleeExecState_CleanUp(BGSProcedureFleeExecState* object, Actor* const& arContext)
{
    Actor* container = arContext;
    void* item = container->pCurrentProcess;
    if (item != NULL)
    {
        AIProcess_StopCurrentIdle(item, container, 0, true);
        AIProcess_SetFleeing(item, 0);
    }
}
}   // namespace ns_BGSProcedureFleeExecState_CleanUp

// @f4 0x1406d4f50  shared/ai/BGSProcedureFlee.cpp:1073
namespace ns_BGSProcedureFleeExecState_SaveGame {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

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

struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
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

    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U>& other) : m_pointer(other.m_pointer)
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

// src: PC_PDB_2019 (BGSProcedureFleeExecState)
class BGSProcedureFleeExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    // src: reasoned name (saves the form ID of the reference behind a handle)
    static void SaveRef(BGSSaveFormBuffer* buffer, const ObjectRefHandle& handle)
    {
        ObjectRefPointer ref = LookupRef(handle);
        buffer->SaveFormID(ref.m_pointer, 0);
        if (ref.m_pointer)
            ref.m_pointer->DecRefHandle();
    }

    const IAIWorldLocation* pLocation;                      // 08
    BGSProcedureTravelExecState* pTravelExecState;          // 10
    BSTSmartPointer<BSPathingRequest> spRequest;            // 18
    NiPoint3 pFleePoint;                                    // 20
    float fFleeDist;                                        // 2c
    float fFleeDestinationRadius;                           // 30
    float fAvoidNodeRadius;                                 // 34
    float fDialogueTimer;                                   // 38
    float fMaxDistRemaining;                                // 3c
    ObjectRefHandleArray AvoidRefsA;                        // 40
    ObjectRefHandle hTeleportDoor;                          // 58
    ObjectRefHandle hRefFleeTo;                             // 5c
    bool bFleeSucceeded;                                    // 60
    bool bUseDynamicGoalLocation;                           // 61
    bool bForgetDeadThreats;                                // 62
    bool bQuiet;                                            // 63
    bool bFaceFleeTarget;                                   // 64
};

// src: PC_PDB_2019 0x1406d4f50
void BGSProcedureFleeExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData)
{
    bool bhasLocation = pLocation != 0;
    apSaveGameBuffer->Write(bhasLocation);
    if (bhasLocation) {
        apSaveGameBuffer->SaveString(pLocation->GetSaveTypeName().QString(), 0);
        pLocation->SaveGame(apSaveGameBuffer);
    }
    bool btravelExecState = pTravelExecState != 0;
    apSaveGameBuffer->Write(btravelExecState);
    if (btravelExecState)
        pTravelExecState->SaveGame(apSaveGameBuffer, apCustomData);
    apSaveGameBuffer->Write(pFleePoint);
    apSaveGameBuffer->Write(fFleeDist);
    apSaveGameBuffer->Write(fFleeDestinationRadius);
    apSaveGameBuffer->Write(fAvoidNodeRadius);
    apSaveGameBuffer->Write(fDialogueTimer);
    apSaveGameBuffer->Write(fMaxDistRemaining);
    const ObjectRefHandleArray* refs = &AvoidRefsA;
    const uint32_t count = refs ? AvoidRefsA.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        SaveRef(apSaveGameBuffer, (*refs)[i]);
    SaveRef(apSaveGameBuffer, hTeleportDoor);
    SaveRef(apSaveGameBuffer, hRefFleeTo);
    apSaveGameBuffer->Write(bFleeSucceeded);
    apSaveGameBuffer->Write(bUseDynamicGoalLocation);
    PathingStreamSaveGame stream;
    stream.PathingStreamSaveGame_ctor(apSaveGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest(spRequest);
    stream.Stream().WriteRequest(sprequest);
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.PathingStreamSaveGame_dtor();
}
}   // namespace ns_BGSProcedureFleeExecState_SaveGame

// @f4 0x1406d5360  shared/ai/BGSProcedureFlee.cpp:1111
namespace ns_BGSProcedureFleeExecState_LoadGame {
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


// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>::SetSize)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t size);

    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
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

// src: PC_PDB_2019 (BGSProcedureFleeExecState)
class BGSProcedureFleeExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pLocation;                                                  // 08
    BGSProcedureTravelExecState* pTravelExecState;                                      // 10
    BSTSmartPointer<BSPathingRequest> spRequest;                                        // 18
    NiPoint3 pFleePoint;                                                                // 20
    float fFleeDist;                                                                    // 2c
    float fFleeDestinationRadius;                                                       // 30
    float fAvoidNodeRadius;                                                             // 34
    float fDialogueTimer;                                                               // 38
    float fMaxDistRemaining;                                                            // 3c
    BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator> AvoidRefsA;         // 40
    BSPointerHandle<TESObjectREFR> hTeleportDoor;                                       // 58
    BSPointerHandle<TESObjectREFR> hRefFleeTo;                                          // 5c
    bool bFleeSucceeded;                                                                // 60
    bool bUseDynamicGoalLocation;                                                       // 61
    bool bForgetDeadThreats;                                                            // 62
    bool bQuiet;                                                                        // 63
    bool bFaceFleeTarget;                                                               // 64
};

// src: PC_PDB_2019 0x1406d5360
void BGSProcedureFleeExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData)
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
    apLoadGameBuffer->LoadDataEndian(&pFleePoint, sizeof(pFleePoint), sizeof(pFleePoint.x));
    apLoadGameBuffer->LoadDataEndian(&fFleeDist, sizeof(fFleeDist), sizeof(fFleeDist));
    apLoadGameBuffer->LoadDataEndian(&fFleeDestinationRadius, sizeof(fFleeDestinationRadius), sizeof(fFleeDestinationRadius));
    apLoadGameBuffer->LoadDataEndian(&fAvoidNodeRadius, sizeof(fAvoidNodeRadius), sizeof(fAvoidNodeRadius));
    apLoadGameBuffer->LoadDataEndian(&fDialogueTimer, sizeof(fDialogueTimer), sizeof(fDialogueTimer));
    apLoadGameBuffer->LoadDataEndian(&fMaxDistRemaining, sizeof(fMaxDistRemaining), sizeof(fMaxDistRemaining));
    const uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
    AvoidRefsA.SetSize(count);
    for (uint32_t i = 0; i < count; ++i)
        apLoadGameBuffer->LoadFormID(AvoidRefsA[i]);
    apLoadGameBuffer->LoadFormID(hTeleportDoor);
    apLoadGameBuffer->LoadFormID(hRefFleeTo);
    apLoadGameBuffer->LoadDataEndian(&bFleeSucceeded, sizeof(bFleeSucceeded), sizeof(bFleeSucceeded));
    apLoadGameBuffer->LoadDataEndian(&bUseDynamicGoalLocation, sizeof(bUseDynamicGoalLocation), sizeof(bUseDynamicGoalLocation));
    PathingStreamLoadGame stream;
    stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
    stream.Stream().ReadRequest(spRequest);
    stream.PathingStreamLoadGame_dtor();
}
}   // namespace ns_BGSProcedureFleeExecState_LoadGame

// @f4 0x1406d5640  shared/ai/BGSProcedureFlee.cpp:1153
namespace ns_BGSProcedureFleeExecState_InitLoadGame {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct IAIWorldLocation {
    virtual void Unknown00();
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
    virtual void LoadGame();
    virtual void Handle(Arg* arg) = 0;  // vtable +0xd0
};

// An object with an optional part at +0x8.  src: reasoned name
struct BGSProcedureFleeExecState {
    char unknown000[0x8];
    IAIWorldLocation* part;

    void BGSProcedureFleeExecState_InitLoadGame(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void BGSProcedureFleeExecState::BGSProcedureFleeExecState_InitLoadGame(Arg* apLoadGameBuffer)
{
    if (part)
        part->Handle(apLoadGameBuffer);
}
}   // namespace ns_BGSProcedureFleeExecState_InitLoadGame

// @f4 0x1406d5d20  shared/ai/BGSProcedureFlee.cpp:544
namespace ns_BGSProcedureFleeExecState_FindTeleportDoor {
// src: PC_PDB_2019 0x1406d5d20 (Shared/AI/BGSProcedureFlee.cpp)

// The value of a handle that refers to nothing.
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
    BSPointerHandle& operator=(const BSPointerHandle& aRhs)
    {
        this->uiHandle = aRhs.uiHandle;
        return *this;
    }
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    uint32_t QRefCount() const { return uiRefCount & 0x3ff; }
    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }

    long uiRefCount;   // 08
};


class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint8_t unk030[0xb8 - 0x30];
    TESObjectCELL* pParentCell;   // b8
    uint8_t unk0c0[0xd0 - 0xc0];
    NiPoint3 Location;            // d0 (OBJ_REFR::location)
    uint8_t unk0dc[0x110 - 0xdc];
};

class Actor : public TESObjectREFR {
};

// A smart pointer to a reference-counted handle object.
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* apObject)
    {
        T* old = m_pObject;
        if (old != apObject) {
            m_pObject = apObject;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);

    static BSPointerHandle<T> GetHandle(T* apObject)
    {
        if (apObject && apObject->QRefCount() == 0)
            return BSPointerHandle<T>();
        return CreateHandle(apObject);
    }
};

class TESDataHandler {
public:
    void EnumReferencesCloseToPoint(TESObjectCELL* apCell, const NiPoint3& arPoint, float afRadius, const NiPoint3& arCenter,
                                    float afCenterRadius, bool (*apCallback)(TESObjectREFR*, __int64), __int64 aiUserData);
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // TESDataHandler singleton
extern float real_457a0000;             // search radius for teleport doors

// TESObjectREFR::GetPersistFlagValue in the symbol map.
bool TESObjectREFR_GetRefPersists(TESObjectREFR* apRef);

// TrySetReferenceTarget: keeps the nearest teleport door away from the threat.
bool BGSProcedureFleeExecState_EvaluateReferenceforTeleportDoor(TESObjectREFR* apRef, TESObjectREFR* apActor);

// The threat being fled from and the door found, shared with the search callback.
extern TESObjectREFR* pcombatActor_BGSProcedureFlee;
extern NiPointer<TESObjectREFR> spstaticTeleportDoor_BGSProcedureFlee;

class BGSProcedureFleeExecState : public IProcedureTreeExecState {
protected:
    bool FindTeleportDoor(Actor* apActor, TESObjectREFR* apThreat);

    uint8_t unk08[0x58 - 0x08];
    BSPointerHandle<TESObjectREFR> hTeleportDoor;   // 58
    BSPointerHandle<TESObjectREFR> hRefFleeTo;      // 5c
    bool bFleeSucceeded;                            // 60
    bool bUseDynamicGoalLocation;                   // 61
    bool bForgetDeadThreats;                        // 62
    bool bQuiet;                                    // 63
    bool bFaceFleeTarget;                           // 64
};

bool BGSProcedureFleeExecState::FindTeleportDoor(Actor* apActor, TESObjectREFR* apThreat)
{
    if (!bUseDynamicGoalLocation)
        return false;
    if (!apThreat)
        return false;

    pcombatActor_BGSProcedureFlee = apThreat;
    if (TESObjectREFR_GetRefPersists(apActor)) {
        BSTSingletonSDMBase_pinstanceS_TESDataHandler->EnumReferencesCloseToPoint(apActor->pParentCell, apActor->Location, real_457a0000, apActor->Location,
                                                  real_457a0000, (bool (*)(TESObjectREFR*, __int64))BGSProcedureFleeExecState_EvaluateReferenceforTeleportDoor, (__int64)apActor);
    }

    hTeleportDoor = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(spstaticTeleportDoor_BGSProcedureFlee);
    bool found = spstaticTeleportDoor_BGSProcedureFlee != 0;
    pcombatActor_BGSProcedureFlee = 0;
    spstaticTeleportDoor_BGSProcedureFlee = 0;
    return found;
}
}   // namespace ns_BGSProcedureFleeExecState_FindTeleportDoor

// @f4 0x1406d5e20  shared/ai/BGSProcedureFlee.cpp:1057
namespace ns_BGSProcedureFleeExecState_UpdateAvoidedRefList {
// src: reasoned name
struct Member {
    char unknown000[1];
};

struct BGSProcedureFleeExecState {
    char unknown000[0x40];
    Member AvoidRefsA;

    void BGSProcedureFleeExecState_UpdateAvoidedRefList();
};

void BSTArray_ConditionalRemove_lambda_a3b4bc66(Member* member, BGSProcedureFleeExecState** owner, int flags);

// Registers this object with its member.
void BGSProcedureFleeExecState::BGSProcedureFleeExecState_UpdateAvoidedRefList()
{
    BGSProcedureFleeExecState* self = this;
    BSTArray_ConditionalRemove_lambda_a3b4bc66(&AvoidRefsA, &self, 0);
}
}   // namespace ns_BGSProcedureFleeExecState_UpdateAvoidedRefList

// @f4 0x1406d6070  shared/ai/BGSProcedureFlee.cpp:746
namespace ns_BGSProcedureFleeExecState_AddAvoidedRef {
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern uint32_t BSTArrayBase_AddUninitialized(void* pArrayBase, void* pFunctor, uint32_t nCapacity, uint32_t nElemSize);

struct Functor {
    void* m_o0;
    void* m_o8;
};

struct Array {
    uint32_t* m_o0;
    uint32_t m_o8;
    uint32_t m_oc;
    uint32_t m_o10;
};

struct BGSProcedureFleeExecState {
    uint8_t m_o0[0x40];
    Array AvoidRefsA;
    void AddAvoidedRef(const uint32_t* pVal);
};

void BGSProcedureFleeExecState::AddAvoidedRef(const uint32_t* ahRef) {
    Array* pArr = &AvoidRefsA;
    uint32_t found = static_cast<uint32_t>(-1);
    uint32_t size = pArr->m_o10;
    for (uint32_t i = 0; i < size && found == static_cast<uint32_t>(-1); ++i) {
        if (pArr->m_o0[i] == *ahRef) {
            found = i;
        }
    }
    if (found == static_cast<uint32_t>(-1)) {
        Functor functor;
        functor.m_o0 = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.m_o8 = pArr;
        uint32_t idx = BSTArrayBase_AddUninitialized(&pArr->m_o10, &functor, pArr->m_o8, 4);
        if (idx != static_cast<uint32_t>(-1)) {
            uint32_t* pDst = pArr->m_o0 + idx;
            if (pDst) {
                *pDst = *ahRef;
            }
        }
    }
}
}   // namespace ns_BGSProcedureFleeExecState_AddAvoidedRef

// @f4 0x1406d6110  shared/ai/BGSProcedureFlee.cpp:754
namespace ns_BGSProcedureFleeExecState_RemoveAvoidedRef {

template <uint32_t IndexBits, uint32_t AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}
    uint32_t value;
};

template <class T, class HandleT = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public HandleT {
public:
    bool operator==(const BSPointerHandle& other) const {
        return this->value == other.value;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:

    uint32_t Find(const T& item) const {
        uint32_t found = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < size && found == 0xFFFFFFFFu; ++i) {
            if (static_cast<const T*>(data)[i] == item) {
                found = i;
            }
        }
        return found;
    }
    void RemoveFastUnchecked(uint32_t index, uint32_t count = 1) {
        uint32_t tail = size - index - 1;
        uint32_t toMove = (tail < count) ? tail : count;
        MoveItems(data, index, size - toMove, toMove, sizeof(T));
        size -= count;
    }

};

class BSPathingRequest;
class BGSProcedureFleeExecState {
public:
    uint64_t vtable;
    const IAIWorldLocation* pLocation;
    BGSProcedureTravelExecState* pTravelExecState;
    BSPathingRequest* spRequest;
    float pFleePoint[3];
    float fFleeDist;
    float fFleeDestinationRadius;
    float fAvoidNodeRadius;
    float fDialogueTimer;
    float fMaxDistRemaining;
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> AvoidRefsA;

protected:
    void RemoveAvoidedRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
};

// src: PC_PDB_2019 0x1406d6110
void BGSProcedureFleeExecState::RemoveAvoidedRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) {

    uint32_t index = AvoidRefsA.Find(ahRef);
    if (index < AvoidRefsA.size) {
        AvoidRefsA.RemoveFastUnchecked(index, 1);
    }

}
}   // namespace ns_BGSProcedureFleeExecState_RemoveAvoidedRef

// @f4 0x1406d61a0  shared/ai/BGSProcedureFlee.cpp:703
namespace ns_BGSProcedureFleeExecState_SetRefFleeTo {
// A 32-bit object handle.  src: reasoned name
struct Handle {
    uint32_t value;
};


extern Handle BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(Handle* handle, TESObjectREFR* target);

// An object holding a handle at +0x5c.  src: reasoned name
struct BGSProcedureFleeExecState {
    char unknown000[0x5c];
    Handle hRefFleeTo;

    void BGSProcedureFleeExecState_SetRefFleeTo(TESObjectREFR* target);
};

// Stores the target's handle, or the null handle for a target with no low flag bits.
void BGSProcedureFleeExecState::BGSProcedureFleeExecState_SetRefFleeTo(TESObjectREFR* apRef)
{
    BGSProcedureFleeExecState* self = this;
    if (apRef && !(apRef->m_uiRefCount & 0x3ff)) {
        self->hRefFleeTo = BSUntypedPointerHandle_21_5_hNull;
    } else {
        Handle made;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&made, apRef);
        self->hRefFleeTo = made;
    }
}
}   // namespace ns_BGSProcedureFleeExecState_SetRefFleeTo

// @f4 0x1406d61f0  shared/ai/BGSProcedureFlee.cpp:695
namespace ns_BGSProcedureFleeExecState_SetTeleportDoor {
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;
extern "C" void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* out);

struct BGSProcedureFleeExecState {
    uint8_t unk00[0x58];
    uint32_t hTeleportDoor;
};

extern "C" void BGSProcedureFleeExecState_SetTeleportDoor(BGSProcedureFleeExecState* self, TESObjectREFR* apdoor)
{
    uint32_t value;
    if (apdoor != nullptr && (apdoor->m_uiRefCount & 0x3FF) == 0) {
        value = BSUntypedPointerHandle_21_5_hNull;
    } else {
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&value);
    }
    self->hTeleportDoor = value;
}
}   // namespace ns_BGSProcedureFleeExecState_SetTeleportDoor

// @f4 0x1406d6460  shared/ai/BGSProcedureFlee.cpp:804
namespace ns_BGSProcedureFleeExecState_EvaluateReferenceforTeleportDoor {
struct ReferenceQuery; // src: reasoned name, supplies both operands for the spatial check.
struct TargetFilter;   // src: reasoned name, supplies the restrictions on the target.

// src: reasoned layout of the reference-counted base.
struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCount;
};

// src: RTTI for the class name. The intervening reference fields are provisional.
class TESFileArray;
struct TESObjectREFR {
    bool IsDeleted() const { return (formFlags >> 5) & 1; }
    bool IsExcluded() const { return (formFlags >> 14) & 1; }
    bool IsInitiallyDisabled() const { return (formFlags >> 11) & 1; }

    void* formVtable;
    TESFileArray* formSource;
    uint32_t formFlags;
    uint32_t formID;
    uint64_t formMetadata;
    BSHandleRefObject handleRefObject;
    void* animationEventSink;
    void* animationGraphHolder;
    void* keywordInterface;
    void* actorValueInterface;
    uint64_t referenceState;
    void* baseObject;
    void* loadedData;
    void* extraData;
    void* extraDataLock;
    uint64_t transformState;
    uint64_t rotationXY;
    uint64_t rotationZAndPositionX;
    uint64_t positionYZ;
    uint64_t referenceScaleAndFlags;
    void* inventoryList;
    void* referenceLinks;
    void* referenceLock;
    uint64_t referenceMetadata;
    uint64_t cellState;
    uint64_t locationState;
    uint64_t streamingState;
    uint64_t attachmentState;
    TESObjectCELL* parentCell;
};

// src: reasoned name, determines when the alternate filter must be used.
struct REFR_LOCK {
    void* type;
    TargetFilter* pKey;
    uint8_t cFlags;
};

// src: reasoned name, position and associated reference used by the spatial query.
struct QueryPoint {
    float x;
    float y;
    float z;
    TESObjectREFR* reference;
};

// src: reasoned name for the spatial query operand. Its field names are provisional.

extern TESObjectREFR* pcombatActor_BGSProcedureFlee;
extern TESObjectREFR* spstaticTeleportDoor_BGSProcedureFlee;
extern TESObjectCELL* pJailMarker;
extern ReferenceQuery* BSTSingletonSDMBase_pinstanceS_Pathing;
extern const float real_43000000;
extern const float real_44480000;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

bool TESObjectREFR_GetInterior(TESObjectREFR* reference);
float TESObjectREFR_GetDistanceSqFromReference(TESObjectREFR* reference, TESObjectREFR* other, bool useBounds, bool ignoreHeight,
    bool allowUnloaded);
bool TESObjectREFR_IsAnOwner(TESObjectREFR* reference, TESObjectREFR* other, bool checkDirectly, bool ignoreDisabled);
NiAVObject* TESObjectREFR_GetTeleport(TESObjectREFR* reference);
REFR_LOCK* TESObjectREFR_GetLock(TESObjectREFR* reference);
bool Actor_HasObjects(TESObjectREFR* other, TargetFilter* filter, void* context, int evaluateAll, int index,
    int* result);
void Pathing_MakePathingLocation_Actor(ReferenceQuery* query, BSPathingLocation* location, TESObjectREFR* reference);
void DoorTeleportData_GetTeleportWorldLocation(NiAVObject* object, QueryPoint* point);
void Pathing_MakePathingLocation_BGSWorldLocation(ReferenceQuery* query, BSPathingLocation* location, const QueryPoint* point);
bool BSPathing_CanCreatePath(ReferenceQuery* query, const BSPathingLocation* from, const BSPathingLocation* to, void* context);
void BSPathingLocation_dtor(BSPathingLocation* location);

// src: reasoned name, retains the reference after the eligibility and spatial checks.
bool TrySetReferenceTarget(TESObjectREFR* reference, TESObjectREFR* aiFilterData)
{
    if (!reference || reference->IsDeleted() || reference->IsExcluded() || reference->IsInitiallyDisabled()) {
        return false;
    }

    int filterResult = 0;
    if (!aiFilterData) {
        return false;
    }
    if (reference->parentCell == pJailMarker || !TESObjectREFR_GetTeleport(reference)) {
        return false;
    }

    float radius = pcombatActor_BGSProcedureFlee && TESObjectREFR_GetInterior(pcombatActor_BGSProcedureFlee) ? real_43000000 : real_44480000;
    float targetDistanceSquared = TESObjectREFR_GetDistanceSqFromReference(reference, aiFilterData, false, false, true);
    float playerDistanceSquared = TESObjectREFR_GetDistanceSqFromReference(reference, pcombatActor_BGSProcedureFlee, false, false, true);
    if (!(playerDistanceSquared > radius * radius || playerDistanceSquared > targetDistanceSquared)) {
        return false;
    }

    REFR_LOCK* restrictions = TESObjectREFR_GetLock(reference);
    if (restrictions && (restrictions->cFlags & 1) && !TESObjectREFR_IsAnOwner(reference, aiFilterData, true, false)) {
        if (!restrictions->pKey || !Actor_HasObjects(aiFilterData, restrictions->pKey, 0, 1, 0, &filterResult)) {
            return false;
        }
    }

    BSPathingLocation actorLoc;
    Pathing_MakePathingLocation_Actor(BSTSingletonSDMBase_pinstanceS_Pathing, &actorLoc, aiFilterData);

    NiAVObject* object = TESObjectREFR_GetTeleport(reference);
    QueryPoint teleportWorldLoc = {NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z, 0};
    DoorTeleportData_GetTeleportWorldLocation(object, &teleportWorldLoc);

    BSPathingLocation doorLoc;
    Pathing_MakePathingLocation_BGSWorldLocation(BSTSingletonSDMBase_pinstanceS_Pathing, &doorLoc, &teleportWorldLoc);

    bool accepted;
    if (!BSPathing_CanCreatePath(BSTSingletonSDMBase_pinstanceS_Pathing, &actorLoc, &doorLoc, 0)) {
        accepted = false;
    } else {
        TESObjectREFR* previous = spstaticTeleportDoor_BGSProcedureFlee;
        if (previous != reference) {
            _InterlockedIncrement(&reference->handleRefObject.refCount);
            spstaticTeleportDoor_BGSProcedureFlee = reference;
            if (previous) {
                BSHandleRefObject* handle = &previous->handleRefObject;
                if ((_InterlockedDecrement(&handle->refCount) & 0x3ff) == 0) {
                    handle->DeleteThis();
                }
            }
        }
        accepted = true;
    }

    BSPathingLocation_dtor(&doorLoc);
    BSPathingLocation_dtor(&actorLoc);
    return accepted;
}
}   // namespace ns_BGSProcedureFleeExecState_EvaluateReferenceforTeleportDoor

// @f4 0x1406d66e0  shared/ai/BGSProcedureFlee.cpp:858
namespace ns_BGSProcedureFleeExecState_StartFleeDialogue {
struct Owner
{
    char pad[0x300];
    void* target;               // 0x300
};

struct Settings
{
    char pad[0xdfd];
    uint8_t flags;              // 0xdfd
};

struct BGSProcedureFleeExecState
{
    char pad0[0x38];
    float fDialogueTimer;                // 0x38
    char pad1[0x63 - 0x3c];
    uint8_t bQuiet;           // 0x63
    void StartFleeDialogue(Owner*** ref);
};

extern Settings* pPlayer_2;
extern float fCombatDialogueFleeMaxElapsedTime_uValue_str;
extern float fCombatDialogueFleeMinElapsedTime_uValue_str;

bool PlayerCharacter_IsImportantConversationRunning(Settings* s);
float CombatFormulas_GetRandomBetween(float a, float b);
void AIProcess_ProcessGreet_DIALOGUE_TYPE(void* target, void* owner, int a, int b, Settings* s, void* p, uint8_t c, uint8_t d, uint8_t e, uint8_t f);

void BGSProcedureFleeExecState::StartFleeDialogue(Owner*** arContext)
{
    Owner* owner = **arContext;
    void* target = owner->target;
    if (target && fDialogueTimer <= 0.0f)
    {
        if (!PlayerCharacter_IsImportantConversationRunning(pPlayer_2) && !(pPlayer_2->flags & 0x10))
        {
            fDialogueTimer = CombatFormulas_GetRandomBetween(fCombatDialogueFleeMinElapsedTime_uValue_str, fCombatDialogueFleeMaxElapsedTime_uValue_str);
            if (!bQuiet)
                AIProcess_ProcessGreet_DIALOGUE_TYPE(target, owner, DT_COMBAT, DST_COMBAT_FLEE, pPlayer_2, 0, 0, 0, 0, 0);
        }
    }
}
}   // namespace ns_BGSProcedureFleeExecState_StartFleeDialogue

// @f4 0x1406d7350  game/ai/AIProcess.h:1380
namespace ns_BGSProcedureFlee_lambda_b7c15fa6_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureFlee_lambda_b7c15fa6_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureFlee_lambda_b7c15fa6_operator_call

// @f4 0x1406d7380  game/ai/AIProcess.h:1395
namespace ns_BGSProcedureFlee_lambda_27db0b3f_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureFlee_lambda_27db0b3f_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureFlee_lambda_27db0b3f_operator_call

// @f4 0x1406d7580  shared/ai/BGSProcedureFlee.cpp:1059
namespace ns_BGSProcedureFlee_lambda_a3b4bc66_operator_call {
struct SmartPtr {
    void* ptr;
};

bool ResolveHandle(const unsigned int* handle, SmartPtr& out);

struct RefCountBase {
    void** vtable;
    uint32_t refCount;
};

template <int N>
struct VTablePad : VTablePad<N - 1> {
    virtual void pad(char (*)[N]) {}
};

template <>
struct VTablePad<0> {
    virtual void pad() {}
};

struct TESForm : VTablePad<191> {
    uint64_t SourceFiles_pArray;
    uint32_t flags;
    uint32_t iFormID;
    uint64_t field18;
    RefCountBase refBase;

    virtual bool ShouldRemove(bool arg);

    bool IsDisabled() const { return (flags >> 0xB) & 1; }
    bool IsDeleted() const { return (flags >> 0x5) & 1; }
};

struct FleeProcedure {
    uint64_t field00[12];
    uint16_t field60;
    uint8_t flag62;
};

struct FleeFleeLambda {
    FleeProcedure* procedure;

    int BGSProcedureFlee_lambda_a3b4bc66_operator_call(const unsigned int* arIter, bool& abRemove);
};

int FleeFleeLambda::BGSProcedureFlee_lambda_a3b4bc66_operator_call(const unsigned int* arIter, bool& abRemove)
{
    int remove = 0;
    SmartPtr spref;
    spref.ptr = nullptr;

    ResolveHandle(arIter, spref);
    TESForm* form = static_cast<TESForm*>(spref.ptr);
    if (!form || form->IsDisabled())
        remove = 1;
    else if ((procedure->flag62 != 0 && form->ShouldRemove(false)) || form->IsDeleted())
        remove = 1;
    abRemove = *reinterpret_cast<bool*>(&remove);

    if (form) {
        RefCountBase* ref = &form->refBase;
        long previous = _InterlockedExchangeAdd(reinterpret_cast<long*>(&ref->refCount), -1);
        uint32_t remaining = static_cast<uint32_t>(previous) - 1;
        if ((remaining & 0x3FF) == 0) {
            typedef void(__cdecl* DestructorFn)(RefCountBase*);
            DestructorFn destroy = reinterpret_cast<DestructorFn>(ref->vtable[1]);
            destroy(ref);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureFlee_lambda_a3b4bc66_operator_call

// @f4 0x1406d7640  shared/ai/BGSProcedureFlee.cpp:1199
namespace ns_UnitTestBGSProcedureFlee {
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
    extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureFleeParamTypes;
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
    const BSFixedString& k = BGSProcedureTyped_ProcedureTypeName_kProcedureFleeParamTypes;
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
}   // namespace ns_UnitTestBGSProcedureFlee

// @f4 0x1406d7700  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureFlee_lambda_9a41e848_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureFlee_lambda_9a41e848_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureFlee_lambda_9a41e848_operator_call

// @f4 0x1406d7780  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureFlee_lambda_b987c323_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureFlee_lambda_b987c323_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureFlee_lambda_b987c323_operator_call

// @f4 0x1406d7830  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureFlee_lambda_67462bc7_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureFlee_lambda_67462bc7_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcedureFlee_lambda_67462bc7_operator_call

// @f4 0x1406d7880  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureFlee_lambda_67462bc7_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x1406d7900  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureFlee_lambda_86939938_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProcedureFlee_lambda_86939938_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureFlee_lambda_86939938_operator_call

// @f4 0x1406d7920  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureFlee_lambda_86939938_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedureFlee_lambda_86939938_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureFlee_lambda_86939938_helper_func_cdecl

// @f4 0x1406d79b0  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureFlee_lambda_0aeaf383_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureFlee_lambda_0aeaf383_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureFlee_lambda_0aeaf383_operator_call

// @f4 0x1406d79f0  game/ai/AIProcess.h:1453
namespace ns_BGSProcedureFlee_lambda_a9fa575c_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSProcedureFlee_lambda_a9fa575c_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureFlee_lambda_a9fa575c_operator_call

// @f4 0x1406d7a30  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureFlee_lambda_93b267aa_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureFlee_lambda_93b267aa_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureFlee_lambda_93b267aa_operator_call

// @f4 0x1406d7a60  bssystem/BSTSmartPointer.h:224
namespace ns_BSTSmartPointer_operator_assign_BSPathingRequest_PathingRequest {
extern "C" long _InterlockedIncrement(long* value);
extern "C" long _InterlockedDecrement(long* value);

struct BSPathingRequest
{
    virtual void unknown000(int flag);
    long uiRefCount;
};

struct SharedPointer
{
    BSPathingRequest* object;
};

SharedPointer* BSTSmartPointer_operator_assign_BSPathingRequest_PathingRequest(SharedPointer* destination, SharedPointer* aRhs)
{
    BSPathingRequest* newObject = aRhs->object;
    BSPathingRequest* oldObject = destination->object;
    if (newObject)
        _InterlockedIncrement(&newObject->uiRefCount);
    destination->object = newObject;
    if (oldObject)
    {
        if (_InterlockedDecrement(&oldObject->uiRefCount) == 0)
            oldObject->unknown000(1);
    }
    return destination;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSPathingRequest_PathingRequest

// @f4 0x1406d7aa0  bssystem/BSTSmartPointer.h:224
namespace ns_BSTSmartPointer_operator_assign_BSPathingRequest_PathingRequestFlee {
struct BSPathingRequest
{
	virtual void* Dtor(unsigned int auiFlags);
	long uiRefCount;
};

BSPathingRequest** BSTSmartPointer_operator_assign_BSPathingRequest_PathingRequestFlee(BSPathingRequest** apThis, BSPathingRequest* const* aRhs)
{
	BSPathingRequest* pNew = *aRhs;
	BSPathingRequest* pOld = *apThis;
	if (pNew)
		_InterlockedIncrement(&pNew->uiRefCount);
	*apThis = pNew;
	if (pOld && !_InterlockedDecrement(&pOld->uiRefCount))
		pOld->Dtor(1);
	return apThis;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSPathingRequest_PathingRequestFlee

// @f4 0x1406d7ce0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_fd6042d7 {
extern "C" int BGSProcedureFlee_lambda_fd6042d7_operator_call(void* ctx, uint32_t* item, bool* removeFlag);

struct UInt32Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint32_t* Data() const { return static_cast<uint32_t*>(data); }

    uint32_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint32_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint32_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint32_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt32EndIter {
    uint32_t* ptr;
    UInt32EndIter(const UInt32Array* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt32EndIter() {}
};

// Iterates array items with a callback and erases items flagged for removal.
// src: reasoned name
void UInt32Array::ForEachRemovable(void* aFunctor, bool abRemoveFast) {
    bool bshouldDelete = false;
    uint32_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt32EndIter(this).ptr && result == 1) {
        bshouldDelete = false;
        result = BGSProcedureFlee_lambda_fd6042d7_operator_call(aFunctor, it, &bshouldDelete);
        if (bshouldDelete) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (abRemoveFast) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_fd6042d7

// @f4 0x1406d7e50  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSProcedureFlee {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_BGSProcedureFlee[];
extern const void* const AutoRegisterCreator_vftable_BGSProcedureFlee[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_IProcedure();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_BGSProcedureFlee(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_BGSProcedureFlee(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_BGSProcedureFlee;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(BSTSingletonImplicit_QInstance_IProcedure()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_BGSProcedureFlee;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureFlee

// @f4 0x1406d7ea0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGSProcedureFlee {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_BGSProcedureFlee;

FactoryBase* BSTSingletonImplicit_QInstance_IProcedure(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSProcedureFlee(AutoRegisterFactory* object, void* aIdentifier) {
    object->vtable = &AutoRegisterFactory_vftable_BGSProcedureFlee;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_IProcedure(object);
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(&base->field_08, aIdentifier, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedureFlee

// @f4 0x1406d7ef0
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureFleeParamTypes_ctor {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureFleeParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureFleeParamTypes[];  // src: RTTI (the template argument)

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

template BGSProcedureTyped<BGSProcedureBase, kProcedureFleeParamTypes>::BGSProcedureTyped();
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureFleeParamTypes_ctor

// @f4 0x1406d7fa0  shared/ai/BGSProcedureFlee.h:54
namespace ns_BGSProcedureFlee_ctor {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureFlee)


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
class BGSProcedureFlee : public BGSProcedureBase
{
public:
    BGSProcedureFlee();
};

BGSProcedureFlee::BGSProcedureFlee()
{
}
}   // namespace ns_BGSProcedureFlee_ctor

// @f4 0x1406d80d0  gamebryo/corelibs/nimain/nismartpointer.h:143
namespace ns_NiPointer_BSPathingAvoidNodeArray_operator_assign_BGSProcedureFlee {
extern "C" void BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(void* self);

struct RefCounted {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    volatile long refCount;
};

extern "C" RefCounted** NiPointer_BSPathingAvoidNodeArray_operator_assign_BGSProcedureFlee(RefCounted** self, RefCounted** arPtr)
{
    RefCounted* incoming = *arPtr;
    RefCounted* current = *self;
    if (current != incoming) {
        if (incoming != nullptr) {
            _InterlockedIncrement(&incoming->refCount);
        }
        *self = incoming;
        if (current != nullptr) {
            BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(current);
        }
    }
    return self;
}
}   // namespace ns_NiPointer_BSPathingAvoidNodeArray_operator_assign_BGSProcedureFlee

// @f4 0x1406d8120
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureFlee {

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
//   AutoRegisterCreator<BGSProcedureFlee, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureFlee_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureFlee

// @f4 0x1406d8170
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureFlee {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureFlee(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureFlee

// @f4 0x1406d81c0
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureFleeParamTypes {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_dtor_kProcedureFleeParamTypes(void* apArg1, int apArg2)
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
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureFleeParamTypes

// @f4 0x1406d8220
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureFleeExecState {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSProcedureFleeExecState(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureFleeExecState

// @f4 0x1406d8270
namespace ns_BSTArrayRefCounted_scalar_deleting_dtor_BSPathingAvoidNode {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(Object*);
void* BSTArrayHeapAllocator_dtor(Object*);

Object* BSTArrayRefCounted_scalar_deleting_dtor_BSPathingAvoidNode(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(apArg1);
        apArg1->m10 = 0;
        if (apArg1->m0 != 0)
        {
            BSTArrayHeapAllocator_Deallocate(apArg1);
            apArg1->m10 = 0;
        }
    }
    BSTArrayBase_dtor(&apArg1->m10);
    BSTArrayHeapAllocator_dtor(apArg1);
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
}   // namespace ns_BSTArrayRefCounted_scalar_deleting_dtor_BSPathingAvoidNode

// @f4 0x1406d8300
namespace ns_BSTDerivedCreator_BGSProcedureFlee_IProcedure_scalar_deleting_dtor {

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
//   BSTDerivedCreator<BGSProcedureFlee, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureFlee_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_BGSProcedureFlee_IProcedure_scalar_deleting_dtor

// @f4 0x1406d8350
namespace ns_BGSProcedureFlee_scalar_deleting_dtor {
extern const unsigned char BGSProcedureFlee_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern void BGSProcedureBase_dtor(void* p);
extern void MemoryManager_Deallocate(void* mgr, void* p, bool release);
extern void MemoryManager_UpdateInitState(void* mgr, unsigned* state);

// BGSProcedureFlee: only the vtable pointer is needed here. // src: PDB 1.10.155
struct BGSProcedureFlee {
    const void* vftable;
};

// Scalar deleting destructor for BGSProcedureFlee. // src: PDB 1.10.155
BGSProcedureFlee* BGSProcedureFlee_scalar_deleting_dtor(BGSProcedureFlee* self, int flags)
{
    self->vftable = BGSProcedureFlee_vftable;
    BGSProcedureBase_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BGSProcedureFlee_scalar_deleting_dtor

// @f4 0x1406d83b0
namespace ns_BGSProcedureFleeExecState_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureFleeExecState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureFleeExecState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSProcedureFleeExecState_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSProcedureFleeExecState_scalar_deleting_dtor

// @f4 0x1406d84d0  bsmain/bstarrayptr.h:95
namespace ns_BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount {
struct BSPathingAvoidNode;

extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

extern "C" void MemoryManager_UpdateInitState(void* pool, uint32_t* initState);
extern "C" void MemoryManager_Deallocate(void* pool, void* block, int flags);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* array);
extern "C" void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* allocator);

struct BSTArrayRefCounted {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
    uint8_t pad18[4];
    uint32_t m_uiRefCount;
};

// src: PC_PDB_2019 0x1406d84d0
void BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(BSTArrayRefCounted* obj)
{
    if (_InterlockedDecrement((long*)&obj->m_uiRefCount) == 0) {
        if (obj) {
            if (*(void**)obj) {
                BSTArrayHeapAllocator_Deallocate(&obj->allocator);
                obj->count.size = 0;
            }
            if (*(void**)obj) {
                BSTArrayHeapAllocator_Deallocate(&obj->allocator);
                obj->count.size = 0;
            }
            BSTArrayBase_dtor(&obj->count);
            BSTArrayHeapAllocator_dtor(&obj->allocator);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, 0);
        }
    }
}
}   // namespace ns_BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount

// @f4 0x1406d8560  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSProcedureFlee_IProcedure_Destroy(void*, IProcedure* product)
{
    delete product;
}
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406d8580  shared/ai/BGSProcedureFlee.h:100
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint8_t unk60;
};

unsigned int BGSProcedureFleeExecState_GetFleeSucceeded(UnkObject* self) {
    return self->unk60;
}

// @f4 0x1406d8590  bspathfinding/IMovementState.h:81
struct vc0 {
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
};


void IMovementState_GetMovementRadius(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s11();
    return;
}

// @f4 0x1406d85a0  shared/ai/BGSProcedure.h:354
namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureFleeParamTypes {
extern const BGSProcedureParamInfo kProcedureFleeParamTypes_2[];

uint8_t BGSProcedureTyped_GetParamRequired_kProcedureFleeParamTypes(const void*, uint32_t iparamIndex)
{
    return kProcedureFleeParamTypes_2[iparamIndex].type;
}
}   // namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureFleeParamTypes

// @f4 0x1406d85c0  bsmain/bstarrayptr.h:85
// Atomically bumps the reference count at +0x18 of the object.
// src: reasoned name

class RefCountedObject
{
public:
    void AddRef();

    char pad00[0x18];
    long m_refCount;   // +0x18
};

void RefCountedObject::AddRef()
{
    _InterlockedIncrement(&m_refCount);
}

// @f4 0x1406d85d0  bspathfinding/IMovementQueryPathFollowing.h:50
// src: reasoned name

extern unsigned char IMovementQueryPathFollowing_TypeString[];

void* IMovementQueryPathFollowing_QClassType()
{
    return IMovementQueryPathFollowing_TypeString;
}

// @f4 0x1406d85e0  shared/ai/BGSProcedure.h:342
namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureFleeParamTypes {
extern const BGSProcedureParamInfo kProcedureFleeParamTypes_2[];

const char* BGSProcedureTyped_QExpectedParamName_kProcedureFleeParamTypes(const void*, uint32_t iparamIndex)
{
    return kProcedureFleeParamTypes_2[iparamIndex].name;
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureFleeParamTypes

// @f4 0x1406d8600  shared/ai/BGSProcedure.h:336
extern "C" {
    extern void* kProcedureFleeParamTypes_0_pTypeCheck[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType_kProcedureFleeParamTypes(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return kProcedureFleeParamTypes_0_pTypeCheck[index];
}

// @f4 0x1406d8620  shared/ai/BGSProcedure.h:348
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureFleeParamTypes {
// BGSProcedureTyped_QExpectedParamTypeName_kProcedureFleeParamTypes: calls virtual function 1 of the object in entry a_index of the table kProcedureFleeParamTypes_0_pTypeCheck.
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

extern Entry kProcedureFleeParamTypes_0_pTypeCheck[];

struct Object {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_kProcedureFleeParamTypes(uint32_t a_index);
};

void Object::BGSProcedureTyped_QExpectedParamTypeName_kProcedureFleeParamTypes(uint32_t iparamIndex)
{
    kProcedureFleeParamTypes_0_pTypeCheck[iparamIndex].object->GetTypeName();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureFleeParamTypes

// @f4 0x1406d8640  shared/ai/BGSProcedureFlee.h:107
namespace ns_BGSProcedureFleeExecState_QRefFleeTo {
struct ObjectHandle
{
    uint32_t value;
};

class IAIWorldLocation;
class BGSProcedureTravelExecState;
struct BGSProcedureFleeExecState
{
    void* dispatch;
    IAIWorldLocation* pLocation;
    BGSProcedureTravelExecState* pTravelExecState;
    uint64_t spRequest;
    uint64_t stateAt20;
    uint64_t stateAt28;
    uint64_t stateAt30;
    uint64_t stateAt38;
    uint64_t AvoidRefsA_pBuffer;
    uint64_t stateAt48;
    uint64_t stateAt50;
    uint32_t hTeleportDoor;
    ObjectHandle hRefFleeTo;

    ObjectHandle* BGSProcedureFleeExecState_QRefFleeTo(ObjectHandle* result) const;
};

ObjectHandle* BGSProcedureFleeExecState::BGSProcedureFleeExecState_QRefFleeTo(ObjectHandle* result) const
{
    *result = hRefFleeTo;
    return result;
}
}   // namespace ns_BGSProcedureFleeExecState_QRefFleeTo

// @f4 0x1406d8650  shared/ai/BGSProcedureFlee.h:108
namespace ns_BGSProcedureFleeExecState_QTeleportDoor {
// BGSProcedureFleeExecState_QTeleportDoor: returns the 32-bit handle at +0x58 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct BGSProcedureFleeExecState {
    uint64_t unk00;  // 00
    uint64_t pLocation;  // 08
    uint64_t pTravelExecState;  // 10
    uint64_t spRequest;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t AvoidRefsA_pBuffer;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint32_t hTeleportDoor;  // 58

    Handle BGSProcedureFleeExecState_QTeleportDoor();
};

Handle BGSProcedureFleeExecState::BGSProcedureFleeExecState_QTeleportDoor()
{
    return Handle(hTeleportDoor);
}
}   // namespace ns_BGSProcedureFleeExecState_QTeleportDoor

// @f4 0x1406d8660  shared/ai/BGSProcedure.h:313
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureFleeParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureFleeParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureFleeParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureFleeParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureFleeParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureFleeParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureFleeParamTypes_QType

// @f4 0x1406d8670  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_QType {
class BSFixedString;
extern BSFixedString BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_TypeName;

class BGSProcedureFleeExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureFleeExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureFleeExecState, IProcedureTreeExecState>::QType() const
{
    return BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_QType

// @f4 0x1406d8680  shared/ai/BGSProcedure.h:314
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureFleeParamTypes_QTypeS {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureFleeParamTypes[];

void* BGSProcedureTyped_BGSProcedureBase_kProcedureFleeParamTypes_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureFleeParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureFleeParamTypes_QTypeS

// @f4 0x1406d8690  bssystem/BSTSmartPointer.h:428
struct PathingRequestFlee
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long uiRefCount;
};

void BSTSmartPointerIntrusiveRefCount_PathingRequestFlee_Release(PathingRequestFlee* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0)
		apObject->Dtor(1);
}

// @f4 0x1406d86b0  gamebryo/corelibs/nimain/nismartpointer.h:82
namespace ns_NiPointer_BSPathingAvoidNodeArray_Release {
void BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(void* object);

// Reasoned: hands the object on when there is one (the owner is not used).
struct NiPointer_BSPathingAvoidNodeArray_Release_Owner
{
    void NiPointer_BSPathingAvoidNodeArray_Release(void* object);
};

void NiPointer_BSPathingAvoidNodeArray_Release_Owner::NiPointer_BSPathingAvoidNodeArray_Release(void* apObject)
{
    if (apObject)
        BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(apObject);
}
}   // namespace ns_NiPointer_BSPathingAvoidNodeArray_Release

// @f4 0x1406d86c0  bspathfinding/BSPathingRequest.h:185
namespace ns_BSPathingRequest_SetAvoidNodeArray {
struct BSPathingAvoidNodeArray {
    uint8_t unk00[0x18];
    long m_uiRefCount;
};

struct BSPathingRequest {
    uint8_t unk00[0x98];
    BSPathingAvoidNodeArray* Restrictions_spAvoidNodeArray;
};

extern "C" void BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(BSPathingAvoidNodeArray* self);

extern "C" void BSPathingRequest_SetAvoidNodeArray(BSPathingRequest* self, BSPathingAvoidNodeArray** aspAvoidNodeArray)
{
    BSPathingAvoidNodeArray* incoming = *aspAvoidNodeArray;
    BSPathingAvoidNodeArray* old = self->Restrictions_spAvoidNodeArray;

    if (old != incoming) {
        if (incoming != nullptr) {
            _InterlockedIncrement(&incoming->m_uiRefCount);
        }
        self->Restrictions_spAvoidNodeArray = incoming;
        if (old != nullptr) {
            BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(old);
        }
    }
}
}   // namespace ns_BSPathingRequest_SetAvoidNodeArray

// @f4 0x1406d86f0  bspathfinding/BSPathingRequest.h:210
extern "C" void BSPathingRequest_SetCantOpenDoors(void* self, uint8_t r8)
{
    struct TargetStruct {
        uint8_t unk00[0xd8];
        uint32_t flags;
    };

    TargetStruct* target = (TargetStruct*)self;
    uint32_t mask_bits = (r8 != 0) ? 8 : 12;

    target->flags &= 0xFFFFFFF3;
    target->flags |= mask_bits;
}

// @f4 0x1406d8710  shared/ai/BGSProcedureFlee.h:101
// An object with a byte field at 0x60; the words below it are not read here.
struct ByteSetter
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint8_t value;   // 0x60
};

// Stores a byte into the object's field at 0x60.
void BGSProcedureFleeExecState_SetFleeSucceeded(ByteSetter* target, uint8_t value)
{
    target->value = value;
}

// @f4 0x1406d8720  bspathfinding/BSPathingGoal.h:130
// stand-in: only the flag byte at 0x3A is known; the fields before it are placeholders at their offsets
class UnknownFlagsOwner {
public:
    void BSPathingGoal_SetLocationUnused();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint16_t unk38;
    uint8_t flags3A;
};

// sets bit 1 of the flag byte at 0x3A
void UnknownFlagsOwner::BSPathingGoal_SetLocationUnused()
{
    flags3A |= 2;
}

// @f4 0x1406d8730  shared/pathfinding/searches/PathingRequestFlee.h:63
void PathingRequestFlee_SetMinFleeDistance(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x140) = value;
}

// @f4 0x1406d8740  bspathfinding/BSPathingRequest.h:135
namespace ns_BSPathingRequest_SetNoDestination {
struct BSPathingRequest
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 Start_Location_pNavMesh;
    unsigned __int64 Start_Location_pNavMeshes;
    unsigned __int64 Start_Location_spCell;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 Goal_Location_pNavMesh;
    unsigned __int64 Goal_Location_pNavMeshes;
    unsigned __int64 Goal_Location_spCell;
    unsigned short Goal_Location_usTriangle;
    unsigned char Goal_Location_uiFlags;
    void SetNoDestination();
};
void BSPathingRequest::SetNoDestination()
{
    Goal_Location_uiFlags |= 0x2u;
}
}   // namespace ns_BSPathingRequest_SetNoDestination

// @f4 0x1406d8750  bspathfinding/BSPathingLocation.h:129
// Sets bit 0x2 of a byte located at offset 0x2a in the object passed in rcx.
void BSPathingLocation_SetUnused(uint8_t* arg)
{
    arg[0x2a] |= 2;
}

// @f4 0x142a5a350  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFlee {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFlee();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFlee() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFlee);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFlee

// @f4 0x142a5a380  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureFlee(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a5a390  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFlee {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFlee;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFlee(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFlee);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFlee

// @f4 0x142a5a3a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureFlee {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureFlee;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureFlee(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureFlee);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureFlee

// @f4 0x142a5a3b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFlee {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFlee;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFlee(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFlee);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFlee

// @f4 0x142a5a3c0  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFlee;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFlee(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFlee);
}

// @f4 0x142a5a3d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureFlee {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureFlee;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureFlee(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureFlee);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureFlee

// @f4 0x142a5a3e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFlee {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFlee;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFlee(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFlee);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFlee

// @f4 0x142a5a3f0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFlee {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFlee();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFlee()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFlee);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFlee

// @f4 0x142a5a410  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureFleeParamTypes_BGSProcedureFlee {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureFleeParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFleeParamTypes_BGSProcedureFlee();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureFleeParamTypes_BGSProcedureFlee()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureFleeParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFleeParamTypes_BGSProcedureFlee);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureFleeParamTypes_BGSProcedureFlee

// @f4 0x142a5a430  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureFlee {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureFlee();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureFlee()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureFlee);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureFlee

// @f4 0x142a5a450  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFlee {
extern unsigned char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFlee();

void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFlee()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFlee);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFlee

// @f4 0x142a5a470  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_TypeName {
extern unsigned char BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_TypeName();

void init_BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_TypeName()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_TypeName);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_TypeName

// @f4 0x142a5a490  shared/ai/BGSTypedItem.h:57
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTravelExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureFlee();

void init_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureFlee()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTravelExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureFlee);
}

// @f4 0x142a5a4b0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFlee {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeProcedure[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFlee();

void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFlee()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFlee);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFlee

// @f4 0x142a5a4d0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFlee {
extern unsigned char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFlee();

void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFlee()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFlee);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFlee

// @f4 0x142a5a4f0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFlee {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFlee();

void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFlee()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFlee);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFlee

// @f4 0x142a5a510  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFlee {
extern unsigned char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFlee();

void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFlee()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFlee);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFlee

// @f4 0x142a5a530  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFlee {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFlee();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFlee()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFlee);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFlee

// @f4 0x142a5a550  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFlee {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFlee();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFlee()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFlee);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFlee

// @f4 0x142a5a570  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFlee {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFlee();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFlee()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFlee);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFlee

// @f4 0x142a5a590  shared/ai/BGSTypedItem.h:57
extern unsigned char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFlee();

void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFlee()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFlee);
}

// @f4 0x142a5a5b0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFlee {
struct StaticObject;
extern StaticObject BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;

void BSFixedString_ctor(StaticObject* object); // its constructor
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFlee();                                // its exit-time destructor
int  atexit_atonexit(void (*function)());              // atexit

// Start-up initialiser: constructs a static object and registers its destructor to run at exit.
void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFlee()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFlee);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFlee

// @f4 0x142a5a5d0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSProcedureFlee {
extern float DEG_1_BGSProcedureFlee;
extern float real_41700000;
extern float DEG_15_BGSProcedureFlee;

void init_DEG_15_BGSProcedureFlee()
{
	DEG_15_BGSProcedureFlee = real_41700000 * DEG_1_BGSProcedureFlee;
}
}   // namespace ns_init_DEG_15_BGSProcedureFlee

// @f4 0x142a5a5f0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSProcedureFlee {
extern float DEG_TO_RAD_BGSProcedureFlee;
extern float DEG_1_BGSProcedureFlee;

void init_DEG_1_BGSProcedureFlee()
{
    DEG_1_BGSProcedureFlee = DEG_TO_RAD_BGSProcedureFlee;
}
}   // namespace ns_init_DEG_1_BGSProcedureFlee

// @f4 0x142a5a610  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSProcedureFlee[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureFlee()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedureFlee, 0);
}

// @f4 0x142a5a620  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureFlee {
extern float fHk2BSScaleSC_BGSProcedureFlee;
extern float fBS2HkScaleSC_BGSProcedureFlee;

float init_bhkConvert_fBS2HkScaleSC_BGSProcedureFlee()
{
    fBS2HkScaleSC_BGSProcedureFlee = 1.0f / fHk2BSScaleSC_BGSProcedureFlee;
    return 1.0f / fHk2BSScaleSC_BGSProcedureFlee;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureFlee

// @f4 0x142a5a640  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureFlee {
extern float DEG_15_BGSProcedureFlee;
extern float fMaxAngleToConsiderForwardC_BGSProcedureFlee;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureFlee()
{
    fMaxAngleToConsiderForwardC_BGSProcedureFlee = DEG_15_BGSProcedureFlee;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureFlee

// @f4 0x142a5a660  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureFlee {
extern float DEG_15_BGSProcedureFlee;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureFlee;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureFlee()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureFlee = DEG_15_BGSProcedureFlee;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureFlee

// @f4 0x142a5a680  bspathfinding/MovementDefines.h:205
extern float DEG_1_BGSProcedureFlee;
extern float fSmallAngleS_BGSProcedureFlee;

void init_Movement_Constants_fSmallAngleS_BGSProcedureFlee()
{
    fSmallAngleS_BGSProcedureFlee = DEG_1_BGSProcedureFlee;
}

// @f4 0x142a5a6a0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureFlee {
extern float DEG_1_BGSProcedureFlee;
extern float fSmallAngleSpeedS_BGSProcedureFlee;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureFlee()
{
    fSmallAngleSpeedS_BGSProcedureFlee = DEG_1_BGSProcedureFlee;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureFlee

// @f4 0x142a5a6c0  shared/ai/BGSProcedureFlee.cpp:89
namespace ns_init_kProcedureFleeParamTypes {
class BGSPackageDataBool;
class BGSPackageDataFloat;
class BGSPackageDataObjectList;
class BGSPackageDataLocation;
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
extern PackageParameter kProcedureFleeParamTypes_2[];

typedef BGSPackageDataTypeCheck<IAITarget, BGSPackageDataObjectList> TargetListCheck;
extern TargetListCheck BGSPackageDataTypeCheck_Instance_IAITarget;
extern unsigned BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataObjectList;
extern void atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataObjectList();

typedef BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataLocation> LocationCheck;
extern LocationCheck BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
extern unsigned BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation;
extern void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation();

typedef BGSPackageDataTypeCheck<BGSPackageDataFloat, BGSPackageDataFloat> FloatTypeCheck;
extern FloatTypeCheck BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
extern unsigned BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat;
extern void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat();

typedef BGSPackageDataTypeCheck<BGSPackageDataBool, BGSPackageDataBool> BoolTypeCheck;
extern BoolTypeCheck BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
extern unsigned BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool;
extern void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool();


template<class Checker>
inline Checker* getPackageChecker(Checker& instance, unsigned& initialized, void (*cleanup)())
{
    if (!(initialized & 1)) {
        initialized |= 1;
        new (&instance) Checker;
        atexit_atonexit(cleanup);
    }
    return &instance;
}

void init_kProcedureFleeParamTypes()
{
    kProcedureFleeParamTypes_2[0].checker = getPackageChecker(BGSPackageDataTypeCheck_Instance_IAITarget, BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataObjectList, atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataObjectList);
    kProcedureFleeParamTypes_2[0].required = false;
    kProcedureFleeParamTypes_2[1].name = "FleeTo";
    kProcedureFleeParamTypes_2[1].checker = getPackageChecker(BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation, BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation, atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation);
    kProcedureFleeParamTypes_2[1].required = false;
    kProcedureFleeParamTypes_2[2].name = "UseDynamicGoalInstead";
    kProcedureFleeParamTypes_2[2].checker = getPackageChecker(BGSPackageDataTypeCheck_Instance_BGSPackageDataBool, BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool, atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    kProcedureFleeParamTypes_2[2].required = true;
    kProcedureFleeParamTypes_2[3].name = "GoalRadius";
    kProcedureFleeParamTypes_2[3].checker = getPackageChecker(BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat, BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat, atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    kProcedureFleeParamTypes_2[3].required = true;
    kProcedureFleeParamTypes_2[4].name = "AvoidNodeRadius";
    kProcedureFleeParamTypes_2[4].checker = getPackageChecker(BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat, BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat, atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    kProcedureFleeParamTypes_2[4].required = true;
    kProcedureFleeParamTypes_2[5].name = "FleeDist";
    kProcedureFleeParamTypes_2[5].checker = getPackageChecker(BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat, BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat, atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    kProcedureFleeParamTypes_2[5].required = true;
    kProcedureFleeParamTypes_2[6].name = "RideHorseIfPossible";
    kProcedureFleeParamTypes_2[6].checker = getPackageChecker(BGSPackageDataTypeCheck_Instance_BGSPackageDataBool, BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool, atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    kProcedureFleeParamTypes_2[6].required = false;
    kProcedureFleeParamTypes_2[7].name = "ForgetDeadThreats";
    kProcedureFleeParamTypes_2[7].checker = getPackageChecker(BGSPackageDataTypeCheck_Instance_BGSPackageDataBool, BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool, atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    kProcedureFleeParamTypes_2[7].required = false;
    kProcedureFleeParamTypes_2[8].name = "Quiet";
    kProcedureFleeParamTypes_2[8].checker = getPackageChecker(BGSPackageDataTypeCheck_Instance_BGSPackageDataBool, BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool, atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    kProcedureFleeParamTypes_2[8].required = false;
    kProcedureFleeParamTypes_2[9].name = "CountsAsIsFleeing";
    kProcedureFleeParamTypes_2[9].checker = getPackageChecker(BGSPackageDataTypeCheck_Instance_BGSPackageDataBool, BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool, atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    kProcedureFleeParamTypes_2[9].required = false;
    kProcedureFleeParamTypes_2[10].name = "FaceFleeTarget";
    kProcedureFleeParamTypes_2[10].checker = getPackageChecker(BGSPackageDataTypeCheck_Instance_BGSPackageDataBool, BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool, atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    kProcedureFleeParamTypes_2[10].required = false;
}
}   // namespace ns_init_kProcedureFleeParamTypes

// @f4 0x142a5aa00  shared/ai/BGSProcedureFlee.cpp:120
namespace ns_init_spstaticTeleportDoor_BGSProcedureFlee {
extern uint8_t atexit_spstaticTeleportDoor_BGSProcedureFlee;
void* atexit_atonexit(void*);

void* init_spstaticTeleportDoor_BGSProcedureFlee(void) {
    return atexit_atonexit(&atexit_spstaticTeleportDoor_BGSProcedureFlee);
}
}   // namespace ns_init_spstaticTeleportDoor_BGSProcedureFlee

// @f4 0x142a5aa10  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureFlee {
extern float fBS2HkScaleSC_BGSProcedureFlee;
extern float vBS2HkScaleSC_BGSProcedureFlee;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcedureFlee;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcedureFlee;

void init_bhkConvert_vBS2HkScaleSC_BGSProcedureFlee()
{
	vBS2HkScaleSC_BGSProcedureFlee = fBS2HkScaleSC_BGSProcedureFlee;
	vBS2HkScaleSC_m128_f32_1_BGSProcedureFlee = fBS2HkScaleSC_BGSProcedureFlee;
	vBS2HkScaleSC_m128_f32_2_BGSProcedureFlee = fBS2HkScaleSC_BGSProcedureFlee;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureFlee

// @f4 0x142a5aa40  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureFlee {
extern float fHk2BSScaleSC_BGSProcedureFlee;
extern float vHk2BSScaleSC_BGSProcedureFlee;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcedureFlee;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcedureFlee;

void init_bhkConvert_vHk2BSScaleSC_BGSProcedureFlee()
{
	vHk2BSScaleSC_BGSProcedureFlee = fHk2BSScaleSC_BGSProcedureFlee;
	vHk2BSScaleSC_m128_f32_1_BGSProcedureFlee = fHk2BSScaleSC_BGSProcedureFlee;
	vHk2BSScaleSC_m128_f32_2_BGSProcedureFlee = fHk2BSScaleSC_BGSProcedureFlee;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureFlee

// @f4 0x142bb9db0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFlee {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFlee

// @f4 0x142bb9e10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFlee {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFlee()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFlee

// @f4 0x142bb9e20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureFlee {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureFlee()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureFlee

// @f4 0x142bb9e30
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFlee()
{
}

// @f4 0x142bb9e40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFlee {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFlee()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFlee

// @f4 0x142bb9e50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureFlee {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureFlee()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureFlee

// @f4 0x142bb9e60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFlee {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFlee()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFlee

// @f4 0x142bb9e70
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFlee {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFlee() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFlee

// @f4 0x142bb9e80
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFleeParamTypes_BGSProcedureFlee {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureFleeParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFleeParamTypes_BGSProcedureFlee() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureFleeParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFleeParamTypes_BGSProcedureFlee

// @f4 0x142bb9e90
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureFlee {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureFlee() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureFlee

// @f4 0x142bb9ea0
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFlee {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFlee() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFlee

// @f4 0x142bb9eb0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_TypeName() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_TypeName); }

// @f4 0x142bb9ec0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureFlee {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTravelExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureFlee() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTravelExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureFlee

// @f4 0x142bb9ed0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFlee {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFlee() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFlee

// @f4 0x142bb9ee0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFlee {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFlee() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFlee

// @f4 0x142bb9ef0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFlee {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFlee() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFlee

// @f4 0x142bb9f00
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFlee {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFlee() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFlee

// @f4 0x142bb9f10
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFlee {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFlee() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFlee

// @f4 0x142bb9f20
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFlee {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFlee() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFlee

// @f4 0x142bb9f30
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFlee() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }

// @f4 0x142bb9f40
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFlee {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFlee() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFlee

// @f4 0x142bb9f50
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFlee {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFlee() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFlee

// @f4 0x142bb9f60
namespace ns_atexit_BGSProcedureFlee_InitSDM_autoRegBGSProcedureFlee {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedureFlee;

void atexit_BGSProcedureFlee_InitSDM_autoRegBGSProcedureFlee()
{
    autoRegBGSProcedureFlee = &IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_atexit_BGSProcedureFlee_InitSDM_autoRegBGSProcedureFlee

// @f4 0x142bb9f70
namespace ns_atexit_spstaticTeleportDoor_BGSProcedureFlee {
// The form part of a game object, in front of its reference count.
class FormPart
{
public:
    virtual ~FormPart();

    uint64_t unk08, unk10, unk18;
};

class ReferenceObject : public FormPart, public BSHandleRefObject
{
};
extern NiPointer<ReferenceObject> spstaticTeleportDoor_BGSProcedureFlee;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void atexit_spstaticTeleportDoor_BGSProcedureFlee()
{
    spstaticTeleportDoor_BGSProcedureFlee.~NiPointer<ReferenceObject>();
}
}   // namespace ns_atexit_spstaticTeleportDoor_BGSProcedureFlee
