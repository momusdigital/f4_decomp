// Functions of game/script/bindings/BGSBGSComponentBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"
#include "shared/Sink.h"

// @f4 0x141457200  game/script/bindings/BGSBGSComponentBindings.cpp:18
struct Holder {
    Sink* sink;
};

// Reports entry 8 as "Component".  src: STRING "Component"
void GameScript_BindBGSComponentTypeToScript(Holder* holder)
{
    holder->sink->Report(8, "Component");
}

// @f4 0x142add750  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSComponentBindings {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSBGSComponentBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSComponentBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSBGSComponentBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSComponentBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSComponentBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSComponentBindings

// @f4 0x142add780  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSComponentBindings {
// init_BSScript_Constants_sEmptyStateNameC_BGSBGSComponentBindings: static initialiser for the "" node name string; schedules its
// release at exit.

extern BSFixedString sEmptyStateNameC_BGSBGSComponentBindings;

BSFixedString* BSFixedString_ctor_char(BSFixedString* a_string, const char* a_text);
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSComponentBindings();
int atexit_atonexit(void (*a_function)());

int init_BSScript_Constants_sEmptyStateNameC_BGSBGSComponentBindings()
{
    BSFixedString_ctor_char(&sEmptyStateNameC_BGSBGSComponentBindings, "");
    return atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSComponentBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSComponentBindings

// @f4 0x142add7b0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSComponentBindings {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSBGSComponentBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSComponentBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSBGSComponentBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSComponentBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSComponentBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSComponentBindings

// @f4 0x142add7e0  bsscript/bsscriptconstants.h:44
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSBGSComponentBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSBGSComponentBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSBGSComponentBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSComponentBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSComponentBindings);
}

// @f4 0x142add810  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSComponentBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSComponentBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSComponentBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSComponentBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSComponentBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSComponentBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSComponentBindings

// @f4 0x142bfb3e0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSComponentBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSComponentBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSComponentBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSComponentBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSComponentBindings

// @f4 0x142bfb3f0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSComponentBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSComponentBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSComponentBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSComponentBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSComponentBindings

// @f4 0x142bfb400
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSComponentBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSComponentBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSComponentBindings); }

// @f4 0x142bfb410
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSComponentBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSComponentBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSComponentBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSComponentBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSComponentBindings

// @f4 0x142bfb420
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSComponentBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSComponentBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSComponentBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSComponentBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSComponentBindings
