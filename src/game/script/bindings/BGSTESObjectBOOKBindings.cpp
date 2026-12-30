// Functions of game/script/bindings/BGSTESObjectBOOKBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>
#include <utility>
#include "shared/Sink.h"

// @f4 0x1413f7b50  game/script/bindings/BGSTESObjectBOOKBindings.cpp:18
struct Holder {
    Sink* sink;
};

// Reports entry 30 as "Book".  src: STRING "Book"
void GameScript_BindTESObjectBOOKTypeToScript(Holder* holder)
{
    holder->sink->Report(30, "Book");
}

// @f4 0x142adb5e0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectBOOKBindings {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSTESObjectBOOKBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectBOOKBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectBOOKBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESObjectBOOKBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectBOOKBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectBOOKBindings

// @f4 0x142adb610  bsscript/bsscriptconstants.h:42
extern unsigned char sEmptyStateNameC_BGSTESObjectBOOKBindings;
extern void BSFixedString_ctor_char(void* string, const char* text);
extern void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectBOOKBindings();
extern int atexit_atonexit(void (*callback)());

// src: reasoned name; initializes an empty static string and registers its cleanup.
int InitializeStaticEmptyString()
{
    BSFixedString_ctor_char(&sEmptyStateNameC_BGSTESObjectBOOKBindings, "");
    return atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectBOOKBindings);
}

// @f4 0x142adb640  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESObjectBOOKBindings {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSTESObjectBOOKBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectBOOKBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESObjectBOOKBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESObjectBOOKBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectBOOKBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESObjectBOOKBindings

// @f4 0x142adb670  bsscript/bsscriptconstants.h:44
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSTESObjectBOOKBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectBOOKBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESObjectBOOKBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESObjectBOOKBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectBOOKBindings);
}

// @f4 0x142adb6a0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectBOOKBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESObjectBOOKBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectBOOKBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectBOOKBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESObjectBOOKBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectBOOKBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectBOOKBindings

// @f4 0x142bfa4d0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESObjectBOOKBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectBOOKBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESObjectBOOKBindings); }

// @f4 0x142bfa4e0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectBOOKBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESObjectBOOKBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectBOOKBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESObjectBOOKBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectBOOKBindings

// @f4 0x142bfa4f0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESObjectBOOKBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectBOOKBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESObjectBOOKBindings); }

// @f4 0x142bfa500
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectBOOKBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESObjectBOOKBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectBOOKBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESObjectBOOKBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectBOOKBindings

// @f4 0x142bfa510
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESObjectBOOKBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectBOOKBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESObjectBOOKBindings); }
