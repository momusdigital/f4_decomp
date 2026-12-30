// Functions of game/script/bindings/BGSBGSExplosionBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1413a8240  game/script/bindings/BGSBGSExplosionBindings.cpp:18
// The interface this object forwards to. Only the slot this code calls is known.
class EventRegistry {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Register(uint32_t id, const char* name);
};

struct ExplosionRegistrar {
    EventRegistry* registry;
};

// Registers the "Explosion" entry (id 0x5A) with the registry.
void GameScript_BindBGSExplosionTypeToScript(ExplosionRegistrar* registrar) {
    registrar->registry->Register(0x5A, "Explosion");
}

// @f4 0x142ad6a10  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSExplosionBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSExplosionBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSExplosionBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSBGSExplosionBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSExplosionBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSExplosionBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSExplosionBindings

// @f4 0x142ad6a40  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSExplosionBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSBGSExplosionBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSExplosionBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSBGSExplosionBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSBGSExplosionBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSExplosionBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSExplosionBindings

// @f4 0x142ad6a70  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSExplosionBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSExplosionBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSExplosionBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSBGSExplosionBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSExplosionBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSExplosionBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSExplosionBindings

// @f4 0x142ad6aa0  bsscript/bsscriptconstants.h:44
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSExplosionBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSExplosionBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSBGSExplosionBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSExplosionBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSExplosionBindings);
}

// @f4 0x142ad6ad0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSExplosionBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSExplosionBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSExplosionBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSExplosionBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSExplosionBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSExplosionBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSExplosionBindings

// @f4 0x142bf8880
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSExplosionBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSExplosionBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSExplosionBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSExplosionBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSExplosionBindings

// @f4 0x142bf8890
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSExplosionBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSExplosionBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSExplosionBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSExplosionBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSExplosionBindings

// @f4 0x142bf88a0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSExplosionBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSExplosionBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSExplosionBindings); }

// @f4 0x142bf88b0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSExplosionBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSExplosionBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSExplosionBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSExplosionBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSExplosionBindings

// @f4 0x142bf88c0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSExplosionBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSExplosionBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSExplosionBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSExplosionBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSExplosionBindings
