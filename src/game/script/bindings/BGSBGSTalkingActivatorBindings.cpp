// Functions of game/script/bindings/BGSBGSTalkingActivatorBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <utility>
#include <intrin.h>

// @f4 0x1413b84b0  game/script/bindings/BGSBGSTalkingActivatorBindings.cpp:18
// src: STRING "TalkingActivator" (the script object type name it passes); reasoned name. It forwards the type id 0x1C and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindBGSTalkingActivatorTypeToScript(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x1C, "TalkingActivator");
}

// @f4 0x142ad8250  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSTalkingActivatorBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSTalkingActivatorBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSTalkingActivatorBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSBGSTalkingActivatorBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSTalkingActivatorBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSTalkingActivatorBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSTalkingActivatorBindings

// @f4 0x142ad8280  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSTalkingActivatorBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSBGSTalkingActivatorBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSTalkingActivatorBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSBGSTalkingActivatorBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSBGSTalkingActivatorBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSTalkingActivatorBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSTalkingActivatorBindings

// @f4 0x142ad82b0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSTalkingActivatorBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSTalkingActivatorBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSTalkingActivatorBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSBGSTalkingActivatorBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSTalkingActivatorBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSTalkingActivatorBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSTalkingActivatorBindings

// @f4 0x142ad82e0  bsscript/bsscriptconstants.h:44
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSTalkingActivatorBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSTalkingActivatorBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSBGSTalkingActivatorBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSTalkingActivatorBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSTalkingActivatorBindings);
}

// @f4 0x142ad8310  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSTalkingActivatorBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSTalkingActivatorBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSTalkingActivatorBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSTalkingActivatorBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSTalkingActivatorBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSTalkingActivatorBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSTalkingActivatorBindings

// @f4 0x142bf9180
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSTalkingActivatorBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSTalkingActivatorBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSTalkingActivatorBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSTalkingActivatorBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSTalkingActivatorBindings

// @f4 0x142bf9190
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSTalkingActivatorBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSTalkingActivatorBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSTalkingActivatorBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSTalkingActivatorBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSTalkingActivatorBindings

// @f4 0x142bf91a0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSTalkingActivatorBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSTalkingActivatorBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSTalkingActivatorBindings); }

// @f4 0x142bf91b0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSTalkingActivatorBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSTalkingActivatorBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSTalkingActivatorBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSTalkingActivatorBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSTalkingActivatorBindings

// @f4 0x142bf91c0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSTalkingActivatorBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSTalkingActivatorBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSTalkingActivatorBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSTalkingActivatorBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSTalkingActivatorBindings
