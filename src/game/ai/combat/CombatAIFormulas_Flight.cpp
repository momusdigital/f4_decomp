// Functions of game/ai/combat/CombatAIFormulas_Flight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "types/CombatAIFormulas.h"

// @f4 0x14123d2a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatAIFormulas_Flight_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatAIFormulas_Flight_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatAIFormulas_Flight_lambda_3917b636_operator_call

// @f4 0x14123d2f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAIFormulas_Flight_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatAIFormulas_Flight_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatAIFormulas_Flight_lambda_4b841932_operator_call

// @f4 0x14123d340  game/ai/combat/CombatAIFormulas_Flight.cpp:40
namespace ns_CombatAIFormulas_CalcOrbitTime {
// Returns the current time factor.  src: traced callee
extern "C" float CombatAIFormulas_CalcModifiedOffensiveMult();

// Blends the two factors.  src: symbol (?LerpByFactor@@YAMMMM@Z)
float LerpByFactor(float fFrom, float fTo, float fFactor);

// Applies the blended factor.  src: traced callee
extern "C" float BSRandom_Float(float fTarget, float fValue);

// The end factor.  src: data in the executable (3.0f)
extern "C" const float fCombatOrbitTimeMin_uValue_str;
// The start factor.  src: data in the executable (12.0f)
extern "C" const float fCombatOrbitTimeMax_uValue_str;

// Blends the time factor and applies it.  src: reasoned name
float CombatAIFormulas_CalcOrbitTime()
{
    float fTime = CombatAIFormulas_CalcModifiedOffensiveMult();
    float fBlended = LerpByFactor(fTime, fCombatOrbitTimeMax_uValue_str, fCombatOrbitTimeMin_uValue_str);

    return BSRandom_Float(fCombatOrbitTimeMin_uValue_str, fBlended);
}
}   // namespace ns_CombatAIFormulas_CalcOrbitTime

// @f4 0x14123d380  game/ai/combat/CombatAIFormulas_Flight.cpp:51
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate(float value, float low, float high);
extern float fCombatDiveBombChanceMin_uValue_str;
extern float fCombatDiveBombChanceMax_uValue_str;

// src: reasoned name (passes the float at offset 0xC4 of the object Actor_GetCombatStyle returns, with the two global limits
// fCombatDiveBombChanceMin_uValue_str and fCombatDiveBombChanceMax_uValue_str, on to CombatAIFormulas_Interpolate).
float CombatAIFormulas_CalcDiveBombChance(void* object)
{
    return CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0xC4), fCombatDiveBombChanceMin_uValue_str, fCombatDiveBombChanceMax_uValue_str);
}

// @f4 0x14123d3b0  game/ai/combat/CombatAIFormulas_Flight.cpp:62

class Actor;
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate(float value, float low, float high);
extern float fCombatHoverChanceMin_uValue_str;
extern float fCombatHoverChanceMax_uValue_str;

// src: reasoned name (passes the float at offset 0xC0 of the object Actor_GetCombatStyle returns, with the two global limits
// fCombatHoverChanceMin_uValue_str and fCombatHoverChanceMax_uValue_str, on to CombatAIFormulas_Interpolate).
float CombatAIFormulas::CalcHoverChance(Actor* object)
{
    return CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0xC0), fCombatHoverChanceMin_uValue_str, fCombatHoverChanceMax_uValue_str);
}


// @f4 0x14123d3e0  game/ai/combat/CombatAIFormulas_Flight.cpp:73
namespace ns_CombatAIFormulas_CalcHoverTime {
extern "C" void* Actor_GetCombatStyle();
extern "C" float CombatAIFormulas_Interpolate(float a, float b, float t);
extern "C" float BSRandom_Float(float a, float b);
extern "C" float fCombatHoverTimeMax_uValue_str;
extern "C" float fCombatHoverTimeMin_uValue_str;

extern "C" float CombatAIFormulas_CalcHoverTime()
{
    void* obj = Actor_GetCombatStyle();
    float t = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(obj) + 0xCC);
    float v = CombatAIFormulas_Interpolate(t, fCombatHoverTimeMin_uValue_str, fCombatHoverTimeMax_uValue_str);
    return BSRandom_Float(fCombatHoverTimeMin_uValue_str, v);
}
}   // namespace ns_CombatAIFormulas_CalcHoverTime

// @f4 0x14123d420  game/ai/combat/CombatAIFormulas_Flight.cpp:85
namespace ns_CombatAIFormulas_CalcHoverStrafeTime {
extern "C" void* Actor_GetCombatStyle();
extern "C" float CombatAIFormulas_Interpolate(float a, float b, float t);
extern "C" float BSRandom_Float(float a, float b);
extern "C" float fCombatHoverStrafeTimeMax_uValue_str;
extern "C" float fCombatHoverStrafeTimeMin_uValue_str;

extern "C" float CombatAIFormulas_CalcHoverStrafeTime()
{
    void* obj = Actor_GetCombatStyle();
    float t = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(obj) + 0xCC);
    float v = CombatAIFormulas_Interpolate(t, fCombatHoverStrafeTimeMin_uValue_str, fCombatHoverStrafeTimeMax_uValue_str);
    return BSRandom_Float(fCombatHoverStrafeTimeMin_uValue_str, v);
}
}   // namespace ns_CombatAIFormulas_CalcHoverStrafeTime

// @f4 0x14123d460  game/ai/combat/CombatAIFormulas_Flight.cpp:97
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate(float value, float low, float high);
extern float fCombatGroundAttackChanceMin_uValue_str;
extern float fCombatGroundAttackChanceMax_uValue_str;

// src: reasoned name (passes the float at offset 0xC8 of the object Actor_GetCombatStyle returns, with the two global limits
// fCombatGroundAttackChanceMin_uValue_str and fCombatGroundAttackChanceMax_uValue_str, on to CombatAIFormulas_Interpolate).
float CombatAIFormulas_CalcGroundAttackChance(void* object)
{
    return CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0xC8), fCombatGroundAttackChanceMin_uValue_str, fCombatGroundAttackChanceMax_uValue_str);
}

// @f4 0x14123d490  game/ai/combat/CombatAIFormulas_Flight.cpp:108
namespace ns_CombatAIFormulas_CalcGroundAttackTime {
extern "C" void* Actor_GetCombatStyle();
extern "C" float CombatAIFormulas_Interpolate(float a, float b, float c);
extern "C" float BSRandom_Float(float a, float b);
extern "C" float fCombatGroundAttackTimeMax_uValue_str;
extern "C" float fCombatGroundAttackTimeMin_uValue_str;

extern "C" float CombatAIFormulas_CalcGroundAttackTime()
{
    void* obj = Actor_GetCombatStyle();
    float xmm0 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(obj) + 0xd0);
    float result = CombatAIFormulas_Interpolate(xmm0, fCombatGroundAttackTimeMin_uValue_str, fCombatGroundAttackTimeMax_uValue_str);
    return BSRandom_Float(fCombatGroundAttackTimeMin_uValue_str, result);
}
}   // namespace ns_CombatAIFormulas_CalcGroundAttackTime

// @f4 0x14123d4d0  game/ai/combat/CombatAIFormulas_Flight.cpp:120

class Actor;
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate(float value, float low, float high);
extern float fCombatPerchAttackChanceMin_uValue_str;
extern float fCombatPerchAttackChanceMax_uValue_str;

// src: reasoned name (passes the float at offset 0xD4 of the object Actor_GetCombatStyle returns, with the two global limits
// fCombatPerchAttackChanceMin_uValue_str and fCombatPerchAttackChanceMax_uValue_str, on to CombatAIFormulas_Interpolate).
float CombatAIFormulas::CalcPerchAttackChance(Actor* object)
{
    return CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0xD4), fCombatPerchAttackChanceMin_uValue_str, fCombatPerchAttackChanceMax_uValue_str);
}


// @f4 0x14123d500  game/ai/combat/CombatAIFormulas_Flight.cpp:131
namespace ns_CombatAIFormulas_CalcPerchAttackTime {
float LerpByFactor(float value, float from, float factor);

extern const float fCombatPerchAttackTimeMin_uValue_str;
extern const float fCombatPerchAttackTimeMax_uValue_str;

struct Settings
{
    uint8_t unk00[0xd8];
    float   unkD8; // 0xd8
};

Settings* Actor_GetCombatStyle();
float BSRandom_Float(float a, float b);

float CombatAIFormulas_CalcPerchAttackTime()
{
    Settings* settings = Actor_GetCombatStyle();
    return BSRandom_Float(fCombatPerchAttackTimeMin_uValue_str, LerpByFactor(settings->unkD8, fCombatPerchAttackTimeMin_uValue_str, fCombatPerchAttackTimeMax_uValue_str));
}
}   // namespace ns_CombatAIFormulas_CalcPerchAttackTime

// @f4 0x14123d540  game/ai/combat/CombatAIFormulas_Flight.cpp:143

class Actor;
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate(float value, float low, float high);
extern float fCombatFlyingAttackChanceMin_uValue_str;
extern float fCombatFlyingAttackChanceMax_uValue_str;

// src: reasoned name (passes the float at offset 0xDC of the object Actor_GetCombatStyle returns, with the two global limits
// fCombatFlyingAttackChanceMin_uValue_str and fCombatFlyingAttackChanceMax_uValue_str, on to CombatAIFormulas_Interpolate).
float CombatAIFormulas::CalcFlyingAttackChance(Actor* object)
{
    return CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0xDC), fCombatFlyingAttackChanceMin_uValue_str, fCombatFlyingAttackChanceMax_uValue_str);
}


// @f4 0x14123d580  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatAIFormulas_Flight_lambda_166e4d1c_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x14123d600  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatAIFormulas_Flight_lambda_a982ae81_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatAIFormulas_Flight_lambda_a982ae81_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatAIFormulas_Flight_lambda_a982ae81_operator_call

// @f4 0x14123d690  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAIFormulas_Flight_lambda_1cc41df1_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatAIFormulas_Flight_lambda_1cc41df1_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatAIFormulas_Flight_lambda_1cc41df1_operator_call

// @f4 0x14123d6b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAIFormulas_Flight_lambda_1cc41df1_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatAIFormulas_Flight_lambda_1cc41df1_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatAIFormulas_Flight_lambda_1cc41df1_helper_func_cdecl

// @f4 0x14123d700  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAIFormulas_Flight_lambda_5ca2b285_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatAIFormulas_Flight_lambda_5ca2b285_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_CombatAIFormulas_Flight_lambda_5ca2b285_operator_call

// @f4 0x14123d750  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatAIFormulas_Flight_lambda_5ca2b285_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x142ac1c40  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Flight {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Flight();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Flight() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Flight);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_Flight

// @f4 0x142ac1c70  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatAIFormulas_Flight()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ac1c80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Flight {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Flight();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Flight()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Flight);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Flight

// @f4 0x142ac1c90  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Flight();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Flight()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Flight);
}

// @f4 0x142ac1ca0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Flight {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Flight();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Flight()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Flight);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Flight

// @f4 0x142ac1cb0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatAIFormulas_Flight {
extern float DEG_1_CombatAIFormulas_Flight;
extern float real_41700000;
extern float DEG_15_CombatAIFormulas_Flight;

void init_DEG_15_CombatAIFormulas_Flight()
{
	DEG_15_CombatAIFormulas_Flight = real_41700000 * DEG_1_CombatAIFormulas_Flight;
}
}   // namespace ns_init_DEG_15_CombatAIFormulas_Flight

// @f4 0x142ac1cd0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatAIFormulas_Flight {
extern float DEG_TO_RAD_CombatAIFormulas_Flight;
extern float DEG_1_CombatAIFormulas_Flight;

void init_DEG_1_CombatAIFormulas_Flight()
{
    DEG_1_CombatAIFormulas_Flight = DEG_TO_RAD_CombatAIFormulas_Flight;
}
}   // namespace ns_init_DEG_1_CombatAIFormulas_Flight

// @f4 0x142ac1cf0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatAIFormulas_Flight[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatAIFormulas_Flight()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatAIFormulas_Flight, 0);
}

// @f4 0x142ac1d00  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatAIFormulas_Flight {
extern float fHk2BSScaleSC_CombatAIFormulas_Flight;
extern float fBS2HkScaleSC_CombatAIFormulas_Flight;

float init_bhkConvert_fBS2HkScaleSC_CombatAIFormulas_Flight()
{
    fBS2HkScaleSC_CombatAIFormulas_Flight = 1.0f / fHk2BSScaleSC_CombatAIFormulas_Flight;
    return 1.0f / fHk2BSScaleSC_CombatAIFormulas_Flight;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatAIFormulas_Flight

// @f4 0x142ac1d20  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAIFormulas_Flight {
extern float DEG_15_CombatAIFormulas_Flight;
extern float fMaxAngleToConsiderForwardC_CombatAIFormulas_Flight;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAIFormulas_Flight()
{
    fMaxAngleToConsiderForwardC_CombatAIFormulas_Flight = DEG_15_CombatAIFormulas_Flight;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAIFormulas_Flight

// @f4 0x142ac1d40  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatAIFormulas_Flight {
extern float DEG_1_CombatAIFormulas_Flight;
extern float fSmallAngleS_CombatAIFormulas_Flight;

void init_Movement_Constants_fSmallAngleS_CombatAIFormulas_Flight()
{
    fSmallAngleS_CombatAIFormulas_Flight = DEG_1_CombatAIFormulas_Flight;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatAIFormulas_Flight

// @f4 0x142ac1d60  bspathfinding/MovementDefines.h:208
extern float DEG_1_CombatAIFormulas_Flight;
extern float fSmallAngleSpeedS_CombatAIFormulas_Flight;

void init_Movement_Constants_fSmallAngleSpeedS_CombatAIFormulas_Flight()
{
    fSmallAngleSpeedS_CombatAIFormulas_Flight = DEG_1_CombatAIFormulas_Flight;
}

// @f4 0x142ac1d80  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatAIFormulas_Flight {
extern float fBS2HkScaleSC_CombatAIFormulas_Flight;
extern float vBS2HkScaleSC_CombatAIFormulas_Flight;
extern float vBS2HkScaleSC_m128_f32_1_CombatAIFormulas_Flight;
extern float vBS2HkScaleSC_m128_f32_2_CombatAIFormulas_Flight;

void init_bhkConvert_vBS2HkScaleSC_CombatAIFormulas_Flight()
{
	vBS2HkScaleSC_CombatAIFormulas_Flight = fBS2HkScaleSC_CombatAIFormulas_Flight;
	vBS2HkScaleSC_m128_f32_1_CombatAIFormulas_Flight = fBS2HkScaleSC_CombatAIFormulas_Flight;
	vBS2HkScaleSC_m128_f32_2_CombatAIFormulas_Flight = fBS2HkScaleSC_CombatAIFormulas_Flight;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatAIFormulas_Flight

// @f4 0x142ac1db0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatAIFormulas_Flight {
extern float fHk2BSScaleSC_CombatAIFormulas_Flight;
extern float vHk2BSScaleSC_CombatAIFormulas_Flight;
extern float vHk2BSScaleSC_m128_f32_1_CombatAIFormulas_Flight;
extern float vHk2BSScaleSC_m128_f32_2_CombatAIFormulas_Flight;

void init_bhkConvert_vHk2BSScaleSC_CombatAIFormulas_Flight()
{
	vHk2BSScaleSC_CombatAIFormulas_Flight = fHk2BSScaleSC_CombatAIFormulas_Flight;
	vHk2BSScaleSC_m128_f32_1_CombatAIFormulas_Flight = fHk2BSScaleSC_CombatAIFormulas_Flight;
	vHk2BSScaleSC_m128_f32_2_CombatAIFormulas_Flight = fHk2BSScaleSC_CombatAIFormulas_Flight;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatAIFormulas_Flight

// @f4 0x142bee0e0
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

// @f4 0x142bee140
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas_Flight()
{
}

// @f4 0x142bee150
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Flight {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Flight()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas_Flight

// @f4 0x142bee160
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Flight {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Flight()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas_Flight
