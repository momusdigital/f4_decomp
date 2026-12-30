// Functions of game/script/bindings/BGSBGSImpactDataSetBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "shared/Sink.h"

// @f4 0x1413a8280  game/script/bindings/BGSBGSImpactDataSetBindings.cpp:18
struct Holder {
    Sink* sink;
};

// Reports entry 104 as "ImpactDataSet".  src: STRING "ImpactDataSet"
void GameScript_BindBGSImpactDataSetTypeToScript(Holder* holder)
{
    holder->sink->Report(104, "ImpactDataSet");
}

// @f4 0x142ad6bf0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSImpactDataSetBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSImpactDataSetBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSImpactDataSetBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSBGSImpactDataSetBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSImpactDataSetBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSImpactDataSetBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSImpactDataSetBindings

// @f4 0x142ad6c20  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSImpactDataSetBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSBGSImpactDataSetBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSImpactDataSetBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSBGSImpactDataSetBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSBGSImpactDataSetBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSImpactDataSetBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSImpactDataSetBindings

// @f4 0x142ad6c50  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSImpactDataSetBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSImpactDataSetBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSImpactDataSetBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSBGSImpactDataSetBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSImpactDataSetBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSImpactDataSetBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSImpactDataSetBindings

// @f4 0x142ad6c80  bsscript/bsscriptconstants.h:44
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSImpactDataSetBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSImpactDataSetBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSBGSImpactDataSetBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSImpactDataSetBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSImpactDataSetBindings);
}

// @f4 0x142ad6cb0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSImpactDataSetBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSImpactDataSetBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSImpactDataSetBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSImpactDataSetBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSImpactDataSetBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSImpactDataSetBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSImpactDataSetBindings

// @f4 0x142bf8920
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSImpactDataSetBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSImpactDataSetBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSImpactDataSetBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSImpactDataSetBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSImpactDataSetBindings

// @f4 0x142bf8930
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSImpactDataSetBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSImpactDataSetBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSImpactDataSetBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSImpactDataSetBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSImpactDataSetBindings

// @f4 0x142bf8940
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSImpactDataSetBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSImpactDataSetBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSImpactDataSetBindings); }

// @f4 0x142bf8950
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSImpactDataSetBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSImpactDataSetBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSImpactDataSetBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSImpactDataSetBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSImpactDataSetBindings

// @f4 0x142bf8960
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSImpactDataSetBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSImpactDataSetBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSImpactDataSetBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSImpactDataSetBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSImpactDataSetBindings
