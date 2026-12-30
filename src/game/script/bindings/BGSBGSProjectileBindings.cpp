// Functions of game/script/bindings/BGSBGSProjectileBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSimpleList.h"
#include "Setting.h"
#include <intrin.h>
#include <stddef.h>

// @f4 0x1413b18b0  game/script/bindings/BGSBGSProjectileBindings.cpp:18
// src: STRING "Projectile" (the script object type name it passes); reasoned name. It forwards the type id 0x33 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindBGSProjectileTypeToScript(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x33, "Projectile");
}

// @f4 0x142ad78d0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSProjectileBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSProjectileBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSProjectileBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSBGSProjectileBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSProjectileBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSProjectileBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSProjectileBindings

// @f4 0x142ad7900  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSProjectileBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSBGSProjectileBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSProjectileBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSBGSProjectileBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSBGSProjectileBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSProjectileBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSProjectileBindings

// @f4 0x142ad7930  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSProjectileBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSProjectileBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSProjectileBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSBGSProjectileBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSProjectileBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSProjectileBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSProjectileBindings

// @f4 0x142ad7960  bsscript/bsscriptconstants.h:44
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSProjectileBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSProjectileBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSBGSProjectileBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSProjectileBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSProjectileBindings);
}

// @f4 0x142ad7990  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSProjectileBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSProjectileBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSProjectileBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSProjectileBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSProjectileBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSProjectileBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSProjectileBindings

// @f4 0x142bf8d70
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSProjectileBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSProjectileBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSProjectileBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSProjectileBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSProjectileBindings

// @f4 0x142bf8d80
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSProjectileBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSProjectileBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSProjectileBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSProjectileBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSProjectileBindings

// @f4 0x142bf8d90
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSProjectileBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSProjectileBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSProjectileBindings); }

// @f4 0x142bf8da0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSProjectileBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSProjectileBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSProjectileBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSProjectileBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSProjectileBindings

// @f4 0x142bf8db0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSProjectileBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSProjectileBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSProjectileBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSProjectileBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSProjectileBindings
