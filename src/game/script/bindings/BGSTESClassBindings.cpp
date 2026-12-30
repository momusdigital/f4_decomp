// Functions of game/script/bindings/BGSTESClassBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <utility>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "shared/Sink.h"

// @f4 0x1413e8f60  game/script/bindings/BGSTESClassBindings.cpp:18
struct Holder {
    Sink* sink;
};

// Reports entry 13 as "Class".  src: STRING "Class"
void GameScript_BindTESClassTypeToScript(Holder* holder)
{
    holder->sink->Report(13, "Class");
}

// @f4 0x142ada090  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESClassBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSTESClassBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESClassBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESClassBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESClassBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESClassBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESClassBindings

// @f4 0x142ada0c0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESClassBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSTESClassBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESClassBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESClassBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESClassBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESClassBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESClassBindings

// @f4 0x142ada0f0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESClassBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSTESClassBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSTESClassBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESClassBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESClassBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESClassBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESClassBindings

// @f4 0x142ada120  bsscript/bsscriptconstants.h:44
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSTESClassBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSTESClassBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESClassBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESClassBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESClassBindings);
}

// @f4 0x142ada150  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESClassBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESClassBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESClassBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESClassBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESClassBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESClassBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESClassBindings

// @f4 0x142bf9d20
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESClassBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESClassBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESClassBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESClassBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESClassBindings

// @f4 0x142bf9d30
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESClassBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESClassBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESClassBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESClassBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESClassBindings

// @f4 0x142bf9d40
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESClassBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESClassBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESClassBindings); }

// @f4 0x142bf9d50
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESClassBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESClassBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESClassBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESClassBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESClassBindings

// @f4 0x142bf9d60
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESClassBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESClassBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESClassBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESClassBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESClassBindings
