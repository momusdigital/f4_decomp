// Functions of game/script/bindings/BGSTESAmmoBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <utility>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "shared/Sink.h"

// @f4 0x1413e8f40  game/script/bindings/BGSTESAmmoBindings.cpp:18
struct Holder {
    Sink* sink;
};

// Reports entry 44 as "Ammo".  src: STRING "Ammo"
void GameScript_BindTESAmmoTypeToScript(Holder* holder)
{
    holder->sink->Report(44, "Ammo");
}

// @f4 0x142ad9fa0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESAmmoBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSTESAmmoBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESAmmoBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESAmmoBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESAmmoBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESAmmoBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESAmmoBindings

// @f4 0x142ad9fd0  bsscript/bsscriptconstants.h:42
class BSFixedString;

void BSFixedString_ctor_char(BSFixedString* string, const char* text); // constructor
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESAmmoBindings();                                         // exit-time destructor of the string
int  atexit_atonexit(void (*function)());                       // atexit

extern BSFixedString sEmptyStateNameC_BGSTESAmmoBindings;

// Static initialiser: an empty fixed string.
int init_BSScript_Constants_sEmptyStateNameC_BGSTESAmmoBindings()
{
    BSFixedString_ctor_char(&sEmptyStateNameC_BGSTESAmmoBindings, "");
    return atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESAmmoBindings);
}

// @f4 0x142ada000  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESAmmoBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSTESAmmoBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSTESAmmoBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESAmmoBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESAmmoBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESAmmoBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESAmmoBindings

// @f4 0x142ada030  bsscript/bsscriptconstants.h:44
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSTESAmmoBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSTESAmmoBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESAmmoBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESAmmoBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESAmmoBindings);
}

// @f4 0x142ada060  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESAmmoBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESAmmoBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESAmmoBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESAmmoBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESAmmoBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESAmmoBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESAmmoBindings

// @f4 0x142bf9cd0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESAmmoBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESAmmoBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESAmmoBindings); }

// @f4 0x142bf9ce0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESAmmoBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESAmmoBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESAmmoBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESAmmoBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESAmmoBindings

// @f4 0x142bf9cf0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESAmmoBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESAmmoBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESAmmoBindings); }

// @f4 0x142bf9d00
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESAmmoBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESAmmoBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESAmmoBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESAmmoBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESAmmoBindings

// @f4 0x142bf9d10
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESAmmoBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESAmmoBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESAmmoBindings); }
