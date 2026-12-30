// Functions of game/script/bindings/BGSBGSMovableStaticBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSimpleList.h"
#include "Setting.h"
#include <intrin.h>
#include <stddef.h>

// @f4 0x1413b11c0  game/script/bindings/BGSBGSMovableStaticBindings.cpp:18
// src: STRING "MovableStatic" (the script object type name it passes); reasoned name. It forwards the type id 0x26 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindBGSMovableStaticTypeToScript(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x26, "MovableStatic");
}

// @f4 0x142ad7410  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSMovableStaticBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSMovableStaticBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSMovableStaticBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSBGSMovableStaticBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSMovableStaticBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSMovableStaticBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSMovableStaticBindings

// @f4 0x142ad7440  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSMovableStaticBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSBGSMovableStaticBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSMovableStaticBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSBGSMovableStaticBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSBGSMovableStaticBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSMovableStaticBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSMovableStaticBindings

// @f4 0x142ad7470  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSMovableStaticBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSMovableStaticBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSMovableStaticBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSBGSMovableStaticBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSMovableStaticBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSMovableStaticBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSMovableStaticBindings

// @f4 0x142ad74a0  bsscript/bsscriptconstants.h:44
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSMovableStaticBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSMovableStaticBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSBGSMovableStaticBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSMovableStaticBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSMovableStaticBindings);
}

// @f4 0x142ad74d0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSMovableStaticBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSMovableStaticBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSMovableStaticBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSMovableStaticBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSMovableStaticBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSMovableStaticBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSMovableStaticBindings

// @f4 0x142bf8bd0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSMovableStaticBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSMovableStaticBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSMovableStaticBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSMovableStaticBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSMovableStaticBindings

// @f4 0x142bf8be0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSMovableStaticBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSMovableStaticBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSMovableStaticBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSMovableStaticBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSMovableStaticBindings

// @f4 0x142bf8bf0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSMovableStaticBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSMovableStaticBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSMovableStaticBindings); }

// @f4 0x142bf8c00
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSMovableStaticBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSMovableStaticBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSMovableStaticBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSMovableStaticBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSMovableStaticBindings

// @f4 0x142bf8c10
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSMovableStaticBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSMovableStaticBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSMovableStaticBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSMovableStaticBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSMovableStaticBindings
