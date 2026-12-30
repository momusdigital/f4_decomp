// Functions of bspathfinding/MovementAgentSaveLoadCompatibility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include "BSSpinLock.h"
#include <cstdint>
#include <intrin.h>
#include "shared/ConstructedObject.h"
#include "shared/CreatorObject.h"
#include "shared/FactoryBase.h"
#include "shared/FixedString.h"
#include "shared/MovementAgent.h"
#include "BSFixedString.h"

// @f4 0x14252f780  bspathfinding/MovementAgentSaveLoadCompatibility.cpp:170
namespace ns_MovementAgentSaveLoadCompatibility_InitSDM {
struct FactoryDispatch;
struct Creator { const FactoryDispatch* dispatch; };
struct Entry { FixedString key; Creator* value; Entry* next; };
struct Registry {
    unsigned flags, capacity, freeCount, lastFree;
    Entry* sentinel;
    Entry local[64];
    Entry* entries;
};
struct OverwriteExisting {};
struct Manager { void* dispatch; Registry factories; };

extern void BSFixedString_ctor_char(FixedString*, const char*);
extern int atexit_atonexit(void (*)());
extern Manager* BSTSingletonImplicit_QInstance_MovementAgent();
extern void BSCRC32_GenerateCRC_uint64(unsigned*, const char*, unsigned);
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive(Registry*, Entry*, unsigned, const FixedString*, Creator* const*, const OverwriteExisting&);
extern void BSTScatterTableBase_Rehash_MovementAgent(Registry*);
extern void MovementAgent_RegisterSaveType(unsigned char, const FixedString*);
extern __declspec(thread) unsigned etMemContextS;
extern unsigned S4_MovementAgentSaveLoadCompatibility;
extern FixedString anonymous_namespace_MovementHandlerAgentAngleControllerLoadScrapper_QClassAgentType_typeString;
extern unsigned anonymous_namespace_MovementHandlerAgentAngleControllerLoadScrapper_QClassAgentType_local_static_guard;
extern Creator autoRegisterMovementHandlerAgentAngleControllerLoadScrapper;
extern const FactoryDispatch AutoRegisterFactory_vftable_MovementHandlerAgentAngleControllerLoadScrapper, AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentAngleControllerLoadScrapper;
extern void atexit_anonymous_namespace_MovementHandlerAgentAngleControllerLoadScrapper_QClassAgentType_typeString();
extern void atexit_MovementAgentSaveLoadCompatibility_InitSDM_autoRegisterMovementHandlerAgentAngleControllerLoadScrapper();
extern FixedString anonymous_namespace_MovementHandlerAgentLargeDeltaLoadScrapper_QClassAgentType_typeString;
extern unsigned anonymous_namespace_MovementHandlerAgentLargeDeltaLoadScrapper_QClassAgentType_local_static_guard;
extern Creator autoRegisterMovementHandlerAgentLargeDeltaLoadScrapper;
extern const FactoryDispatch AutoRegisterFactory_vftable_MovementHandlerAgentLargeDeltaLoadScrapper, AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentLargeDeltaLoadScrapper;
extern void atexit_anonymous_namespace_MovementHandlerAgentLargeDeltaLoadScrapper_QClassAgentType_typeString();
extern void atexit_MovementAgentSaveLoadCompatibility_InitSDM_autoRegisterMovementHandlerAgentLargeDeltaLoadScrapper();
extern FixedString anonymous_namespace_MovementHandlerAgentTranslationControllerLoadScrapper_QClassAgentType_typeString;
extern unsigned anonymous_namespace_MovementHandlerAgentTranslationControllerLoadScrapper_QClassAgentType_local_static_guard;
extern Creator autoRegisterMovementHandlerAgentTranslationControllerLoadScrapper;
extern const FactoryDispatch AutoRegisterFactory_vftable_MovementHandlerAgentTranslationControllerLoadScrapper, AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentTranslationControllerLoadScrapper;
extern void atexit_anonymous_namespace_MovementHandlerAgentTranslationControllerLoadScrapper_QClassAgentType_typeString();
extern void atexit_MovementAgentSaveLoadCompatibility_InitSDM_autoRegisterMovementHandlerAgentTranslationControllerLoadScrapper();

inline void registerFactory(const FixedString* name, Creator* const& creator) {
    Registry* registry = &BSTSingletonImplicit_QInstance_MovementAgent()->factories;
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(&hash, name->data, 0);
    unsigned keyHash = hash;
    OverwriteExisting overwrite;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive(registry, registry->entries, keyHash, name, &creator, overwrite))
        BSTScatterTableBase_Rehash_MovementAgent(registry);
}

struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned category) : previous(etMemContextS) {
        etMemContextS = category;
    }
    void restore() const { etMemContextS = previous; }
};

void MovementAgentSaveLoadCompatibility_InitSDM() {
    MemoryContext context(76);
    if (!(S4_MovementAgentSaveLoadCompatibility & 1)) {
        S4_MovementAgentSaveLoadCompatibility |= 1;
        if (!(anonymous_namespace_MovementHandlerAgentAngleControllerLoadScrapper_QClassAgentType_local_static_guard & 1)) {
            anonymous_namespace_MovementHandlerAgentAngleControllerLoadScrapper_QClassAgentType_local_static_guard |= 1;
            BSFixedString_ctor_char(&anonymous_namespace_MovementHandlerAgentAngleControllerLoadScrapper_QClassAgentType_typeString, "Angle Controller");
            atexit_atonexit(atexit_anonymous_namespace_MovementHandlerAgentAngleControllerLoadScrapper_QClassAgentType_typeString);
        }
        autoRegisterMovementHandlerAgentAngleControllerLoadScrapper.dispatch = &AutoRegisterFactory_vftable_MovementHandlerAgentAngleControllerLoadScrapper;
        registerFactory(&anonymous_namespace_MovementHandlerAgentAngleControllerLoadScrapper_QClassAgentType_typeString, &autoRegisterMovementHandlerAgentAngleControllerLoadScrapper);
        autoRegisterMovementHandlerAgentAngleControllerLoadScrapper.dispatch = &AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentAngleControllerLoadScrapper;
        MovementAgent_RegisterSaveType(2, &anonymous_namespace_MovementHandlerAgentAngleControllerLoadScrapper_QClassAgentType_typeString);
        atexit_atonexit(atexit_MovementAgentSaveLoadCompatibility_InitSDM_autoRegisterMovementHandlerAgentAngleControllerLoadScrapper);
    }
    if (!(S4_MovementAgentSaveLoadCompatibility & 2)) {
        S4_MovementAgentSaveLoadCompatibility |= 2;
        if (!(anonymous_namespace_MovementHandlerAgentLargeDeltaLoadScrapper_QClassAgentType_local_static_guard & 1)) {
            anonymous_namespace_MovementHandlerAgentLargeDeltaLoadScrapper_QClassAgentType_local_static_guard |= 1;
            BSFixedString_ctor_char(&anonymous_namespace_MovementHandlerAgentLargeDeltaLoadScrapper_QClassAgentType_typeString, "Large Delta Idle");
            atexit_atonexit(atexit_anonymous_namespace_MovementHandlerAgentLargeDeltaLoadScrapper_QClassAgentType_typeString);
        }
        autoRegisterMovementHandlerAgentLargeDeltaLoadScrapper.dispatch = &AutoRegisterFactory_vftable_MovementHandlerAgentLargeDeltaLoadScrapper;
        registerFactory(&anonymous_namespace_MovementHandlerAgentLargeDeltaLoadScrapper_QClassAgentType_typeString, &autoRegisterMovementHandlerAgentLargeDeltaLoadScrapper);
        autoRegisterMovementHandlerAgentLargeDeltaLoadScrapper.dispatch = &AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentLargeDeltaLoadScrapper;
        MovementAgent_RegisterSaveType(6, &anonymous_namespace_MovementHandlerAgentLargeDeltaLoadScrapper_QClassAgentType_typeString);
        atexit_atonexit(atexit_MovementAgentSaveLoadCompatibility_InitSDM_autoRegisterMovementHandlerAgentLargeDeltaLoadScrapper);
    }
    if (!(S4_MovementAgentSaveLoadCompatibility & 4)) {
        S4_MovementAgentSaveLoadCompatibility |= 4;
        if (!(anonymous_namespace_MovementHandlerAgentTranslationControllerLoadScrapper_QClassAgentType_local_static_guard & 1)) {
            anonymous_namespace_MovementHandlerAgentTranslationControllerLoadScrapper_QClassAgentType_local_static_guard |= 1;
            BSFixedString_ctor_char(&anonymous_namespace_MovementHandlerAgentTranslationControllerLoadScrapper_QClassAgentType_typeString, "Translation Controller");
            atexit_atonexit(atexit_anonymous_namespace_MovementHandlerAgentTranslationControllerLoadScrapper_QClassAgentType_typeString);
        }
        autoRegisterMovementHandlerAgentTranslationControllerLoadScrapper.dispatch = &AutoRegisterFactory_vftable_MovementHandlerAgentTranslationControllerLoadScrapper;
        registerFactory(&anonymous_namespace_MovementHandlerAgentTranslationControllerLoadScrapper_QClassAgentType_typeString, &autoRegisterMovementHandlerAgentTranslationControllerLoadScrapper);
        autoRegisterMovementHandlerAgentTranslationControllerLoadScrapper.dispatch = &AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentTranslationControllerLoadScrapper;
        MovementAgent_RegisterSaveType(9, &anonymous_namespace_MovementHandlerAgentTranslationControllerLoadScrapper_QClassAgentType_typeString);
        atexit_atonexit(atexit_MovementAgentSaveLoadCompatibility_InitSDM_autoRegisterMovementHandlerAgentTranslationControllerLoadScrapper);
    }
    context.restore();
}
}   // namespace ns_MovementAgentSaveLoadCompatibility_InitSDM

// @f4 0x14252fb10  bspathfinding/bspathingstream.h:142
struct Self_14252fb10 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual uint32_t Read(uint32_t* value);
};

// Reads one 32-bit value through the object's fifth virtual function and stores it into *out; returns what the read reports.
uint32_t BSPathingStreamRead_ReadEnum_MovementHandlerAgentLargeDeltaLoadScrapper(Self_14252fb10* object, uint32_t* out)
{
    uint32_t value;
    uint32_t result = object->Read(&value);
    *out = value;
    return result;
}

// @f4 0x14252fb30  bspathfinding/bspathingstream.h:142
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source14252fb30 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum_MovementHandlerAgentTranslationControllerLoadScrapper(Source14252fb30* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}

// @f4 0x14252fb50  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentAngleControllerLoadScrapper {
// Forward declarations of vftables // src: PDB 1.10.155
extern const void *AutoRegisterFactory_vftable_MovementHandlerAgentAngleControllerLoadScrapper[];
extern const void *AutoRegisterCreator_vftable_MovementHandlerAgentAngleControllerLoadScrapper[];

// Forward declarations of callees // src: PDB 1.10.155
struct BSTFactoryManager; // src: reasoned
struct BSFixedString; // src: reasoned
BSTFactoryManager *__fastcall BSTSingletonImplicit_QInstance_MovementAgent(void);
void __fastcall BSTScatterTableBase_SetAtImpl_MovementAgent(void *scatterTable, const BSFixedString *identifier, const void **creatorPtr);

// AutoRegisterCreator constructor // src: PDB 1.10.155
struct AutoRegisterCreator { // src: reasoned
    const void *__vftable;
};

AutoRegisterCreator *__fastcall AutoRegisterCreator_ctor_MovementHandlerAgentAngleControllerLoadScrapper( // src: PDB 1.10.155
    AutoRegisterCreator *thisPtr,
    const BSFixedString *arIdentifier)
{
    thisPtr->__vftable = AutoRegisterFactory_vftable_MovementHandlerAgentAngleControllerLoadScrapper;
    AutoRegisterCreator *thisa = thisPtr;
    BSTFactoryManager *movementAgent = BSTSingletonImplicit_QInstance_MovementAgent();
    BSTScatterTableBase_SetAtImpl_MovementAgent((void *)((uintptr_t)movementAgent + 8), arIdentifier, (const void **)&thisa);
    thisPtr->__vftable = AutoRegisterCreator_vftable_MovementHandlerAgentAngleControllerLoadScrapper;
    return thisPtr;
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentAngleControllerLoadScrapper

// @f4 0x14252fba0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentLargeDeltaLoadScrapper {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_MovementHandlerAgentLargeDeltaLoadScrapper[];
extern const void* const AutoRegisterCreator_vftable_MovementHandlerAgentLargeDeltaLoadScrapper[];


struct FactoryManager14252fba0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager14252fba0* BSTSingletonImplicit_QInstance_MovementAgent();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* factories, const BSFixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator14252fba0 {
    const void* const* vftable;

    AutoRegisterCreator14252fba0* AutoRegisterCreator_ctor_MovementHandlerAgentLargeDeltaLoadScrapper(const BSFixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator14252fba0* AutoRegisterCreator14252fba0::AutoRegisterCreator_ctor_MovementHandlerAgentLargeDeltaLoadScrapper(const BSFixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_MovementHandlerAgentLargeDeltaLoadScrapper;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_MovementAgent(BSTSingletonImplicit_QInstance_MovementAgent()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_MovementHandlerAgentLargeDeltaLoadScrapper;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentLargeDeltaLoadScrapper

// @f4 0x14252fbf0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentTranslationControllerLoadScrapper {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_MovementHandlerAgentTranslationControllerLoadScrapper[];
extern const void* const AutoRegisterCreator_vftable_MovementHandlerAgentTranslationControllerLoadScrapper[];


struct FactoryManager14252fbf0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager14252fbf0* BSTSingletonImplicit_QInstance_MovementAgent();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* factories, const BSFixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator14252fbf0 {
    const void* const* vftable;

    AutoRegisterCreator14252fbf0* AutoRegisterCreator_ctor_MovementHandlerAgentTranslationControllerLoadScrapper(const BSFixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator14252fbf0* AutoRegisterCreator14252fbf0::AutoRegisterCreator_ctor_MovementHandlerAgentTranslationControllerLoadScrapper(const BSFixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_MovementHandlerAgentTranslationControllerLoadScrapper;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_MovementAgent(BSTSingletonImplicit_QInstance_MovementAgent()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_MovementHandlerAgentTranslationControllerLoadScrapper;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentTranslationControllerLoadScrapper

// @f4 0x14252fc40  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentAngleControllerLoadScrapper {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const AutoRegisterFactory_vftable_MovementHandlerAgentAngleControllerLoadScrapper[];


struct FactoryManager14252fc40 {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager14252fc40* BSTSingletonImplicit_QInstance_MovementAgent();
// Register a creator under a key.
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* factories, const BSFixedString& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct AutoRegisterFactory14252fc40 {
    const void* const* vftable;

    AutoRegisterFactory14252fc40* AutoRegisterFactory_ctor_MovementHandlerAgentAngleControllerLoadScrapper(const BSFixedString& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
AutoRegisterFactory14252fc40* AutoRegisterFactory14252fc40::AutoRegisterFactory_ctor_MovementHandlerAgentAngleControllerLoadScrapper(const BSFixedString& aIdentifier)
{
    vftable = AutoRegisterFactory_vftable_MovementHandlerAgentAngleControllerLoadScrapper;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_MovementAgent(BSTSingletonImplicit_QInstance_MovementAgent()->factories, aIdentifier, self);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentAngleControllerLoadScrapper

// @f4 0x14252fc90  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentLargeDeltaLoadScrapper {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const AutoRegisterFactory_vftable_MovementHandlerAgentLargeDeltaLoadScrapper[];


struct FactoryManager14252fc90 {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager14252fc90* BSTSingletonImplicit_QInstance_MovementAgent();
// Register a creator under a key.
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* factories, const BSFixedString& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct AutoRegisterFactory14252fc90 {
    const void* const* vftable;

    AutoRegisterFactory14252fc90* AutoRegisterFactory_ctor_MovementHandlerAgentLargeDeltaLoadScrapper(const BSFixedString& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
AutoRegisterFactory14252fc90* AutoRegisterFactory14252fc90::AutoRegisterFactory_ctor_MovementHandlerAgentLargeDeltaLoadScrapper(const BSFixedString& aIdentifier)
{
    vftable = AutoRegisterFactory_vftable_MovementHandlerAgentLargeDeltaLoadScrapper;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_MovementAgent(BSTSingletonImplicit_QInstance_MovementAgent()->factories, aIdentifier, self);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentLargeDeltaLoadScrapper

// @f4 0x14252fce0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentTranslationControllerLoadScrapper {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const AutoRegisterFactory_vftable_MovementHandlerAgentTranslationControllerLoadScrapper[];


struct FactoryManager14252fce0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager14252fce0* BSTSingletonImplicit_QInstance_MovementAgent();
// Register a creator under a key.
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* factories, const BSFixedString& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct AutoRegisterFactory14252fce0 {
    const void* const* vftable;

    AutoRegisterFactory14252fce0* AutoRegisterFactory_ctor_MovementHandlerAgentTranslationControllerLoadScrapper(const BSFixedString& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
AutoRegisterFactory14252fce0* AutoRegisterFactory14252fce0::AutoRegisterFactory_ctor_MovementHandlerAgentTranslationControllerLoadScrapper(const BSFixedString& aIdentifier)
{
    vftable = AutoRegisterFactory_vftable_MovementHandlerAgentTranslationControllerLoadScrapper;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_MovementAgent(BSTSingletonImplicit_QInstance_MovementAgent()->factories, aIdentifier, self);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentTranslationControllerLoadScrapper

// @f4 0x14252fd30  bspathfinding/MovementAgent.h:166
namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentAngleControllerLoadScrapper {
// Vtables stored into the object during construction.
extern void* AutoRegisterFactory_vftable_MovementHandlerAgentAngleControllerLoadScrapper;
extern void* AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentAngleControllerLoadScrapper;

FactoryBase* BSTSingletonImplicit_QInstance_MovementAgent(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentAngleControllerLoadScrapper(CreatorObject* object, void* arIdentifier, bool aucSaveType)
{
    object->vtable = &AutoRegisterFactory_vftable_MovementHandlerAgentAngleControllerLoadScrapper;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementAgent(object);
    BSTScatterTableBase_SetAtImpl_MovementAgent(&base->field_08, arIdentifier, &self);
    object->vtable = &AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentAngleControllerLoadScrapper;
    MovementAgent_RegisterSaveType(aucSaveType, arIdentifier);
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentAngleControllerLoadScrapper

// @f4 0x14252fda0  bspathfinding/MovementAgent.h:166
namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentLargeDeltaLoadScrapper {
// Vtables stored into the object during construction.
extern void* AutoRegisterFactory_vftable_MovementHandlerAgentLargeDeltaLoadScrapper;
extern void* AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentLargeDeltaLoadScrapper;

FactoryBase* BSTSingletonImplicit_QInstance_MovementAgent(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentLargeDeltaLoadScrapper(CreatorObject* object, void* arIdentifier, bool aucSaveType)
{
    object->vtable = &AutoRegisterFactory_vftable_MovementHandlerAgentLargeDeltaLoadScrapper;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementAgent(object);
    BSTScatterTableBase_SetAtImpl_MovementAgent(&base->field_08, arIdentifier, &self);
    object->vtable = &AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentLargeDeltaLoadScrapper;
    MovementAgent_RegisterSaveType(aucSaveType, arIdentifier);
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentLargeDeltaLoadScrapper

// @f4 0x14252fe10  bspathfinding/MovementAgent.h:166
namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentTranslationControllerLoadScrapper {
// Vtables stored into the object during construction.
extern void* AutoRegisterFactory_vftable_MovementHandlerAgentTranslationControllerLoadScrapper;
extern void* AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentTranslationControllerLoadScrapper;

FactoryBase* BSTSingletonImplicit_QInstance_MovementAgent(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentTranslationControllerLoadScrapper(CreatorObject* object, void* arIdentifier, bool aucSaveType)
{
    object->vtable = &AutoRegisterFactory_vftable_MovementHandlerAgentTranslationControllerLoadScrapper;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementAgent(object);
    BSTScatterTableBase_SetAtImpl_MovementAgent(&base->field_08, arIdentifier, &self);
    object->vtable = &AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentTranslationControllerLoadScrapper;
    MovementAgent_RegisterSaveType(aucSaveType, arIdentifier);
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentTranslationControllerLoadScrapper

// @f4 0x14252feb0  bspathfinding/MovementAgentSaveLoadCompatibility.cpp:20
namespace ns_MovementHandlerAgentAngleControllerLoadScrapper_ctor {
// Base constructor of the object.
void MovementAgent_ctor(ConstructedObject* object);

extern const char MovementHandlerAgentAngleControllerLoadScrapper_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* MovementHandlerAgentAngleControllerLoadScrapper_ctor(ConstructedObject* object)
{
    MovementAgent_ctor(object);
    object->vtable = &MovementHandlerAgentAngleControllerLoadScrapper_vftable;
    return object;
}
}   // namespace ns_MovementHandlerAgentAngleControllerLoadScrapper_ctor

// @f4 0x14252fee0  bspathfinding/MovementAgentSaveLoadCompatibility.cpp:65
namespace ns_MovementHandlerAgentLargeDeltaLoadScrapper_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const MovementHandlerAgentLargeDeltaLoadScrapper_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* MovementHandlerAgentLargeDeltaLoadScrapper_ctor();
};
// Base class constructor.
void MovementAgent_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::MovementHandlerAgentLargeDeltaLoadScrapper_ctor()
{
    MovementAgent_ctor(this);
    vftable = MovementHandlerAgentLargeDeltaLoadScrapper_vftable;
    return this;
}
}   // namespace ns_MovementHandlerAgentLargeDeltaLoadScrapper_ctor

// @f4 0x14252ff10  bspathfinding/MovementAgentSaveLoadCompatibility.cpp:117
namespace ns_MovementHandlerAgentTranslationControllerLoadScrapper_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const MovementHandlerAgentTranslationControllerLoadScrapper_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* MovementHandlerAgentTranslationControllerLoadScrapper_ctor();
};
// Base class constructor.
void MovementAgent_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::MovementHandlerAgentTranslationControllerLoadScrapper_ctor()
{
    MovementAgent_ctor(this);
    vftable = MovementHandlerAgentTranslationControllerLoadScrapper_vftable;
    return this;
}
}   // namespace ns_MovementHandlerAgentTranslationControllerLoadScrapper_ctor

// @f4 0x142530030
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentAngleControllerLoadScrapper {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentAngleControllerLoadScrapper(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentAngleControllerLoadScrapper(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentAngleControllerLoadScrapper

// @f4 0x142530080
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentLargeDeltaLoadScrapper {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentLargeDeltaLoadScrapper(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentLargeDeltaLoadScrapper(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentLargeDeltaLoadScrapper

// @f4 0x1425300d0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentTranslationControllerLoadScrapper {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentTranslationControllerLoadScrapper(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentTranslationControllerLoadScrapper(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentTranslationControllerLoadScrapper

// @f4 0x142530120
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentAngleControllerLoadScrapper {
extern const unsigned char IBSTCreator_MovementAgent_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* cbuffer, void* initFence);      // MemoryManager::UpdateInitState // src: PDB 1.10.155
void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool zero); // MemoryManager::Deallocate // src: PDB 1.10.155

// AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAngleControllerLoadScrapper,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64>>::scalar deleting destructor // src: PDB 1.10.155
void* AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentAngleControllerLoadScrapper(void* thisPtr, int shouldDeallocate)
{
    *reinterpret_cast<const void**>(thisPtr) = IBSTCreator_MovementAgent_vftable;

    if (shouldDeallocate & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentAngleControllerLoadScrapper

// @f4 0x142530170
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentLargeDeltaLoadScrapper {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentLargeDeltaLoadScrapper(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentLargeDeltaLoadScrapper(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentLargeDeltaLoadScrapper

// @f4 0x1425301c0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentTranslationControllerLoadScrapper {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentTranslationControllerLoadScrapper(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentTranslationControllerLoadScrapper(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentTranslationControllerLoadScrapper

// @f4 0x142530210
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentAngleControllerLoadScrapper {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentAngleControllerLoadScrapper(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentAngleControllerLoadScrapper(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentAngleControllerLoadScrapper

// @f4 0x142530260
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentLargeDeltaLoadScrapper {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentLargeDeltaLoadScrapper(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentLargeDeltaLoadScrapper(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentLargeDeltaLoadScrapper

// @f4 0x1425302b0
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentTranslationControllerLoadScrapper {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentTranslationControllerLoadScrapper(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentTranslationControllerLoadScrapper(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentTranslationControllerLoadScrapper

// @f4 0x142530300
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentAngleControllerLoadScrapper {

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MovementHandlerAgentAngleControllerLoadScrapper, MovementAgent> (RTTI type descriptor; a template argument is in an anonymous namespace)
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementHandlerAgentAngleControllerLoadScrapper_MovementAgent_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* object, uint32_t flags)
{
    object->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentAngleControllerLoadScrapper

// @f4 0x142530350

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MovementHandlerAgentLargeDeltaLoadScrapper, MovementAgent> (RTTI type descriptor; a template argument is in an anonymous namespace)
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementHandlerAgentLargeDeltaLoadScrapper_MovementAgent_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* object, uint32_t flags)
{
    object->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x1425303a0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentTranslationControllerLoadScrapper {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentTranslationControllerLoadScrapper(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentTranslationControllerLoadScrapper(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentTranslationControllerLoadScrapper

// @f4 0x1425303f0
extern const void* const MovementHandlerAgentAngleControllerLoadScrapper_vftable[];
void MovementAgent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI MovementHandlerAgentAngleControllerLoadScrapper; REASONED destroys the object and conditionally releases its storage.
void* DeleteMovementHandlerAgentAngleControllerLoadScrapper(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = MovementHandlerAgentAngleControllerLoadScrapper_vftable;
    MovementAgent_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}

// @f4 0x142530450
namespace ns_MovementHandlerAgentLargeDeltaLoadScrapper_scalar_deleting_dtor {
extern const void* const MovementHandlerAgentLargeDeltaLoadScrapper_vftable[];
void MovementAgent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI MovementHandlerAgentLargeDeltaLoadScrapper; REASONED destroys the object and conditionally releases its storage.
void* DeleteMovementHandlerAgentLargeDeltaLoadScrapper(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = MovementHandlerAgentLargeDeltaLoadScrapper_vftable;
    MovementAgent_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_MovementHandlerAgentLargeDeltaLoadScrapper_scalar_deleting_dtor

// @f4 0x1425304b0
namespace ns_MovementHandlerAgentTranslationControllerLoadScrapper_scalar_deleting_dtor {
extern const void* const MovementHandlerAgentTranslationControllerLoadScrapper_vftable[];
void MovementAgent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI MovementHandlerAgentTranslationControllerLoadScrapper; REASONED destroys the object and conditionally releases its storage.
void* DeleteMovementHandlerAgentTranslationControllerLoadScrapper(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = MovementHandlerAgentTranslationControllerLoadScrapper_vftable;
    MovementAgent_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_MovementHandlerAgentTranslationControllerLoadScrapper_scalar_deleting_dtor

// @f4 0x142530510  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_MovementHandlerAgentAngleControllerLoadScrapper {
struct MovementAgent;

struct MovementAgent
{
	void** pVtable;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* MovementHandlerAgentAngleControllerLoadScrapper_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void MovementAgent_ctor(MovementAgent*);

MovementAgent* BSTDerivedCreator_Create_MovementHandlerAgentAngleControllerLoadScrapper()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MovementAgent* r1 = static_cast<MovementAgent*>(MemoryManager_Instance_cbuffer.Allocate(0x18, 0, false));
	if (r1)
	{
	MovementAgent_ctor(r1);
	r1->pVtable = MovementHandlerAgentAngleControllerLoadScrapper_vftable;
	return r1;
	}
	return r1;
}
}   // namespace ns_BSTDerivedCreator_Create_MovementHandlerAgentAngleControllerLoadScrapper

// @f4 0x142530580  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_MovementHandlerAgentLargeDeltaLoadScrapper {
struct MovementAgent;

struct MovementAgent
{
	void** pVtable;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* MovementHandlerAgentLargeDeltaLoadScrapper_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void MovementAgent_ctor(MovementAgent*);

MovementAgent* BSTDerivedCreator_Create_MovementHandlerAgentLargeDeltaLoadScrapper()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MovementAgent* r1 = static_cast<MovementAgent*>(MemoryManager_Instance_cbuffer.Allocate(0x18, 0, false));
	if (r1)
	{
	MovementAgent_ctor(r1);
	r1->pVtable = MovementHandlerAgentLargeDeltaLoadScrapper_vftable;
	return r1;
	}
	return r1;
}
}   // namespace ns_BSTDerivedCreator_Create_MovementHandlerAgentLargeDeltaLoadScrapper

// @f4 0x1425305f0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_MovementHandlerAgentTranslationControllerLoadScrapper {
struct MovementAgent;

struct MovementAgent
{
	void** pVtable;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* MovementHandlerAgentTranslationControllerLoadScrapper_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void MovementAgent_ctor(MovementAgent*);

MovementAgent* BSTDerivedCreator_Create_MovementHandlerAgentTranslationControllerLoadScrapper()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MovementAgent* r1 = static_cast<MovementAgent*>(MemoryManager_Instance_cbuffer.Allocate(0x18, 0, false));
	if (r1)
	{
	MovementAgent_ctor(r1);
	r1->pVtable = MovementHandlerAgentTranslationControllerLoadScrapper_vftable;
	return r1;
	}
	return r1;
}
}   // namespace ns_BSTDerivedCreator_Create_MovementHandlerAgentTranslationControllerLoadScrapper

// @f4 0x142530660  bssystem/bstcreatefactory.h:111
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_MovementHandlerAgentAngleControllerLoadScrapper(void*, MovementAgent* product)
{
    delete product;
}
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142530680  bssystem/bstcreatefactory.h:111
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_MovementHandlerAgentLargeDeltaLoadScrapper(void*, MovementAgent* product)
{
    delete product;
}
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x1425306a0  bssystem/bstcreatefactory.h:111
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_MovementHandlerAgentTranslationControllerLoadScrapper(void*, MovementAgent* product)
{
    delete product;
}
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x1425306c0  bspathfinding/MovementAgentSaveLoadCompatibility.cpp:46
// Reports the object's type tag.
char MovementHandlerAgentAngleControllerLoadScrapper_GetAgentSaveType()
{
    return 2;
}

// @f4 0x1425306d0  bspathfinding/MovementAgentSaveLoadCompatibility.cpp:91
// Virtual slot returning the handler's delta kind: a large-delta load scrapper.
unsigned char MovementHandlerAgentLargeDeltaLoadScrapper_GetAgentSaveType()
{
    return 6;
}

// @f4 0x1425306e0  bspathfinding/MovementAgentSaveLoadCompatibility.cpp:143
// Virtual slot returning the handler's delta kind: a translation-controller load scrapper.
unsigned char MovementHandlerAgentTranslationControllerLoadScrapper_GetAgentSaveType()
{
    return 9;
}

// @f4 0x1425306f0  bspathfinding/MovementAgentSaveLoadCompatibility.cpp:34
namespace ns_MovementHandlerAgentAngleControllerLoadScrapper_GetAgentType {
extern int anonymous_namespace_MovementHandlerAgentAngleControllerLoadScrapper_QClassAgentType_local_static_guard;
extern unsigned char anonymous_namespace_MovementHandlerAgentAngleControllerLoadScrapper_QClassAgentType_typeString[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_MovementHandlerAgentAngleControllerLoadScrapper_QClassAgentType_typeString();

void* MovementHandlerAgentAngleControllerLoadScrapper_GetAgentType()
{
    if ((anonymous_namespace_MovementHandlerAgentAngleControllerLoadScrapper_QClassAgentType_local_static_guard & 1) == 0)
    {
        anonymous_namespace_MovementHandlerAgentAngleControllerLoadScrapper_QClassAgentType_local_static_guard = anonymous_namespace_MovementHandlerAgentAngleControllerLoadScrapper_QClassAgentType_local_static_guard | 1;
        BSFixedString_ctor_char(anonymous_namespace_MovementHandlerAgentAngleControllerLoadScrapper_QClassAgentType_typeString, "Angle Controller");
        atexit_atonexit(atexit_anonymous_namespace_MovementHandlerAgentAngleControllerLoadScrapper_QClassAgentType_typeString);
    }
    return anonymous_namespace_MovementHandlerAgentAngleControllerLoadScrapper_QClassAgentType_typeString;
}
}   // namespace ns_MovementHandlerAgentAngleControllerLoadScrapper_GetAgentType

// @f4 0x142530750  bspathfinding/MovementAgentSaveLoadCompatibility.cpp:79
namespace ns_MovementHandlerAgentLargeDeltaLoadScrapper_GetAgentType {
extern int anonymous_namespace_MovementHandlerAgentLargeDeltaLoadScrapper_QClassAgentType_local_static_guard;
extern unsigned char anonymous_namespace_MovementHandlerAgentLargeDeltaLoadScrapper_QClassAgentType_typeString[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_MovementHandlerAgentLargeDeltaLoadScrapper_QClassAgentType_typeString();

void* MovementHandlerAgentLargeDeltaLoadScrapper_GetAgentType()
{
    if ((anonymous_namespace_MovementHandlerAgentLargeDeltaLoadScrapper_QClassAgentType_local_static_guard & 1) == 0)
    {
        anonymous_namespace_MovementHandlerAgentLargeDeltaLoadScrapper_QClassAgentType_local_static_guard = anonymous_namespace_MovementHandlerAgentLargeDeltaLoadScrapper_QClassAgentType_local_static_guard | 1;
        BSFixedString_ctor_char(anonymous_namespace_MovementHandlerAgentLargeDeltaLoadScrapper_QClassAgentType_typeString, "Large Delta Idle");
        atexit_atonexit(atexit_anonymous_namespace_MovementHandlerAgentLargeDeltaLoadScrapper_QClassAgentType_typeString);
    }
    return anonymous_namespace_MovementHandlerAgentLargeDeltaLoadScrapper_QClassAgentType_typeString;
}
}   // namespace ns_MovementHandlerAgentLargeDeltaLoadScrapper_GetAgentType

// @f4 0x1425307b0  bspathfinding/MovementAgentSaveLoadCompatibility.cpp:131
namespace ns_MovementHandlerAgentTranslationControllerLoadScrapper_GetAgentType {
extern int anonymous_namespace_MovementHandlerAgentTranslationControllerLoadScrapper_QClassAgentType_local_static_guard;
extern unsigned char anonymous_namespace_MovementHandlerAgentTranslationControllerLoadScrapper_QClassAgentType_typeString[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_MovementHandlerAgentTranslationControllerLoadScrapper_QClassAgentType_typeString();

void* MovementHandlerAgentTranslationControllerLoadScrapper_GetAgentType()
{
    if ((anonymous_namespace_MovementHandlerAgentTranslationControllerLoadScrapper_QClassAgentType_local_static_guard & 1) == 0)
    {
        anonymous_namespace_MovementHandlerAgentTranslationControllerLoadScrapper_QClassAgentType_local_static_guard = anonymous_namespace_MovementHandlerAgentTranslationControllerLoadScrapper_QClassAgentType_local_static_guard | 1;
        BSFixedString_ctor_char(anonymous_namespace_MovementHandlerAgentTranslationControllerLoadScrapper_QClassAgentType_typeString, "Translation Controller");
        atexit_atonexit(atexit_anonymous_namespace_MovementHandlerAgentTranslationControllerLoadScrapper_QClassAgentType_typeString);
    }
    return anonymous_namespace_MovementHandlerAgentTranslationControllerLoadScrapper_QClassAgentType_typeString;
}
}   // namespace ns_MovementHandlerAgentTranslationControllerLoadScrapper_GetAgentType

// @f4 0x142530810  bspathfinding/MovementAgentSaveLoadCompatibility.cpp:53
// Virtual slot 3: the angle-controller load scrapper reports no extra value.
int MovementHandlerAgentAngleControllerLoadScrapper_GetPipelineStageInterface()
{
    return 0;
}

// @f4 0x142530820  bspathfinding/MovementAgentSaveLoadCompatibility.cpp:98
// Virtual slot 3: the large-delta load scrapper reports no extra value.
int MovementHandlerAgentLargeDeltaLoadScrapper_GetPipelineStageInterface()
{
    return 0;
}

// @f4 0x142530830  bspathfinding/MovementAgentSaveLoadCompatibility.cpp:150
// Virtual slot 3: the translation-controller load scrapper reports no extra value.
int MovementHandlerAgentTranslationControllerLoadScrapper_GetPipelineStageInterface()
{
    return 0;
}

// @f4 0x142530840  bspathfinding/MovementAgentSaveLoadCompatibility.cpp:57
// Does nothing (an empty override or callback).
void MovementHandlerAgentAngleControllerLoadScrapper_LoadGame()
{
}

// @f4 0x142530850  bspathfinding/MovementAgentSaveLoadCompatibility.cpp:102
namespace ns_MovementHandlerAgentLargeDeltaLoadScrapper_LoadGame {
class MovementHandlerAgentLargeDeltaLoadScrapper;

struct BSPathingStreamRead {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Read(uint32_t* value);
};

// src: RTTI (slot 12 of the anonymous-namespace MovementHandlerAgentLargeDeltaLoadScrapper's vtable); the function's
// name is not known. Reads one value from the source it is given into a local and discards it.
void MovementHandlerAgentLargeDeltaLoadScrapper_LoadGame(MovementHandlerAgentLargeDeltaLoadScrapper* object, BSPathingStreamRead& source)
{
    uint32_t value;
    source.Read(&value);
}
}   // namespace ns_MovementHandlerAgentLargeDeltaLoadScrapper_LoadGame

// @f4 0x142530870  bspathfinding/MovementAgentSaveLoadCompatibility.cpp:154
namespace ns_MovementHandlerAgentTranslationControllerLoadScrapper_LoadGame {
class MovementHandlerAgentTranslationControllerLoadScrapper;

struct BSPathingStreamRead {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void ReadValue(uint32_t* value);
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void ReadFlag(bool* value);
};

// src: RTTI (slot 12 of the anonymous-namespace MovementHandlerAgentTranslationControllerLoadScrapper's vtable); the
// function's name is not known. Reads a flag and a 32-bit value from the source and discards both.
void MovementHandlerAgentTranslationControllerLoadScrapper_LoadGame(MovementHandlerAgentTranslationControllerLoadScrapper* object, BSPathingStreamRead& source)
{
    bool flag = false;
    source.ReadFlag(&flag);
    uint32_t value;
    source.ReadValue(&value);
}
}   // namespace ns_MovementHandlerAgentTranslationControllerLoadScrapper_LoadGame

// @f4 0x1425308d0  bspathfinding/MovementAgentSaveLoadCompatibility.cpp:27
extern int anonymous_namespace_MovementHandlerAgentAngleControllerLoadScrapper_QClassAgentType_local_static_guard;
extern unsigned char anonymous_namespace_MovementHandlerAgentAngleControllerLoadScrapper_QClassAgentType_typeString[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_MovementHandlerAgentAngleControllerLoadScrapper_QClassAgentType_typeString();

void* MovementHandlerAgentAngleControllerLoadScrapper_QClassAgentType()
{
    if ((anonymous_namespace_MovementHandlerAgentAngleControllerLoadScrapper_QClassAgentType_local_static_guard & 1) == 0)
    {
        anonymous_namespace_MovementHandlerAgentAngleControllerLoadScrapper_QClassAgentType_local_static_guard = anonymous_namespace_MovementHandlerAgentAngleControllerLoadScrapper_QClassAgentType_local_static_guard | 1;
        BSFixedString_ctor_char(anonymous_namespace_MovementHandlerAgentAngleControllerLoadScrapper_QClassAgentType_typeString, "Angle Controller");
        atexit_atonexit(atexit_anonymous_namespace_MovementHandlerAgentAngleControllerLoadScrapper_QClassAgentType_typeString);
    }
    return anonymous_namespace_MovementHandlerAgentAngleControllerLoadScrapper_QClassAgentType_typeString;
}

// @f4 0x142530930  bspathfinding/MovementAgentSaveLoadCompatibility.cpp:72
namespace ns_MovementHandlerAgentLargeDeltaLoadScrapper_QClassAgentType {
extern int anonymous_namespace_MovementHandlerAgentLargeDeltaLoadScrapper_QClassAgentType_local_static_guard;
extern unsigned char anonymous_namespace_MovementHandlerAgentLargeDeltaLoadScrapper_QClassAgentType_typeString[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_MovementHandlerAgentLargeDeltaLoadScrapper_QClassAgentType_typeString();

void* MovementHandlerAgentLargeDeltaLoadScrapper_QClassAgentType()
{
    if ((anonymous_namespace_MovementHandlerAgentLargeDeltaLoadScrapper_QClassAgentType_local_static_guard & 1) == 0)
    {
        anonymous_namespace_MovementHandlerAgentLargeDeltaLoadScrapper_QClassAgentType_local_static_guard = anonymous_namespace_MovementHandlerAgentLargeDeltaLoadScrapper_QClassAgentType_local_static_guard | 1;
        BSFixedString_ctor_char(anonymous_namespace_MovementHandlerAgentLargeDeltaLoadScrapper_QClassAgentType_typeString, "Large Delta Idle");
        atexit_atonexit(atexit_anonymous_namespace_MovementHandlerAgentLargeDeltaLoadScrapper_QClassAgentType_typeString);
    }
    return anonymous_namespace_MovementHandlerAgentLargeDeltaLoadScrapper_QClassAgentType_typeString;
}
}   // namespace ns_MovementHandlerAgentLargeDeltaLoadScrapper_QClassAgentType

// @f4 0x142530990  bspathfinding/MovementAgentSaveLoadCompatibility.cpp:124
namespace ns_MovementHandlerAgentTranslationControllerLoadScrapper_QClassAgentType {
extern int anonymous_namespace_MovementHandlerAgentTranslationControllerLoadScrapper_QClassAgentType_local_static_guard;
extern unsigned char anonymous_namespace_MovementHandlerAgentTranslationControllerLoadScrapper_QClassAgentType_typeString[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_MovementHandlerAgentTranslationControllerLoadScrapper_QClassAgentType_typeString();

void* MovementHandlerAgentTranslationControllerLoadScrapper_QClassAgentType()
{
    if ((anonymous_namespace_MovementHandlerAgentTranslationControllerLoadScrapper_QClassAgentType_local_static_guard & 1) == 0)
    {
        anonymous_namespace_MovementHandlerAgentTranslationControllerLoadScrapper_QClassAgentType_local_static_guard = anonymous_namespace_MovementHandlerAgentTranslationControllerLoadScrapper_QClassAgentType_local_static_guard | 1;
        BSFixedString_ctor_char(anonymous_namespace_MovementHandlerAgentTranslationControllerLoadScrapper_QClassAgentType_typeString, "Translation Controller");
        atexit_atonexit(atexit_anonymous_namespace_MovementHandlerAgentTranslationControllerLoadScrapper_QClassAgentType_typeString);
    }
    return anonymous_namespace_MovementHandlerAgentTranslationControllerLoadScrapper_QClassAgentType_typeString;
}
}   // namespace ns_MovementHandlerAgentTranslationControllerLoadScrapper_QClassAgentType

// @f4 0x142c03040
namespace ns_atexit_MovementAgentSaveLoadCompatibility_InitSDM_autoRegisterMovementHandlerAgentAngleControllerLoadScrapper {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementHandlerAgentAngleControllerLoadScrapper;

void atexit_MovementAgentSaveLoadCompatibility_InitSDM_autoRegisterMovementHandlerAgentAngleControllerLoadScrapper()
{
    autoRegisterMovementHandlerAgentAngleControllerLoadScrapper = &IBSTCreator_MovementAgent_vftable;
}
}   // namespace ns_atexit_MovementAgentSaveLoadCompatibility_InitSDM_autoRegisterMovementHandlerAgentAngleControllerLoadScrapper

// @f4 0x142c03050
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementHandlerAgentLargeDeltaLoadScrapper;

void atexit_MovementAgentSaveLoadCompatibility_InitSDM_autoRegisterMovementHandlerAgentLargeDeltaLoadScrapper()
{
    autoRegisterMovementHandlerAgentLargeDeltaLoadScrapper = &IBSTCreator_MovementAgent_vftable;
}

// @f4 0x142c03060
namespace ns_atexit_MovementAgentSaveLoadCompatibility_InitSDM_autoRegisterMovementHandlerAgentTranslationControllerLoadScrapper {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementHandlerAgentTranslationControllerLoadScrapper;

void atexit_MovementAgentSaveLoadCompatibility_InitSDM_autoRegisterMovementHandlerAgentTranslationControllerLoadScrapper()
{
    autoRegisterMovementHandlerAgentTranslationControllerLoadScrapper = &IBSTCreator_MovementAgent_vftable;
}
}   // namespace ns_atexit_MovementAgentSaveLoadCompatibility_InitSDM_autoRegisterMovementHandlerAgentTranslationControllerLoadScrapper

// @f4 0x142c03070
namespace ns_atexit_anonymous_namespace_MovementHandlerAgentAngleControllerLoadScrapper_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char anonymous_namespace_MovementHandlerAgentAngleControllerLoadScrapper_QClassAgentType_typeString;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_MovementHandlerAgentAngleControllerLoadScrapper_QClassAgentType_typeString() { BSFixedString_dtor(&anonymous_namespace_MovementHandlerAgentAngleControllerLoadScrapper_QClassAgentType_typeString); }
}   // namespace ns_atexit_anonymous_namespace_MovementHandlerAgentAngleControllerLoadScrapper_QClassAgentType_typeString

// @f4 0x142c03080
namespace ns_atexit_anonymous_namespace_MovementHandlerAgentLargeDeltaLoadScrapper_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char anonymous_namespace_MovementHandlerAgentLargeDeltaLoadScrapper_QClassAgentType_typeString;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_MovementHandlerAgentLargeDeltaLoadScrapper_QClassAgentType_typeString() { BSFixedString_dtor(&anonymous_namespace_MovementHandlerAgentLargeDeltaLoadScrapper_QClassAgentType_typeString); }
}   // namespace ns_atexit_anonymous_namespace_MovementHandlerAgentLargeDeltaLoadScrapper_QClassAgentType_typeString

// @f4 0x142c03090
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char anonymous_namespace_MovementHandlerAgentTranslationControllerLoadScrapper_QClassAgentType_typeString;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_MovementHandlerAgentTranslationControllerLoadScrapper_QClassAgentType_typeString() { BSFixedString_dtor(&anonymous_namespace_MovementHandlerAgentTranslationControllerLoadScrapper_QClassAgentType_typeString); }
