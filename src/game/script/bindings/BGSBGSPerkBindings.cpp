// Functions of game/script/bindings/BGSBGSPerkBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSimpleList.h"
#include "Setting.h"
#include <intrin.h>
#include <stddef.h>

// @f4 0x1413b1880  game/script/bindings/BGSBGSPerkBindings.cpp:26
// src: STRING "Perk" (the script object type name it passes); reasoned name. It forwards the type id 0x5F and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindBGSPerkTypeToScript(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x5F, "Perk");
}

// @f4 0x1413b18a0  game/script/bindings/BGSBGSPerkBindings.cpp:33
// Does nothing (an empty override or callback).
void GameScript_BindBGSPerkToScript()
{
}

// @f4 0x142ad77e0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSPerkBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSPerkBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSPerkBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSBGSPerkBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSPerkBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSPerkBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSPerkBindings

// @f4 0x142ad7810  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSPerkBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSBGSPerkBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSPerkBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSBGSPerkBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSBGSPerkBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSPerkBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSPerkBindings

// @f4 0x142ad7840  bsscript/bsscriptconstants.h:45
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSPerkBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSPerkBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSBGSPerkBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSPerkBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSPerkBindings);
}

// @f4 0x142ad7870  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSPerkBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSPerkBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSPerkBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSBGSPerkBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSPerkBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSPerkBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSPerkBindings

// @f4 0x142ad78a0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSPerkBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSPerkBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSPerkBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSPerkBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSPerkBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSPerkBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSPerkBindings

// @f4 0x142bf8d20
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSPerkBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSPerkBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSPerkBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSPerkBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSPerkBindings

// @f4 0x142bf8d30
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSPerkBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSPerkBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSPerkBindings); }

// @f4 0x142bf8d40
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSPerkBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSPerkBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSPerkBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSPerkBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSPerkBindings

// @f4 0x142bf8d50
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSPerkBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSPerkBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSPerkBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSPerkBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSPerkBindings

// @f4 0x142bf8d60
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSPerkBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSPerkBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSPerkBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSPerkBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSPerkBindings
