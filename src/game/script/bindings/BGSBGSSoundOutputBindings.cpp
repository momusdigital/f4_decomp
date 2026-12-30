// Functions of game/script/bindings/BGSBGSSoundOutputBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <utility>
#include <intrin.h>

// @f4 0x1413b8490  game/script/bindings/BGSBGSSoundOutputBindings.cpp:18
// src: STRING "OutputModel" (the script object type name it passes); reasoned name. It forwards the type id 0x87 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindBGSSoundOutputTypeToScript(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x87, "OutputModel");
}

// @f4 0x142ad8160  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundOutputBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSSoundOutputBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundOutputBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundOutputBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSSoundOutputBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundOutputBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundOutputBindings

// @f4 0x142ad8190  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundOutputBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSBGSSoundOutputBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundOutputBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundOutputBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSBGSSoundOutputBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundOutputBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundOutputBindings

// @f4 0x142ad81c0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSSoundOutputBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSSoundOutputBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSSoundOutputBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSBGSSoundOutputBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSSoundOutputBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSSoundOutputBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSSoundOutputBindings

// @f4 0x142ad81f0  bsscript/bsscriptconstants.h:44
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSSoundOutputBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSSoundOutputBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSBGSSoundOutputBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSSoundOutputBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSSoundOutputBindings);
}

// @f4 0x142ad8220  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundOutputBindings {
struct FixedString;
extern FixedString sUngroupedPropertyGroupNameC_BGSBGSSoundOutputBindings;

void BSFixedString_ctor_char(FixedString* value, const char* text);
int atexit_atonexit(void (*cleanup)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundOutputBindings();

int init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundOutputBindings()
{
    BSFixedString_ctor_char(&sUngroupedPropertyGroupNameC_BGSBGSSoundOutputBindings, "");
    return atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundOutputBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundOutputBindings

// @f4 0x142bf9130
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundOutputBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSSoundOutputBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundOutputBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSSoundOutputBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundOutputBindings

// @f4 0x142bf9140
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundOutputBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSSoundOutputBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundOutputBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSSoundOutputBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundOutputBindings

// @f4 0x142bf9150
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSSoundOutputBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSSoundOutputBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSSoundOutputBindings); }

// @f4 0x142bf9160
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSSoundOutputBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSSoundOutputBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSSoundOutputBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSSoundOutputBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSSoundOutputBindings

// @f4 0x142bf9170
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundOutputBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSSoundOutputBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundOutputBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSSoundOutputBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundOutputBindings
