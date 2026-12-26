// src/f4staging/f4blk_140700000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>

// @f4 0x140702000
namespace f4m_140702000 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_140702000(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace f4m_140702000

// @f4 0x140702020
namespace f4m_140702020 {
struct Object_140702020
{
    void FUN_140702020(const uint32_t& value);

    uint8_t unk00[0x160];
    uint32_t value; // 0x160
};

// Sets the value.
void Object_140702020::FUN_140702020(const uint32_t& value)
{
    this->value = value;
}
}   // namespace f4m_140702020

// @f4 0x140702030
namespace f4m_140702030 {
struct Obj {
    char m_pad[0x170];
    int m_value;
};

void FUN_140702030(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_140702030

// @f4 0x140702040
namespace f4m_140702040 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140702040(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140702040

// @f4 0x140702060
namespace f4m_140702060 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140702060(void **item);
};

bool HolderStub::FUN_140702060(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140702060

// @f4 0x1407020a0
namespace f4m_1407020a0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1407020a0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1407020a0

// @f4 0x1407020b0
namespace f4m_1407020b0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407020b0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407020b0

// @f4 0x140702100
namespace f4m_140702100 {
// A record whose top flag bits give its kind.
struct Record {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

// Receiver at 0x100 inside the dispatcher.
struct DispatchSink {
    uint32_t unk00;
};

// Global dispatcher; only the sink at 0x100 is used here.
struct Dispatcher {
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

// Passes a record of kind 0x10000000 or 0x20000000 to the dispatcher's sink; always reports success.
bool FUN_140702100(void* unused, Record** recordSlot)
{
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140702100

// @f4 0x140702150
namespace f4m_140702150 {
// src: RTTI .?AVBGSProcedureTravel@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureTravel {
public:
    virtual uint32_t FUN_140702150();  // vtable slot 17
    virtual bool FUN_140702500();  // vtable slot 23
};

// Returns the constant 8 for this class.
uint32_t BGSProcedureTravel::FUN_140702150()
{
    return 8;
}
}   // namespace f4m_140702150

// @f4 0x140702160
namespace f4m_140702160 {
class Actor;
class TESQuest;
class TESFile;
class TESObjectREFR;
class TESWorldSpace;
class BGSWorldLocation;
class BGSVisitProceduresInitActorLocation;
class BGSPackageDataList;
class IPackageDataAIWorldLocationHandle;
class BSPathingRequest;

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

class IPackageData
{
public:
    virtual ~IPackageData();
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

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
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

void* PackageDataArray_GetAt_1406c09e0(void* pArray, unsigned int uiIndex, void* pDataList);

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
            PackageDataArray_GetAt_1406c09e0(const_cast<ParameterArray*>(&Parameters), index, const_cast<BGSPackageDataList*>(context.rParams.GetDataList())));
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
}   // namespace f4m_140702160

// @f4 0x1407022f0
namespace f4m_1407022f0 {
extern "C" void* FUN_1406c0780(void* a, void* b, void* c, void* d);
extern "C" void* FUN_1406c09e0(void* a, uint32_t b, void* c);

struct Cls_1407022f0 {
    uint8_t unk00[8];
};

struct Sub_1407022f0 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
    uint8_t unk18[0xa];
    uint8_t unk22;
};

struct Inner_1407022f0 {
    uint8_t unk00[8];
    uint8_t unk08;
};

extern "C" void FUN_1407022f0(Cls_1407022f0* self, void* arg)
{
    Sub_1407022f0* rbx = *reinterpret_cast<Sub_1407022f0**>(reinterpret_cast<uint8_t*>(arg) + 8);
    void* rcx = rbx->unk08;
    if (rcx != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(rcx);
        if (reinterpret_cast<bool(*)(void*)>(vtbl[0x13])(rcx)) {
            return;
        }
    }
    void* r = FUN_1406c0780(self, arg, nullptr, &rbx->unk08);
    rbx->unk10 = r;
    void* v = *reinterpret_cast<void**>(arg);
    void* v2 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(v) + 0x10);
    void* p = FUN_1406c09e0(reinterpret_cast<uint8_t*>(self) + 8, 2, v2);
    uint8_t b;
    if (p != nullptr) {
        b = static_cast<uint8_t>((static_cast<uint8_t>(reinterpret_cast<Inner_1407022f0*>(p)->unk08) >> 1) & 1);
    } else {
        b = 1;
    }
    rbx->unk22 = b;
}
}   // namespace f4m_1407022f0

// @f4 0x140702380
namespace f4m_140702380 {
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
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual float GetRadius() const;                // 11
    virtual void Unk12();
    virtual void Unk13();
    virtual bool IsArea() const;                    // 14
    virtual void Unk15();
    virtual void Unk16();
    virtual bool UsesRadius() const;                // 17
    virtual void Unk18();
    virtual bool IsValid() const;                   // 19
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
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

struct BGSProcessParams;

// src: PC_PDB_2019 (BGSProcessContext)
struct BGSProcessContext
{
    BGSProcessParams& rParams;              // 00
    IProcedureTreeExecState& rExecState;    // 08
    bool bNodeDone;                         // 10
    bool bNodeSucceeded;                    // 11
    bool bSuccessCompletesPackage;          // 12
};

class IAITarget;

extern float DAT_14371afa0;     // minimum radius for placing the actor at a random spot inside the destination (200)

// src: PC_PDB_2019 (IVisitProcedures)
class IVisitProcedures
{
public:
    virtual ~IVisitProcedures();
};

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
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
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
            float fMinRadius = DAT_14371afa0;
            if (rState.pDestination->GetRadius() > fMinRadius)
                arVisitor.bRandomizeLocationInInterior = true;
        }
    }
}
}   // namespace f4m_140702380

// @f4 0x140702470
namespace f4m_140702470 {
struct Actor_140702470
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17();
    virtual void v18(); virtual bool v19();
};

struct Target_140702470 { int pad; };

struct Entity_140702470
{
    Target_140702470* target;       // 0x00
    uint8_t pad08[8];
    void* key;                      // 0x10
};

struct Holder_140702470
{
    uint8_t pad00[8];
    Actor_140702470* actor;         // 0x08
};

struct PackageData_140702470
{
    uint8_t pad00[8];
    uint16_t flags;                 // 0x08
    bool IsFlagged() const { return (flags >> 1) & 1; }
};
struct Context_140702470
{
    Entity_140702470* entity;       // 0x00
    Holder_140702470* holder;       // 0x08
};

void* PackageDataArray_GetAt_1406c09e0(void* array, uint32_t index, void* key);
bool FUN_140db61a0(Target_140702470* t);
void FUN_140db50f0(Target_140702470* t);

class BGSProcedureTravel
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual void v9(Context_140702470* context);
    virtual void v10();
    virtual void FUN_140702470(Context_140702470* context);

    uint8_t array[0x20];            // 0x08
};

inline bool HasFlag_140702470(void* array, void* key)
{
    PackageData_140702470* data = (PackageData_140702470*)PackageDataArray_GetAt_1406c09e0(array, 1, key);
    if (data)
        return data->IsFlagged();
    return false;
}
void BGSProcedureTravel::FUN_140702470(Context_140702470* context)
{
    Actor_140702470* actor = context->holder->actor;
    if (!actor || !actor->v19())
        v9(context);
    if (HasFlag_140702470(array, context->entity->key))
    {
        Target_140702470* target = context->entity->target;
        if (FUN_140db61a0(target))
            FUN_140db50f0(target);
    }
}
}   // namespace f4m_140702470

// @f4 0x140702500
namespace f4m_140702500 {
class BGSProcedureTravel;

bool FUN_140702500(const BGSProcedureTravel*)
{
    return true;
}
}   // namespace f4m_140702500

// @f4 0x140702510
namespace f4m_140702510 {
class BGSProcedureTravel; // src: RTTI
class IProcedure;         // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* FUN_141b41d40( BSFixedString* outStr, const char* text );
extern "C" void           FUN_141b41fc0( BSFixedString* dst, const BSFixedString* src );
extern "C" void           FUN_141b41e60( BSFixedString* str );
extern "C" void           FUN_141b10830( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           FUN_140010200(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void FUN_140012400( ProcedureFactoryTable* table );
extern "C" int  FUN_142936bcc( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    FUN_141b41fc0( this, FUN_141b41d40( &temp, text ) );
    FUN_141b41e60( &temp );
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

extern "C" ProcedureFactoryManager* FUN_140012080();

extern "C" BSFixedString DAT_1458ceba0;
extern "C" uint64_t      DAT_145a05910;
extern "C" uint32_t      DAT_145a05918;
extern "C" void          DAT_142bbbd80();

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
    DAT_1458ceba0.Assign( "Travel" );

    if ( ( DAT_145a05918 & 1 ) == 0 )
    {
        DAT_145a05918 |= 1;
        void* self = new ( &DAT_145a05910 )
            AutoRegisterFactory<ProcedureTravelCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &FUN_140012080()->table;
        uint32_t               crc;
        FUN_141b10830( &crc, DAT_1458ceba0.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !FUN_140010200( table, table->entries, hash, &DAT_1458ceba0, &self, &existing ) )
        {
            FUN_140012400( table );
        }
        new ( &DAT_145a05910 ) AutoRegisterCreator<BGSProcedureTravel, ProcedureFactoryManager>();
        FUN_142936bcc( &DAT_142bbbd80 );
    }
}
}   // namespace f4m_140702510

// @f4 0x140702640
namespace f4m_140702640 {
struct Object
{
	void** pVtable;
	volatile unsigned __int64 u8;
	volatile unsigned __int64 u10;
	volatile unsigned __int64 u18;
	volatile unsigned __int64 u20;
	volatile unsigned short u28;
};
extern void* DAT_142cf94b8[];

Object* FUN_140702640(Object* apThis)
{
	apThis->pVtable = DAT_142cf94b8;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u28 = 0;
	apThis->u20 = 1;
	return apThis;
}
}   // namespace f4m_140702640

// @f4 0x140702670
namespace f4m_140702670 {
extern "C" void* DAT_142cf94b8;
extern "C" void* DAT_142c49808;
extern "C" void FUN_1407026c0(void* self);

struct RefCounted_140702670 {
    void* vtable;
    volatile long refCount;
};

struct BGSProcedureTravelExecState_140702670 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    RefCounted_140702670* unk18;
};

extern "C" void FUN_140702670(BGSProcedureTravelExecState_140702670* self)
{
    self->vtable = &DAT_142cf94b8;
    FUN_1407026c0(self);
    RefCounted_140702670* p = self->unk18;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            typedef void (*DtorFn)(RefCounted_140702670*, int);
            reinterpret_cast<DtorFn>(vt[0])(p, 1);
        }
    }
    self->vtable = &DAT_142c49808;
}
}   // namespace f4m_140702670

// @f4 0x1407026c0
namespace f4m_1407026c0 {
// Object held at this+8; its vtable slot 23 yields the pending travel handle.
class TravelPendingState {
public:
    virtual void* virt00();
    virtual void* virt01();
    virtual void* virt02();
    virtual void* virt03();
    virtual void* virt04();
    virtual void* virt05();
    virtual void* virt06();
    virtual void* virt07();
    virtual void* virt08();
    virtual void* virt09();
    virtual void* virt10();
    virtual void* virt11();
    virtual void* virt12();
    virtual void* virt13();
    virtual void* virt14();
    virtual void* virt15();
    virtual void* virt16();
    virtual void* virt17();
    virtual void* virt18();
    virtual void* virt19();
    virtual void* virt20();
    virtual void* virt21();
    virtual void* virt22();
    virtual void* TakePendingHandle();
};

// Handle returned by the travel lookup; its vtable slot 2 releases the pending state.
class TravelHandleOwner {
public:
    virtual void virt00();
    virtual void virt01();
    virtual void ReleasePending(TravelPendingState* pending);
};

extern "C" {
void* FUN_140005480();
TravelHandleOwner* FUN_140004370(void* context, void* pendingHandle);
}

class BGSProcedureTravelExecState {
public:
    void* unk00;
    TravelPendingState* pending;
    char unk10[0x19];
    bool released;

    void ResetTravel();
};

// BGSProcedureTravelExecState, virtual function slot 2.  src: reasoned name
void BGSProcedureTravelExecState::ResetTravel()
{
    TravelPendingState* pending = this->pending;
    if (pending) {
        void* handle = pending->TakePendingHandle();
        void* context = FUN_140005480();
        TravelHandleOwner* owner = FUN_140004370(context, handle);
        if (owner)
            owner->ReleasePending(pending);
        this->pending = nullptr;
        this->released = false;
        return;
    }

    this->pending = nullptr;
    this->released = false;
}
}   // namespace f4m_1407026c0

// @f4 0x140702750
namespace f4m_140702750 {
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
void FUN_140702750(Self* self, SourceObject* pSource)
{
    void* pResult = pSource->m_pVTable->slot1(pSource);

    self->m_uField10 = 0;
    self->m_uField20 = 1;
    self->m_pField08 = pResult;
    self->m_bField28 = false;
    self->m_bField29 = false;
}
}   // namespace f4m_140702750

// @f4 0x140702790
namespace f4m_140702790 {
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

unsigned int FUN_140db8920(Type2_0*);
unsigned __int64 FUN_140704470(unsigned __int64, Arg1*, unsigned int);
unsigned __int64 FUN_140703d40(unsigned __int64, Arg1*, unsigned int);
unsigned __int64 FUN_140702c70(unsigned __int64, Arg1*, unsigned int);

unsigned __int64 FUN_140702790(unsigned __int64 auiArg0, Arg1* apArg1, unsigned char auiArg2)
{
	Type2_0* v0 = (Type2_0*)apArg1->p0->p0;
	unsigned __int64 v1;
	v1 = (unsigned __int64)apArg1->p0;
	if (apArg1->p0->p0->u300)
	{
	unsigned int r0 = FUN_140db8920(v0);
	if ((unsigned int)r0)
	{
	if ((unsigned int)r0 != 1)
	{
	if (((unsigned int)r0 + 0xfffffffe) > 1)
	{
	return (unsigned int)r0 + 0xfffffffe;
	}
	return FUN_140704470(auiArg0, apArg1, (unsigned char)((unsigned char)auiArg2));

	}
	return FUN_140703d40(auiArg0, apArg1, (unsigned char)((unsigned char)auiArg2));

	}
	unsigned __int64 r3 = FUN_140702c70(auiArg0, apArg1, (unsigned char)((unsigned char)auiArg2));
	v1 = r3;
	}
	return v1;
}
}   // namespace f4m_140702790

// @f4 0x140702830
namespace f4m_140702830 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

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

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long m_refCount;   // 08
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
    virtual void vf0b();
    // src: reasoned name (slot 12, writes a pathing request smart pointer)
    virtual void WriteRequest(const BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamSaveGame); constructor and destructor are out of line
struct PathingStreamSaveGame
{
    void FUN_140f3fe10(BGSSaveGameBuffer* buffer);                // constructor
    void FUN_140f3fe30();                                         // destructor

    BSPathingStreamWrite& Stream() { return *reinterpret_cast<BSPathingStreamWrite*>(this); }

    void* m_vtable;                 // 00
    BGSSaveGameBuffer* m_buffer;    // 08
};

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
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
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    // src: reasoned name (slot 23, the type name saved before the location)
    virtual const BSFixedString& GetSaveTypeName() const;
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;       // slot 24
};

// src: RTTI (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
};

// stand-in: the base of IPackageDataAIWorldLocationHandle ahead of its IPackageData part
class IPackageDataAIWorldLocationHandleBase
{
public:
    virtual ~IPackageDataAIWorldLocationHandleBase();
};

// src: RTTI (IPackageDataAIWorldLocationHandle)
class IPackageDataAIWorldLocationHandle : public IPackageDataAIWorldLocationHandleBase, public IPackageData
{
};

// src: PC_PDB_2019 (BGSPackageDataList)
class BGSPackageDataList
{
public:
    uint8_t GetUIDForData(const IPackageData* data) const;

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CustomActorPackageData)
class CustomActorPackageData
{
public:
    void* m_vtable;                     // 00 (ActorPackageData)
    BGSPackageDataList PackageData;     // 08
    void* pProcedureExecState;          // 20
};

class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);   // slot 6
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
    stream.FUN_140f3fe10(apSaveGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest(spRequest);
    stream.Stream().WriteRequest(sprequest);
    apSaveGameBuffer->Write(bTriggeredLandingProcedure);
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.FUN_140f3fe30();
}
}   // namespace f4m_140702830

// @f4 0x140702a00
namespace f4m_140702a00 {
// src: symbol map (BSFixedString); constructor and destructor are out of line
class BSFixedString
{
public:
    void FUN_141b41ca0();       // constructor (empty string)
    void FUN_141b41e60();       // destructor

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
    void FUN_140d06d40(BSFixedString& string);                     // loads a pooled string
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: RTTI (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
};

// stand-in: the base of IPackageDataAIWorldLocationHandle ahead of its IPackageData part
class IPackageDataAIWorldLocationHandleBase
{
public:
    virtual ~IPackageDataAIWorldLocationHandleBase();
};

// src: RTTI (IPackageDataAIWorldLocationHandle)
class IPackageDataAIWorldLocationHandle : public IPackageDataAIWorldLocationHandleBase, public IPackageData
{
};

// src: PC_PDB_2019 (BGSPackageDataList)
class BGSPackageDataList
{
public:
    IPackageData* GetByUID(uint8_t uid) const;

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CustomActorPackageData)
class CustomActorPackageData
{
public:
    void* m_vtable;                     // 00 (ActorPackageData)
    BGSPackageDataList PackageData;     // 08
    void* pProcedureExecState;          // 20
};

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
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
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    // src: reasoned name (slot 25, reads the location back)
    virtual void LoadGame(BGSLoadFormBuffer* buffer);
};

// src: symbol map (IBSTCreator<IAIWorldLocation>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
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

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long m_refCount;   // 08
};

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
    void FUN_140f3fa20(BGSLoadGameBuffer* buffer);                // constructor
    void FUN_140f3fa40();                                         // destructor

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

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);   // slot 7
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
        string.FUN_141b41ca0();
        apLoadGameBuffer->FUN_140d06d40(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pDestination = location;
        string.FUN_141b41e60();
    }
    uint8_t uipackDataUID = 0xff;
    apLoadGameBuffer->LoadDataEndian(&uipackDataUID, sizeof(uipackDataUID), sizeof(uipackDataUID));
    pPackLocData = 0;
    if (apCustomData)
        pPackLocData = static_cast<IPackageDataAIWorldLocationHandle*>(apCustomData->PackageData.GetByUID(uipackDataUID));
    PathingStreamLoadGame stream;
    stream.FUN_140f3fa20(apLoadGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest;
    stream.Stream().ReadRequest(sprequest);
    spRequest = sprequest;
    if (apLoadGameBuffer->GetVersion() >= 0x2d)
        apLoadGameBuffer->LoadDataEndian(&bTriggeredLandingProcedure, sizeof(bTriggeredLandingProcedure), sizeof(bTriggeredLandingProcedure));
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.FUN_140f3fa40();
}
}   // namespace f4m_140702a00

// @f4 0x140702c50
namespace f4m_140702c50 {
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

    void FUN_140702c50(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::FUN_140702c50(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_140702c50
