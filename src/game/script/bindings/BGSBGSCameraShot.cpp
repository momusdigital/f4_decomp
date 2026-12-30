// Functions of game/script/bindings/BGSBGSCameraShot in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "BSFixedString.h"

// @f4 0x1412c7820  game/script/bindings/BGSBGSCameraShot.cpp:18
// src: STRING "CameraShot" (the script object type name it passes); reasoned name. It forwards the type id 0x63 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindBGSCameraShotTypeToScript(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x63, "CameraShot");
}

// @f4 0x142ad1e80  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSCameraShot {
struct BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSCameraShot;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSCameraShot();
int atexit_atonexit(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int init_BSScript_Constants_sBaseObjectNameC_BGSBGSCameraShot()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSCameraShot, "ScriptObject");
    return atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSCameraShot);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSCameraShot

// @f4 0x142ad1eb0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSCameraShot {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSBGSCameraShot[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSCameraShot();

void init_BSScript_Constants_sEmptyStateNameC_BGSBGSCameraShot()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSBGSCameraShot, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSCameraShot);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSCameraShot

// @f4 0x142ad1ee0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSCameraShot {
struct BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSCameraShot;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSCameraShot();
int atexit_atonexit(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int init_BSScript_Constants_sSelfVarNameC_BGSBGSCameraShot()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSCameraShot, "self");
    return atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSCameraShot);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSCameraShot

// @f4 0x142ad1f10  bsscript/bsscriptconstants.h:44
struct BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSCameraShot;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSCameraShot();
int atexit_atonexit(void (*function)());

// Builds the global "::State" string and schedules its release.  src: STRING "::State"
int init_BSScript_Constants_sStateVarNameC_BGSBGSCameraShot()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSCameraShot, "::State");
    return atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSCameraShot);
}

// @f4 0x142ad1f40  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSCameraShot {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSCameraShot[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSCameraShot();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSCameraShot()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSCameraShot, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSCameraShot);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSCameraShot

// @f4 0x142bf6c60
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSCameraShot {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSCameraShot;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSCameraShot() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSCameraShot); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSCameraShot

// @f4 0x142bf6c70
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSCameraShot {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSCameraShot;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSCameraShot() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSCameraShot); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSCameraShot

// @f4 0x142bf6c80
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSCameraShot;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSCameraShot() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSCameraShot); }

// @f4 0x142bf6c90
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSCameraShot {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSCameraShot;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSCameraShot() { BSFixedString_dtor(&sStateVarNameC_BGSBGSCameraShot); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSCameraShot

// @f4 0x142bf6ca0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSCameraShot {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSCameraShot;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSCameraShot() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSCameraShot); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSCameraShot
