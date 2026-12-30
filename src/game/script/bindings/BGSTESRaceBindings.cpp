// Functions of game/script/bindings/BGSTESRaceBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <stddef.h>
#include "BSTArray.h"
#include "shared/ManagedObject.h"
#include "shared/Sink.h"

// @f4 0x14144d1d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSTESRaceBindings_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSTESRaceBindings_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSTESRaceBindings_lambda_3917b636_operator_call

// @f4 0x14144d220  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTESRaceBindings_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSTESRaceBindings_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSTESRaceBindings_lambda_4b841932_operator_call

// @f4 0x14144d270  game/script/bindings/BGSTESRaceBindings.cpp:18
struct Holder {
    Sink* sink;
};

// Reports entry 17 as "Race".  src: STRING "Race"
void GameScript_BindTESRaceTypeToScript(Holder* holder)
{
    holder->sink->Report(17, "Race");
}

// @f4 0x14144d290  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSTESRaceBindings_lambda_062ac3ec_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x14144d2a0  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSTESRaceBindings_lambda_062ac3ec_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x14144d330  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTESRaceBindings_lambda_87349f49_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSTESRaceBindings_lambda_87349f49_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSTESRaceBindings_lambda_87349f49_operator_call

// @f4 0x14144d380  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTESRaceBindings_lambda_87349f49_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSTESRaceBindings_lambda_87349f49_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSTESRaceBindings_lambda_87349f49_helper_func_cdecl

// @f4 0x142adcbf0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSTESRaceBindings {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSTESRaceBindings();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSTESRaceBindings()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSTESRaceBindings);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSTESRaceBindings

// @f4 0x142adcc00  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTESRaceBindings();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTESRaceBindings()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTESRaceBindings);
}

// @f4 0x142adcc10  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSTESRaceBindings {
extern float DEG_1_BGSTESRaceBindings;
extern float DEG_15_BGSTESRaceBindings;

void init_DEG_15_BGSTESRaceBindings()
{
    DEG_15_BGSTESRaceBindings = DEG_1_BGSTESRaceBindings * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSTESRaceBindings

// @f4 0x142adcc30  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSTESRaceBindings {
extern float DEG_TO_RAD_BGSTESRaceBindings;
extern float DEG_1_BGSTESRaceBindings;

void init_DEG_1_BGSTESRaceBindings()
{
    DEG_1_BGSTESRaceBindings = DEG_TO_RAD_BGSTESRaceBindings;
}
}   // namespace ns_init_DEG_1_BGSTESRaceBindings

// @f4 0x142adcc50  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSTESRaceBindings[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSTESRaceBindings()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSTESRaceBindings, 0);
}

// @f4 0x142adcc60  bspathfinding/MovementDefines.h:247
extern float DEG_15_BGSTESRaceBindings;
extern float fMaxAngleToConsiderForwardC_BGSTESRaceBindings;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSTESRaceBindings()
{
    fMaxAngleToConsiderForwardC_BGSTESRaceBindings = DEG_15_BGSTESRaceBindings;
}

// @f4 0x142adcc80  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSTESRaceBindings {
extern float DEG_1_BGSTESRaceBindings;
extern float fSmallAngleS_BGSTESRaceBindings;

void init_Movement_Constants_fSmallAngleS_BGSTESRaceBindings()
{
    fSmallAngleS_BGSTESRaceBindings = DEG_1_BGSTESRaceBindings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSTESRaceBindings

// @f4 0x142adcca0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSTESRaceBindings {
extern float DEG_1_BGSTESRaceBindings;
extern float fSmallAngleSpeedS_BGSTESRaceBindings;

void init_Movement_Constants_fSmallAngleSpeedS_BGSTESRaceBindings()
{
    fSmallAngleSpeedS_BGSTESRaceBindings = DEG_1_BGSTESRaceBindings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSTESRaceBindings

// @f4 0x142adccc0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESRaceBindings {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSTESRaceBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESRaceBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESRaceBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESRaceBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESRaceBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESRaceBindings

// @f4 0x142adccf0  bsscript/bsscriptconstants.h:42
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSTESRaceBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESRaceBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESRaceBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESRaceBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESRaceBindings);
}

// @f4 0x142adcd20  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESRaceBindings {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSTESRaceBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSTESRaceBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESRaceBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESRaceBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESRaceBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESRaceBindings

// @f4 0x142adcd50  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESRaceBindings {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSTESRaceBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSTESRaceBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESRaceBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESRaceBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESRaceBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESRaceBindings

// @f4 0x142adcd80  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESRaceBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESRaceBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESRaceBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESRaceBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESRaceBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESRaceBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESRaceBindings

// @f4 0x142bfaf90
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSTESRaceBindings()
{
}

// @f4 0x142bfafa0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTESRaceBindings {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTESRaceBindings()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTESRaceBindings

// @f4 0x142bfafb0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESRaceBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESRaceBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESRaceBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESRaceBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESRaceBindings

// @f4 0x142bfafc0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESRaceBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESRaceBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESRaceBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESRaceBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESRaceBindings

// @f4 0x142bfafd0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESRaceBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESRaceBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESRaceBindings); }

// @f4 0x142bfafe0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESRaceBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESRaceBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESRaceBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESRaceBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESRaceBindings

// @f4 0x142bfaff0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESRaceBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESRaceBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESRaceBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESRaceBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESRaceBindings
