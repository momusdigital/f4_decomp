// Functions of game/script/bindings/BGSBGSConstructibleObjectBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>

// @f4 0x1413a6570  game/script/bindings/BGSBGSConstructibleObjectBindings.cpp:18
// The "ConstructibleObject" form type name, kept as a plain data blob.  src: string in the executable
extern "C" char str_ConstructibleObject[];

// The registry that receives a form type and its name.  src: reasoned name
class FormTypeRegistry
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void RegisterType(uint32_t uiType, const char* pcName);  // 0x38
};

// The object whose first member holds the registry.  src: reasoned name
struct FormTypeOwner
{
    FormTypeRegistry* m_pRegistry;  // 0x00
};

// Registers the ConstructibleObject form type (0x8F) with the registry.  src: reasoned name
void RegisterConstructibleObjectType(FormTypeOwner* pOwner)
{
    pOwner->m_pRegistry->RegisterType(0x8F, str_ConstructibleObject);
}

// @f4 0x142ad6690  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSConstructibleObjectBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSConstructibleObjectBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSConstructibleObjectBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSBGSConstructibleObjectBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSConstructibleObjectBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSConstructibleObjectBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSConstructibleObjectBindings

// @f4 0x142ad66c0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSConstructibleObjectBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSBGSConstructibleObjectBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSConstructibleObjectBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSBGSConstructibleObjectBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSBGSConstructibleObjectBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSConstructibleObjectBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSConstructibleObjectBindings

// @f4 0x142ad66f0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSConstructibleObjectBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSConstructibleObjectBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSConstructibleObjectBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSBGSConstructibleObjectBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSConstructibleObjectBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSConstructibleObjectBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSConstructibleObjectBindings

// @f4 0x142ad6720  bsscript/bsscriptconstants.h:44
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSConstructibleObjectBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSConstructibleObjectBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSBGSConstructibleObjectBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSConstructibleObjectBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSConstructibleObjectBindings);
}

// @f4 0x142ad6750  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSConstructibleObjectBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSConstructibleObjectBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSConstructibleObjectBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSConstructibleObjectBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSConstructibleObjectBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSConstructibleObjectBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSConstructibleObjectBindings

// @f4 0x142bf8750
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSConstructibleObjectBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSConstructibleObjectBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSConstructibleObjectBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSConstructibleObjectBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSConstructibleObjectBindings

// @f4 0x142bf8760
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSConstructibleObjectBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSConstructibleObjectBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSConstructibleObjectBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSConstructibleObjectBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSConstructibleObjectBindings

// @f4 0x142bf8770
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSConstructibleObjectBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSConstructibleObjectBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSConstructibleObjectBindings); }

// @f4 0x142bf8780
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSConstructibleObjectBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSConstructibleObjectBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSConstructibleObjectBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSConstructibleObjectBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSConstructibleObjectBindings

// @f4 0x142bf8790
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSConstructibleObjectBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSConstructibleObjectBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSConstructibleObjectBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSConstructibleObjectBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSConstructibleObjectBindings
