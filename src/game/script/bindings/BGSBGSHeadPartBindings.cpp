// Functions of game/script/bindings/BGSBGSHeadPartBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "BSFixedString.h"

// @f4 0x1412c7840  game/script/bindings/BGSBGSHeadPartBindings.cpp:23
// src: STRING "HeadPart" (the script object type name it passes); reasoned name. It forwards the type id 0xF and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindBGSHeadPartTypeToScript(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0xF, "HeadPart");
}

// @f4 0x142ad1f70  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSHeadPartBindings {
struct BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSHeadPartBindings;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSHeadPartBindings();
int atexit_atonexit(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int init_BSScript_Constants_sBaseObjectNameC_BGSBGSHeadPartBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSHeadPartBindings, "ScriptObject");
    return atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSHeadPartBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSHeadPartBindings

// @f4 0x142ad1fa0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSHeadPartBindings {
// init_BSScript_Constants_sEmptyStateNameC_BGSBGSHeadPartBindings: static initialiser for the "" node name string; schedules its
// release at exit.

extern BSFixedString sEmptyStateNameC_BGSBGSHeadPartBindings;

BSFixedString* BSFixedString_ctor_char(BSFixedString* a_string, const char* a_text);
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSHeadPartBindings();
int atexit_atonexit(void (*a_function)());

int init_BSScript_Constants_sEmptyStateNameC_BGSBGSHeadPartBindings()
{
    BSFixedString_ctor_char(&sEmptyStateNameC_BGSBGSHeadPartBindings, "");
    return atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSHeadPartBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSHeadPartBindings

// @f4 0x142ad1fd0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSHeadPartBindings {
struct BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSHeadPartBindings;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSHeadPartBindings();
int atexit_atonexit(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int init_BSScript_Constants_sSelfVarNameC_BGSBGSHeadPartBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSHeadPartBindings, "self");
    return atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSHeadPartBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSHeadPartBindings

// @f4 0x142ad2000  bsscript/bsscriptconstants.h:44
struct BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSHeadPartBindings;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSHeadPartBindings();
int atexit_atonexit(void (*function)());

// Builds the global "::State" string and schedules its release.  src: STRING "::State"
int init_BSScript_Constants_sStateVarNameC_BGSBGSHeadPartBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSHeadPartBindings, "::State");
    return atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSHeadPartBindings);
}

// @f4 0x142ad2030  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSHeadPartBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSHeadPartBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSHeadPartBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSHeadPartBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSHeadPartBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSHeadPartBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSHeadPartBindings

// @f4 0x142bf6cb0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSHeadPartBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSHeadPartBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSHeadPartBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSHeadPartBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSHeadPartBindings

// @f4 0x142bf6cc0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSHeadPartBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSHeadPartBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSHeadPartBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSHeadPartBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSHeadPartBindings

// @f4 0x142bf6cd0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSHeadPartBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSHeadPartBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSHeadPartBindings); }

// @f4 0x142bf6ce0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSHeadPartBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSHeadPartBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSHeadPartBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSHeadPartBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSHeadPartBindings

// @f4 0x142bf6cf0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSHeadPartBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSHeadPartBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSHeadPartBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSHeadPartBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSHeadPartBindings
