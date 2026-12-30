// Functions of game/script/bindings/BGSTESObjectLIGHBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <utility>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "shared/Sink.h"

// @f4 0x1413fab90  game/script/bindings/BGSTESObjectLIGHBindings.cpp:20
struct Holder {
    Sink* sink;
};

// Reports entry 34 as "Light".  src: STRING "Light"
void GameScript_BindTESObjectLIGHTypeToScript(Holder* holder)
{
    holder->sink->Report(34, "Light");
}

// @f4 0x142adba00  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectLIGHBindings {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSTESObjectLIGHBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectLIGHBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectLIGHBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESObjectLIGHBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectLIGHBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectLIGHBindings

// @f4 0x142adba30  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESObjectLIGHBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSTESObjectLIGHBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectLIGHBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESObjectLIGHBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESObjectLIGHBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectLIGHBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESObjectLIGHBindings

// @f4 0x142adba60  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESObjectLIGHBindings {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSTESObjectLIGHBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectLIGHBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESObjectLIGHBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESObjectLIGHBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectLIGHBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESObjectLIGHBindings

// @f4 0x142adba90  bsscript/bsscriptconstants.h:44
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSTESObjectLIGHBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectLIGHBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESObjectLIGHBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESObjectLIGHBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectLIGHBindings);
}

// @f4 0x142adbac0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectLIGHBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESObjectLIGHBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectLIGHBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectLIGHBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESObjectLIGHBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectLIGHBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectLIGHBindings

// @f4 0x142bfa650
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectLIGHBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESObjectLIGHBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectLIGHBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESObjectLIGHBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectLIGHBindings

// @f4 0x142bfa660
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectLIGHBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESObjectLIGHBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectLIGHBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESObjectLIGHBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectLIGHBindings

// @f4 0x142bfa670
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESObjectLIGHBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectLIGHBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESObjectLIGHBindings); }

// @f4 0x142bfa680
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectLIGHBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESObjectLIGHBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectLIGHBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESObjectLIGHBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectLIGHBindings

// @f4 0x142bfa690
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectLIGHBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESObjectLIGHBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectLIGHBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESObjectLIGHBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectLIGHBindings
