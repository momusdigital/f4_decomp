// Functions of shared/havok/HitCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "hkPlanarPrelude.h"
#include <stdlib.h>
#include <stdint.h>
#include "Setting.h"
#include <windows.h>
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"

// @f4 0x140635db0  bsmain/BSModelDB.h:365
namespace ns_HitCaster_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* HitCaster_lambda_3763db3e_ctor(PairB220* self, void* _ArHandle, void* _Pres)
{
    self->first = _ArHandle;
    self->second = _Pres;
    return self;
}
}   // namespace ns_HitCaster_lambda_3763db3e_ctor

// @f4 0x140635dd0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool HitCaster_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::HitCaster_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140635e10  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:74
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_HitCaster(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}

// @f4 0x140635e30  bsmain/Setting.h:704
namespace ns_HitCaster_lambda_b4f61d57_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* HitCaster_lambda_b4f61d57_ctor(PairB220* self, void* _Bres, void* _This)
{
    self->first = _Bres;
    self->second = _This;
    return self;
}
}   // namespace ns_HitCaster_lambda_b4f61d57_ctor

// @f4 0x140635e50  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int HitCaster_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x140635eb0  bsmain/Setting.h:728
// HitCaster_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item* a_item);  // 20
};

struct Callback {
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t HitCaster_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::HitCaster_lambda_8070c6ed_operator_call(void* a_key, Item* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}

// @f4 0x1406361f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HitCaster_lambda_9614dfab_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HitCaster_lambda_9614dfab_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HitCaster_lambda_9614dfab_operator_call

// @f4 0x140636270  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HitCaster_lambda_f0dc9368_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool HitCaster_lambda_f0dc9368_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_HitCaster_lambda_f0dc9368_operator_call

// @f4 0x140636300  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HitCaster_lambda_7e9af140_operator_call {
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

bool HitCaster_lambda_7e9af140_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_HitCaster_lambda_7e9af140_operator_call

// @f4 0x140636350  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HitCaster_lambda_7e9af140_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x1406363d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HitCaster_lambda_2996617c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool HitCaster_lambda_2996617c_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HitCaster_lambda_2996617c_operator_call

// @f4 0x1406363f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HitCaster_lambda_2996617c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool HitCaster_lambda_2996617c_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HitCaster_lambda_2996617c_helper_func_cdecl

// @f4 0x1429d95e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HitCaster {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HitCaster;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HitCaster(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HitCaster);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HitCaster

// @f4 0x1429d95f0  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HitCaster;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HitCaster(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HitCaster);
}

// @f4 0x1429d9600  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HitCaster[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HitCaster()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HitCaster, 0);
}

// @f4 0x1429d9610  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_HitCaster {
extern float fHk2BSScaleSC_HitCaster;
extern float fBS2HkScaleSC_HitCaster;

float init_bhkConvert_fBS2HkScaleSC_HitCaster()
{
    fBS2HkScaleSC_HitCaster = 1.0f / fHk2BSScaleSC_HitCaster;
    return 1.0f / fHk2BSScaleSC_HitCaster;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_HitCaster

// @f4 0x1429d9710  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_HitCaster {
extern float fBS2HkScaleSC_HitCaster;
extern float vBS2HkScaleSC_HitCaster;
extern float vBS2HkScaleSC_m128_f32_1_HitCaster;
extern float vBS2HkScaleSC_m128_f32_2_HitCaster;

void init_bhkConvert_vBS2HkScaleSC_HitCaster()
{
	vBS2HkScaleSC_HitCaster = fBS2HkScaleSC_HitCaster;
	vBS2HkScaleSC_m128_f32_1_HitCaster = fBS2HkScaleSC_HitCaster;
	vBS2HkScaleSC_m128_f32_2_HitCaster = fBS2HkScaleSC_HitCaster;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_HitCaster

// @f4 0x1429d9740  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_HitCaster;
extern float vHk2BSScaleSC_HitCaster;
extern float vHk2BSScaleSC_m128_f32_1_HitCaster;
extern float vHk2BSScaleSC_m128_f32_2_HitCaster;

void init_bhkConvert_vHk2BSScaleSC_HitCaster()
{
	vHk2BSScaleSC_HitCaster = fHk2BSScaleSC_HitCaster;
	vHk2BSScaleSC_m128_f32_1_HitCaster = fHk2BSScaleSC_HitCaster;
	vHk2BSScaleSC_m128_f32_2_HitCaster = fHk2BSScaleSC_HitCaster;
}

// @f4 0x142b70350
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HitCaster {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HitCaster()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HitCaster

// @f4 0x142b70360
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HitCaster {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HitCaster()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HitCaster
