// Functions of game/script/bindings/BGSTESShoutBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <stddef.h>
#include "hkPlanarPrelude.h"
#include "shared/Sink.h"

// @f4 0x14144d3e0  game/script/bindings/BGSTESShoutBindings.cpp:18
struct Holder {
    Sink* sink;
};

// Reports entry 123 as "Shout".  src: STRING "Shout"
void GameScript_BindTESShoutTypeToScript(Holder* holder)
{
    holder->sink->Report(123, "Shout");
}

// @f4 0x142adcdb0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESShoutBindings {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSTESShoutBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESShoutBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESShoutBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESShoutBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESShoutBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESShoutBindings

// @f4 0x142adcde0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESShoutBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSTESShoutBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESShoutBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESShoutBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESShoutBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESShoutBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESShoutBindings

// @f4 0x142adce10  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESShoutBindings {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSTESShoutBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSTESShoutBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESShoutBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESShoutBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESShoutBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESShoutBindings

// @f4 0x142adce40  bsscript/bsscriptconstants.h:44
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSTESShoutBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSTESShoutBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESShoutBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESShoutBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESShoutBindings);
}

// @f4 0x142adce70  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESShoutBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESShoutBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESShoutBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESShoutBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESShoutBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESShoutBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESShoutBindings

// @f4 0x142bfb000
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESShoutBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESShoutBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESShoutBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESShoutBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESShoutBindings

// @f4 0x142bfb010
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESShoutBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESShoutBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESShoutBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESShoutBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESShoutBindings

// @f4 0x142bfb020
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESShoutBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESShoutBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESShoutBindings); }

// @f4 0x142bfb030
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESShoutBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESShoutBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESShoutBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESShoutBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESShoutBindings

// @f4 0x142bfb040
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESShoutBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESShoutBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESShoutBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESShoutBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESShoutBindings
