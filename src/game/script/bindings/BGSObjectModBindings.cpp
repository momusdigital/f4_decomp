// Functions of game/script/bindings/BGSObjectModBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "shared/ManagedObject.h"
#include "shared/Sink.h"

// @f4 0x14147f720  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSObjectModBindings_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSObjectModBindings_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSObjectModBindings_lambda_3917b636_operator_call

// @f4 0x14147f770  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSObjectModBindings_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSObjectModBindings_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSObjectModBindings_lambda_4b841932_operator_call

// @f4 0x14147f7c0  game/script/bindings/BGSObjectModBindings.cpp:18
struct Holder {
    Sink* sink;
};

// Reports entry 144 as "ObjectMod".  src: STRING "ObjectMod"
void GameScript_BindObjectModTypeToScript(Holder* holder)
{
    holder->sink->Report(144, "ObjectMod");
}

// @f4 0x142adf160  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSObjectModBindings {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSObjectModBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSObjectModBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSObjectModBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSObjectModBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSObjectModBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSObjectModBindings

// @f4 0x142adf190  bsscript/bsscriptconstants.h:42
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSObjectModBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSObjectModBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSObjectModBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSObjectModBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSObjectModBindings);
}

// @f4 0x142adf1c0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSObjectModBindings {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSObjectModBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSObjectModBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSObjectModBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSObjectModBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSObjectModBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSObjectModBindings

// @f4 0x142adf1f0  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSObjectModBindings {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSObjectModBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSObjectModBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSObjectModBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSObjectModBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSObjectModBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSObjectModBindings

// @f4 0x142adf220  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSObjectModBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSObjectModBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSObjectModBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSObjectModBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSObjectModBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSObjectModBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSObjectModBindings

// @f4 0x142bfbd00
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSObjectModBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSObjectModBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSObjectModBindings); }

// @f4 0x142bfbd10
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSObjectModBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSObjectModBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSObjectModBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSObjectModBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSObjectModBindings

// @f4 0x142bfbd20
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSObjectModBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSObjectModBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSObjectModBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSObjectModBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSObjectModBindings

// @f4 0x142bfbd30
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSObjectModBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSObjectModBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSObjectModBindings() { BSFixedString_dtor(&sStateVarNameC_BGSObjectModBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSObjectModBindings

// @f4 0x142bfbd40
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSObjectModBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSObjectModBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSObjectModBindings); }
