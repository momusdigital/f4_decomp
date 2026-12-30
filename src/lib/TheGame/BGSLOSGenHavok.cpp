// Functions of lib/TheGame/BGSLOSGenHavok in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <stdint.h>
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"

// @f4 0x1407fe4e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSLOSGenHavok_lambda_76aa98d8_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSLOSGenHavok_lambda_76aa98d8_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSLOSGenHavok_lambda_76aa98d8_operator_call

// @f4 0x1407fe560  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSLOSGenHavok_lambda_e65883e1_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSLOSGenHavok_lambda_e65883e1_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSLOSGenHavok_lambda_e65883e1_operator_call

// @f4 0x1407fe5f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSLOSGenHavok_lambda_6ececf4b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSLOSGenHavok_lambda_6ececf4b_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSLOSGenHavok_lambda_6ececf4b_operator_call

// @f4 0x1407fe640  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSLOSGenHavok_lambda_6ececf4b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSLOSGenHavok_lambda_6ececf4b_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSLOSGenHavok_lambda_6ececf4b_helper_func_cdecl

// @f4 0x1407fe6c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSLOSGenHavok_lambda_54243cb7_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSLOSGenHavok_lambda_54243cb7_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSLOSGenHavok_lambda_54243cb7_operator_call

// @f4 0x1407fe6e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSLOSGenHavok_lambda_54243cb7_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSLOSGenHavok_lambda_54243cb7_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSLOSGenHavok_lambda_54243cb7_helper_func_cdecl

// @f4 0x142a6b840  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSLOSGenHavok {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSLOSGenHavok;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSLOSGenHavok(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSLOSGenHavok);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSLOSGenHavok

// @f4 0x142a6b850  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLOSGenHavok {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLOSGenHavok;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLOSGenHavok(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLOSGenHavok);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLOSGenHavok

// @f4 0x142a6b860  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLOSGenHavok {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLOSGenHavok;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLOSGenHavok(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLOSGenHavok);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLOSGenHavok

// @f4 0x142a6b870  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSLOSGenHavok {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSLOSGenHavok;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSLOSGenHavok(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSLOSGenHavok);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSLOSGenHavok

// @f4 0x142a6b880  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSLOSGenHavok[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSLOSGenHavok()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSLOSGenHavok, 0);
}

// @f4 0x142a6b890  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSLOSGenHavok {
extern float fHk2BSScaleSC_BGSLOSGenHavok;
extern float fBS2HkScaleSC_BGSLOSGenHavok;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSLOSGenHavok()
{
    fBS2HkScaleSC_BGSLOSGenHavok = 1.0f / fHk2BSScaleSC_BGSLOSGenHavok;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSLOSGenHavok

// @f4 0x142a6b8b0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSLOSGenHavok {
extern float fBS2HkScaleSC_BGSLOSGenHavok;
extern float vBS2HkScaleSC_BGSLOSGenHavok;
extern float vBS2HkScaleSC_m128_f32_1_BGSLOSGenHavok;
extern float vBS2HkScaleSC_m128_f32_2_BGSLOSGenHavok;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BGSLOSGenHavok()
{
    vBS2HkScaleSC_BGSLOSGenHavok = fBS2HkScaleSC_BGSLOSGenHavok;
    vBS2HkScaleSC_m128_f32_1_BGSLOSGenHavok = fBS2HkScaleSC_BGSLOSGenHavok;
    vBS2HkScaleSC_m128_f32_2_BGSLOSGenHavok = fBS2HkScaleSC_BGSLOSGenHavok;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSLOSGenHavok

// @f4 0x142a6b8e0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSLOSGenHavok {
extern float fHk2BSScaleSC_BGSLOSGenHavok;
extern float vHk2BSScaleSC_BGSLOSGenHavok;
extern float vHk2BSScaleSC_m128_f32_1_BGSLOSGenHavok;
extern float vHk2BSScaleSC_m128_f32_2_BGSLOSGenHavok;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BGSLOSGenHavok()
{
    vHk2BSScaleSC_BGSLOSGenHavok = fHk2BSScaleSC_BGSLOSGenHavok;
    vHk2BSScaleSC_m128_f32_1_BGSLOSGenHavok = fHk2BSScaleSC_BGSLOSGenHavok;
    vHk2BSScaleSC_m128_f32_2_BGSLOSGenHavok = fHk2BSScaleSC_BGSLOSGenHavok;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSLOSGenHavok

// @f4 0x142bc2320
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSLOSGenHavok {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSLOSGenHavok()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSLOSGenHavok

// @f4 0x142bc2330
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLOSGenHavok {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLOSGenHavok()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLOSGenHavok

// @f4 0x142bc2340
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLOSGenHavok {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLOSGenHavok()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLOSGenHavok

// @f4 0x142bc2350
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSLOSGenHavok {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSLOSGenHavok()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSLOSGenHavok
