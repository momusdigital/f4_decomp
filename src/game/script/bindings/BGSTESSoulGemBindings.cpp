// Functions of game/script/bindings/BGSTESSoulGemBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <stddef.h>
#include "hkPlanarPrelude.h"
#include "shared/Sink.h"

// @f4 0x14144d400  game/script/bindings/BGSTESSoulGemBindings.cpp:20
struct Holder {
    Sink* sink;
};

// Reports entry 54 as "SoulGem".  src: STRING "SoulGem"
void GameScript_BindTESSoulGemTypeToScript(Holder* holder)
{
    holder->sink->Report(54, "SoulGem");
}

// @f4 0x142adcea0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESSoulGemBindings {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSTESSoulGemBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESSoulGemBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESSoulGemBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESSoulGemBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESSoulGemBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESSoulGemBindings

// @f4 0x142adced0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESSoulGemBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSTESSoulGemBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESSoulGemBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESSoulGemBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESSoulGemBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESSoulGemBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESSoulGemBindings

// @f4 0x142adcf00  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESSoulGemBindings {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSTESSoulGemBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSTESSoulGemBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESSoulGemBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESSoulGemBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESSoulGemBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESSoulGemBindings

// @f4 0x142adcf30  bsscript/bsscriptconstants.h:44
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSTESSoulGemBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSTESSoulGemBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESSoulGemBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESSoulGemBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESSoulGemBindings);
}

// @f4 0x142adcf60  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESSoulGemBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESSoulGemBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESSoulGemBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESSoulGemBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESSoulGemBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESSoulGemBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESSoulGemBindings

// @f4 0x142bfb050
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESSoulGemBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESSoulGemBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESSoulGemBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESSoulGemBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESSoulGemBindings

// @f4 0x142bfb060
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESSoulGemBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESSoulGemBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESSoulGemBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESSoulGemBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESSoulGemBindings

// @f4 0x142bfb070
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESSoulGemBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESSoulGemBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESSoulGemBindings); }

// @f4 0x142bfb080
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESSoulGemBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESSoulGemBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESSoulGemBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESSoulGemBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESSoulGemBindings

// @f4 0x142bfb090
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESSoulGemBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESSoulGemBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESSoulGemBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESSoulGemBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESSoulGemBindings
