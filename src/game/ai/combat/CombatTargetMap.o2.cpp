// Functions of game/ai/combat/CombatTargetMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"

// @f4 0x142aba9f0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatTargetMap()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142abaa00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatTargetMap {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatTargetMap();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatTargetMap()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatTargetMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatTargetMap

// @f4 0x142abaa10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTargetMap {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTargetMap();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTargetMap()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTargetMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTargetMap

// @f4 0x142abaa20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTargetMap {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTargetMap();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTargetMap()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTargetMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTargetMap

// @f4 0x142abaa30  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatTargetMap {
extern float DEG_1_CombatTargetMap;
extern float DEG_15_CombatTargetMap;

// Derives one global setting from another at startup.
void init_DEG_15_CombatTargetMap()
{
    DEG_15_CombatTargetMap = DEG_1_CombatTargetMap * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatTargetMap

// @f4 0x142abaa50  bscore/bscoremath.h:56
namespace ns_init_DEG_180_CombatTargetMap {
extern float DEG_1_CombatTargetMap;
extern float DEG_180_CombatTargetMap;

// Derives one global setting from another at startup.
void init_DEG_180_CombatTargetMap()
{
    DEG_180_CombatTargetMap = DEG_1_CombatTargetMap * 180.0f;
}
}   // namespace ns_init_DEG_180_CombatTargetMap

// @f4 0x142abaa70  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatTargetMap {
extern float DEG_TO_RAD_CombatTargetMap;
extern float DEG_1_CombatTargetMap;

void init_DEG_1_CombatTargetMap()
{
    DEG_1_CombatTargetMap = DEG_TO_RAD_CombatTargetMap;
}
}   // namespace ns_init_DEG_1_CombatTargetMap

// @f4 0x142abaa90  bscore/bscoremath.h:58
extern float DEG_1_CombatTargetMap;
extern float DEG_360_CombatTargetMap;

// Derives one global setting from another at startup.
void init_DEG_360_CombatTargetMap()
{
    DEG_360_CombatTargetMap = DEG_1_CombatTargetMap * 360.0f;
}

// @f4 0x142abaab0  bscore/bscoremath.h:50
namespace ns_init_DEG_60_CombatTargetMap {
extern float DEG_1_CombatTargetMap;
extern float DEG_60_CombatTargetMap;

// Derives one global setting from another at startup.
void init_DEG_60_CombatTargetMap()
{
    DEG_60_CombatTargetMap = DEG_1_CombatTargetMap * 60.0f;
}
}   // namespace ns_init_DEG_60_CombatTargetMap

// @f4 0x142abaad0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatTargetMap[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatTargetMap()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatTargetMap, 0);
}

// @f4 0x142abaae0  game/ai/combat/CombatTargetMap.cpp:1114
namespace ns_init_autoRegisterCombatPathingRequestFindTargetLocation {
struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindTargetLocation();
void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindTargetLocation(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFindTargetLocation(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindTargetLocation(StaticSlot* slot);
int atexit_atonexit(void (*callback)());
void atexit_autoRegisterCombatPathingRequestFindTargetLocation();

extern StaticSlot autoRegisterCombatPathingRequestFindTargetLocation;
extern StaticSlot autoRegisterCombatPathingRequestFindTargetLocation_at_8;
extern StaticSlot autoRegisterCombatPathingRequestFindTargetLocation_at_10;
extern StaticSlot autoRegisterCombatPathingRequestFindTargetLocation_at_18;
extern StaticSlot autoRegisterCombatPathingRequestFindTargetLocation_at_20;
extern StaticSlot autoRegisterCombatPathingRequestFindTargetLocation_at_28;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_17;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_18;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_19;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_20;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_21;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_22;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathingRequestFindTargetLocation() {
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindTargetLocation(&autoRegisterCombatPathingRequestFindTargetLocation, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindTargetLocation());
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFindTargetLocation(&autoRegisterCombatPathingRequestFindTargetLocation_at_8, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindTargetLocation());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindTargetLocation(&autoRegisterCombatPathingRequestFindTargetLocation_at_10);
    autoRegisterCombatPathingRequestFindTargetLocation.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_17;
    autoRegisterCombatPathingRequestFindTargetLocation_at_8.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_18;
    autoRegisterCombatPathingRequestFindTargetLocation_at_10.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_19;
    autoRegisterCombatPathingRequestFindTargetLocation_at_18.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_20;
    autoRegisterCombatPathingRequestFindTargetLocation_at_20.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_21;
    autoRegisterCombatPathingRequestFindTargetLocation_at_28.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_22;
    atexit_atonexit(atexit_autoRegisterCombatPathingRequestFindTargetLocation);
}
}   // namespace ns_init_autoRegisterCombatPathingRequestFindTargetLocation

// @f4 0x142ababe0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatTargetMap {
extern float fHk2BSScaleSC_CombatTargetMap;
extern float fBS2HkScaleSC_CombatTargetMap;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatTargetMap()
{
    fBS2HkScaleSC_CombatTargetMap = 1.0f / fHk2BSScaleSC_CombatTargetMap;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatTargetMap

// @f4 0x142abac00  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatTargetMap {
extern float DEG_15_CombatTargetMap;
extern float fMaxAngleToConsiderForwardC_CombatTargetMap;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatTargetMap()
{
    fMaxAngleToConsiderForwardC_CombatTargetMap = DEG_15_CombatTargetMap;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatTargetMap

// @f4 0x142abac20  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatTargetMap {
extern float DEG_1_CombatTargetMap;
extern float fSmallAngleS_CombatTargetMap;

void init_Movement_Constants_fSmallAngleS_CombatTargetMap()
{
    fSmallAngleS_CombatTargetMap = DEG_1_CombatTargetMap;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatTargetMap

// @f4 0x142abac40  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatTargetMap {
extern float DEG_1_CombatTargetMap;
extern float fSmallAngleSpeedS_CombatTargetMap;

void init_Movement_Constants_fSmallAngleSpeedS_CombatTargetMap()
{
    fSmallAngleSpeedS_CombatTargetMap = DEG_1_CombatTargetMap;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatTargetMap

// @f4 0x142abac60  game/ai/combat/CombatTargetMap.cpp:49
namespace ns_init_registerCombatTargetLocation {
struct GlobalObject;
extern GlobalObject registerCombatTargetLocation;
void AutoRegisterCombatObject_CombatTargetLocation_ctor(GlobalObject* object);
void atexit_registerCombatTargetLocation();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatTargetLocation()
{
    AutoRegisterCombatObject_CombatTargetLocation_ctor(&registerCombatTargetLocation);
    return atexit_atonexit(atexit_registerCombatTargetLocation);
}
}   // namespace ns_init_registerCombatTargetLocation

// @f4 0x142abac80  game/ai/combat/CombatTargetMap.cpp:50
struct GlobalObject;
extern GlobalObject registerCombatTargetLocationSearch;
void AutoRegisterCombatObject_CombatTargetLocationSearch_ctor(GlobalObject* object);
void atexit_registerCombatTargetLocationSearch();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatTargetLocationSearch()
{
    AutoRegisterCombatObject_CombatTargetLocationSearch_ctor(&registerCombatTargetLocationSearch);
    return atexit_atonexit(atexit_registerCombatTargetLocationSearch);
}

// @f4 0x142abaca0  game/ai/combat/CombatTargetMap.cpp:51
namespace ns_init_registerCombatTargetLocationSearchResult {
struct GlobalObject;
extern GlobalObject registerCombatTargetLocationSearchResult;
void AutoRegisterCombatObject_CombatTargetLocationSearchResult_ctor(GlobalObject* object);
void atexit_registerCombatTargetLocationSearchResult();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatTargetLocationSearchResult()
{
    AutoRegisterCombatObject_CombatTargetLocationSearchResult_ctor(&registerCombatTargetLocationSearchResult);
    return atexit_atonexit(atexit_registerCombatTargetLocationSearchResult);
}
}   // namespace ns_init_registerCombatTargetLocationSearchResult

// @f4 0x142abacc0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatTargetMap {
extern float fBS2HkScaleSC_CombatTargetMap;
extern float vBS2HkScaleSC_CombatTargetMap;
extern float vBS2HkScaleSC_m128_f32_1_CombatTargetMap;
extern float vBS2HkScaleSC_m128_f32_2_CombatTargetMap;

void init_bhkConvert_vBS2HkScaleSC_CombatTargetMap()
{
	vBS2HkScaleSC_CombatTargetMap = fBS2HkScaleSC_CombatTargetMap;
	vBS2HkScaleSC_m128_f32_1_CombatTargetMap = fBS2HkScaleSC_CombatTargetMap;
	vBS2HkScaleSC_m128_f32_2_CombatTargetMap = fBS2HkScaleSC_CombatTargetMap;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatTargetMap

// @f4 0x142abacf0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatTargetMap {
extern float fHk2BSScaleSC_CombatTargetMap;
extern float vHk2BSScaleSC_CombatTargetMap;
extern float vHk2BSScaleSC_m128_f32_1_CombatTargetMap;
extern float vHk2BSScaleSC_m128_f32_2_CombatTargetMap;

void init_bhkConvert_vHk2BSScaleSC_CombatTargetMap()
{
	vHk2BSScaleSC_CombatTargetMap = fHk2BSScaleSC_CombatTargetMap;
	vHk2BSScaleSC_m128_f32_1_CombatTargetMap = fHk2BSScaleSC_CombatTargetMap;
	vHk2BSScaleSC_m128_f32_2_CombatTargetMap = fHk2BSScaleSC_CombatTargetMap;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatTargetMap

// @f4 0x142beacb0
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

// @f4 0x142bead10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatTargetMap {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatTargetMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatTargetMap

// @f4 0x142bead20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTargetMap {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTargetMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTargetMap

// @f4 0x142bead30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTargetMap {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTargetMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTargetMap

// @f4 0x142bead40
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IPathBuilderFactoryBase_vftable[];
extern unsigned char IBSTCreator_BSPathingRequest_vftable[];
extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* autoRegisterCombatPathingRequestFindTargetLocation;
extern void* autoRegisterCombatPathingRequestFindTargetLocation_at_8;
extern void* autoRegisterCombatPathingRequestFindTargetLocation_at_10;
extern void* autoRegisterCombatPathingRequestFindTargetLocation_at_18;
extern void* autoRegisterCombatPathingRequestFindTargetLocation_at_20;
extern void* autoRegisterCombatPathingRequestFindTargetLocation_at_28;

void* atexit_autoRegisterCombatPathingRequestFindTargetLocation()
{
    autoRegisterCombatPathingRequestFindTargetLocation_at_28 = IBSTCreator_CombatObjectBase_vftable;
    autoRegisterCombatPathingRequestFindTargetLocation_at_20 = IBSTCreator_CombatObjectBase_vftable;
    autoRegisterCombatPathingRequestFindTargetLocation_at_18 = IBSTCreator_CombatObjectBase_vftable;
    autoRegisterCombatPathingRequestFindTargetLocation_at_10 = IBSTCreator_CombatObjectBase_vftable;
    autoRegisterCombatPathingRequestFindTargetLocation_at_8 = IPathBuilderFactoryBase_vftable;
    autoRegisterCombatPathingRequestFindTargetLocation = IBSTCreator_BSPathingRequest_vftable;
    return IBSTCreator_BSPathingRequest_vftable;
}

// @f4 0x142beadc0
namespace ns_atexit_registerCombatTargetLocation {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatTargetLocation;

void atexit_registerCombatTargetLocation()
{
    registerCombatTargetLocation = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatTargetLocation

// @f4 0x142beadd0
namespace ns_atexit_registerCombatTargetLocationSearch {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatTargetLocationSearch;

void atexit_registerCombatTargetLocationSearch()
{
    registerCombatTargetLocationSearch = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatTargetLocationSearch

// @f4 0x142beade0
namespace ns_atexit_registerCombatTargetLocationSearchResult {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatTargetLocationSearchResult;

void atexit_registerCombatTargetLocationSearchResult()
{
    registerCombatTargetLocationSearchResult = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatTargetLocationSearchResult
