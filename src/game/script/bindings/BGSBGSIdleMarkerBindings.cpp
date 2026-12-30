// Functions of game/script/bindings/BGSBGSIdleMarkerBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>

// @f4 0x1412c7860  game/script/bindings/BGSBGSIdleMarkerBindings.cpp:18
// src: STRING "IdleMarker" (the script object type name it passes); reasoned name. It forwards the type id 0x31 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindBGSIdleMarkerTypeToScript(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x31, "IdleMarker");
}

// @f4 0x142ad2060  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSIdleMarkerBindings {
struct BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSIdleMarkerBindings;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSIdleMarkerBindings();
int atexit_atonexit(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int init_BSScript_Constants_sBaseObjectNameC_BGSBGSIdleMarkerBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSIdleMarkerBindings, "ScriptObject");
    return atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSIdleMarkerBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSIdleMarkerBindings

// @f4 0x142ad2090  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSIdleMarkerBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSBGSIdleMarkerBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSIdleMarkerBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSBGSIdleMarkerBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSBGSIdleMarkerBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSIdleMarkerBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSIdleMarkerBindings

// @f4 0x142ad20c0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSIdleMarkerBindings {
struct BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSIdleMarkerBindings;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSIdleMarkerBindings();
int atexit_atonexit(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int init_BSScript_Constants_sSelfVarNameC_BGSBGSIdleMarkerBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSIdleMarkerBindings, "self");
    return atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSIdleMarkerBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSIdleMarkerBindings

// @f4 0x142ad20f0  bsscript/bsscriptconstants.h:44
struct BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSIdleMarkerBindings;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSIdleMarkerBindings();
int atexit_atonexit(void (*function)());

// Builds the global "::State" string and schedules its release.  src: STRING "::State"
int init_BSScript_Constants_sStateVarNameC_BGSBGSIdleMarkerBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSIdleMarkerBindings, "::State");
    return atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSIdleMarkerBindings);
}

// @f4 0x142ad2120  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSIdleMarkerBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSIdleMarkerBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSIdleMarkerBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSIdleMarkerBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSIdleMarkerBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSIdleMarkerBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSIdleMarkerBindings

// @f4 0x142bf6d00
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSIdleMarkerBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSIdleMarkerBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSIdleMarkerBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSIdleMarkerBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSIdleMarkerBindings

// @f4 0x142bf6d10
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSIdleMarkerBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSIdleMarkerBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSIdleMarkerBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSIdleMarkerBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSIdleMarkerBindings

// @f4 0x142bf6d20
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSIdleMarkerBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSIdleMarkerBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSIdleMarkerBindings); }

// @f4 0x142bf6d30
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSIdleMarkerBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSIdleMarkerBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSIdleMarkerBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSIdleMarkerBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSIdleMarkerBindings

// @f4 0x142bf6d40
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSIdleMarkerBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSIdleMarkerBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSIdleMarkerBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSIdleMarkerBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSIdleMarkerBindings
