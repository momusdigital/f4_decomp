// Functions of game/script/bindings/BGSActorValueBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "shared/FixedString.h"
#include "shared/Sink.h"

// @f4 0x1413a4e20  game/script/bindings/BGSActorValueBindings.cpp:34
struct Holder {
    Sink* sink;
};

// Reports entry 98 as "ActorValue".  src: STRING "ActorValue"
void GameScript_BindActorValueTypeToScript(Holder* holder)
{
    holder->sink->Report(98, "ActorValue");
}

// @f4 0x1413a4e40  game/script/bindings/BGSActorValueBindings.cpp:41
// Does nothing (an empty override or callback).
void GameScript_BindActorValueToScript()
{
}

// @f4 0x1413a4e50  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSActorValueBindings_lambda_3be798f6_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1413a4e60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSActorValueBindings_lambda_3be798f6_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSActorValueBindings_lambda_3be798f6_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSActorValueBindings_lambda_3be798f6_operator_call

// @f4 0x1413a4ef0  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSActorValueBindings_lambda_c1b5c7f4_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x1413a4f10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSActorValueBindings_lambda_c1b5c7f4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool BGSActorValueBindings_lambda_c1b5c7f4_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSActorValueBindings_lambda_c1b5c7f4_helper_func_cdecl

// @f4 0x142ad61b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSActorValueBindings {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSActorValueBindings();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSActorValueBindings()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSActorValueBindings);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSActorValueBindings

// @f4 0x142ad61c0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSActorValueBindings {
extern FixedString sBaseObjectNameC_BGSActorValueBindings;
FixedString* BSFixedString_ctor_char(FixedString* string, const char* text);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSActorValueBindings();
int atexit_atonexit(void (*cleanup)());

int init_BSScript_Constants_sBaseObjectNameC_BGSActorValueBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSActorValueBindings, "ScriptObject");
    return atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSActorValueBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSActorValueBindings

// @f4 0x142ad61f0  bsscript/bsscriptconstants.h:42
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSActorValueBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSActorValueBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSActorValueBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSActorValueBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSActorValueBindings);
}

// @f4 0x142ad6220  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSActorValueBindings {
struct FixedString;

extern FixedString sSelfVarNameC_BGSActorValueBindings;
void BSFixedString_ctor_char(FixedString* destination, const char* text);
void atexit_BSScript_Constants_sSelfVarNameC_BGSActorValueBindings();
int atexit_atonexit(void (*cleanup)());

int init_BSScript_Constants_sSelfVarNameC_BGSActorValueBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSActorValueBindings, "self");
    return atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSActorValueBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSActorValueBindings

// @f4 0x142ad6250  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSActorValueBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSActorValueBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSActorValueBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSActorValueBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSActorValueBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSActorValueBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSActorValueBindings

// @f4 0x142ad6280  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSActorValueBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSActorValueBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSActorValueBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSActorValueBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSActorValueBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSActorValueBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSActorValueBindings

// @f4 0x142bf8590
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSActorValueBindings()
{
}

// @f4 0x142bf85a0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSActorValueBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSActorValueBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSActorValueBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSActorValueBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSActorValueBindings

// @f4 0x142bf85b0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSActorValueBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSActorValueBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSActorValueBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSActorValueBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSActorValueBindings

// @f4 0x142bf85c0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSActorValueBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSActorValueBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSActorValueBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSActorValueBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSActorValueBindings

// @f4 0x142bf85d0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSActorValueBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSActorValueBindings() { BSFixedString_dtor(&sStateVarNameC_BGSActorValueBindings); }

// @f4 0x142bf85e0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSActorValueBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSActorValueBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSActorValueBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSActorValueBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSActorValueBindings
