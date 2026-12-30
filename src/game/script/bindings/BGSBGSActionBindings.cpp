// Functions of game/script/bindings/BGSBGSActionBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <utility>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include <new>
#include "shared/Sink.h"

// @f4 0x1413a5600  game/script/bindings/BGSBGSActionBindings.cpp:18
struct Holder {
    Sink* sink;
};

// Reports entry 6 as "Action".  src: STRING "Action"
void GameScript_BindBGSActionTypeToScript(Holder* holder)
{
    holder->sink->Report(6, "Action");
}

// @f4 0x142ad63c0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSActionBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSActionBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSActionBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSBGSActionBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSActionBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSActionBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSActionBindings

// @f4 0x142ad63f0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSActionBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSBGSActionBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSActionBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSBGSActionBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSBGSActionBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSActionBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSActionBindings

// @f4 0x142ad6420  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSActionBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSActionBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSActionBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSBGSActionBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSActionBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSActionBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSActionBindings

// @f4 0x142ad6450  bsscript/bsscriptconstants.h:44
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSActionBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSActionBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSBGSActionBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSActionBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSActionBindings);
}

// @f4 0x142ad6480  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSActionBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSActionBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSActionBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSActionBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSActionBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSActionBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSActionBindings

// @f4 0x142bf8660
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSActionBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSActionBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSActionBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSActionBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSActionBindings

// @f4 0x142bf8670
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSActionBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSActionBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSActionBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSActionBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSActionBindings

// @f4 0x142bf8680
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSActionBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSActionBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSActionBindings); }

// @f4 0x142bf8690
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSActionBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSActionBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSActionBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSActionBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSActionBindings

// @f4 0x142bf86a0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSActionBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSActionBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSActionBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSActionBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSActionBindings
