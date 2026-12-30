// Functions of game/script/bindings/BGSBGSLocationRefTypeBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "shared/Sink.h"

// @f4 0x1413aeef0  game/script/bindings/BGSBGSLocationRefTypeBindings.cpp:18
struct Holder {
    Sink* sink;
};

// Reports entry 5 as "LocationRefType".  src: STRING "LocationRefType"
void GameScript_BindBGSLocationRefTypeTypeToScript(Holder* holder)
{
    holder->sink->Report(5, "LocationRefType");
}

// @f4 0x142ad7010  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSLocationRefTypeBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSLocationRefTypeBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSLocationRefTypeBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSBGSLocationRefTypeBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSLocationRefTypeBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSLocationRefTypeBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSLocationRefTypeBindings

// @f4 0x142ad7040  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSLocationRefTypeBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSBGSLocationRefTypeBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSLocationRefTypeBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSBGSLocationRefTypeBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSBGSLocationRefTypeBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSLocationRefTypeBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSLocationRefTypeBindings

// @f4 0x142ad7070  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSLocationRefTypeBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSLocationRefTypeBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSLocationRefTypeBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSBGSLocationRefTypeBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSLocationRefTypeBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSLocationRefTypeBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSLocationRefTypeBindings

// @f4 0x142ad70a0  bsscript/bsscriptconstants.h:44
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSLocationRefTypeBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSLocationRefTypeBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSBGSLocationRefTypeBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSLocationRefTypeBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSLocationRefTypeBindings);
}

// @f4 0x142ad70d0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSLocationRefTypeBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSLocationRefTypeBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSLocationRefTypeBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSLocationRefTypeBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSLocationRefTypeBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSLocationRefTypeBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSLocationRefTypeBindings

// @f4 0x142bf8a90
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSLocationRefTypeBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSLocationRefTypeBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSLocationRefTypeBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSLocationRefTypeBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSLocationRefTypeBindings

// @f4 0x142bf8aa0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSLocationRefTypeBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSLocationRefTypeBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSLocationRefTypeBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSLocationRefTypeBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSLocationRefTypeBindings

// @f4 0x142bf8ab0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSLocationRefTypeBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSLocationRefTypeBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSLocationRefTypeBindings); }

// @f4 0x142bf8ac0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSLocationRefTypeBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSLocationRefTypeBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSLocationRefTypeBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSLocationRefTypeBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSLocationRefTypeBindings

// @f4 0x142bf8ad0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSLocationRefTypeBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSLocationRefTypeBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSLocationRefTypeBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSLocationRefTypeBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSLocationRefTypeBindings
