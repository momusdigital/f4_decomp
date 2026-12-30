// Functions of game/script/bindings/BGSBGSTextureSetBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <utility>
#include <intrin.h>

// @f4 0x1413b8f20  game/script/bindings/BGSBGSTextureSetBindings.cpp:18
// src: STRING "TextureSet" (the script object type name it passes); reasoned name. It forwards the type id 0x9 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindBGSTextureSetTypeToScript(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x9, "TextureSet");
}

// @f4 0x142ad8530  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSTextureSetBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSTextureSetBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSTextureSetBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSBGSTextureSetBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSTextureSetBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSTextureSetBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSTextureSetBindings

// @f4 0x142ad8560  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSTextureSetBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSBGSTextureSetBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSTextureSetBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSBGSTextureSetBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSBGSTextureSetBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSTextureSetBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSTextureSetBindings

// @f4 0x142ad8590  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSTextureSetBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSTextureSetBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSTextureSetBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSBGSTextureSetBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSTextureSetBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSTextureSetBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSTextureSetBindings

// @f4 0x142ad85c0  bsscript/bsscriptconstants.h:44
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSTextureSetBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSTextureSetBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSBGSTextureSetBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSTextureSetBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSTextureSetBindings);
}

// @f4 0x142ad85f0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSTextureSetBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSTextureSetBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSTextureSetBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSTextureSetBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSTextureSetBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSTextureSetBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSTextureSetBindings

// @f4 0x142bf92e0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSTextureSetBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSTextureSetBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSTextureSetBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSTextureSetBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSTextureSetBindings

// @f4 0x142bf92f0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSTextureSetBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSTextureSetBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSTextureSetBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSTextureSetBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSTextureSetBindings

// @f4 0x142bf9300
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSTextureSetBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSTextureSetBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSTextureSetBindings); }

// @f4 0x142bf9310
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSTextureSetBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSTextureSetBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSTextureSetBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSTextureSetBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSTextureSetBindings

// @f4 0x142bf9320
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSTextureSetBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSTextureSetBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSTextureSetBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSTextureSetBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSTextureSetBindings
