// Functions of shared/ai/BGSProcedureActivate in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/AutoRegisterFactory.h"
#include "shared/BGSProcedureParamInfo.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/FactoryBase.h"
#include "shared/Form.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/IPackageData.h"
#include "shared/IProcedure.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "BSFixedString.h"
#include "shared/IProcedureTreeExecState.h"
#include "shared/BSPathingRequest.h"
#include "TESObjectREFR.h"
#include "BSTArray_inst.h"
#include "shared/IBSTCreator.h"
#include "AITimeStamp.h"
#include "Actor.h"
#include "types/IAITarget.h"
#include "types/CustomActorPackageData.h"
#include "shared/BGSPackageDataList.h"
#include "types/BGSProcedureTravelExecState.h"
#include "types/BGSKeyword.h"
#include "types/TBO_InstanceData.h"
#include "types/TESRace.h"
#include "types/ExtraDataList.h"
#include "enums/BSContainer.h"
#include "types/BGSAnimationSubGraphDataSingleton.h"

// @f4 0x1406c38a0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSProcedureActivate_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1406c38c0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSProcedureActivate_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSProcedureActivate_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x1406c3900  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSProcedureActivate_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1406c3910  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureActivate_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureActivate_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureActivate_lambda_3917b636_operator_call

// @f4 0x1406c3960  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureActivate_lambda_4b841932_operator_call {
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

bool BGSProcedureActivate_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSProcedureActivate_lambda_4b841932_operator_call

// @f4 0x1406c39b0  shared/ai/BGSProcedureActivate.cpp:135
namespace ns_BGSProcedureActivate_GetNumParamsExpected {
// src: RTTI .?AVBGSProcedureActivate@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureActivate {
public:
    virtual uint32_t GetNumParamsExpected();  // vtable slot 17
};

// Returns the constant 2 for this class.
uint32_t BGSProcedureActivate::GetNumParamsExpected()
{
    return 2;
}
}   // namespace ns_BGSProcedureActivate_GetNumParamsExpected

// @f4 0x1406c39c0  shared/ai/BGSProcedureActivate.cpp:226
namespace ns_BGSProcedureActivate_InitExecState {
// src: PC_PDB_2019 0x1406c39c0 (declaration types; members are read and written at byte offsets)

uint8_t* BGSProcedureBase_ParameterArray_GetParam_2(uint8_t*, uint32_t, uint8_t*);
void BGSProcedureActivateExecState_SetLocationFromTarget(uint8_t*, uint8_t*);

void BGSProcedureActivate_InitExecState(uint8_t* self, uint8_t* arContext)
{
    uint64_t targContext[2];
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint32_t v4;
    uint8_t* v5;
    uint8_t* v6;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    uint8_t* param;
    uint64_t t6;
    uint64_t t7;
    uint64_t r8;
    uint8_t* t9;
    uint64_t t10;
    uint64_t t11;
    uint64_t r12;
    uint64_t t13;
    uint64_t t14;
    uint64_t t15;
    uint8_t* param2;
    t0 = *(uint64_t*)(arContext);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8);
    t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    t3 = *(uint64_t*)(arContext + 0x8);
    *(uint64_t*)(targContext) = t2;
    *(uint64_t*)((uint8_t*)targContext + 0x8) = t1;
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x30) == (uint64_t)0)) {
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x10);
        param = BGSProcedureBase_ParameterArray_GetParam_2((self + 0x8), 0, (uint8_t*)t4);
        if (((uint64_t)param != (uint64_t)0)) {
            v0 = (param - 0x8);
        } else {
            v0 = 0;
        }
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x30) = (uint64_t)v0;
        v1 = v0;
    } else {
        v1 = (uint8_t*)t2;
    }
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x38) == (uint64_t)0)) {
        t6 = *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x30);
        if ((t6 != (uint64_t)0)) {
            t7 = *(uint64_t*)((uint8_t*)(uint8_t*)t6);
            r8 = ((uint64_t (*)(uint64_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t7 + 0x28))(t6, ((uint8_t*)targContext));
            t9 = *(uint8_t**)((uint8_t*)(uint8_t*)t7 + 0x28);
            *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x38) = r8;
            v2 = (uint8_t*)r8;
        } else {
            v2 = v1;
        }
        v3 = v2;
    } else {
        v3 = v1;
    }
    t10 = *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x40);
    if ((t10 != (uint64_t)0)) {
        t11 = *(uint64_t*)((uint8_t*)(uint8_t*)t10);
        r12 = ((uint64_t (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)t11 + 0x98))(t10);
        if (((uint8_t)r12 == (uint8_t)0x0)) {
            if ((*(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x30) != (uint64_t)0)) {
                BGSProcedureActivateExecState_SetLocationFromTarget((uint8_t*)t3, arContext);
            }
        }
    } else {
        t13 = *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x30);
        if ((t13 != (uint64_t)0)) {
            BGSProcedureActivateExecState_SetLocationFromTarget((uint8_t*)t3, arContext);
        }
    }
    if (((int32_t)*(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x58) < 0)) {
        t14 = *(uint64_t*)(arContext);
        t15 = *(uint64_t*)((uint8_t*)(uint8_t*)t14 + 0x10);
        param2 = BGSProcedureBase_ParameterArray_GetParam_2((self + 0x8), 1, (uint8_t*)t15);
        if (((uint64_t)param2 != (uint64_t)0)) {
            v4 = *(uint32_t*)(param2 + 0x10);
            v5 = param2;
        } else {
            v4 = 1;
            v5 = 0;
        }
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x58) = v4;
        v6 = (uint8_t*)v4;
    } else {
        v6 = arContext;
    }
}
}   // namespace ns_BGSProcedureActivate_InitExecState

// @f4 0x1406c3aa0  shared/ai/BGSProcedureActivate.cpp:270
namespace ns_BGSProcedureActivate_InitActorLocation {
extern "C" void BGSVisitProceduresInitActorLocation_SetInitialLocation(void* self, void* arg);

struct VTable {
    void* unk00[9];
    void* func48;
    void* unk50[9];
    bool (*func98)(void*);
};

struct BGSProcedureActivate {
    VTable* vtable;
};

struct Inner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

struct BGSProcessContext {
    uint64_t rParams;
    Inner* rExecState;
};

extern "C" void BGSProcedureActivate_InitActorLocation(BGSProcedureActivate* self, BGSProcessContext* arContext, void* arVisitor)
{
    Inner* inner = arContext->rExecState;
    void* obj40 = inner->unk40;
    bool flag = false;
    if (obj40 != nullptr) {
        VTable* vt = *reinterpret_cast<VTable**>(obj40);
        flag = vt->func98(obj40);
    }
    if (!flag) {
        VTable* vt = self->vtable;
        reinterpret_cast<void (*)(BGSProcedureActivate*, BGSProcessContext*)>(vt->func48)(self, arContext);
    }
    void* obj40b = inner->unk40;
    if (obj40b != nullptr) {
        VTable* vt = *reinterpret_cast<VTable**>(obj40b);
        if (vt->func98(obj40b)) {
            BGSVisitProceduresInitActorLocation_SetInitialLocation(arVisitor, inner->unk40);
        }
    }
}
}   // namespace ns_BGSProcedureActivate_InitActorLocation

// @f4 0x1406c3b20  shared/ai/BGSProcedureActivate.cpp:297
namespace ns_BGSProcedureActivate_Process {
extern "C" void BGSProcedureActivateExecState_Process(void* self, void* arg);

struct BGSProcedureActivate {
    void* vtable;
};

struct Inner {
    uint8_t unk00[0x30];
    void* unk30;
    void* unk38;
    void* unk40;
};

struct BGSProcessContext {
    uint8_t unk00[8];
    Inner* rExecState;
};

extern "C" void BGSProcedureActivate_Process(BGSProcedureActivate* self, BGSProcessContext* arContext)
{
    Inner* inner = arContext->rExecState;
    if (inner->unk30 != nullptr && inner->unk38 != nullptr && inner->unk40 != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(inner->unk40);
        if (reinterpret_cast<bool(*)(void*)>(vtbl[0x13])(inner->unk40)) {
            BGSProcedureActivateExecState_Process(inner, arContext);
            return;
        }
    }
    void** vtbl2 = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(void*, void*)>(vtbl2[9])(self, arContext);
    BGSProcedureActivateExecState_Process(inner, arContext);
}
}   // namespace ns_BGSProcedureActivate_Process

// @f4 0x1406c3b90  shared/ai/BGSProcedureActivate.cpp:140
namespace ns_BGSProcedureActivate_InitSDM {
class BGSProcedureActivate; // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureActivate, IProcedure>     ProcedureActivateCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes;
extern "C" uint64_t      autoRegBGSProcedureActivate;
extern "C" uint32_t      S17_BGSProcedureActivate;
extern "C" void          atexit_BGSProcedureActivate_InitSDM_autoRegBGSProcedureActivate();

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

void RegisterProcedureActivateFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes.Assign( "Activate" );

    if ( ( S17_BGSProcedureActivate & 1 ) == 0 )
    {
        S17_BGSProcedureActivate |= 1;
        void* self = new ( &autoRegBGSProcedureActivate )
            AutoRegisterFactory<ProcedureActivateCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedureActivate ) AutoRegisterCreator<BGSProcedureActivate, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedureActivate_InitSDM_autoRegBGSProcedureActivate );
    }
}
}   // namespace ns_BGSProcedureActivate_InitSDM

// @f4 0x1406c3cc0  shared/ai/BGSProcedureActivate.cpp:1318
namespace ns_BGSProcedureActivateExecState_ctor {
struct BGSProcedureActivateExecState
{
	void** pVtable;
	void** pVtable8;
	void** pVtable10;
	volatile unsigned __int64 u18;
	volatile unsigned __int64 u20;
	volatile unsigned char u28;
	char pad29[0x7];
	volatile unsigned __int64 u30;
	volatile unsigned __int64 u38;
	volatile unsigned __int64 u40;
	volatile unsigned __int64 u48;
	volatile unsigned __int64 u50;
	volatile unsigned int u58;
	volatile unsigned int u5c;
	volatile unsigned int u60;
	volatile unsigned char u64;
};
extern void* BGSProcedureActivateExecState_vftable_BGSTypedItem[];
extern void* BGSProcedureActivateExecState_vftable_AttachReference[];
extern void* BGSProcedureActivateExecState_vftable_TESFurnitureEvent[];

BGSProcedureActivateExecState* BGSProcedureActivateExecState_ctor(BGSProcedureActivateExecState* apThis)
{
	apThis->pVtable = BGSProcedureActivateExecState_vftable_BGSTypedItem;
	apThis->pVtable8 = BGSProcedureActivateExecState_vftable_AttachReference;
	apThis->pVtable10 = BGSProcedureActivateExecState_vftable_TESFurnitureEvent;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u40 = 0;
	apThis->u48 = 0;
	apThis->u50 = 0;
	apThis->u5c = 0;
	apThis->u64 = 0;
	apThis->u58 = 0xffffffff;
	apThis->u60 = 0x10000;
	return apThis;
}
}   // namespace ns_BGSProcedureActivateExecState_ctor

// @f4 0x1406c3d20  shared/ai/BGSProcedureActivate.cpp:1325
namespace ns_BGSProcedureActivateExecState_Init_IAIWorldLocation {
struct BGSProcedureActivateExecState;

struct BGSProcedureActivateExecState
{
	char pad00[0x30];
	unsigned __int64 pActivateItem;
	unsigned __int64 pActivateObject;
	unsigned __int64 pLocation;
	char pad48[0x10];
	unsigned int iNumToActivate;
	unsigned int fActivateAnimTimer;
	unsigned char bActivateAnim;
	unsigned char bLocationIsExactForFurniture;
    void Init(unsigned __int64 auiArg1, int auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, bool auiArg5);
};

void BGSProcedureActivateExecState::Init(unsigned __int64 apActivateItem, int aiNumToActivate, unsigned __int64 apAcquireObject, unsigned __int64 apLocation, bool abLocationIsExactForFurniture)
{
	pActivateItem = apActivateItem;
	pActivateObject = apAcquireObject;
	pLocation = apLocation;
	iNumToActivate = (unsigned int)aiNumToActivate;
	fActivateAnimTimer = 0;
	bActivateAnim = 0;
	bLocationIsExactForFurniture = (unsigned char)((unsigned char)abLocationIsExactForFurniture);
}
}   // namespace ns_BGSProcedureActivateExecState_Init_IAIWorldLocation

// @f4 0x1406c3d50  shared/ai/BGSProcedureActivate.cpp:1339
namespace ns_BGSProcedureActivateExecState_Init_BGSProcessContext {
struct Object;

struct Object
{
	char pad00[0x30];
	unsigned __int64 u30;
	unsigned __int64 u38;
	char pad40[0x18];
	unsigned int u58;
	unsigned int u5c;
	unsigned char u60;
};

void BGSProcedureActivateExecState_SetLocationFromTarget();

void BGSProcedureActivateExecState_Init_BGSProcessContext(Object* apThis, void*, unsigned __int64 apActivateItem, int aiNumToActivate, unsigned __int64 apAcquireObject)
{
	apThis->u30 = apActivateItem;
	apThis->u58 = (unsigned int)aiNumToActivate;
	apThis->u5c = 0;
	apThis->u60 = 0;
	apThis->u38 = apAcquireObject;
	BGSProcedureActivateExecState_SetLocationFromTarget();
}
}   // namespace ns_BGSProcedureActivateExecState_Init_BGSProcessContext

// @f4 0x1406c3d80  shared/ai/BGSProcedureActivate.cpp:1427
namespace ns_BGSProcedureActivateExecState_dtor {
struct BGSProcedureActivateExecState;
class BSPathingRequest;
class Type2_20;
struct BSActorPathingMessageQueue;

struct BGSProcedureActivateExecState
{
	void** pVtable;
	void** pVtable8;
	void** pVtable10;
	BSActorPathingMessageQueue* DeferredPathHelper_spMessageQueue;
	Type2_20* DeferredPathHelper_spRequest;
	char pad28[0x20];
	BSPathingRequest* spRequest;
};

class BSPathingRequest
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

class Type2_20
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

struct BSActorPathingMessageQueue
{
	volatile long u0;
};

extern void* BGSProcedureActivateExecState_vftable_BGSTypedItem[];
extern void* BGSProcedureActivateExecState_vftable_AttachReference[];
extern void* BGSProcedureActivateExecState_vftable_TESFurnitureEvent[];
extern void* BSTEventSink_TESFurnitureEvent_vftable[];
extern void* BSTEventSink_AttachReference_Event_vftable[];
extern void* IProcedureTreeExecState_vftable[];
void BGSProcedureActivateExecState_RecycleChildren();
void BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue*, unsigned int);

void BGSProcedureActivateExecState_dtor(BGSProcedureActivateExecState* apThis)
{
	apThis->pVtable = BGSProcedureActivateExecState_vftable_BGSTypedItem;
	apThis->pVtable8 = BGSProcedureActivateExecState_vftable_AttachReference;
	apThis->pVtable10 = BGSProcedureActivateExecState_vftable_TESFurnitureEvent;
	BGSProcedureActivateExecState_RecycleChildren();
	BSPathingRequest* p482 = apThis->spRequest;
	if (p482)
	{
	if (!_InterlockedDecrement(&p482->u8))
	{
	p482->V0(1);
	}
	}
	Type2_20* p202 = apThis->DeferredPathHelper_spRequest;
	if (p202)
	{
	if (!_InterlockedDecrement(&p202->u8))
	{
	p202->V0(1);
	}
	}
	BSActorPathingMessageQueue* p182 = apThis->DeferredPathHelper_spMessageQueue;
	if (p182)
	{
	if (!_InterlockedDecrement(&p182->u0))
	{
	BSActorPathingMessageQueue_scalar_deleting_dtor(p182, 1);
	}
	}
	apThis->pVtable10 = BSTEventSink_TESFurnitureEvent_vftable;
	apThis->pVtable8 = BSTEventSink_AttachReference_Event_vftable;
	apThis->pVtable = IProcedureTreeExecState_vftable;
}
}   // namespace ns_BGSProcedureActivateExecState_dtor

// @f4 0x1406c3f40  shared/ai/BGSProcedureActivate.cpp:321
namespace ns_BGSProcedureActivateExecState_Process {

class TESBoundObject;

class IAIWorldLocation
{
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
    virtual void GetPreferSoftPathing();
    virtual void GetPathingOrientAtEndTolerance();
    virtual void GetWorldLocation();
    virtual void IsSpherical();
    virtual void GetAsRef();
    virtual bool IsValid() const;   // slot 0x98 / 8 = 19
};

class BGSProcessParams
{
public:
    Actor* GetActor() const { return pActor; }
    Actor* pActor;
};


class BGSProcessContext
{
public:
    void SetNodeFailed();

    BGSProcessParams& rParams;          // 0x00
    IProcedureTreeExecState& rExecState;// 0x08
    bool bNodeDone;                     // 0x10
    bool bNodeSucceeded;                // 0x11
    bool bSuccessCompletesPackage;      // 0x12
};

class BGSProcedureActivateExecState
{
public:
    void Process(BGSProcessContext& arContext);
protected:
    void ProcessHigh(BGSProcessContext& arContext);
    void ProcessLow(BGSProcessContext& arContext);
public:
    char pad00[0x30];
    IAITarget* pActivateItem;               // 0x30
    TESBoundObject* pActivateObject;        // 0x38
    const IAIWorldLocation* pLocation;      // 0x40
};

// src: PC_PDB_2019 0x1406c3f40
void BGSProcedureActivateExecState::Process(BGSProcessContext& arContext)
{
    if (pActivateItem && pActivateObject && pLocation && pLocation->IsValid())
    {
        switch (arContext.rParams.GetActor()->GetProcessLevel())
        {
        case 0:
        case 1:
            ProcessHigh(arContext);
            break;
        case 2:
        case 3:
            ProcessLow(arContext);
            break;
        }
    }
    else
    {
        arContext.SetNodeFailed();
    }
}
}   // namespace ns_BGSProcedureActivateExecState_Process

// @f4 0x1406c3fd0  shared/ai/BGSProcedureActivate.cpp:1587
namespace ns_BGSProcedureActivateExecState_SetExternalTarget {
class IAITarget;
struct BGSProcedureActivateExecState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t DeferredPathHelper_spMessageQueue;
    uint64_t DeferredPathHelper_spRequest;
    uint64_t unk28;
    void* pActivateItem;
    void SetExternalTarget(IAITarget* value);
};

void BGSProcedureActivateExecState::SetExternalTarget(IAITarget* apTarget) {
    pActivateItem = apTarget;
}
}   // namespace ns_BGSProcedureActivateExecState_SetExternalTarget

// @f4 0x1406c3fe0  shared/ai/BGSProcedureActivate.cpp:1599
struct RefCounted {
    void** vtable;
    long refCount;
};

extern "C" void BGSProcedureActivateExecState_SetPathRequest(uint8_t* self, RefCounted** src)
{
    RefCounted* incoming = *src;
    RefCounted* current = *reinterpret_cast<RefCounted**>(self + 0x48);
    if (incoming == current) {
        return;
    }
    if (incoming != nullptr) {
        _InterlockedIncrement(&incoming->refCount);
    }
    *reinterpret_cast<RefCounted**>(self + 0x48) = incoming;
    if (current != nullptr) {
        if (_InterlockedDecrement(&current->refCount) == 0) {
            void (*dtor)(RefCounted*, int) = reinterpret_cast<void (*)(RefCounted*, int)>(current->vtable[0]);
            dtor(current, 1);
        }
    }
}

// @f4 0x1406c4020  shared/ai/BGSProcedureActivate.cpp:1607
class CopiedReferencedObject {
public:
  virtual ~CopiedReferencedObject();
  long referenceCount;
};
// src: reasoned — copies an intrusive reference, releasing the previous output
// value.
void CopyObjectReference(const void *owner, CopiedReferencedObject **output) {
  CopiedReferencedObject *value =
      *reinterpret_cast<CopiedReferencedObject *const *>(
          static_cast<const uint8_t *>(owner) + 0x48);
  CopiedReferencedObject *previous = *output;
  if (value != previous) {
    if (value)
      _InterlockedIncrement(&value->referenceCount);
    *output = value;
    if (previous && _InterlockedDecrement(&previous->referenceCount) == 0)
      delete previous;
  }
}

// @f4 0x1406c4060  shared/ai/BGSProcedureActivate.cpp:1457
namespace ns_BGSProcedureActivateExecState_SaveGame {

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

// stand-in: the base of IAITarget ahead of its IPackageData part
class IAITargetBase
{
public:
    virtual ~IAITargetBase();
};




class TESBoundObject : public TESForm
{
};


// src: PC_PDB_2019 (BSTEventSink<AttachReference::Event>)
class AttachReferenceEventSink
{
public:
    virtual ~AttachReferenceEventSink();
};

// src: PC_PDB_2019 (BSTEventSink<TESFurnitureEvent>)
class TESFurnitureEventSink
{
public:
    virtual ~TESFurnitureEventSink();
};

// src: PC_PDB_2019 (BGSProcedureActivateExecState)
class BGSProcedureActivateExecState : public IProcedureTreeExecState, public AttachReferenceEventSink, public TESFurnitureEventSink
{
public:
    // src: PC_PDB_2019 (BGSProcedureActivateExecState::ActivationCompletionInfo)
    struct ActivationCompletionInfo
    {
        void SaveGame(BGSSaveFormBuffer* buffer);
    };

    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    uint8_t DeferredPathHelper[0x30 - 0x18];                // 18
    IAITarget* pActivateItem;                               // 30
    TESBoundObject* pActivateObject;                        // 38
    const IAIWorldLocation* pLocation;                      // 40
    BSTSmartPointer<BSPathingRequest> spRequest;            // 48
    ActivationCompletionInfo* pCompletionInfo;              // 50
    int32_t iNumToActivate;                                 // 58
    float fActivateAnimTimer;                               // 5c
    bool bActivateAnim;                                     // 60
    bool bLocationIsExactForFurniture;                      // 61
    bool bCheckedIfCanMaintainSpeedAtGoal;                  // 62
    bool bWalkingEnterFailed;                               // 63
    bool bFailedPathingToFurniture;                         // 64
};

// src: PC_PDB_2019 0x1406c4060
void BGSProcedureActivateExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData)
{
    bool bhasLocation = pLocation != 0;
    uint8_t uipackDataUID = 0xff;
    if (apCustomData) {
        const BGSPackageDataList& list = apCustomData->PackageData;
        uipackDataUID = list.GetUIDForData(pActivateItem);
    }
    apSaveGameBuffer->Write(uipackDataUID);
    apSaveGameBuffer->SaveFormID(pActivateObject, 0);
    apSaveGameBuffer->Write(bhasLocation);
    if (bhasLocation) {
        apSaveGameBuffer->SaveString(pLocation->GetSaveTypeName().QString(), 0);
        pLocation->SaveGame(apSaveGameBuffer);
    }
    apSaveGameBuffer->Write(iNumToActivate);
    apSaveGameBuffer->Write(fActivateAnimTimer);
    apSaveGameBuffer->Write(bActivateAnim);
    apSaveGameBuffer->Write(bLocationIsExactForFurniture);
    apSaveGameBuffer->Write(bCheckedIfCanMaintainSpeedAtGoal);
    apSaveGameBuffer->Write(bWalkingEnterFailed);
    PathingStreamSaveGame stream;
    stream.PathingStreamSaveGame_ctor(apSaveGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest(spRequest);
    stream.Stream().WriteRequest(sprequest);
    bool bhasCompletionInfo = pCompletionInfo != 0;
    apSaveGameBuffer->Write(bhasCompletionInfo);
    if (bhasCompletionInfo)
        pCompletionInfo->SaveGame(apSaveGameBuffer);
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.PathingStreamSaveGame_dtor();
}
}   // namespace ns_BGSProcedureActivateExecState_SaveGame

// @f4 0x1406c42d0  shared/ai/BGSProcedureActivate.cpp:1497
namespace ns_BGSProcedureActivateExecState_LoadGame {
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
extern uint32_t BSUntypedPointerHandle_21_5_hNull;      // the invalid handle value

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : m_handle(BSUntypedPointerHandle_21_5_hNull) {}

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

// stand-in: the base of IAITarget ahead of its IPackageData part
class IAITargetBase
{
public:
    virtual ~IAITargetBase();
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



typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> ProcedureTreeExecStateFactory;

extern const BSFixedString BGSTypedItem_TypeName_BGSProcedureTravelExecState;      // type name of the travel exec state


// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t formID);

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (TESBoundObject)
class TESBoundObject : public TESForm
{
};

// src: reasoned name (reads a form ID and looks the form up)
template <class T>
inline T* LoadForm(BGSLoadGameBuffer* buffer)
{
    uint32_t formID = 0;
    buffer->LoadFormID(formID);
    return dynamic_cast<T*>(TESForm::GetFormByNumericID(formID));
}

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019 (BSTEventSink<AttachReference::Event>)
class AttachReferenceEventSink
{
public:
    virtual ~AttachReferenceEventSink();
};

// src: PC_PDB_2019 (BSTEventSink<TESFurnitureEvent>)
class TESFurnitureEventSink
{
public:
    virtual ~TESFurnitureEventSink();
};

void AttachReference_RegisterSink(AttachReferenceEventSink* sink);              // registers an attach-reference sink
void TESObjectREFR_Events_RegisterForFurniture(TESFurnitureEventSink* sink);                 // registers a furniture event sink

// src: PC_PDB_2019 (BGSProcedureActivateExecState)
class BGSProcedureActivateExecState : public IProcedureTreeExecState, public AttachReferenceEventSink, public TESFurnitureEventSink
{
public:
    // src: PC_PDB_2019 (BGSProcedureActivateExecState::ActivationCompletionInfo)
    struct ActivationCompletionInfo
    {
        ActivationCompletionInfo() : eType(0) {}

        void* operator new(size_t size) { return GetMemoryManager().Allocate(size, 0, false); }

        // src: reasoned name (reads the completion info back)
        void LoadGame(BGSLoadGameBuffer* buffer)
        {
            buffer->LoadFormID(hActivateRef);
            buffer->LoadFormID(hTargetRef);
            buffer->LoadDataEndian(&eType, sizeof(eType), sizeof(eType));
        }

        BSPointerHandle<TESObjectREFR> hActivateRef;    // 00
        BSPointerHandle<TESObjectREFR> hTargetRef;      // 04
        int32_t eType;                                  // 08
    };

    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    uint8_t DeferredPathHelper[0x30 - 0x18];                // 18
    IAITarget* pActivateItem;                               // 30
    TESBoundObject* pActivateObject;                        // 38
    const IAIWorldLocation* pLocation;                      // 40
    BSTSmartPointer<BSPathingRequest> spRequest;            // 48
    ActivationCompletionInfo* pCompletionInfo;              // 50
    int32_t iNumToActivate;                                 // 58
    float fActivateAnimTimer;                               // 5c
    bool bActivateAnim;                                     // 60
    bool bLocationIsExactForFurniture;                      // 61
    bool bCheckedIfCanMaintainSpeedAtGoal;                  // 62
    bool bWalkingEnterFailed;                               // 63
    bool bFailedPathingToFurniture;                         // 64
};

// src: PC_PDB_2019 0x1406c42d0
void BGSProcedureActivateExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData)
{
    bool bhasLocation = false;
    uint8_t uipackDataUID = 0xff;
    apLoadGameBuffer->LoadDataEndian(&uipackDataUID, sizeof(uipackDataUID), sizeof(uipackDataUID));
    pActivateItem = 0;
    if (apCustomData)
        pActivateItem = static_cast<IAITarget*>(apCustomData->PackageData.GetByUID(uipackDataUID));
    pActivateObject = LoadForm<TESBoundObject>(apLoadGameBuffer);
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
    apLoadGameBuffer->LoadDataEndian(&iNumToActivate, sizeof(iNumToActivate), sizeof(iNumToActivate));
    apLoadGameBuffer->LoadDataEndian(&fActivateAnimTimer, sizeof(fActivateAnimTimer), sizeof(fActivateAnimTimer));
    apLoadGameBuffer->LoadDataEndian(&bActivateAnim, sizeof(bActivateAnim), sizeof(bActivateAnim));
    apLoadGameBuffer->LoadDataEndian(&bLocationIsExactForFurniture, sizeof(bLocationIsExactForFurniture), sizeof(bLocationIsExactForFurniture));
    apLoadGameBuffer->LoadDataEndian(&bCheckedIfCanMaintainSpeedAtGoal, sizeof(bCheckedIfCanMaintainSpeedAtGoal), sizeof(bCheckedIfCanMaintainSpeedAtGoal));
    apLoadGameBuffer->LoadDataEndian(&bWalkingEnterFailed, sizeof(bWalkingEnterFailed), sizeof(bWalkingEnterFailed));
    PathingStreamLoadGame stream;
    stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest;
    stream.Stream().ReadRequest(sprequest);
    spRequest = sprequest;
    bool bhasCompletionInfo;
    apLoadGameBuffer->LoadDataEndian(&bhasCompletionInfo, sizeof(bhasCompletionInfo), sizeof(bhasCompletionInfo));
    if (bhasCompletionInfo) {
        pCompletionInfo = new ActivationCompletionInfo;
        pCompletionInfo->LoadGame(apLoadGameBuffer);
        switch (pCompletionInfo->eType) {
        case 0:
            AttachReference_RegisterSink(this);
            break;
        case 1:
            TESObjectREFR_Events_RegisterForFurniture(this);
            break;
        }
    }
    bFailedPathingToFurniture = false;
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.PathingStreamLoadGame_dtor();
}
}   // namespace ns_BGSProcedureActivateExecState_LoadGame

// @f4 0x1406c4610  shared/ai/BGSProcedureActivate.cpp:1574
namespace ns_BGSProcedureActivateExecState_InitLoadGame {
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

// An object with an optional part at +0x40.  src: reasoned name
struct BGSProcedureActivateExecState {
    char unknown000[0x40];
    IAIWorldLocation* part;

    void BGSProcedureActivateExecState_InitLoadGame(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void BGSProcedureActivateExecState::BGSProcedureActivateExecState_InitLoadGame(Arg* apLoadGameBuffer)
{
    if (part)
        part->Handle(apLoadGameBuffer);
}
}   // namespace ns_BGSProcedureActivateExecState_InitLoadGame

// @f4 0x1406c6cf0  shared/ai/BGSProcedureActivate.cpp:1556
#pragma push_macro("LocalBSHandleRefObject")
namespace ns_BGSProcedureActivateExecState_ActivationCompletionInfo_SaveGame {
// addr: 0x1406c6cf0
// src: Fallout BGSProcedureActivateExecState::ActivationCompletionInfo::SaveGame (PC_PDB_2019 0x1406c6cf0)

#define LocalBSHandleRefObject BSHandleRefObject

class TESForm;
class LocalBGSSaveGameBuffer;

class LocalBSHandleRefObject
{
public:
    virtual ~LocalBSHandleRefObject();
    volatile long uiRefCountAndHandle;

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCountAndHandle) & 0x3ff) == 0)
            DeleteThis();
    }
    virtual void DeleteThis();
};

class LocalTESObjectREFR
{
public:
    uint8_t pad00[0x20];
    LocalBSHandleRefObject kHandleRef;
};

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t& handle, LocalTESObjectREFR*& out) throw();
// BGSSaveGameBuffer::SaveFormID
void BGSSaveGameBuffer_SaveFormID_TESForm(LocalBGSSaveGameBuffer* buffer, const TESForm* apForm, uint32_t auiFlags);
// BGSSaveGameBuffer::SaveDataEndian
void BGSSaveGameBuffer_SaveDataEndian(LocalBGSSaveGameBuffer* buffer, const void* apData, uint32_t auiSize, uint32_t auiCount, uint32_t auiFlags);

struct ObjectRefHandle
{
    uint32_t uiHandle;
};

struct LocalSP { LocalTESObjectREFR* p; };
inline LocalSP LocalGetSmartPointer(ObjectRefHandle aHandle)
{
    LocalSP spResult;
    spResult.p = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(aHandle.uiHandle, spResult.p);
    return spResult;
}

struct LocalActivationCompletionInfo
{
    ObjectRefHandle hActor;
    ObjectRefHandle hTarget;
    uint32_t eType;
    void Save(LocalBGSSaveGameBuffer* apSaveGameBuffer);
};

void LocalActivationCompletionInfo::Save(LocalBGSSaveGameBuffer* apSaveGameBuffer)
{
    LocalSP spActor = LocalGetSmartPointer(hActor);
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, (const TESForm*)spActor.p, 0);
    if (spActor.p)
        spActor.p->kHandleRef.DecRefCount();
    LocalSP spTarget = LocalGetSmartPointer(hTarget);
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, (const TESForm*)spTarget.p, 0);
    if (spTarget.p)
        spTarget.p->kHandleRef.DecRefCount();
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, &eType, 4, 4, 0);
}
}   // namespace ns_BGSProcedureActivateExecState_ActivationCompletionInfo_SaveGame
#pragma pop_macro("LocalBSHandleRefObject")

// @f4 0x1406c6de0  shared/ai/BGSProcedureActivate.cpp:1565
extern "C" void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(void* self, void* src);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, void* src, uint32_t size, uint32_t count);

extern "C" void BGSProcedureActivateExecState_ActivationCompletionInfo_LoadGame(void* self, void* writer)
{
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(writer, self);
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(writer, reinterpret_cast<uint8_t*>(self) + 4);
    BGSLoadGameBuffer_LoadDataEndian(writer, reinterpret_cast<uint8_t*>(self) + 8, 4, 4);
}

// @f4 0x1406c6e40  game/ai/AIProcess.h:1380
namespace ns_BGSProcedureActivate_lambda_6517d641_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureActivate_lambda_6517d641_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureActivate_lambda_6517d641_operator_call

// @f4 0x1406c6e70  game/ai/AIProcess.h:1395
namespace ns_BGSProcedureActivate_lambda_c53aa7e9_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureActivate_lambda_c53aa7e9_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureActivate_lambda_c53aa7e9_operator_call

// @f4 0x1406c6e90  shared/ai/BGSProcedureActivate.cpp:78
extern "C" int TESObjectREFR_GetInventoryObjectCount(void* self, void* ptr);

extern "C" int GetAmountToTake(void* self, void* ptr, int count)
{
    int result;
    if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xE0) == ptr) {
        result = 1;
    } else {
        result = TESObjectREFR_GetInventoryObjectCount(self, ptr);
    }
    if (result < count) {
        count = result;
    }
    return count;
}

// @f4 0x1406c6ed0  shared/ai/BGSProcedureActivate.cpp:90
namespace ns_IsDogmeatFetching {
class TESObjectREFR;

enum ENUM_FORM_ID : int
{
    kMISC = 0x1f,
    kNPC = 0x2d
};

class TESForm
{
public:
    virtual ~TESForm();

    unsigned char pad08[0x1a - 0x08];
    unsigned char cFormType;

    ENUM_FORM_ID GetFormType() const
    {
        return static_cast<ENUM_FORM_ID>(cFormType);
    }
};

class TESBoundObject : public TESForm
{
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};


class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);
};

class TESContainer
{
public:
    static bool ContainerCanHoldType(ENUM_FORM_ID aeType);
};


struct OBJ_REFR
{
    unsigned char pad00[0x20];
    TESBoundObject* objectReference;
};

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void UnknownVirtual1();
    virtual void UnknownVirtual2();
    virtual void UnknownVirtual3();
    virtual void UnknownVirtual4();
    virtual void UnknownVirtual5();
    virtual void UnknownVirtual6();
    virtual void UnknownVirtual7();
    virtual void UnknownVirtual8();
    virtual void UnknownVirtual9();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual11();
    virtual void UnknownVirtual12();
    virtual void UnknownVirtual13();
    virtual void UnknownVirtual14();
    virtual void UnknownVirtual15();
    virtual void UnknownVirtual16();
    virtual void UnknownVirtual17();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual19();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual21();
    virtual void UnknownVirtual22();
    virtual void UnknownVirtual23();
    virtual void UnknownVirtual24();
    virtual void UnknownVirtual25();
    virtual void UnknownVirtual26();
    virtual void UnknownVirtual27();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual29();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual31();
    virtual void UnknownVirtual32();
    virtual void UnknownVirtual33();
    virtual void UnknownVirtual34();
    virtual void UnknownVirtual35();
    virtual void UnknownVirtual36();
    virtual void UnknownVirtual37();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual39();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual41();
    virtual void UnknownVirtual42();
    virtual void UnknownVirtual43();
    virtual void UnknownVirtual44();
    virtual void UnknownVirtual45();
    virtual void UnknownVirtual46();
    virtual void UnknownVirtual47();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual49();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual51();
    virtual void UnknownVirtual52();
    virtual void UnknownVirtual53();
    virtual void UnknownVirtual54();
    virtual void UnknownVirtual55();
    virtual void UnknownVirtual56();
    virtual void UnknownVirtual57();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual59();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual61();
    virtual void UnknownVirtual62();
    virtual void UnknownVirtual63();
    virtual void UnknownVirtual64();
    virtual void UnknownVirtual65();
    virtual void UnknownVirtual66();
    virtual void UnknownVirtual67();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual69();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual71();
    virtual void UnknownVirtual72();
    virtual void UnknownVirtual73();
    virtual void UnknownVirtual74();
    virtual void UnknownVirtual75();
    virtual void UnknownVirtual76();
    virtual void UnknownVirtual77();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual79();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual81();
    virtual void UnknownVirtual82();
    virtual void UnknownVirtual83();
    virtual void UnknownVirtual84();
    virtual void UnknownVirtual85();
    virtual void UnknownVirtual86();
    virtual void UnknownVirtual87();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual89();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual91();
    virtual void UnknownVirtual92();
    virtual void UnknownVirtual93();
    virtual void UnknownVirtual94();
    virtual void UnknownVirtual95();
    virtual void UnknownVirtual96();
    virtual void UnknownVirtual97();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtual99();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual101();
    virtual void UnknownVirtual102();
    virtual void UnknownVirtual103();
    virtual void UnknownVirtual104();
    virtual void UnknownVirtual105();
    virtual void UnknownVirtual106();
    virtual void UnknownVirtual107();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual109();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual111();
    virtual void UnknownVirtual112();
    virtual void UnknownVirtual113();
    virtual void UnknownVirtual114();
    virtual void UnknownVirtual115();
    virtual void UnknownVirtual116();
    virtual void UnknownVirtual117();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual119();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual121();
    virtual void UnknownVirtual122();
    virtual void UnknownVirtual123();
    virtual void UnknownVirtual124();
    virtual void UnknownVirtual125();
    virtual void UnknownVirtual126();
    virtual void UnknownVirtual127();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual129();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual131();
    virtual void UnknownVirtual132();
    virtual void UnknownVirtual133();
    virtual void UnknownVirtual134();
    virtual void UnknownVirtual135();
    virtual void UnknownVirtual136();
    virtual void UnknownVirtual137();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual139();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual141();
    virtual void UnknownVirtual142();
    virtual void UnknownVirtual143();
    virtual void UnknownVirtual144();
    virtual void UnknownVirtual145();
    virtual void UnknownVirtual146();
    virtual void UnknownVirtual147();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual149();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual151();
    virtual void UnknownVirtual152();
    virtual void UnknownVirtual153();
    virtual void UnknownVirtual154();
    virtual void UnknownVirtual155();
    virtual void UnknownVirtual156();
    virtual void UnknownVirtual157();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual159();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual161();
    virtual void UnknownVirtual162();
    virtual void UnknownVirtual163();
    virtual void UnknownVirtual164();
    virtual void UnknownVirtual165();
    virtual void UnknownVirtual166();
    virtual void UnknownVirtual167();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual169();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual171();
    virtual void UnknownVirtual172();
    virtual void UnknownVirtual173();
    virtual void UnknownVirtual174();
    virtual void UnknownVirtual175();
    virtual void UnknownVirtual176();
    virtual void UnknownVirtual177();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual179();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual181();
    virtual void UnknownVirtual182();
    virtual void UnknownVirtual183();
    virtual void UnknownVirtual184();
    virtual void UnknownVirtual185();
    virtual void UnknownVirtual186();
    virtual void UnknownVirtual187();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual189();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual191();
    virtual bool IsDead(bool abNotEssential) const;

    unsigned char pad08[0x50 - 0x08];
    IKeywordFormBase keywordForm; // IKeywordFormBase subobject at +0x50.
    unsigned char pad58[0xc0 - 0x58];
    OBJ_REFR data;
    unsigned char padE8[0x100 - 0xe8];
    ExtraDataList* spExtraList; // Stored pointer of the extra-list smart pointer.

    unsigned int GetInventoryObjectCount(const TESBoundObject* apObject) const;
};

class Actor : public TESObjectREFR
{
};

extern BGSKeyword* DogmeatKeyword_pForm;
extern BGSKeyword* DogmeatCanNotRetrieveKeyword_pForm;

namespace
{
// Whether sending Dogmeat to this target counts as a fetch: the object is a misc item, a dead actor or something a
// container can hold, exactly one is wanted, the dog has the fetch keyword and the target is not marked against it.
// src: PC_PDB_2019 0x1406c6ed0
bool IsDogmeatFetching(Actor& arActor, TESObjectREFR* apTarget, TESBoundObject* apActivateObject, int auiNumToActivate)
{
    bool bResult = false;
    if (apActivateObject)
    {
        const ENUM_FORM_ID formType = apActivateObject->GetFormType();
        if (formType == kMISC || (formType == kNPC && apTarget->IsDead(false)) || TESContainer::ContainerCanHoldType(formType))
        {
            const int count = apTarget->data.objectReference == apActivateObject
                ? 1 : static_cast<int>(apTarget->GetInventoryObjectCount(apActivateObject));
            const BGSKeyword* fetchKeyword = DogmeatKeyword_pForm;
            const BGSKeyword* noFetchKeyword = DogmeatCanNotRetrieveKeyword_pForm;
            const BGSKeywordForm* targetKeywords = BGSKeywordForm::GetFormAsKeywordForm(apTarget->data.objectReference);
            if (count < auiNumToActivate)
                auiNumToActivate = count;
            if (auiNumToActivate == 1 && fetchKeyword)
            {
                const TBO_InstanceData* actorData = arActor.spExtraList->GetInstanceData();
                const IKeywordFormBase& actorKeywords = arActor.keywordForm;
                if (actorKeywords.HasKeyword(fetchKeyword, actorData))
                {
                    if (noFetchKeyword && targetKeywords)
                    {
                        const TBO_InstanceData* targetData = apTarget->spExtraList->GetInstanceData();
                        const IKeywordFormBase& targetKeywordForm = *targetKeywords;
                        if (!targetKeywordForm.HasKeyword(noFetchKeyword, targetData))
                            bResult = true;
                    }
                    else
                        bResult = true;
                }
            }
        }
    }
    return bResult;
}
}
}   // namespace ns_IsDogmeatFetching

// @f4 0x1406c7010  shared/ai/BGSProcedureActivate.cpp:359
namespace ns_NeedToExitPowerArmorToUseTarget {
extern "C" long _InterlockedExchangeAdd(volatile long* Addend, long Value);

struct Actor;
struct RefInterface;

struct BGSKeyword {
    unsigned char unk00;
};

struct Handle {
    unsigned char unk00;
};

struct RefVtable {
    void* unk00;
    void (*release)(RefInterface* self);
};

struct RefInterface {
    RefVtable* vtable;
    volatile long refCount;

    void DecRef()
    {
        unsigned int newRefCount = (unsigned int)_InterlockedExchangeAdd(&refCount, -1) - 1;
        if ((newRefCount & 0x3ff) == 0)
            vtable->release(this);
    }
};

struct NiPointerHolder {
    unsigned char unk00[0x20];
    RefInterface ref;
};

struct SmartHolder {
    NiPointerHolder* p;
};

struct ActorRef {
    NiPointerHolder* volatile object;
};

struct ActorVtable {
    unsigned char unk00[0x488];
    TESRace* (*getRace)(Actor* self);
};

struct Actor {
    ActorVtable* vtable;
    unsigned char unk08[0x410];
    TESRace* pRace;
};


class ScrapHeap;
struct BSScrapArrayAllocator {
    void* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};


struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct AllocatorFunctor {
    void* vtable;
    BSScrapArrayAllocator* allocator;
};

struct BSFixedString {
    void* pData;
    void* unk08;

    ~BSFixedString();
};

struct Interaction {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
    unsigned char unk1c[0xc];
    BSFixedString text;
};

struct SubInteraction {
    unsigned char unk00[0x20];
};

struct EVENT_COLLECT_FILTER {
    unsigned int AnimationFilter;
    unsigned char bDefaultCheckConditions;
    unsigned char unk05[3];
};

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;

bool PowerArmor_QActorInPowerArmor(Actor& actor);
BGSKeyword* PowerArmor_GetPreventCoreStealingKeyword();
bool TESObjectREFR_WornHasKeyword(Actor* actor, BGSKeyword* keyword);
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Handle& handle, ActorRef& pointer);
TESRace* PowerArmor_GetPowerArmorRace();
void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, AllocatorFunctor& functor, unsigned int itemSize, unsigned int count);
void EVENT_COLLECT_FILTER_ctor_TESIdleManager(EVENT_COLLECT_FILTER* filter);
unsigned int Actor_GetAnimationSex(Actor* actor);
void InteractionUtils_CollectInteractionData(TESRace* race, unsigned int sex, bool useAlt, unsigned int role, unsigned int id, Actor* actor, const NiPointerHolder& target, const EVENT_COLLECT_FILTER* filter, Array* array);
void AnimationSystemUtils_UtilsClipData_dtor(SubInteraction* item);
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* base);

// `anonymous namespace'::NeedToExitPowerArmorToUseTarget(Actor& arActor,
// BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > ahTarget)
// src: PC_PDB_2019 0x1406c7010
bool NeedToExitPowerArmorToUseTarget(Actor* arActor, Handle* ahTarget)
{
    bool result = false;

    if (PowerArmor_QActorInPowerArmor(*arActor))
    {
        BGSKeyword* keyword = PowerArmor_GetPreventCoreStealingKeyword();
        if (!TESObjectREFR_WornHasKeyword(arActor, keyword))
        {
            unsigned long long zero = 0;

            EVENT_COLLECT_FILTER filter;
            ActorRef sptarget;
            sptarget.object = (NiPointerHolder*)zero;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(*ahTarget, sptarget);

            TESRace* actorRace = arActor->vtable->getRace(arActor);
            TESRace* powerRace = PowerArmor_GetPowerArmorRace();
            TESRace* race;
            if (actorRace == powerRace)
                race = arActor->pRace;
            else
                race = PowerArmor_GetPowerArmorRace();

            Array entryData;
            entryData.allocator.pScrapHeap = (void*)zero;
            entryData.allocator.pBuffer = (void*)zero;
            entryData.allocator.uiAllocSize = (unsigned int)zero;
            BSTArrayBase_ctor(&entryData.base);

            AllocatorFunctor functor;
            functor.vtable = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            functor.allocator = &entryData.allocator;
            BSTArrayBase_InitialReserve(&entryData.base, functor, 9, 0x38);

            EVENT_COLLECT_FILTER_ctor_TESIdleManager(&filter);

            SmartHolder smartObject; smartObject.p = sptarget.object;

            if (race)
            {
                InteractionUtils_CollectInteractionData(race, Actor_GetAnimationSex(arActor), false, BGSAnimationSubGraphDataSingleton::SGR_FURNITURE, 0x8a, arActor, *smartObject.p, &filter, &entryData);
            }

            unsigned int count = entryData.base.size;
            if (count != 0)
                result = true;

            if (entryData.allocator.pBuffer)
            {
                if (count != 0)
                {
                    Interaction* item = (Interaction*)entryData.allocator.pBuffer;
                    for (unsigned int i = 0; i != count; ++i)
                    {
                        item->text.~BSFixedString();
                        SubInteraction* sub = (SubInteraction*)item->allocator.pBuffer;
                        if (sub)
                        {
                            unsigned int subCount = item->base.size;
                            for (unsigned int j = 0; j < subCount; ++j)
                                AnimationSystemUtils_UtilsClipData_dtor(&sub[j]);
                            BSScrapArrayAllocator_Deallocate(&item->allocator);
                            item->base.size = (unsigned int)zero;
                        }
                        BSTArrayBase_dtor(&item->base);
                        ++item;
                    }
                }
                BSScrapArrayAllocator_Deallocate(&entryData.allocator);
                entryData.base.size = (unsigned int)zero;
            }
            BSTArrayBase_dtor(&entryData.base);

            if (smartObject.p)
                smartObject.p->ref.DecRef();
        }
    }

    return result;
}
}   // namespace ns_NeedToExitPowerArmorToUseTarget

// @f4 0x1406c7320  shared/ai/BGSProcedureActivate.cpp:1616
namespace ns_UnitTestBGSProcedureActivate {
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
    extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes;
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
    const BSFixedString& k = BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes;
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
}   // namespace ns_UnitTestBGSProcedureActivate

// @f4 0x1406c73e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureActivate_lambda_40c3882f_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureActivate_lambda_40c3882f_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureActivate_lambda_40c3882f_operator_call

// @f4 0x1406c7460  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureActivate_lambda_28bfd9d2_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureActivate_lambda_28bfd9d2_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureActivate_lambda_28bfd9d2_operator_call

// @f4 0x1406c74f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureActivate_lambda_847c6c16_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProcedureActivate_lambda_847c6c16_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureActivate_lambda_847c6c16_operator_call

// @f4 0x1406c7510  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureActivate_lambda_847c6c16_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedureActivate_lambda_847c6c16_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureActivate_lambda_847c6c16_helper_func_cdecl

// @f4 0x1406c7560  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureActivate_lambda_0bf337fb_operator_call {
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

bool BGSProcedureActivate_lambda_0bf337fb_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSProcedureActivate_lambda_0bf337fb_operator_call

// @f4 0x1406c75b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureActivate_lambda_0bf337fb_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureActivate_lambda_0bf337fb_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcedureActivate_lambda_0bf337fb_helper_func_cdecl

// @f4 0x1406c7650  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureActivate_lambda_5a653488_operator_call {
uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& arEquippedItem)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(arEquippedItem.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureActivate_lambda_5a653488_operator_call

// @f4 0x1406c7690  game/ai/AIProcess.h:1453
namespace ns_BGSProcedureActivate_lambda_c221730b_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSProcedureActivate_lambda_c221730b_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureActivate_lambda_c221730b_operator_call

// @f4 0x1406c76d0  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureActivate_lambda_0f4d0e17_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureActivate_lambda_0f4d0e17_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureActivate_lambda_0f4d0e17_operator_call

// @f4 0x1406c7700  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSProcedureActivate {
class BGSProcedureActivate;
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
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureActivate, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureActivate, IProcedure > {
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
class AutoRegisterCreator<BGSProcedureActivate, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureActivate, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureActivate, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureActivate, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureActivate

// @f4 0x1406c7750  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGSProcedureActivate {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_BGSProcedureActivate;

FactoryBase* BSTSingletonImplicit_QInstance_IProcedure(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSProcedureActivate(AutoRegisterFactory* object, void* aIdentifier) {
    object->vtable = &AutoRegisterFactory_vftable_BGSProcedureActivate;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_IProcedure(object);
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(&base->field_08, aIdentifier, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedureActivate

// @f4 0x1406c77a0
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureActivateParamTypes_ctor {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureActivateParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureActivateParamTypes[];  // src: RTTI (the template argument)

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

template BGSProcedureTyped<BGSProcedureBase, kProcedureActivateParamTypes>::BGSProcedureTyped();
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureActivateParamTypes_ctor

// @f4 0x1406c7880  shared/ai/BGSProcedureActivate.h:67
namespace ns_BGSProcedureActivate_ctor {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureActivate)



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
class BGSProcedureActivate : public BGSProcedureBase
{
public:
    BGSProcedureActivate();
};

BGSProcedureActivate::BGSProcedureActivate()
{
}
}   // namespace ns_BGSProcedureActivate_ctor

// @f4 0x1406c7940
namespace ns_BGSDeferredPathHelper_dtor {
struct BSActorPathingMessageQueue
{
    long uiRefCount;
};

struct BSPathingRequest
{
    virtual void unk00(int flags) = 0;

    long uiRefCount;
};

struct BGSDeferredPathHelper
{
    BSActorPathingMessageQueue* spMessageQueue;
    BSPathingRequest* spRequest;
};

void BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue* shared, int destroy);

void BGSDeferredPathHelper_dtor(BGSDeferredPathHelper* holder)
{
    BSPathingRequest* inner = holder->spRequest;
    if (inner != 0)
    {
        if (_InterlockedDecrement(&inner->uiRefCount) == 0)
            inner->unk00(1);
    }

    BSActorPathingMessageQueue* shared = holder->spMessageQueue;
    if (shared != 0)
    {
        if (_InterlockedDecrement(&shared->uiRefCount) == 0)
            BSActorPathingMessageQueue_scalar_deleting_dtor(shared, 1);
    }
}
}   // namespace ns_BGSDeferredPathHelper_dtor

// @f4 0x1406c79d0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureActivate {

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
//   AutoRegisterCreator<BGSProcedureActivate, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureActivate_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureActivate

// @f4 0x1406c7a20
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureActivate {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureActivate(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureActivate

// @f4 0x1406c7a70
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureActivateParamTypes {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_dtor_kProcedureActivateParamTypes(void* apArg1, int apArg2)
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
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureActivateParamTypes

// @f4 0x1406c7ad0
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureActivateExecState {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSProcedureActivateExecState(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureActivateExecState

// @f4 0x1406c7b20
namespace ns_BSTDerivedCreator_BGSProcedureActivate_IProcedure_scalar_deleting_dtor {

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
//   BSTDerivedCreator<BGSProcedureActivate, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureActivate_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_BGSProcedureActivate_IProcedure_scalar_deleting_dtor

// @f4 0x1406c7b70
namespace ns_BSTEventSink_AttachReference_Event_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_AttachReference_Event_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_AttachReference_Event_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_AttachReference_Event_vftable;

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
}   // namespace ns_BSTEventSink_AttachReference_Event_scalar_deleting_dtor

// @f4 0x1406c7bc0
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_TESFurnitureEvent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_TESFurnitureEvent_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_TESFurnitureEvent_vftable;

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

// @f4 0x1406c7c10
namespace ns_BGSProcedureActivate_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureActivate, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureActivate
{
public:
	virtual ~BGSProcedureActivate() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureActivate_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedureActivate::BGSProcedureActivate_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedureActivate::~BGSProcedureActivate();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedureActivate_scalar_deleting_dtor

// @f4 0x1406c7c70
namespace ns_BGSProcedureActivateExecState_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureActivateExecState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureActivateExecState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSProcedureActivateExecState_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSProcedureActivateExecState_scalar_deleting_dtor

// @f4 0x1406c7d70  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSProcedureActivate_IProcedure_Destroy(void*, IProcedure* product)
{
    delete product;
}
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406c7e10  bspathfinding/BSPathingSolution.h:583
struct BSPathingSolution_GetLastNode_BGSProcedureActivate_Param
{
    uint8_t unk00[0x90];
    uint64_t unk90;
    uint32_t unk98;
    uint8_t unk9c[0x04];
    uint32_t unk0a0;
};

extern "C" uint64_t BSPathingSolution_GetLastNode_BGSProcedureActivate(BSPathingSolution_GetLastNode_BGSProcedureActivate_Param* self)
{
    uint32_t count = self->unk0a0;

    if (count == 0)
    {
        return 0;
    }

    uint64_t index = (uint64_t)(count - 1);
    uint64_t base = self->unk90;
    return base + (index * 9 * 8);
}

// @f4 0x1406c7e30  shared/ai/Package.h:140
struct TESPackage
{
    unsigned __int64 unk00;
    unsigned __int64 SourceFiles;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned int PackData_iPackFlags;
    unsigned char GetMustComplete() const;
};
unsigned char TESPackage::GetMustComplete() const
{
    unsigned char bits = static_cast<unsigned char>(PackData_iPackFlags >> 2);
    return static_cast<unsigned char>(bits & 0x1ULL);
}

// @f4 0x1406c7e40  shared/ai/BGSProcedure.h:354
namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureActivateParamTypes {
extern const BGSProcedureParamInfo kProcedureActivateParamTypes_2[];

uint8_t BGSProcedureTyped_GetParamRequired_kProcedureActivateParamTypes(const void*, uint32_t iparamIndex)
{
    return kProcedureActivateParamTypes_2[iparamIndex].type;
}
}   // namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureActivateParamTypes

// @f4 0x1406c7e60  game/ai/ActorPackage.h:103
namespace ns_ActorPackage_GetUsePrefSpeed {
struct ActorPackage
{
    unsigned __int64 PackageLock;
    unsigned __int64 pPackage;
    unsigned __int64 pData;
    unsigned __int64 unk18;
    unsigned int fPackageStartTime;
    unsigned int iModifiedPackageFlag;
    unsigned char GetUsePrefSpeed() const;
};
unsigned char ActorPackage::GetUsePrefSpeed() const
{
    unsigned char bits = static_cast<unsigned char>(iModifiedPackageFlag >> 13);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_ActorPackage_GetUsePrefSpeed

// @f4 0x1406c7f30  game/ai/ActorState.h:46
extern "C" {
    bool ActorState_IsInFlyMoveState(void* param_rcx);
}

extern "C" bool ActorState_IsInFlyMoveState(void* param_rcx) {
    struct UnkStruct {
        uint64_t unk00;
        uint32_t field_8;
    };

    UnkStruct* self = (UnkStruct*)param_rcx;
    uint32_t val = self->field_8;
    bool result = ((val & 0x1c000) == 0x8000);

    return result;
}

// @f4 0x1406c7f50  bspathfinding/BSPathingSolution.h:737
namespace ns_BSPathingSolution_MakeSplineForNodes {
// A 72-byte entry with a sub-record at 0x38.
struct Entry
{
    uint8_t unk00[0x38];
    uint8_t sub[0x10]; // 0x38
};

void BSPathingSpline_SetKeys_NiPoint3(void* target, Entry* entry, void* sub, Entry* next, void* nextSub, bool flag);

struct BSPathingSolution
{
    void BSPathingSolution_MakeSplineForNodes(uint32_t index, void* target);

    uint8_t          unk00[0x90];
    Entry* CurrentPathingNodes_pBuffer; // 0x90
};

void BSPathingSolution::BSPathingSolution_MakeSplineForNodes(uint32_t auiFirstNodeIndex, void* arOutSpline)
{
    Entry* a = &CurrentPathingNodes_pBuffer[auiFirstNodeIndex];
    Entry* b = &CurrentPathingNodes_pBuffer[auiFirstNodeIndex + 1];
    BSPathingSpline_SetKeys_NiPoint3(arOutSpline, a, a->sub, b, b->sub, false);
}
}   // namespace ns_BSPathingSolution_MakeSplineForNodes

// @f4 0x1406c7fb0  shared/ai/BGSProcedure.h:342
namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureActivateParamTypes {
extern const BGSProcedureParamInfo kProcedureActivateParamTypes_2[];

const char* BGSProcedureTyped_QExpectedParamName_kProcedureActivateParamTypes(const void*, uint32_t iparamIndex)
{
    return kProcedureActivateParamTypes_2[iparamIndex].name;
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureActivateParamTypes

// @f4 0x1406c7fd0  shared/ai/BGSProcedure.h:336
extern "C" {
    extern void* kProcedureActivateParamTypes_0_pTypeCheck[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType_kProcedureActivateParamTypes(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return kProcedureActivateParamTypes_0_pTypeCheck[index];
}

// @f4 0x1406c7ff0  shared/ai/BGSProcedure.h:348
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureActivateParamTypes {
// BGSProcedureTyped_QExpectedParamTypeName_kProcedureActivateParamTypes: calls virtual function 1 of the object in entry a_index of the table kProcedureActivateParamTypes_0_pTypeCheck.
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

extern Entry kProcedureActivateParamTypes_0_pTypeCheck[];

struct Object {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_kProcedureActivateParamTypes(uint32_t a_index);
};

void Object::BGSProcedureTyped_QExpectedParamTypeName_kProcedureActivateParamTypes(uint32_t iparamIndex)
{
    kProcedureActivateParamTypes_0_pTypeCheck[iparamIndex].object->GetTypeName();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureActivateParamTypes

// @f4 0x1406c8010  game/ai/custompackages/CustomPackage.h:67
namespace ns_CustomActorPackageData_QPackageData {
struct CustomActorPackageData {
    uint64_t unk00;
    uint8_t unk08;
    void* QPackageData();
};

void* CustomActorPackageData::QPackageData() {
    return &unk08;
}
}   // namespace ns_CustomActorPackageData_QPackageData

// @f4 0x1406c8020  game/ai/ActorPackage.h:96
struct ActorPackage {
    uint64_t PackageLock;
    uint64_t pPackage;
    uint64_t pData;
    uint64_t unk18;
    uint64_t unk20;
    uint16_t iModifiedInterruptFlag;
    uint8_t ucActorPackageFlags;
    uint8_t ucPreferredSpeed;
    unsigned int QPreferredSpeed();
};

unsigned int ActorPackage::QPreferredSpeed() {
    return ucPreferredSpeed;
}

// @f4 0x1406c8030  shared/ai/BGSProcedure.h:313
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureActivateParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureActivateParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureActivateParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureActivateParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureActivateParamTypes_QType

// @f4 0x1406c8040  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_BGSProcedureActivateExecState_IProcedureTreeExecState_QType {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_BGSProcedureActivateExecState;

class BGSProcedureActivateExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureActivateExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureActivateExecState, IProcedureTreeExecState>::QType() const
{
    return BGSTypedItem_TypeName_BGSProcedureActivateExecState;
}
}   // namespace ns_BGSTypedItem_BGSProcedureActivateExecState_IProcedureTreeExecState_QType

// @f4 0x1406c8050  shared/ai/BGSProcedure.h:314
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureActivateParamTypes_QTypeS {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes[];

void* BGSProcedureTyped_BGSProcedureBase_kProcedureActivateParamTypes_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureActivateParamTypes_QTypeS

// @f4 0x1406c8060  shared/ai/IAIWorldLocation.h:74
// src: reasoned name - null-checked virtual predicate dispatch at vtable slot 0x98

struct CBlkPredicate;

struct CBlkPredicateVtbl
{
    char pad_0x00[0x98];
    bool (__fastcall *test)(CBlkPredicate *);
};

struct CBlkPredicate
{
    CBlkPredicateVtbl *vtable;
};

bool QValidLocation(CBlkPredicate *obj)
{
    if (obj != nullptr && obj->vtable->test(obj))
        return true;
    return false;
}

// @f4 0x1406c8150  bspathfinding/BSPathingRequest.h:207
// Reasoned: bit 4 of the flag byte at 0x83.
struct BSPathingRequest_SetGoalHeightFixed_Object
{
    void BSPathingRequest_SetGoalHeightFixed(bool on);

    uint8_t unk00[0x83];
    uint8_t flags; // 0x83
};

void BSPathingRequest_SetGoalHeightFixed_Object::BSPathingRequest_SetGoalHeightFixed(bool on)
{
    flags = (flags & ~0x10) | (on ? 0x10 : 0);
}

// @f4 0x1406c8170  bspathfinding/BSPathingRequest.h:167
namespace ns_BSPathingRequest_SetGoalPointToFace {
struct BSPathingRequest;

struct BSPathingRequest
{
    uint8_t pad0[0x48];
    unsigned char m48; // +0x48
    void SetGoalPointToFace();
};

void BSPathingGoal_SetPointToFace(void*);

void BSPathingRequest::SetGoalPointToFace()
{
    BSPathingGoal_SetPointToFace(&m48);
}
}   // namespace ns_BSPathingRequest_SetGoalPointToFace

// @f4 0x1406c8180  bspathfinding/BSPathingGoal.h:112
namespace ns_BSPathingGoal_SetHeightType {
struct BSPathingGoal
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 Location_pNavMesh;
    unsigned __int64 Location_pNavMeshes;
    unsigned __int64 Location_spCell;
    unsigned short Location_usTriangle;
    unsigned char Location_uiFlags;
    unsigned char Location_uiClientData;
    void SetHeightType(unsigned char value);
};
void BSPathingGoal::SetHeightType(unsigned char aeType)
{
    Location_uiClientData &= 0xefu;
    Location_uiClientData |= aeType;
}
}   // namespace ns_BSPathingGoal_SetHeightType

// @f4 0x1406c8190  game/ai/ActorState.h:99
void ActorState_DoSetMoveMode();

void ActorState_SetMoveMode(void)
{
    ActorState_DoSetMoveMode();
    return;
}

// @f4 0x1406c81a0  bspathfinding/BSPathingGoal.h:116
namespace ns_BSPathingGoal_SetTargetType {
struct BSPathingGoal
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 Location_pNavMesh;
    unsigned __int64 Location_pNavMeshes;
    unsigned __int64 Location_spCell;
    unsigned short Location_usTriangle;
    unsigned char Location_uiFlags;
    unsigned char Location_uiClientData;
    void SetTargetType(unsigned char value);
};
void BSPathingGoal::SetTargetType(unsigned char aeType)
{
    Location_uiClientData &= 0xf3u;
    Location_uiClientData |= aeType;
}
}   // namespace ns_BSPathingGoal_SetTargetType

// @f4 0x142a58260  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureActivate {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureActivate();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureActivate() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureActivate);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureActivate

// @f4 0x142a58290  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureActivate(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a582a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureActivate {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureActivate;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureActivate(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureActivate);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureActivate

// @f4 0x142a582b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureActivate {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureActivate;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureActivate(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureActivate);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureActivate

// @f4 0x142a582c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureActivate {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureActivate;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureActivate(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureActivate);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureActivate

// @f4 0x142a582d0  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureActivate;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureActivate(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureActivate);
}

// @f4 0x142a582e0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSProcedureActivate {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSProcedureActivate();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSProcedureActivate() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSProcedureActivate);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSProcedureActivate

// @f4 0x142a58300  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureActivate {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureActivate();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureActivate() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureActivate);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureActivate

// @f4 0x142a58320  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_BGSProcedureActivate {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_BGSProcedureActivate();
extern uint64_t BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_BGSProcedureActivate() {
    BSFixedString_ctor(&BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_BGSProcedureActivate);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_BGSProcedureActivate

// @f4 0x142a58340  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureActivate {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureActivate();
extern uint64_t BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureActivate() {
    BSFixedString_ctor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureActivate);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureActivate

// @f4 0x142a58360  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSProcedureActivate {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSProcedureActivate();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureActivateExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSProcedureActivate() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureActivateExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSProcedureActivate);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSProcedureActivate

// @f4 0x142a58380  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureActivate {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureActivate();
extern uint64_t BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureActivate() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureActivate);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureActivate

// @f4 0x142a583a0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureActivate {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureActivate();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeProcedure;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureActivate() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureActivate);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureActivate

// @f4 0x142a583c0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureActivate {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureActivate();
extern uint64_t BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureActivate() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureActivate);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureActivate

// @f4 0x142a583e0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureActivate {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureActivate();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureActivate() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureActivate);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureActivate

// @f4 0x142a58400  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureActivate {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureActivate();
extern uint64_t BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureActivate() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureActivate);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureActivate

// @f4 0x142a58420  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureActivate {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureActivate();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureActivate() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureActivate);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureActivate

// @f4 0x142a58440  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureActivate {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureActivate();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureActivate() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureActivate);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureActivate

// @f4 0x142a58460  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureActivate {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureActivate();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureActivate() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureActivate);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureActivate

// @f4 0x142a58480  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureActivate {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureActivate();
extern uint64_t BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureActivate() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureActivate);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureActivate

// @f4 0x142a584a0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureActivate {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureActivate();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureActivate() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureActivate);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureActivate

// @f4 0x142a584c0  bscore/bscoremath.h:47
extern float DEG_1_BGSProcedureActivate;
extern float real_41700000;
extern float DEG_15_BGSProcedureActivate;

void init_DEG_15_BGSProcedureActivate()
{
	DEG_15_BGSProcedureActivate = real_41700000 * DEG_1_BGSProcedureActivate;
}

// @f4 0x142a584e0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSProcedureActivate {
extern float DEG_TO_RAD_BGSProcedureActivate;
extern float DEG_1_BGSProcedureActivate;

void init_DEG_1_BGSProcedureActivate()
{
    DEG_1_BGSProcedureActivate = DEG_TO_RAD_BGSProcedureActivate;
}
}   // namespace ns_init_DEG_1_BGSProcedureActivate

// @f4 0x142a58500  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSProcedureActivate[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureActivate()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedureActivate, 0);
}

// @f4 0x142a58510  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureActivate {
extern float fHk2BSScaleSC_BGSProcedureActivate;
extern float fBS2HkScaleSC_BGSProcedureActivate;

float init_bhkConvert_fBS2HkScaleSC_BGSProcedureActivate()
{
    fBS2HkScaleSC_BGSProcedureActivate = 1.0f / fHk2BSScaleSC_BGSProcedureActivate;
    return 1.0f / fHk2BSScaleSC_BGSProcedureActivate;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureActivate

// @f4 0x142a58530  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureActivate {
extern float DEG_15_BGSProcedureActivate;
extern float fMaxAngleToConsiderForwardC_BGSProcedureActivate;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureActivate()
{
    fMaxAngleToConsiderForwardC_BGSProcedureActivate = DEG_15_BGSProcedureActivate;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureActivate

// @f4 0x142a58550  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureActivate {
extern float DEG_15_BGSProcedureActivate;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureActivate;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureActivate()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureActivate = DEG_15_BGSProcedureActivate;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureActivate

// @f4 0x142a58570  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureActivate {
extern float DEG_1_BGSProcedureActivate;
extern float fSmallAngleS_BGSProcedureActivate;

void init_Movement_Constants_fSmallAngleS_BGSProcedureActivate()
{
    fSmallAngleS_BGSProcedureActivate = DEG_1_BGSProcedureActivate;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureActivate

// @f4 0x142a58590  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureActivate {
extern float DEG_1_BGSProcedureActivate;
extern float fSmallAngleSpeedS_BGSProcedureActivate;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureActivate()
{
    fSmallAngleSpeedS_BGSProcedureActivate = DEG_1_BGSProcedureActivate;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureActivate

// @f4 0x142a585b0  shared/ai/BGSProcedureActivate.cpp:130
namespace ns_init_kProcedureActivateParamTypes {
extern const char* kProcedureActivateParamTypes_1_pParamName;
extern int BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef;
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataInt;
extern unsigned char BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable[];
extern unsigned char BGSPackageDataTypeCheck_BGSPackageDataInt_BGSPackageDataInt_vftable[];
extern unsigned char kProcedureActivateParamTypes_0_bRequired;
extern unsigned char kProcedureActivateParamTypes_1_bRequired;
extern void* kProcedureActivateParamTypes_0_pTypeCheck;
extern void* kProcedureActivateParamTypes_1_pTypeCheck;
extern void* BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataInt;
void* atexit_atonexit(void (*)());
void atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef();
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataInt();

void* init_kProcedureActivateParamTypes()
{
    if ((BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef = BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef | 1;
        BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance = BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef);
    }
    kProcedureActivateParamTypes_0_bRequired = 1;
    kProcedureActivateParamTypes_0_pTypeCheck = &BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
    kProcedureActivateParamTypes_1_pParamName = "NumToActivate";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataInt & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataInt = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataInt | 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataInt = BGSPackageDataTypeCheck_BGSPackageDataInt_BGSPackageDataInt_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataInt);
    }
    kProcedureActivateParamTypes_1_bRequired = 1;
    kProcedureActivateParamTypes_1_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataInt;
    return &BGSPackageDataTypeCheck_Instance_BGSPackageDataInt;
}
}   // namespace ns_init_kProcedureActivateParamTypes

// @f4 0x142a58650  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureActivate {
extern float fBS2HkScaleSC_BGSProcedureActivate;
extern float vBS2HkScaleSC_BGSProcedureActivate;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcedureActivate;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcedureActivate;

void init_bhkConvert_vBS2HkScaleSC_BGSProcedureActivate()
{
	vBS2HkScaleSC_BGSProcedureActivate = fBS2HkScaleSC_BGSProcedureActivate;
	vBS2HkScaleSC_m128_f32_1_BGSProcedureActivate = fBS2HkScaleSC_BGSProcedureActivate;
	vBS2HkScaleSC_m128_f32_2_BGSProcedureActivate = fBS2HkScaleSC_BGSProcedureActivate;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureActivate

// @f4 0x142a58680  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureActivate {
extern float fHk2BSScaleSC_BGSProcedureActivate;
extern float vHk2BSScaleSC_BGSProcedureActivate;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcedureActivate;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcedureActivate;

void init_bhkConvert_vHk2BSScaleSC_BGSProcedureActivate()
{
	vHk2BSScaleSC_BGSProcedureActivate = fHk2BSScaleSC_BGSProcedureActivate;
	vHk2BSScaleSC_m128_f32_1_BGSProcedureActivate = fHk2BSScaleSC_BGSProcedureActivate;
	vHk2BSScaleSC_m128_f32_2_BGSProcedureActivate = fHk2BSScaleSC_BGSProcedureActivate;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureActivate

// @f4 0x142bb9390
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

// @f4 0x142bb93f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureActivate {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureActivate()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureActivate

// @f4 0x142bb9400
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureActivate {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureActivate()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureActivate

// @f4 0x142bb9410
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureActivate {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureActivate()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureActivate

// @f4 0x142bb9420
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureActivate {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureActivate()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureActivate

// @f4 0x142bb9430
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSProcedureActivate() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes); }

// @f4 0x142bb9440
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureActivate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureActivate() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureActivate

// @f4 0x142bb9450
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_BGSProcedureActivate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_BGSProcedureActivate() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_BGSProcedureActivate

// @f4 0x142bb9460
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureActivate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureActivate() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureActivate

// @f4 0x142bb9470
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSProcedureActivate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureActivateExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSProcedureActivate() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureActivateExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSProcedureActivate

// @f4 0x142bb9480
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureActivate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureActivate() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureActivate

// @f4 0x142bb9490
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureActivate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureActivate() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureActivate

// @f4 0x142bb94a0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureActivate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureActivate() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureActivate

// @f4 0x142bb94b0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureActivate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureActivate() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureActivate

// @f4 0x142bb94c0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureActivate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureActivate() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureActivate

// @f4 0x142bb94d0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureActivate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureActivate() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureActivate

// @f4 0x142bb94e0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureActivate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureActivate() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureActivate

// @f4 0x142bb94f0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureActivate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureActivate() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureActivate

// @f4 0x142bb9500
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureActivate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureActivate() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureActivate

// @f4 0x142bb9510
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureActivate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureActivate() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureActivate

// @f4 0x142bb9520
namespace ns_atexit_BGSProcedureActivate_InitSDM_autoRegBGSProcedureActivate {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedureActivate;

void atexit_BGSProcedureActivate_InitSDM_autoRegBGSProcedureActivate()
{
    autoRegBGSProcedureActivate = &IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_atexit_BGSProcedureActivate_InitSDM_autoRegBGSProcedureActivate
