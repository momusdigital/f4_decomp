// Functions of game/script/bindings/BGSBGSAssociationTypeBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <utility>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include <new>
#include "shared/Sink.h"

// @f4 0x1413a5620  game/script/bindings/BGSBGSAssociationTypeBindings.cpp:18
struct Holder {
    Sink* sink;
};

// Reports entry 127 as "AssociationType".  src: STRING "AssociationType"
void GameScript_BindBGSAssociationTypeTypeToScript(Holder* holder)
{
    holder->sink->Report(127, "AssociationType");
}

// @f4 0x142ad64b0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSAssociationTypeBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSAssociationTypeBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSAssociationTypeBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSBGSAssociationTypeBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSAssociationTypeBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSAssociationTypeBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSAssociationTypeBindings

// @f4 0x142ad64e0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSAssociationTypeBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSBGSAssociationTypeBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSAssociationTypeBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSBGSAssociationTypeBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSBGSAssociationTypeBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSAssociationTypeBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSAssociationTypeBindings

// @f4 0x142ad6510  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSAssociationTypeBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSAssociationTypeBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSAssociationTypeBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSBGSAssociationTypeBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSAssociationTypeBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSAssociationTypeBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSAssociationTypeBindings

// @f4 0x142ad6540  bsscript/bsscriptconstants.h:44
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSAssociationTypeBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSAssociationTypeBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSBGSAssociationTypeBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSAssociationTypeBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSAssociationTypeBindings);
}

// @f4 0x142ad6570  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSAssociationTypeBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSAssociationTypeBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSAssociationTypeBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSAssociationTypeBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSAssociationTypeBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSAssociationTypeBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSAssociationTypeBindings

// @f4 0x142bf86b0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSAssociationTypeBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSAssociationTypeBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSAssociationTypeBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSAssociationTypeBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSAssociationTypeBindings

// @f4 0x142bf86c0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSAssociationTypeBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSAssociationTypeBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSAssociationTypeBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSAssociationTypeBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSAssociationTypeBindings

// @f4 0x142bf86d0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSAssociationTypeBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSAssociationTypeBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSAssociationTypeBindings); }

// @f4 0x142bf86e0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSAssociationTypeBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSAssociationTypeBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSAssociationTypeBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSAssociationTypeBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSAssociationTypeBindings

// @f4 0x142bf86f0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSAssociationTypeBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSAssociationTypeBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSAssociationTypeBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSAssociationTypeBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSAssociationTypeBindings
