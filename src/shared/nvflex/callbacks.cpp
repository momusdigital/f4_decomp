// Functions of shared/nvflex/callbacks in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "shared/ManagedObject.h"

// @f4 0x140255110  bsmain/BSQueuedResourceCollection.h:216
namespace ns_callbacks_lambda_7cdf9bbe_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool callbacks_lambda_7cdf9bbe_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_callbacks_lambda_7cdf9bbe_operator_call

// @f4 0x140255190  bsmain/BSQueuedResourceCollection.h:216
namespace ns_callbacks_lambda_db680ba2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool callbacks_lambda_db680ba2_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_callbacks_lambda_db680ba2_operator_call

// @f4 0x140255220  bsmain/BSQueuedResourceCollection.h:251
namespace ns_callbacks_lambda_5ebbf27c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool callbacks_lambda_5ebbf27c_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_callbacks_lambda_5ebbf27c_operator_call

// @f4 0x140255270  bsmain/BSQueuedResourceCollection.h:251
namespace ns_callbacks_lambda_5ebbf27c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool callbacks_lambda_5ebbf27c_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_callbacks_lambda_5ebbf27c_helper_func_cdecl

// @f4 0x1402552f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_callbacks_lambda_5bb5c81b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool callbacks_lambda_5bb5c81b_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_callbacks_lambda_5bb5c81b_operator_call

// @f4 0x140255310  bsmain/BSQueuedResourceCollection.h:251
namespace ns_callbacks_lambda_5bb5c81b_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool callbacks_lambda_5bb5c81b_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_callbacks_lambda_5bb5c81b_helper_func_cdecl

// @f4 0x1429bd160  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_callbacks {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_callbacks;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_callbacks(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_callbacks);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_callbacks

// @f4 0x1429bd170  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_callbacks {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_callbacks;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_callbacks(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_callbacks);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_callbacks

// @f4 0x1429bd180  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_callbacks[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_callbacks()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_callbacks, 0);
}

// @f4 0x1429bd190  shared/nvflex/defaults.h:22
namespace ns_init_NVFlex_default_collisionDistance_callbacks {
extern float default_radius_callbacks;
extern float real_3f000000;
extern float default_collisionDistance_callbacks;

void init_NVFlex_default_collisionDistance_callbacks()
{
	default_collisionDistance_callbacks = real_3f000000 * default_radius_callbacks;
}
}   // namespace ns_init_NVFlex_default_collisionDistance_callbacks

// @f4 0x1429bd1b0  shared/nvflex/defaults.h:37
extern float fHk2BSScaleSC_callbacks;
extern float real_c11cf5c3;
extern float default_gravity_callbacks;

void init_NVFlex_default_gravity_callbacks()
{
	default_gravity_callbacks = real_c11cf5c3 * fHk2BSScaleSC_callbacks;
}

// @f4 0x1429bd1d0  shared/nvflex/defaults.h:28
namespace ns_init_NVFlex_default_maxSpeed_callbacks {
extern float fHk2BSScaleSC_callbacks;
extern float real_42480000;
extern float default_maxSpeed_callbacks;

void init_NVFlex_default_maxSpeed_callbacks()
{
	default_maxSpeed_callbacks = real_42480000 * fHk2BSScaleSC_callbacks;
}
}   // namespace ns_init_NVFlex_default_maxSpeed_callbacks

// @f4 0x1429bd1f0  shared/nvflex/defaults.h:20
namespace ns_init_NVFlex_default_radius_callbacks {
extern float fHk2BSScaleSC_callbacks;
extern float real_3d4ccccd;
extern float default_radius_callbacks;

void init_NVFlex_default_radius_callbacks()
{
	default_radius_callbacks = real_3d4ccccd * fHk2BSScaleSC_callbacks;
}
}   // namespace ns_init_NVFlex_default_radius_callbacks

// @f4 0x1429bd210  shared/nvflex/defaults.h:32
namespace ns_init_NVFlex_default_sleepThreshold_callbacks {
extern float default_radius_callbacks;
extern float real_3e99999a;
extern float default_sleepThreshold_callbacks;

void init_NVFlex_default_sleepThreshold_callbacks()
{
	default_sleepThreshold_callbacks = real_3e99999a * default_radius_callbacks;
}
}   // namespace ns_init_NVFlex_default_sleepThreshold_callbacks

// @f4 0x1429bd230  shared/nvflex/defaults.h:33
namespace ns_init_NVFlex_default_solidRestDistance_callbacks {
extern float default_radius_callbacks;
extern float default_solidRestDistance_callbacks;

void init_NVFlex_default_solidRestDistance_callbacks()
{
    default_solidRestDistance_callbacks = default_radius_callbacks;
}
}   // namespace ns_init_NVFlex_default_solidRestDistance_callbacks

// @f4 0x1429bd250  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_callbacks {
extern float fHk2BSScaleSC_callbacks;
extern float fBS2HkScaleSC_callbacks;

float init_bhkConvert_fBS2HkScaleSC_callbacks()
{
    fBS2HkScaleSC_callbacks = 1.0f / fHk2BSScaleSC_callbacks;
    return 1.0f / fHk2BSScaleSC_callbacks;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_callbacks

// @f4 0x1429bd270  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_callbacks {
extern "C" float fBS2HkScaleSC_callbacks;
extern "C" float vBS2HkScaleSC_callbacks;
extern "C" float vBS2HkScaleSC_m128_f32_1_callbacks;
extern "C" float vBS2HkScaleSC_m128_f32_2_callbacks;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_callbacks()
{
    float v = fBS2HkScaleSC_callbacks;
    vBS2HkScaleSC_callbacks = v;
    vBS2HkScaleSC_m128_f32_1_callbacks = v;
    vBS2HkScaleSC_m128_f32_2_callbacks = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_callbacks

// @f4 0x1429bd2a0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_callbacks {
extern "C" float fHk2BSScaleSC_callbacks;
extern "C" float vHk2BSScaleSC_callbacks;
extern "C" float vHk2BSScaleSC_m128_f32_1_callbacks;
extern "C" float vHk2BSScaleSC_m128_f32_2_callbacks;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_callbacks()
{
    float v = fHk2BSScaleSC_callbacks;
    vHk2BSScaleSC_callbacks = v;
    vHk2BSScaleSC_m128_f32_1_callbacks = v;
    vHk2BSScaleSC_m128_f32_2_callbacks = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_callbacks

// @f4 0x142b60b90
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_callbacks()
{
}

// @f4 0x142b60ba0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_callbacks {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_callbacks()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_callbacks
