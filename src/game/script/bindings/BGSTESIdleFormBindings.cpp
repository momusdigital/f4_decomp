// Functions of game/script/bindings/BGSTESIdleFormBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <new>
#include <intrin.h>
#include "shared/Sink.h"

// @f4 0x1413f1300  game/script/bindings/BGSTESIdleFormBindings.cpp:18
struct Holder {
    Sink* sink;
};

// Reports entry 81 as "Idle".  src: STRING "Idle"
void GameScript_BindTESIdleFormTypeToScript(Holder* holder)
{
    holder->sink->Report(81, "Idle");
}

// @f4 0x142adab10  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESIdleFormBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSTESIdleFormBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESIdleFormBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESIdleFormBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESIdleFormBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESIdleFormBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESIdleFormBindings

// @f4 0x142adab40  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESIdleFormBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSTESIdleFormBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESIdleFormBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESIdleFormBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESIdleFormBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESIdleFormBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESIdleFormBindings

// @f4 0x142adab70  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESIdleFormBindings {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSTESIdleFormBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSTESIdleFormBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESIdleFormBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESIdleFormBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESIdleFormBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESIdleFormBindings

// @f4 0x142adaba0  bsscript/bsscriptconstants.h:44
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSTESIdleFormBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSTESIdleFormBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESIdleFormBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESIdleFormBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESIdleFormBindings);
}

// @f4 0x142adabd0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESIdleFormBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESIdleFormBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESIdleFormBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESIdleFormBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESIdleFormBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESIdleFormBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESIdleFormBindings

// @f4 0x142bfa130
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESIdleFormBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESIdleFormBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESIdleFormBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESIdleFormBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESIdleFormBindings

// @f4 0x142bfa140
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESIdleFormBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESIdleFormBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESIdleFormBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESIdleFormBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESIdleFormBindings

// @f4 0x142bfa150
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESIdleFormBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESIdleFormBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESIdleFormBindings); }

// @f4 0x142bfa160
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESIdleFormBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESIdleFormBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESIdleFormBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESIdleFormBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESIdleFormBindings

// @f4 0x142bfa170
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESIdleFormBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESIdleFormBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESIdleFormBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESIdleFormBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESIdleFormBindings
