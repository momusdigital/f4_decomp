// Functions of shared/ai/BGSProcedureTravel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "shared/BSTDerivedCreator.h"
#include "shared/EntryManager.h"
#include "shared/Form.h"
#include "shared/IPackageData.h"
#include "shared/IProcedure.h"
#include "shared/IProcedureTreeExecState.h"
#include "shared/ManagedObject.h"
#include "shared/MatchContext.h"
#include "shared/OwnerStandIn.h"
#include "shared/PointerList.h"
#include "shared/PolymorphicObject.h"
#include "BSFixedString.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "shared/BGSPackageDataList.h"
#include "shared/BSPathingRequest.h"
#include "shared/RefCounted.h"
#include "TESForm.h"
#include "shared/IBSTCreator.h"
#include "AITimeStamp.h"
#include "shared/BGSProcedureParamInfo.h"
#include "types/BGSProcessParams.h"
#include "types/IAITarget.h"
#include "types/IVisitProcedures.h"
#include "types/CustomActorPackageData.h"
#include "types/IPackageDataAIWorldLocationHandle.h"
#include "AIProcess.h"
#include "ActorPackage.h"
#include "enums/BSContainer.h"

// @f4 0x140702040  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSProcedureTravel_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x140702060  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSProcedureTravel_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSProcedureTravel_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x1407020a0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSProcedureTravel_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1407020b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureTravel_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureTravel_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureTravel_lambda_3917b636_operator_call

// @f4 0x140702100  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureTravel_lambda_4b841932_operator_call {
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
bool BGSProcedureTravel_lambda_4b841932_operator_call(void* unused, Record** aHandle)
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
}   // namespace ns_BGSProcedureTravel_lambda_4b841932_operator_call

// @f4 0x140702150  shared/ai/BGSProcedureTravel.cpp:88
namespace ns_BGSProcedureTravel_GetNumParamsExpected {
// src: RTTI .?AVBGSProcedureTravel@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureTravel {
public:
    virtual uint32_t GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureTravel_GetContinueWhenDone();  // vtable slot 23
};

// Returns the constant 8 for this class.
uint32_t BGSProcedureTravel::GetNumParamsExpected()
{
    return 8;
}
}   // namespace ns_BGSProcedureTravel_GetNumParamsExpected

// @f4 0x140702160  shared/ai/BGSProcedureTravel.cpp:218
namespace ns_BGSProcedureTravel_Process {
class TESQuest;
class TESFile;
class TESWorldSpace;
class BGSWorldLocation;
class BGSVisitProceduresInitActorLocation;
class IPackageDataAIWorldLocationHandle;

class IAIWorldLocation
{
public:
    // Unidentified virtuals preceding IsValid.
    virtual ~IAIWorldLocation();
    virtual IAIWorldLocation* Clone() const;
    virtual void RecycleChildren() const;
    virtual void UnknownVirtual18();
    virtual float GetRefDistanceSqFrom(TESObjectREFR*) const;
    virtual bool IsRefAt(TESObjectREFR*) const;
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual TESWorldSpace* GetWorldSpace() const;
    virtual float GetOuterBoundRadius() const;
    virtual void UnknownVirtual58();
    virtual bool IsMobile() const;
    virtual bool GetPathingShouldOrientAtEnd() const;
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual bool GetWorldLocation(BGSWorldLocation&) const;
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual bool IsValid() const;
};

class BGSPackageDataBool : public IPackageData
{
public:
    bool GetValue() const { return (uiFlags & 2) != 0; }
    uintptr_t uiFlags; // name inferred
};

class BGSProcessParams
{
public:
    Actor* pActor;
    TESQuest* pQuest;
    BGSPackageDataList* pDataList;

    BGSPackageDataList* GetDataList() const { return pDataList; }
};

class BGSProcessContext
{
public:
    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;

};

class BGSProcedureTravelExecState : public IProcedureTreeExecState
{
public:
    const IAIWorldLocation* pLocation; // name inferred
    IPackageDataAIWorldLocationHandle* pLocationHandle; // name inferred
    BSPathingRequest* pPathRequest; // pointee inferred
    bool uiUnknown20; // meaning unknown
    bool uiUnknown21; // meaning unknown
    bool uiUnknown22; // meaning unknown
    bool uiUnknown23; // meaning unknown
    bool uiUnknown24; // meaning unknown
    bool uiUnknown25; // meaning unknown
    bool uiUnknown26; // meaning unknown
    bool uiUnknown27; // meaning unknown
    bool uiUnknown28; // meaning unknown

    void Process(BGSProcessContext&, bool);
};

void* PackageDataArray_GetAt(void* pArray, unsigned int uiIndex, void* pDataList);

class BGSProcedureBase
{
protected:
    class ParameterArray
    {
    public:
        IPackageData* GetParam(unsigned int, const BGSPackageDataList*) const;
    };
    ParameterArray Parameters;

    bool GetBoolParam(BGSProcessContext& context, unsigned int index) const
    {
        const BGSPackageDataBool* value = static_cast<const BGSPackageDataBool*>(
            PackageDataArray_GetAt(const_cast<ParameterArray*>(&Parameters), index, context.rParams.GetDataList()));
        return value ? value->GetValue() : false;
    }

public:
    virtual ~BGSProcedureBase();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void Load(TESFile*);
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual IProcedureTreeExecState* CreateExecState() const;
    virtual void InitExecState(BGSProcessContext&) const;
    virtual void InitActorLocation(BGSProcessContext&, BGSVisitProceduresInitActorLocation&) const;
    virtual void InitActorAnimPose(BGSProcessContext&) const;
    virtual void Process(BGSProcessContext&) const;
};

class BGSProcedureTravel : public BGSProcedureBase
{
public:
    virtual void Process(BGSProcessContext&) const;
};

// src: PC_PDB_2019 0x140702160
void BGSProcedureTravel::Process(BGSProcessContext& arContext) const
{
    BGSProcedureTravelExecState& state = static_cast<BGSProcedureTravelExecState&>(arContext.rExecState);
    if (!state.pLocation || !state.pLocation->IsValid())
        InitExecState(arContext);
    if (state.pLocation && state.pLocation->IsValid())
    {
        bool travelOption = GetBoolParam(arContext, 1);
        state.uiUnknown25 = GetBoolParam(arContext, 6);
        state.uiUnknown24 = !state.uiUnknown25 && GetBoolParam(arContext, 3);
        state.uiUnknown26 = GetBoolParam(arContext, 4);
        state.uiUnknown27 = GetBoolParam(arContext, 5);
        state.uiUnknown28 = GetBoolParam(arContext, 7);
        state.Process(arContext, travelOption);
    }
}
}   // namespace ns_BGSProcedureTravel_Process

// @f4 0x1407022f0  shared/ai/BGSProcedureTravel.cpp:109
namespace ns_BGSProcedureTravel_InitExecState {
extern "C" void* BGSProcedureBase_AllocateLocation(void* a, void* b, void* c, void* d);
extern "C" void* BGSProcedureBase_ParameterArray_GetParam_2(void* a, uint32_t b, void* c);

struct BGSProcedureTravel {
    uint8_t unk00[8];
};

struct Sub {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
    uint8_t unk18[0xa];
    uint8_t unk22;
};

struct Inner {
    uint8_t unk00[8];
    uint8_t unk08;
};

extern "C" void BGSProcedureTravel_InitExecState(BGSProcedureTravel* self, void* arContext)
{
    Sub* rbx = *reinterpret_cast<Sub**>(reinterpret_cast<uint8_t*>(arContext) + 8);
    void* rcx = rbx->unk08;
    if (rcx != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(rcx);
        if (reinterpret_cast<bool(*)(void*)>(vtbl[0x13])(rcx)) {
            return;
        }
    }
    void* r = BGSProcedureBase_AllocateLocation(self, arContext, nullptr, &rbx->unk08);
    rbx->unk10 = r;
    void* v = *reinterpret_cast<void**>(arContext);
    void* v2 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(v) + 0x10);
    void* p = BGSProcedureBase_ParameterArray_GetParam_2(reinterpret_cast<uint8_t*>(self) + 8, 2, v2);
    uint8_t b;
    if (p != nullptr) {
        b = static_cast<uint8_t>((static_cast<uint8_t>(reinterpret_cast<Inner*>(p)->unk08) >> 1) & 1);
    } else {
        b = 1;
    }
    rbx->unk22 = b;
}
}   // namespace ns_BGSProcedureTravel_InitExecState

// @f4 0x140702380  shared/ai/BGSProcedureTravel.cpp:168
namespace ns_BGSProcedureTravel_InitActorLocation {
// src: PC_PDB_2019 0x140702380
// virtual void BGSProcedureTravel::InitActorLocation(BGSProcessContext& arContext,
// BGSVisitProceduresInitActorLocation& arVisitor) const (Shared/AI/BGSProcedureTravel.cpp): makes sure the travel
// destination is set up (InitExecState), then offers it as the actor's initial location and says whether the actor
// should be placed at its perimeter or at a random spot inside it.

// src: PC_PDB_2019 (IAIWorldLocation; slot names reasoned from their use here)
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
    virtual float GetRadius() const;                // 11
    virtual void IsMobile();
    virtual void GetPathingShouldOrientAtEnd();
    virtual bool IsArea() const;                    // 14
    virtual void GetPathingOrientAtEndTolerance();
    virtual void GetWorldLocation();
    virtual bool UsesRadius() const;                // 17
    virtual void GetAsRef();
    virtual bool IsValid() const;                   // 19
};

// Reasoned: the execution state of a travel procedure (its destination and how to place the actor there).
class BGSProcedureTravelExecState : public IProcedureTreeExecState
{
public:
    IAIWorldLocation* pDestination;     // 08
    char unk10[0x24 - 0x10];
    bool bAlwaysInside;                 // 24
    bool bAtPerimeter;                  // 25
};


// src: PC_PDB_2019 (BGSProcessContext)
struct BGSProcessContext
{
    BGSProcessParams& rParams;              // 00
    IProcedureTreeExecState& rExecState;    // 08
    bool bNodeDone;                         // 10
    bool bNodeSucceeded;                    // 11
    bool bSuccessCompletesPackage;          // 12
};


extern float fAIRandomizeInitialLocationMinRadius_uValue_str;     // minimum radius for placing the actor at a random spot inside the destination (200)


// src: PC_PDB_2019 (BGSVisitProceduresInitActorLocation)
class BGSVisitProceduresInitActorLocation : public IVisitProcedures
{
public:
    void SetInitialLocation(const IAIWorldLocation* apLocation);

    const IAIWorldLocation* pInitialLocation;   // 08
    const IAITarget* pInitialTarget;            // 10
    uint32_t hInitialRef;                       // 18
    bool bRandomizeLocationInInterior;          // 1c
    bool bRandomizeLocationAtPerimeter;         // 1d
    bool bPreferredTrisOnly;                    // 1e
    bool bLookingForSafePos;                    // 1f
    bool bAllowMovingToSafePos;                 // 20
    bool bLocationFound;                        // 21
};

// src: PC_PDB_2019 (BGSProcedureBase, reduced)
class BGSProcedureBase
{
public:
    virtual ~BGSProcedureBase();
    virtual void Copy();
    virtual void Compare();
    virtual void Save();
    virtual void Load();
    virtual void InitItem();
    virtual void Validate();
    virtual void ValidateExecState();
    virtual void CreateExecState();
    virtual void InitExecState(BGSProcessContext& arContext) const;                                             // 09
    virtual void InitActorLocation(BGSProcessContext& arContext, BGSVisitProceduresInitActorLocation& arVisitor) const;   // 10
};

// src: PC_PDB_2019 (BGSProcedureTravel)
class BGSProcedureTravel : public BGSProcedureBase
{
public:
    virtual void InitActorLocation(BGSProcessContext& arContext, BGSVisitProceduresInitActorLocation& arVisitor) const;
};

void BGSProcedureTravel::InitActorLocation(BGSProcessContext& arContext, BGSVisitProceduresInitActorLocation& arVisitor) const
{
    BGSProcedureTravelExecState& rState = static_cast<BGSProcedureTravelExecState&>(arContext.rExecState);
    if (!rState.pDestination || !rState.pDestination->IsValid())
        InitExecState(arContext);

    if (rState.pDestination && rState.pDestination->IsValid()) {
        arVisitor.SetInitialLocation(rState.pDestination);
        if (rState.bAtPerimeter || (!rState.bAlwaysInside && rState.pDestination && !rState.pDestination->IsArea()))
            arVisitor.bRandomizeLocationAtPerimeter = true;
        else if (!rState.pDestination->UsesRadius())
            arVisitor.bRandomizeLocationInInterior = true;
        else {
            float fMinRadius = fAIRandomizeInitialLocationMinRadius_uValue_str;
            if (rState.pDestination->GetRadius() > fMinRadius)
                arVisitor.bRandomizeLocationInInterior = true;
        }
    }
}
}   // namespace ns_BGSProcedureTravel_InitActorLocation

// @f4 0x140702470  shared/ai/BGSProcedureTravel.cpp:135
namespace ns_BGSProcedureTravel_InitActorAnimPose {
struct Actor
{
    virtual void v0(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void IsRefAt(); virtual void GetOrientation(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame();
    virtual void LoadGame(); virtual bool InitLoadGame();
};

struct Target { int pad; };

struct BGSProcessParams
{
    Target* rProcessingActor;       // 0x00
    uint8_t pad08[8];
    void* PackageData;                      // 0x10
};

struct Holder
{
    uint8_t pad00[8];
    Actor* actor;         // 0x08
};

struct PackageData
{
    uint8_t pad00[8];
    uint16_t flags;                 // 0x08
    bool IsFlagged() const { return (flags >> 1) & 1; }
};
struct BGSProcessContext
{
    BGSProcessParams* rParams;       // 0x00
    Holder* rExecState;       // 0x08
};

void* PackageDataArray_GetAt(void* array, uint32_t index, void* key);
bool Actor_CanUseMount(Target* t);
void Actor_FindHorsetoRideOnLoad(Target* t);

class BGSProcedureTravel
{
public:
    virtual void v0(); virtual void Copy(); virtual void Compare(); virtual void Save();
    virtual void Load(); virtual void InitItem(); virtual void Validate(); virtual void ValidateExecState();
    virtual void CreateExecState();
    virtual void InitExecState(BGSProcessContext* context);
    virtual void InitActorLocation();
    virtual void InitActorAnimPose(BGSProcessContext& context);

    uint8_t array[0x20];            // 0x08
};

inline bool HasFlag(void* array, void* key)
{
    PackageData* data = (PackageData*)PackageDataArray_GetAt(array, 1, key);
    if (data)
        return data->IsFlagged();
    return false;
}
void BGSProcedureTravel::InitActorAnimPose(BGSProcessContext& arContext)
{
    Actor* actor = arContext.rExecState->actor;
    if (!actor || !actor->InitLoadGame())
        InitExecState(&arContext);
    if (HasFlag(array, arContext.rParams->PackageData))
    {
        Target* target = arContext.rParams->rProcessingActor;
        if (Actor_CanUseMount(target))
            Actor_FindHorsetoRideOnLoad(target);
    }
}
}   // namespace ns_BGSProcedureTravel_InitActorAnimPose

// @f4 0x140702500  shared/ai/BGSProcedureTravel.cpp:208
namespace ns_BGSProcedureTravel_GetContinueWhenDone {
class BGSProcedureTravel;

bool BGSProcedureTravel_GetContinueWhenDone(const BGSProcedureTravel*)
{
    return true;
}
}   // namespace ns_BGSProcedureTravel_GetContinueWhenDone

// @f4 0x140702510  shared/ai/BGSProcedureTravel.cpp:95
namespace ns_BGSProcedureTravel_InitSDM {
class BGSProcedureTravel; // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureTravel, IProcedure>       ProcedureTravelCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes;
extern "C" uint64_t      autoRegBGSProcedureTravel;
extern "C" uint32_t      S14_BGSProcedureTravel;
extern "C" void          atexit_BGSProcedureTravel_InitSDM_autoRegBGSProcedureTravel();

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

void RegisterProcedureTravelFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes.Assign( "Travel" );

    if ( ( S14_BGSProcedureTravel & 1 ) == 0 )
    {
        S14_BGSProcedureTravel |= 1;
        void* self = new ( &autoRegBGSProcedureTravel )
            AutoRegisterFactory<ProcedureTravelCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedureTravel ) AutoRegisterCreator<BGSProcedureTravel, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedureTravel_InitSDM_autoRegBGSProcedureTravel );
    }
}
}   // namespace ns_BGSProcedureTravel_InitSDM

// @f4 0x140702640  shared/ai/BGSProcedureTravel.cpp:259
namespace ns_BGSProcedureTravelExecState_ctor {
struct BGSProcedureTravelExecState
{
	void** pVtable;
	volatile unsigned __int64 u8;
	volatile unsigned __int64 u10;
	volatile unsigned __int64 u18;
	volatile unsigned __int64 u20;
	volatile unsigned short u28;
};
extern void* BGSProcedureTravelExecState_vftable[];

BGSProcedureTravelExecState* BGSProcedureTravelExecState_ctor(BGSProcedureTravelExecState* apThis)
{
	apThis->pVtable = BGSProcedureTravelExecState_vftable;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u28 = 0;
	apThis->u20 = 1;
	return apThis;
}
}   // namespace ns_BGSProcedureTravelExecState_ctor

// @f4 0x140702670  shared/ai/BGSProcedureTravel.cpp:1136
namespace ns_BGSProcedureTravelExecState_dtor {
extern "C" void* BGSProcedureTravelExecState_vftable;
extern "C" void* IProcedureTreeExecState_vftable;
extern "C" void BGSProcedureTravelExecState_RecycleChildren(void* self);


struct BGSProcedureTravelExecState {
    void* vtable;
    uint64_t pDestination;
    uint64_t pPackLocData;
    RefCounted* spRequest_pPtr;
};

extern "C" void BGSProcedureTravelExecState_dtor(BGSProcedureTravelExecState* self)
{
    self->vtable = &BGSProcedureTravelExecState_vftable;
    BGSProcedureTravelExecState_RecycleChildren(self);
    RefCounted* p = self->spRequest_pPtr;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            typedef void (*DtorFn)(RefCounted*, int);
            reinterpret_cast<DtorFn>(vt[0])(p, 1);
        }
    }
    self->vtable = &IProcedureTreeExecState_vftable;
}
}   // namespace ns_BGSProcedureTravelExecState_dtor

// @f4 0x1407026c0  shared/ai/BGSProcedureTravel.cpp:1146
namespace ns_BGSProcedureTravelExecState_RecycleChildren {
// Object held at this+8; its vtable slot 23 yields the pending travel handle.
class IAIWorldLocation {
public:
    virtual void* virt00();
    virtual void* Clone();
    virtual void* RecycleChildren();
    virtual void* IsInSameSpaceAs();
    virtual void* GetRefDistanceSqFrom();
    virtual void* IsRefAt();
    virtual void* GetOrientation();
    virtual void* GetLocationCoord();
    virtual void* GetParentCell();
    virtual void* GetWorldSpace();
    virtual void* GetOuterBoundRadius();
    virtual void* GetRadius();
    virtual void* IsMobile();
    virtual void* GetPathingShouldOrientAtEnd();
    virtual void* GetPreferSoftPathing();
    virtual void* GetPathingOrientAtEndTolerance();
    virtual void* GetWorldLocation();
    virtual void* IsSpherical();
    virtual void* GetAsRef();
    virtual void* IsValid();
    virtual void* IsAirborne();
    virtual void* GetHeight();
    virtual void* SetRadius();
    virtual void* TakePendingHandle();
};

// Handle returned by the travel lookup; its vtable slot 2 releases the pending state.
class TravelHandleOwner {
public:
    virtual void virt00();
    virtual void Create();
    virtual void ReleasePending(IAIWorldLocation* pending);
};

extern "C" {
void* BSTSingletonImplicit_QInstance_IAIWorldLocation();
TravelHandleOwner* BSTFactoryManager_GetFactory_IAIWorldLocation(void* context, void* pendingHandle);
}

class BGSProcedureTravelExecState {
public:
    void* unk00;
    IAIWorldLocation* pending;
    char unk10[0x19];
    bool released;

    void ResetTravel();
};

// BGSProcedureTravelExecState, virtual function slot 2.  src: reasoned name
void BGSProcedureTravelExecState::ResetTravel()
{
    IAIWorldLocation* pending = this->pending;
    if (pending) {
        void* handle = pending->TakePendingHandle();
        void* context = BSTSingletonImplicit_QInstance_IAIWorldLocation();
        TravelHandleOwner* owner = BSTFactoryManager_GetFactory_IAIWorldLocation(context, handle);
        if (owner)
            owner->ReleasePending(pending);
        this->pending = nullptr;
        this->released = false;
        return;
    }

    this->pending = nullptr;
    this->released = false;
}
}   // namespace ns_BGSProcedureTravelExecState_RecycleChildren

// @f4 0x140702750  shared/ai/BGSProcedureTravel.cpp:262
// The source object's vtable: slot 1 produces the value.  src: reasoned name
struct SourceVtbl {
    void* m_pad00;
    void* (*slot1)(void* self);   // +0x08
};

// The source object.  src: reasoned name
struct SourceObject {
    SourceVtbl* m_pVTable;   // +0x00
};

// The destination object.  src: reasoned name
struct Self {
    uint8_t m_pad00[0x08];
    void* m_pField08;      // +0x08
    uint64_t m_uField10;   // +0x10
    uint8_t m_pad18[0x08];
    uint64_t m_uField20;   // +0x20
    bool m_bField28;       // +0x28
    bool m_bField29;       // +0x29
};

// Stores the produced value and resets the state fields.  src: reasoned name
//
// The two adjacent bools merge into the game's word store at +0x28, and their
// byte width is what keeps the two qword zero/one stores as immediates instead
// of a shared zero register.
void BGSProcedureTravelExecState_Init(Self* self, SourceObject* pSource)
{
    void* pResult = pSource->m_pVTable->slot1(pSource);

    self->m_uField10 = 0;
    self->m_uField20 = 1;
    self->m_pField08 = pResult;
    self->m_bField28 = false;
    self->m_bField29 = false;
}

// @f4 0x140702790  shared/ai/BGSProcedureTravel.cpp:288
struct Arg1;
struct Type1_0;
struct Type2_0;

struct Arg1
{
	Type1_0* p0;
};

struct Type1_0
{
	Type2_0* p0;
};

struct Type2_0
{
	char pad00[0x300];
	unsigned __int64 u300;
};

unsigned int Actor_GetProcessLevel(Type2_0*);
unsigned __int64 BGSProcedureTravelExecState_ProcessLow(unsigned __int64, Arg1*, unsigned int);
unsigned __int64 BGSProcedureTravelExecState_ProcessMiddleHigh(unsigned __int64, Arg1*, unsigned int);
unsigned __int64 BGSProcedureTravelExecState_ProcessHigh(unsigned __int64, Arg1*, unsigned int);

unsigned __int64 BGSProcedureTravelExecState_Process(unsigned __int64 auiArg0, Arg1* apArg1, unsigned char auiArg2)
{
	Type2_0* v0 = apArg1->p0->p0;
	unsigned __int64 v1;
	v1 = (unsigned __int64)apArg1->p0;
	if (apArg1->p0->p0->u300)
	{
	unsigned int processLevel = Actor_GetProcessLevel(v0);
	if ((unsigned int)processLevel)
	{
	if ((unsigned int)processLevel != 1)
	{
	if (((unsigned int)processLevel + 0xfffffffe) > 1)
	{
	return (unsigned int)processLevel + 0xfffffffe;
	}
	return BGSProcedureTravelExecState_ProcessLow(auiArg0, apArg1, (unsigned char)((unsigned char)auiArg2));

	}
	return BGSProcedureTravelExecState_ProcessMiddleHigh(auiArg0, apArg1, (unsigned char)((unsigned char)auiArg2));

	}
	unsigned __int64 processHigh = BGSProcedureTravelExecState_ProcessHigh(auiArg0, apArg1, (unsigned char)((unsigned char)auiArg2));
	v1 = processHigh;
	}
	return v1;
}

// @f4 0x140702830  shared/ai/BGSProcedureTravel.cpp:1061
namespace ns_BGSProcedureTravelExecState_SaveGame {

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

// stand-in: the base of IPackageDataAIWorldLocationHandle ahead of its IPackageData part
class IPackageDataAIWorldLocationHandleBase
{
public:
    virtual ~IPackageDataAIWorldLocationHandleBase();
};




class TESBoundObject : public TESForm
{
};


// src: PC_PDB_2019 (BGSProcedureTravelExecState)
class BGSProcedureTravelExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pDestination;                       // 08
    const IPackageDataAIWorldLocationHandle* pPackLocData;      // 10
    BSTSmartPointer<BSPathingRequest> spRequest;                // 18
    bool bNewPackage;                                           // 20
    bool bDoneClothesChange;                                    // 21
    bool bPreferPreferredPath;                                  // 22
    bool bAtDestination;                                        // 23
    bool bForceSoftRadius;                                      // 24
    bool bForceHardRadius;                                      // 25
    bool bIgnoreHeading;                                        // 26
    bool bSearchForLandingSite;                                 // 27
    bool bAllowWarpingInDialogue;                               // 28
    bool bTriggeredLandingProcedure;                            // 29
};

// src: PC_PDB_2019 0x140702830
void BGSProcedureTravelExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData)
{
    apSaveGameBuffer->Write(bNewPackage);
    apSaveGameBuffer->Write(bDoneClothesChange);
    apSaveGameBuffer->Write(bAtDestination);
    bool bhasDestination = pDestination != 0;
    apSaveGameBuffer->Write(bhasDestination);
    if (bhasDestination) {
        apSaveGameBuffer->SaveString(pDestination->GetSaveTypeName().QString(), 0);
        pDestination->SaveGame(apSaveGameBuffer);
    }
    uint8_t uipackDataUID = 0xff;
    if (apCustomData) {
        const BGSPackageDataList& list = apCustomData->PackageData;
        uipackDataUID = list.GetUIDForData(pPackLocData);
    }
    apSaveGameBuffer->Write(uipackDataUID);
    PathingStreamSaveGame stream;
    stream.PathingStreamSaveGame_ctor(apSaveGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest(spRequest);
    stream.Stream().WriteRequest(sprequest);
    apSaveGameBuffer->Write(bTriggeredLandingProcedure);
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.PathingStreamSaveGame_dtor();
}
}   // namespace ns_BGSProcedureTravelExecState_SaveGame

// @f4 0x140702a00  shared/ai/BGSProcedureTravel.cpp:1090
namespace ns_BGSProcedureTravelExecState_LoadGame {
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
    virtual ~BGSLoadGameBuffer();
    // src: reasoned name (slot 1, the save version being loaded)
    virtual uint8_t GetVersion() const;

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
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



// src: PC_PDB_2019 (BGSProcedureTravelExecState)
class BGSProcedureTravelExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pDestination;                       // 08
    const IPackageDataAIWorldLocationHandle* pPackLocData;      // 10
    BSTSmartPointer<BSPathingRequest> spRequest;                // 18
    bool bNewPackage;                                           // 20
    bool bDoneClothesChange;                                    // 21
    bool bPreferPreferredPath;                                  // 22
    bool bAtDestination;                                        // 23
    bool bForceSoftRadius;                                      // 24
    bool bForceHardRadius;                                      // 25
    bool bIgnoreHeading;                                        // 26
    bool bSearchForLandingSite;                                 // 27
    bool bAllowWarpingInDialogue;                               // 28
    bool bTriggeredLandingProcedure;                            // 29
};

// src: PC_PDB_2019 0x140702a00
void BGSProcedureTravelExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData)
{
    apLoadGameBuffer->LoadDataEndian(&bNewPackage, sizeof(bNewPackage), sizeof(bNewPackage));
    apLoadGameBuffer->LoadDataEndian(&bDoneClothesChange, sizeof(bDoneClothesChange), sizeof(bDoneClothesChange));
    apLoadGameBuffer->LoadDataEndian(&bAtDestination, sizeof(bAtDestination), sizeof(bAtDestination));
    bool bhasDestination;
    apLoadGameBuffer->LoadDataEndian(&bhasDestination, sizeof(bhasDestination), sizeof(bhasDestination));
    if (bhasDestination) {
        BSFixedString string;
        string.BSFixedString_ctor();
        apLoadGameBuffer->LoadStringA(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pDestination = location;
        string.BSFixedString_dtor();
    }
    uint8_t uipackDataUID = 0xff;
    apLoadGameBuffer->LoadDataEndian(&uipackDataUID, sizeof(uipackDataUID), sizeof(uipackDataUID));
    pPackLocData = 0;
    if (apCustomData)
        pPackLocData = static_cast<IPackageDataAIWorldLocationHandle*>(apCustomData->PackageData.GetByUID(uipackDataUID));
    PathingStreamLoadGame stream;
    stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest;
    stream.Stream().ReadRequest(sprequest);
    spRequest = sprequest;
    if (apLoadGameBuffer->GetVersion() >= 0x2d)
        apLoadGameBuffer->LoadDataEndian(&bTriggeredLandingProcedure, sizeof(bTriggeredLandingProcedure), sizeof(bTriggeredLandingProcedure));
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.PathingStreamLoadGame_dtor();
}
}   // namespace ns_BGSProcedureTravelExecState_LoadGame

// @f4 0x140702c50  shared/ai/BGSProcedureTravel.cpp:1127
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Handle(Arg* arg) = 0;  // vtable +0xd0
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void BGSProcedureTravelExecState_InitLoadGame(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::BGSProcedureTravelExecState_InitLoadGame(Arg* arg)
{
    if (part)
        part->Handle(arg);
}

// @f4 0x140704780  shared/ai/BGSProcedureTravel.cpp:668
namespace ns_BGSProcedureTravelExecState_UpdateActorSpeed {

// The distance measure the visitor captures: slot 4 gives an actor's distance.
class IAIWorldLocation {
public:
    virtual void Unk00();
    virtual void Clone();
    virtual void RecycleChildren();
    virtual void IsInSameSpaceAs();
    virtual float GetDistance(Actor* actor);  // 4
};

// What the visitor captures (the distance measure at +0x08).
struct BGSProcedureTravelExecState {
    void* unk00;                        // 00
    IAIWorldLocation* pDestination;     // 08
    void UpdateActorSpeed(Actor*** item, float radius);
};


extern TESObjectREFR* TESObjectREFR_pPlayerRefr;  // the player's reference
extern float fCommandRunDistance_uValue_str;           // the fixed update distance setting value

ActorPackage* AIProcess_GetActorPackageThatIsRunning(AIProcess* process);   // the process's current package data
uint32_t AIProcess_QCommandType(AIProcess* process);               // whether the process uses the fixed distance
uint16_t ActorState_GetMoveModeForMaxSpeed(void* actorData, uint8_t level);   // the level for a package-set value
// The process level for a distance against the near/far limits.
uint32_t AIProcess_CalculateMoveMode(AIProcess* process, Actor* actor, float distance, float nearLimit, float farLimit, bool unk1,
                       bool unk2);
void AIProcess_SetActorsAnimation(AIProcess* process, Actor* actor, uint32_t level, bool unk);   // sets the process level

// Whether the package sets the level itself (bit 13 of its flags).
inline bool ProcessLevelFromPackage(const ActorPackage* package)
{
    return (package->iModifiedPackageFlag >> 13) & 1;
}

// src: reasoned name (a capturing visitor over actors; the real name is not known yet).
// Updates an actor's process level (the player excepted): from its distance against the fixed limit when the process
// uses it, from the package when the package sets it, or from its distance against the given radius (and four times
// that) otherwise.
void BGSProcedureTravelExecState::UpdateActorSpeed(Actor*** arContext, float afRadius)
{
    Actor* actor = **arContext;
    if (actor == TESObjectREFR_pPlayerRefr) {
        return;
    }
    AIProcess* process = *reinterpret_cast<AIProcess**>(reinterpret_cast<char*>(actor) + 0x300);
    ActorPackage* package = AIProcess_GetActorPackageThatIsRunning(process);
    uint32_t level;
    if (AIProcess_QCommandType(process)) {
        const float distance = pDestination->GetDistance(actor);
        const float limit = fCommandRunDistance_uValue_str * fCommandRunDistance_uValue_str;
        level = AIProcess_CalculateMoveMode(process, actor, distance, limit, limit, false, false);
    } else if (package && ProcessLevelFromPackage(package)) {
        level = ActorState_GetMoveModeForMaxSpeed(reinterpret_cast<char*>(actor) + 0x128, package->ucPreferredSpeed);
    } else {
        const float distance = pDestination->GetDistance(actor);
        const float nearLimit = afRadius * afRadius;
        level = AIProcess_CalculateMoveMode(process, actor, distance, nearLimit, nearLimit * 4.0f, false, true);
    }
    AIProcess_SetActorsAnimation(process, actor, level, true);
}
}   // namespace ns_BGSProcedureTravelExecState_UpdateActorSpeed

// @f4 0x140704890  shared/ai/BGSProcedureTravel.cpp:278
namespace ns_BGSProcedureTravelExecState_GetUseSoftRadius {
// What a context may be bound to; its fifteenth virtual function says whether it is ready.
class IAIWorldLocation {
public:
    virtual void Slot00();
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
    virtual bool IsReady();
};

struct BGSProcedureTravelExecState {
    uint64_t unk00;
    IAIWorldLocation* pDestination;
    uint64_t pPackLocData;
    uint64_t spRequest;
    uint32_t unk20;
    bool bForceSoftRadius;
    bool bForceHardRadius;
    bool GetUseSoftRadius();
};

// Whether the context can be used: never when disabled; otherwise when forced, unbound, or bound to a ready object.
bool BGSProcedureTravelExecState::GetUseSoftRadius()
{
    return bForceHardRadius ? false : (bForceSoftRadius || !pDestination || pDestination->IsReady());
}
}   // namespace ns_BGSProcedureTravelExecState_GetUseSoftRadius

// @f4 0x1407048e0  game/ai/AIProcess.h:1380
namespace ns_BGSProcedureTravel_lambda_04b6ef10_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureTravel_lambda_04b6ef10_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureTravel_lambda_04b6ef10_operator_call

// @f4 0x140704910  game/ai/AIProcess.h:1395
namespace ns_BGSProcedureTravel_lambda_b182f6fb_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureTravel_lambda_b182f6fb_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureTravel_lambda_b182f6fb_operator_call

// @f4 0x140704960  shared/ai/BGSProcedureTravel.cpp:1155
namespace ns_UnitTestBGSProcedureTravel {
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
    extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes;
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
    const BSFixedString& k = BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes;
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
}   // namespace ns_UnitTestBGSProcedureTravel

// @f4 0x140704a20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureTravel_lambda_83c4c547_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureTravel_lambda_83c4c547_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureTravel_lambda_83c4c547_operator_call

// @f4 0x140704aa0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureTravel_lambda_b127f499_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureTravel_lambda_b127f499_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureTravel_lambda_b127f499_operator_call

// @f4 0x140704b50  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProcedureTravel_lambda_d99b9e2f_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x140704b70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureTravel_lambda_d99b9e2f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedureTravel_lambda_d99b9e2f_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureTravel_lambda_d99b9e2f_helper_func_cdecl

// @f4 0x140704bc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureTravel_lambda_1127fe56_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSProcedureTravel_lambda_1127fe56_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_BGSProcedureTravel_lambda_1127fe56_operator_call

// @f4 0x140704c10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureTravel_lambda_1127fe56_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureTravel_lambda_1127fe56_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcedureTravel_lambda_1127fe56_helper_func_cdecl

// @f4 0x140704c90  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureTravel_lambda_621980e0_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureTravel_lambda_621980e0_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureTravel_lambda_621980e0_operator_call

// @f4 0x140704cd0  game/ai/AIProcess.h:1453
namespace ns_BGSProcedureTravel_lambda_6dc1d655_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSProcedureTravel_lambda_6dc1d655_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureTravel_lambda_6dc1d655_operator_call

// @f4 0x140704d60  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureTravel_lambda_3b1bb199_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureTravel_lambda_3b1bb199_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureTravel_lambda_3b1bb199_operator_call

// @f4 0x140704e00  bssystem/BSTSmartPointer.h:224
namespace ns_BSTSmartPointer_operator_assign_PathingRequest_PathingRequestFlyLand {
struct PathingRequest
{
	virtual void* Dtor(unsigned int auiFlags);
	long uiRefCount;
};

PathingRequest** BSTSmartPointer_operator_assign_PathingRequest_PathingRequestFlyLand(PathingRequest** apThis, PathingRequest* const* aRhs)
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
}   // namespace ns_BSTSmartPointer_operator_assign_PathingRequest_PathingRequestFlyLand

// @f4 0x140704e40  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_621980e0 {
struct Record
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
};

struct Element
{
    Record* record;
    uint8_t unknown008[0x20];
};

struct ElementArray
{
    Element* begin() const { return count == 0 ? 0 : data; }
    Element* end() const { return count == 0 ? 0 : data + count; }

    Element* data;
    uint8_t unknown008[8];
    uint32_t count;
};

struct Context
{
    const uint8_t* key;
    void** receiver;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* receiver, Element& element);

int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_621980e0(ElementArray* array, Context* functor)
{
    for (Element& element : *array)
    {
        if (element.record->unknown01a == *functor->key)
            BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*functor->receiver, element);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_621980e0

// @f4 0x140704ec0  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_ab7e3d17 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_6de19dfe_lambda_650ba21a(void* element, void* first, void* second);

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_ab7e3d17(PointerList* list, MatchContext* functor) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_6de19dfe_lambda_650ba21a(element, functor->first, functor->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_ab7e3d17

// @f4 0x140704f40  shared/tesforms/character/BGSEquipSlot.h:126
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_6de19dfe_lambda_650ba21a {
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
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_6de19dfe_lambda_650ba21a(BGSEquipSlot* list, void* arCheckSlotFunctor, Key** arFunctor)
{
    if (list->ParentSlotA.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (BGSEquipSlot* item : list->ParentSlotA) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_6de19dfe_lambda_650ba21a(item, arCheckSlotFunctor, arFunctor);
                if (result != 1)
                    break;
            }
            return result;
        }
        return BSContainer::Continue;
    }
    return list->pConditionActorValue != *reinterpret_cast<Key**>(*arFunctor);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_6de19dfe_lambda_650ba21a

// @f4 0x140705010  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_04b6ef10 {
struct EntryTarget {
    char field_00[0x1a];
    uint8_t kind;
};

struct ListEntry {
    EntryTarget* target;
    char field_08[0x20];
};

// A BSTArray<ListEntry> laid out as the engine's arrays are.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ListEntry* begin() const {
        return base.size == 0 ? 0 : static_cast<ListEntry*>(allocator.data);
    }
    ListEntry* end() const {
        return base.size == 0 ? 0 : static_cast<ListEntry*>(allocator.data) + base.size;
    }
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* container);
EntryArray* AIProcess_GetEquippedItemArray(void* container);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* target, ListEntry* entry);

int AIProcess_ForEachEquippedItem_lambda_04b6ef10(void* container, uint8_t aeFormType, void* const* arFunctor)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(container);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    EntryArray* entries = AIProcess_GetEquippedItemArray(container);
    if (entries) {
        for (ListEntry& entry : *entries) {
            if (entry.target->kind == aeFormType) {
                BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*arFunctor, &entry);
            }
        }
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        uint32_t newCount = lockCount - 1;
        if (newCount == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            return newCount + 1;
        }
        _InterlockedDecrement((long*)&lock->lockCount);
    }
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_04b6ef10

// @f4 0x1407050f0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSProcedureTravel {
class BGSProcedureTravel;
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
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTravel, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureTravel, IProcedure > {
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
class AutoRegisterCreator<BGSProcedureTravel, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTravel, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureTravel, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureTravel, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureTravel

// @f4 0x140705140  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGSProcedureTravel {
struct FixedString;
struct ProcedureFactoryTable;
struct TravelProcedureCreator;

struct ProcedureFactoryManager
{
    void* dispatch;

    ProcedureFactoryTable* Table()
    {
        return reinterpret_cast<ProcedureFactoryTable*>(this + 1);
    }
};

extern const void* AutoRegisterFactory_vftable_BGSProcedureTravel[];

ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(ProcedureFactoryTable* table, const FixedString& name,
                   TravelProcedureCreator* const& creator);

struct TravelProcedureCreator
{
    const void* dispatch;
    TravelProcedureCreator* AutoRegisterFactory_ctor_BGSProcedureTravel(const FixedString& name);
};

TravelProcedureCreator* TravelProcedureCreator::AutoRegisterFactory_ctor_BGSProcedureTravel(const FixedString& aIdentifier)
{
    dispatch = AutoRegisterFactory_vftable_BGSProcedureTravel;
    TravelProcedureCreator* creator = this;
    ProcedureFactoryManager* manager = BSTSingletonImplicit_QInstance_IProcedure();
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(manager->Table(), aIdentifier, creator);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedureTravel

// @f4 0x140705190
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureTravelParamTypes_ctor {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureTravelParamTypes[];  // src: RTTI (the template argument)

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

template BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>::BGSProcedureTyped();
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureTravelParamTypes_ctor

// @f4 0x140705200  shared/ai/BGSProcedureTravel.h:48
namespace ns_BGSProcedureTravel_ctor {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureTravel)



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
class BGSProcedureTravel : public BGSProcedureBase
{
public:
    BGSProcedureTravel();
};

BGSProcedureTravel::BGSProcedureTravel()
{
}
}   // namespace ns_BGSProcedureTravel_ctor

// @f4 0x1407052b0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureTravel {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureTravel(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureTravel

// @f4 0x140705300
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureTravel {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureTravel(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureTravel

// @f4 0x140705350
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureTravelParamTypes {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_dtor_kProcedureTravelParamTypes(void* apArg1, int apArg2)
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
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureTravelParamTypes

// @f4 0x1407053b0
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSProcedureTravelExecState(PolymorphicObject* object, uint32_t flags)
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

// @f4 0x140705400
namespace ns_BSTDerivedCreator_BGSProcedureTravel_IProcedure_scalar_deleting_dtor {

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
//   BSTDerivedCreator<BGSProcedureTravel, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureTravel_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_BGSProcedureTravel_IProcedure_scalar_deleting_dtor

// @f4 0x140705450
namespace ns_BGSProcedureTravel_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureTravel, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureTravel
{
public:
	virtual ~BGSProcedureTravel() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureTravel_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedureTravel::BGSProcedureTravel_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedureTravel::~BGSProcedureTravel();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedureTravel_scalar_deleting_dtor

// @f4 0x1407054b0
namespace ns_BGSProcedureTravelExecState_scalar_deleting_dtor {
struct BGSProcedureTravelExecState;
struct PathingRequest;

struct BGSProcedureTravelExecState
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    PathingRequest* spRequest; // +0x18
};

struct PathingRequest
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char IProcedureTreeExecState_vftable[];
extern unsigned char BGSProcedureTravelExecState_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BGSProcedureTravelExecState_RecycleChildren(BGSProcedureTravelExecState*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTravelExecState_scalar_deleting_dtor(BGSProcedureTravelExecState* apArg1, int apArg2)
{
    apArg1->m0 = BGSProcedureTravelExecState_vftable;
    BGSProcedureTravelExecState_RecycleChildren(apArg1, apArg2);
    if (apArg1->spRequest != 0)
    {
        PathingRequest* value2 = apArg1->spRequest;
        if (_InterlockedDecrement((long*)&apArg1->spRequest->uiRefCount) == 0)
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
}   // namespace ns_BGSProcedureTravelExecState_scalar_deleting_dtor

// @f4 0x1407055e0  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSProcedureTravel_IProcedure_Destroy(void*, IProcedure* product)
{
    delete product;
}
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x140705600  shared/ai/Package.h:137
// Stand-in for the object whose flags word sits at +0x20.
struct Unk705600 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    unsigned int unk20;
};

// src: reasoned name - returns bit 1 of the flags word at +0x20.
bool TESPackage_GetMustReachLocation(Unk705600* obj)
{
    return ((obj->unk20 >> 1) & 1) ? true : false;
}

// @f4 0x140705610  shared/ai/BGSProcedure.h:354
struct Entry18b
{
	unsigned char ucValue;
	char acPad[23];
};
extern Entry18b kProcedureTravelParamTypes_0_bRequired[];

unsigned char BGSProcedureTyped_GetParamRequired_kProcedureTravelParamTypes(void* apThis, unsigned int auiIndex)
{
	return kProcedureTravelParamTypes_0_bRequired[auiIndex].ucValue;
}

// @f4 0x140705630  shared/ai/BGSProcedure.h:342
extern "C" {
    extern void* kProcedureTravelParamTypes_2[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamName_kProcedureTravelParamTypes(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return kProcedureTravelParamTypes_2[index];
}

// @f4 0x140705650  shared/ai/BGSProcedure.h:336
extern "C" {
    extern void* kProcedureTravelParamTypes_0_pTypeCheck[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType_kProcedureTravelParamTypes(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return kProcedureTravelParamTypes_0_pTypeCheck[index];
}

// @f4 0x140705670  shared/ai/BGSProcedure.h:348
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureTravelParamTypes {
// BGSProcedureTyped_QExpectedParamTypeName_kProcedureTravelParamTypes: calls virtual function 1 of the object in entry a_index of the table kProcedureTravelParamTypes_0_pTypeCheck.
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

extern Entry kProcedureTravelParamTypes_0_pTypeCheck[];

struct Object {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_kProcedureTravelParamTypes(uint32_t a_index);
};

void Object::BGSProcedureTyped_QExpectedParamTypeName_kProcedureTravelParamTypes(uint32_t iparamIndex)
{
    kProcedureTravelParamTypes_0_pTypeCheck[iparamIndex].object->GetTypeName();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureTravelParamTypes

// @f4 0x140705690  shared/ai/BGSProcedure.h:313
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureTravelParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureTravelParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureTravelParamTypes_QType

// @f4 0x1407056a0  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_BGSProcedureTravelExecState_IProcedureTreeExecState_QType {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_BGSProcedureTravelExecState;

class BGSProcedureTravelExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureTravelExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureTravelExecState, IProcedureTreeExecState>::QType() const
{
    return BGSTypedItem_TypeName_BGSProcedureTravelExecState;
}
}   // namespace ns_BGSTypedItem_BGSProcedureTravelExecState_IProcedureTreeExecState_QType

// @f4 0x1407056b0  shared/ai/BGSProcedure.h:314
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureTravelParamTypes_QTypeS {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes[];

void* BGSProcedureTyped_BGSProcedureBase_kProcedureTravelParamTypes_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureTravelParamTypes_QTypeS

// @f4 0x1407056c0  shared/pathfinding/searches/PathingRequestFly.h:167
void PathingRequestFly_SetHeightOffsetMax(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x158) = value;
}

// @f4 0x1407056d0  shared/pathfinding/searches/PathingRequestFly.h:154
void PathingRequestFly_SetHeightOffsetMin(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x154) = value;
}

// @f4 0x1407056e0  shared/ai/BGSProcessContext.h:106
// Stand-in for the object whose byte field at 0x1d is written.
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint8_t unk1c;
    uint8_t unk1d;
};

void BGSVisitProceduresInitActorLocation_SetRandomizeLocationAtPerimeter(UnkObject* self, char value) {
    self->unk1d = value;
}

// @f4 0x1407056f0  shared/pathfinding/searches/PathingRequestFly.h:141
struct PathingRequestFly {
    char m_pad[0x15c];
    unsigned char bUseHeightOffset;
    void SetUseHeightOffset(bool v);
};

void PathingRequestFly::SetUseHeightOffset(bool v) { bUseHeightOffset = v; }

// @f4 0x142a5fe50  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureTravel {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureTravel();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureTravel() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureTravel);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureTravel

// @f4 0x142a5fe80  bsmain/bspointerhandlemanager.h:614
// The callee clears both dwords of a BSSpinLock and returns the pointer: a lock initializer.  src: reasoned name
BSSpinLock* BSReadWriteLock_ctor(BSSpinLock* lock);

// The global lock initialized by this thunk.
extern BSSpinLock BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

BSSpinLock* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureTravel()
{
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a5fe90  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureTravel {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureTravel();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureTravel()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureTravel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureTravel

// @f4 0x142a5fea0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureTravel {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureTravel();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureTravel()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureTravel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureTravel

// @f4 0x142a5feb0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureTravel {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureTravel();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureTravel()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureTravel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureTravel

// @f4 0x142a5fec0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureTravel {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureTravel();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureTravel()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureTravel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureTravel

// @f4 0x142a5fed0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureTravel {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureTravel();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureTravel()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureTravel);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureTravel

// @f4 0x142a5fef0  shared/ai/BGSProcedure.h:361
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureTravel();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureTravel()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureTravel);
}

// @f4 0x142a5ff10  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureTravel {
extern unsigned char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureTravel();

void init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureTravel()
{
    BSFixedString_ctor(BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureTravel);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureTravel

// @f4 0x142a5ff30  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureTravel {
extern unsigned char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureTravel();

void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureTravel()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureTravel);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureTravel

// @f4 0x142a5ff50  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureTravel {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTravelExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureTravel();

void init_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureTravel()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTravelExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureTravel);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureTravel

// @f4 0x142a5ff70  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureTravel {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeProcedure[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureTravel();

void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureTravel()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureTravel);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureTravel

// @f4 0x142a5ff90  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureTravel {
extern unsigned char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureTravel();

void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureTravel()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureTravel);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureTravel

// @f4 0x142a5ffb0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureTravel {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureTravel();

void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureTravel()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureTravel);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureTravel

// @f4 0x142a5ffd0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureTravel {
extern unsigned char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureTravel();

void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureTravel()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureTravel);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureTravel

// @f4 0x142a5fff0  shared/ai/BGSTypedItem.h:57
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureTravel();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureTravel()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureTravel);
}

// @f4 0x142a60010  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureTravel {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureTravel();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureTravel()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureTravel);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureTravel

// @f4 0x142a60030  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureTravel {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureTravel();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureTravel()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureTravel);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureTravel

// @f4 0x142a60050  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureTravel {
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureTravel();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureTravel()
{
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureTravel);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureTravel

// @f4 0x142a60070  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureTravel {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureTravel();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureTravel()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureTravel);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureTravel

// @f4 0x142a60090  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSProcedureTravel {
extern float DEG_1_BGSProcedureTravel;
extern float DEG_15_BGSProcedureTravel;

// Derives one global setting from another at startup.
void init_DEG_15_BGSProcedureTravel()
{
    DEG_15_BGSProcedureTravel = DEG_1_BGSProcedureTravel * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSProcedureTravel

// @f4 0x142a600b0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSProcedureTravel {
extern float DEG_TO_RAD_BGSProcedureTravel;
extern float DEG_1_BGSProcedureTravel;

void init_DEG_1_BGSProcedureTravel()
{
    DEG_1_BGSProcedureTravel = DEG_TO_RAD_BGSProcedureTravel;
}
}   // namespace ns_init_DEG_1_BGSProcedureTravel

// @f4 0x142a600d0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSProcedureTravel[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureTravel()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedureTravel, 0);
}

// @f4 0x142a600e0  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_BGSProcedureTravel;
extern float fBS2HkScaleSC_BGSProcedureTravel;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSProcedureTravel()
{
    fBS2HkScaleSC_BGSProcedureTravel = 1.0f / fHk2BSScaleSC_BGSProcedureTravel;
}

// @f4 0x142a60100  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureTravel {
extern float DEG_15_BGSProcedureTravel;
extern float fMaxAngleToConsiderForwardC_BGSProcedureTravel;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureTravel()
{
    fMaxAngleToConsiderForwardC_BGSProcedureTravel = DEG_15_BGSProcedureTravel;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureTravel

// @f4 0x142a60120  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureTravel {
extern float DEG_15_BGSProcedureTravel;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureTravel;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureTravel()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureTravel = DEG_15_BGSProcedureTravel;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureTravel

// @f4 0x142a60140  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureTravel {
extern float DEG_1_BGSProcedureTravel;
extern float fSmallAngleS_BGSProcedureTravel;

void init_Movement_Constants_fSmallAngleS_BGSProcedureTravel()
{
    fSmallAngleS_BGSProcedureTravel = DEG_1_BGSProcedureTravel;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureTravel

// @f4 0x142a60160  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureTravel {
extern float DEG_1_BGSProcedureTravel;
extern float fSmallAngleSpeedS_BGSProcedureTravel;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureTravel()
{
    fSmallAngleSpeedS_BGSProcedureTravel = DEG_1_BGSProcedureTravel;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureTravel

// @f4 0x142a60180  shared/ai/BGSProcedureTravel.cpp:75
namespace ns_init_kProcedureTravelParamTypes {
class BGSPackageDataBool;
class BGSPackageDataLocation;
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
extern PackageParameter kProcedureTravelParamTypes_2[];

typedef BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataLocation> LocationTypeCheck;
extern LocationTypeCheck BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
extern unsigned BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation;
extern void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation();

typedef BGSPackageDataTypeCheck<BGSPackageDataBool, BGSPackageDataBool> BoolTypeCheck;
extern BoolTypeCheck BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
extern unsigned BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool;
extern void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool();

void init_kProcedureTravelParamTypes()
{
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation) LocationTypeCheck;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation);
    }
    kProcedureTravelParamTypes_2[0].checker = &BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
    kProcedureTravelParamTypes_2[0].required = true;

    kProcedureTravelParamTypes_2[1].name = "RideHorseIfPossible";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataBool) BoolTypeCheck;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureTravelParamTypes_2[1].checker = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureTravelParamTypes_2[1].required = false;

    kProcedureTravelParamTypes_2[2].name = "PreferPreferredPath";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataBool) BoolTypeCheck;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureTravelParamTypes_2[2].checker = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureTravelParamTypes_2[2].required = false;

    kProcedureTravelParamTypes_2[3].name = "ForceSoftRadius";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataBool) BoolTypeCheck;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureTravelParamTypes_2[3].checker = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureTravelParamTypes_2[3].required = false;

    kProcedureTravelParamTypes_2[4].name = "IgnoreHeading";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataBool) BoolTypeCheck;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureTravelParamTypes_2[4].checker = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureTravelParamTypes_2[4].required = false;

    kProcedureTravelParamTypes_2[5].name = "SearchForLandingSite";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataBool) BoolTypeCheck;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureTravelParamTypes_2[5].checker = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureTravelParamTypes_2[5].required = false;

    kProcedureTravelParamTypes_2[6].name = "ForceHardRadius";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataBool) BoolTypeCheck;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureTravelParamTypes_2[6].checker = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureTravelParamTypes_2[6].required = false;

    kProcedureTravelParamTypes_2[7].name = "AllowWarpInDialogue";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataBool) BoolTypeCheck;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureTravelParamTypes_2[7].checker = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureTravelParamTypes_2[7].required = false;
}
}   // namespace ns_init_kProcedureTravelParamTypes

// @f4 0x142a603c0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureTravel {
extern float fBS2HkScaleSC_BGSProcedureTravel;
extern float vBS2HkScaleSC_BGSProcedureTravel;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcedureTravel;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcedureTravel;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BGSProcedureTravel()
{
    vBS2HkScaleSC_BGSProcedureTravel = fBS2HkScaleSC_BGSProcedureTravel;
    vBS2HkScaleSC_m128_f32_1_BGSProcedureTravel = fBS2HkScaleSC_BGSProcedureTravel;
    vBS2HkScaleSC_m128_f32_2_BGSProcedureTravel = fBS2HkScaleSC_BGSProcedureTravel;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureTravel

// @f4 0x142a603f0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureTravel {
extern float fHk2BSScaleSC_BGSProcedureTravel;
extern float vHk2BSScaleSC_BGSProcedureTravel;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcedureTravel;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcedureTravel;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BGSProcedureTravel()
{
    vHk2BSScaleSC_BGSProcedureTravel = fHk2BSScaleSC_BGSProcedureTravel;
    vHk2BSScaleSC_m128_f32_1_BGSProcedureTravel = fHk2BSScaleSC_BGSProcedureTravel;
    vHk2BSScaleSC_m128_f32_2_BGSProcedureTravel = fHk2BSScaleSC_BGSProcedureTravel;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureTravel

// @f4 0x142bbbc00
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureTravel {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;

    void Release()
    {
        const long remaining = _InterlockedExchangeAdd(&m_uiRefCount, -1) - 1;
        if (!(remaining & 0x3ff))
            DeleteThis();
    }
};

struct ReferenceSlot
{
    NiRefObject* object;
    uint32_t handle;
    uint32_t nextFree;
};

const int referenceSlotCount = 0x200000;
extern ReferenceSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[referenceSlotCount];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureTravel()
{
    int index = referenceSlotCount - 1;
    ReferenceSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + referenceSlotCount;
    do
    {
        NiRefObject* object = (--slot)->object;
        if (object)
            object->Release();
    } while (--index >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureTravel

// @f4 0x142bbbc60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureTravel {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureTravel()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureTravel

// @f4 0x142bbbc70
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureTravel()
{
}

// @f4 0x142bbbc80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureTravel {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureTravel()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureTravel

// @f4 0x142bbbc90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureTravel {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureTravel()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureTravel

// @f4 0x142bbbca0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureTravel {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureTravel() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureTravel

// @f4 0x142bbbcb0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureTravel {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureTravel() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureTravel

// @f4 0x142bbbcc0
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureTravel {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureTravel() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureTravel

// @f4 0x142bbbcd0
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureTravel {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureTravel() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureTravel

// @f4 0x142bbbce0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureTravel {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTravelExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureTravel() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTravelExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureTravel

// @f4 0x142bbbcf0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureTravel() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }

// @f4 0x142bbbd00
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureTravel {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureTravel() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureTravel

// @f4 0x142bbbd10
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureTravel {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureTravel() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureTravel

// @f4 0x142bbbd20
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureTravel {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureTravel() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureTravel

// @f4 0x142bbbd30
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureTravel {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureTravel() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureTravel

// @f4 0x142bbbd40
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureTravel {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureTravel() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureTravel

// @f4 0x142bbbd50
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureTravel {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureTravel() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureTravel

// @f4 0x142bbbd60
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureTravel {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureTravel() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureTravel

// @f4 0x142bbbd70
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureTravel() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }

// @f4 0x142bbbd80
namespace ns_atexit_BGSProcedureTravel_InitSDM_autoRegBGSProcedureTravel {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedureTravel;

void atexit_BGSProcedureTravel_InitSDM_autoRegBGSProcedureTravel()
{
    autoRegBGSProcedureTravel = &IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_atexit_BGSProcedureTravel_InitSDM_autoRegBGSProcedureTravel
