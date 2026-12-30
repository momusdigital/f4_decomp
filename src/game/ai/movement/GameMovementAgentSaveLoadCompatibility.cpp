// Functions of game/ai/movement/GameMovementAgentSaveLoadCompatibility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <intrin.h>
#include <emmintrin.h>
#include "BSTArray.h"
#include "shared/CreatorObject.h"
#include "shared/DeletableObject.h"
#include "shared/FactoryBase.h"
#include "shared/FixedString.h"
#include "shared/VtableObject.h"
#include "shared/MovementAgent.h"
#include "BSFixedString.h"

// @f4 0x1409c3110  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementPlannerAgentHorseControlsLoadScrapper {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_MovementPlannerAgentHorseControlsLoadScrapper[];
extern const void* const AutoRegisterCreator_vftable_MovementPlannerAgentHorseControlsLoadScrapper[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_MovementPlannerAgentHorseControlsLoadScrapper(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_MovementPlannerAgentHorseControlsLoadScrapper(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_MovementPlannerAgentHorseControlsLoadScrapper;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_MovementAgent(BSTSingletonImplicit_QInstance_MovementAgent()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_MovementPlannerAgentHorseControlsLoadScrapper;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementPlannerAgentHorseControlsLoadScrapper

// @f4 0x1409c3160  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementPlannerAgentKeepOffsetLoadScrapper {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_MovementPlannerAgentKeepOffsetLoadScrapper[];
extern const void* const AutoRegisterCreator_vftable_MovementPlannerAgentKeepOffsetLoadScrapper[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_MovementPlannerAgentKeepOffsetLoadScrapper(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_MovementPlannerAgentKeepOffsetLoadScrapper(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_MovementPlannerAgentKeepOffsetLoadScrapper;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_MovementAgent(BSTSingletonImplicit_QInstance_MovementAgent()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_MovementPlannerAgentKeepOffsetLoadScrapper;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementPlannerAgentKeepOffsetLoadScrapper

// @f4 0x1409c31b0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementPlannerAgentHorseControlsLoadScrapper {
// The factory vtable this constructor installs; src: RTTI vtable symbol
// ??_7?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@6B@
extern void *AutoRegisterFactory_vftable_MovementPlannerAgentHorseControlsLoadScrapper;

// The object being registered.
struct RegisterObject {
    void **vtable;   // +0x00
};

// The registration manager the object registers itself with.
struct RegisterManager {
    uint64_t unk000;
    uint64_t unk008;
};

RegisterManager *BSTSingletonImplicit_QInstance_MovementAgent();
void BSTScatterTableBase_SetAtImpl_MovementAgent(void *manager, void *creator, RegisterObject **registered);

void *AutoRegisterFactory_ctor_MovementPlannerAgentHorseControlsLoadScrapper(RegisterObject *self, void *aIdentifier)
{
    self->vtable = &AutoRegisterFactory_vftable_MovementPlannerAgentHorseControlsLoadScrapper;

    RegisterObject *registered = self;
    BSTScatterTableBase_SetAtImpl_MovementAgent(&BSTSingletonImplicit_QInstance_MovementAgent()->unk008, aIdentifier, &registered);

    return self;
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementPlannerAgentHorseControlsLoadScrapper

// @f4 0x1409c3200  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementPlannerAgentKeepOffsetLoadScrapper {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const AutoRegisterFactory_vftable_MovementPlannerAgentKeepOffsetLoadScrapper[];


struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();
// Register a creator under a key.
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* factories, const BSFixedString& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct LocalAutoRegisterFactory {
    const void* const* vftable;

    LocalAutoRegisterFactory* AutoRegisterFactory_ctor_MovementPlannerAgentKeepOffsetLoadScrapper(const BSFixedString& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
LocalAutoRegisterFactory* LocalAutoRegisterFactory::AutoRegisterFactory_ctor_MovementPlannerAgentKeepOffsetLoadScrapper(const BSFixedString& aIdentifier)
{
    vftable = AutoRegisterFactory_vftable_MovementPlannerAgentKeepOffsetLoadScrapper;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_MovementAgent(BSTSingletonImplicit_QInstance_MovementAgent()->factories, aIdentifier, self);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementPlannerAgentKeepOffsetLoadScrapper

// @f4 0x1409c3250  bspathfinding/MovementAgent.h:166
namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementPlannerAgentHorseControlsLoadScrapper {
// Vtables stored into the object during construction.
extern void* AutoRegisterFactory_vftable_MovementPlannerAgentHorseControlsLoadScrapper;
extern void* AutoRegisterMovementAgentCreator_vftable_MovementPlannerAgentHorseControlsLoadScrapper;

FactoryBase* BSTSingletonImplicit_QInstance_MovementAgent(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_ctor_MovementPlannerAgentHorseControlsLoadScrapper(CreatorObject* object, void* arIdentifier, bool aucSaveType)
{
    object->vtable = &AutoRegisterFactory_vftable_MovementPlannerAgentHorseControlsLoadScrapper;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementAgent(object);
    BSTScatterTableBase_SetAtImpl_MovementAgent(&base->field_08, arIdentifier, &self);
    object->vtable = &AutoRegisterMovementAgentCreator_vftable_MovementPlannerAgentHorseControlsLoadScrapper;
    MovementAgent_RegisterSaveType(aucSaveType, arIdentifier);
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementPlannerAgentHorseControlsLoadScrapper

// @f4 0x1409c32c0  bspathfinding/MovementAgent.h:166
namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementPlannerAgentKeepOffsetLoadScrapper {
// Vtables stored into the object during construction.
extern void* AutoRegisterFactory_vftable_MovementPlannerAgentKeepOffsetLoadScrapper;
extern void* AutoRegisterMovementAgentCreator_vftable_MovementPlannerAgentKeepOffsetLoadScrapper;

FactoryBase* BSTSingletonImplicit_QInstance_MovementAgent(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_ctor_MovementPlannerAgentKeepOffsetLoadScrapper(CreatorObject* object, void* arIdentifier, bool aucSaveType)
{
    object->vtable = &AutoRegisterFactory_vftable_MovementPlannerAgentKeepOffsetLoadScrapper;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementAgent(object);
    BSTScatterTableBase_SetAtImpl_MovementAgent(&base->field_08, arIdentifier, &self);
    object->vtable = &AutoRegisterMovementAgentCreator_vftable_MovementPlannerAgentKeepOffsetLoadScrapper;
    MovementAgent_RegisterSaveType(aucSaveType, arIdentifier);
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementPlannerAgentKeepOffsetLoadScrapper

// @f4 0x1409c3360  game/ai/movement/GameMovementAgentSaveLoadCompatibility.cpp:23
namespace ns_MovementPlannerAgentHorseControlsLoadScrapper_ctor {
extern char MovementPlannerAgentHorseControlsLoadScrapper_vftable;

void MovementAgent_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* MovementPlannerAgentHorseControlsLoadScrapper_ctor(VtableObject* object)
{
    MovementAgent_ctor(object);
    object->vtable = &MovementPlannerAgentHorseControlsLoadScrapper_vftable;
    return object;
}
}   // namespace ns_MovementPlannerAgentHorseControlsLoadScrapper_ctor

// @f4 0x1409c3390  game/ai/movement/GameMovementAgentSaveLoadCompatibility.cpp:68
namespace ns_MovementPlannerAgentKeepOffsetLoadScrapper_ctor {
extern char MovementPlannerAgentKeepOffsetLoadScrapper_vftable;

void MovementAgent_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* MovementPlannerAgentKeepOffsetLoadScrapper_ctor(VtableObject* object)
{
    MovementAgent_ctor(object);
    object->vtable = &MovementPlannerAgentKeepOffsetLoadScrapper_vftable;
    return object;
}
}   // namespace ns_MovementPlannerAgentKeepOffsetLoadScrapper_ctor

// @f4 0x1409c3460
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementPlannerAgentHorseControlsLoadScrapper {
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

	void* AutoRegisterCreator_scalar_deleting_dtor_MovementPlannerAgentHorseControlsLoadScrapper(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterCreator_scalar_deleting_dtor_MovementPlannerAgentHorseControlsLoadScrapper(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementPlannerAgentHorseControlsLoadScrapper

// @f4 0x1409c34b0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementPlannerAgentKeepOffsetLoadScrapper {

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
//   AutoRegisterCreator<MovementPlannerAgentKeepOffsetLoadScrapper, BSTCreateFactoryManager, BSFixedString, MovementAgent, 0EA> (RTTI type descriptor; a template argument is in an anonymous namespace)
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementPlannerAgentKeepOffsetLoadScrapper_BSTCreateFactoryManager_BSFixedString_MovementAgent_0EA_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementPlannerAgentKeepOffsetLoadScrapper

// @f4 0x1409c3500
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementPlannerAgentHorseControlsLoadScrapper {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementPlannerAgentHorseControlsLoadScrapper(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_dtor_MovementPlannerAgentHorseControlsLoadScrapper(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementPlannerAgentHorseControlsLoadScrapper

// @f4 0x1409c3550
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementPlannerAgentKeepOffsetLoadScrapper {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementPlannerAgentKeepOffsetLoadScrapper(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_dtor_MovementPlannerAgentKeepOffsetLoadScrapper(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementPlannerAgentKeepOffsetLoadScrapper

// @f4 0x1409c35a0
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementPlannerAgentHorseControlsLoadScrapper {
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

	void* AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementPlannerAgentHorseControlsLoadScrapper(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementPlannerAgentHorseControlsLoadScrapper(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementPlannerAgentHorseControlsLoadScrapper

// @f4 0x1409c35f0
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementPlannerAgentKeepOffsetLoadScrapper {
struct HeapManager;

extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern const void* IBSTCreator_MovementAgent_vftable[];  // IBSTCreator<MovementAgent> vtable (src: RTTI)

void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* block, bool aligned);

// Creator interface for movement agents (src: RTTI IBSTCreator<MovementAgent>).
struct MovementAgentCreator {
    const void* const* vtable;

    MovementAgentCreator* AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementPlannerAgentKeepOffsetLoadScrapper(uint32_t flags);
};

// Deleting destructor: restores the interface vtable and frees the object when bit 0 is set.
MovementAgentCreator* MovementAgentCreator::AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementPlannerAgentKeepOffsetLoadScrapper(uint32_t flags)
{
    vtable = IBSTCreator_MovementAgent_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementPlannerAgentKeepOffsetLoadScrapper

// @f4 0x1409c3640
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementPlannerAgentHorseControlsLoadScrapper {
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

	void* BSTDerivedCreator_scalar_deleting_dtor_MovementPlannerAgentHorseControlsLoadScrapper(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::BSTDerivedCreator_scalar_deleting_dtor_MovementPlannerAgentHorseControlsLoadScrapper(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementPlannerAgentHorseControlsLoadScrapper

// @f4 0x1409c3690

// Interface for factory creators producing objects of type T.
template <class T>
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
//   BSTDerivedCreator<MovementPlannerAgentKeepOffsetLoadScrapper, MovementAgent> (first argument in an anonymous namespace)
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementPlannerAgentKeepOffsetLoadScrapper_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}

// @f4 0x1409c36e0
namespace ns_MovementPlannerAgentHorseControlsLoadScrapper_scalar_deleting_dtor {
extern const void* const MovementPlannerAgentHorseControlsLoadScrapper_vftable[];
void MovementAgent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI MovementPlannerAgentHorseControlsLoadScrapper; REASONED destroys the object and conditionally releases its storage.
void* DeleteMovementPlannerAgentHorseControlsLoadScrapper(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = MovementPlannerAgentHorseControlsLoadScrapper_vftable;
    MovementAgent_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_MovementPlannerAgentHorseControlsLoadScrapper_scalar_deleting_dtor

// @f4 0x1409c3740
namespace ns_MovementPlannerAgentKeepOffsetLoadScrapper_scalar_deleting_dtor {
extern const void* const MovementPlannerAgentKeepOffsetLoadScrapper_vftable[];
void MovementAgent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI MovementPlannerAgentKeepOffsetLoadScrapper; REASONED destroys the object and conditionally releases its storage.
void* DeleteMovementPlannerAgentKeepOffsetLoadScrapper(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = MovementPlannerAgentKeepOffsetLoadScrapper_vftable;
    MovementAgent_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_MovementPlannerAgentKeepOffsetLoadScrapper_scalar_deleting_dtor

// @f4 0x1409c37a0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_MovementPlannerAgentHorseControlsLoadScrapper {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct MovementAgent
{
    const void* vtable;
    void* owner;
    unsigned int flags;
};

// Base scrapper constructor.
void MovementAgent_ctor(MovementAgent* scrapper) throw();

// MovementPlannerAgentHorseControlsLoadScrapper vtable.
extern const void* MovementPlannerAgentHorseControlsLoadScrapper_vftable[];

MovementAgent* BSTDerivedCreator_Create_MovementPlannerAgentHorseControlsLoadScrapper()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MovementAgent* scrapper = static_cast<MovementAgent*>(
        MemoryManager_Instance_cbuffer.Allocate(sizeof(MovementAgent), 0, false));
    if (scrapper)
    {
        MovementAgent_ctor(scrapper);
        scrapper->vtable = MovementPlannerAgentHorseControlsLoadScrapper_vftable;
        return scrapper;
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_MovementPlannerAgentHorseControlsLoadScrapper

// @f4 0x1409c3810  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_MovementPlannerAgentKeepOffsetLoadScrapper {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t size, uint32_t a, uint32_t b);
extern "C" void MovementAgent_ctor(void* self);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" void* MovementPlannerAgentKeepOffsetLoadScrapper_vftable;

struct MovementAgent {
    void* vtable;
};

extern "C" MovementAgent* BSTDerivedCreator_Create_MovementPlannerAgentKeepOffsetLoadScrapper()
{
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MovementAgent* obj =
        static_cast<MovementAgent*>(
            MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, 0));
    if (obj != nullptr) {
        MovementAgent_ctor(obj);
        obj->vtable = &MovementPlannerAgentKeepOffsetLoadScrapper_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_MovementPlannerAgentKeepOffsetLoadScrapper

// @f4 0x1409c3880  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_MovementPlannerAgentHorseControlsLoadScrapper {
// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_Destroy_MovementPlannerAgentHorseControlsLoadScrapper(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_Destroy_MovementPlannerAgentHorseControlsLoadScrapper(DeletableObject* apCreatedObject) const
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_MovementPlannerAgentHorseControlsLoadScrapper

// @f4 0x1409c38a0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_MovementPlannerAgentKeepOffsetLoadScrapper {
// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_Destroy_MovementPlannerAgentKeepOffsetLoadScrapper(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_Destroy_MovementPlannerAgentKeepOffsetLoadScrapper(DeletableObject* apCreatedObject) const
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_MovementPlannerAgentKeepOffsetLoadScrapper

// @f4 0x1409c38c0  game/ai/movement/GameMovementAgentSaveLoadCompatibility.cpp:49
// Returns the constant byte value.
uint8_t MovementPlannerAgentHorseControlsLoadScrapper_GetAgentSaveType()
{
    return 0x89;
}

// @f4 0x1409c38d0  game/ai/movement/GameMovementAgentSaveLoadCompatibility.cpp:94
namespace ns_MovementPlannerAgentKeepOffsetLoadScrapper_GetAgentSaveType {
namespace {

// src: RTTI
class MovementPlannerAgentKeepOffsetLoadScrapper
{
public:
    virtual unsigned char GetAgentSaveType();
};

unsigned char MovementPlannerAgentKeepOffsetLoadScrapper::GetAgentSaveType()
{
    return 0x8A;
}

}
}   // namespace ns_MovementPlannerAgentKeepOffsetLoadScrapper_GetAgentSaveType

// @f4 0x1409c38e0  game/ai/movement/GameMovementAgentSaveLoadCompatibility.cpp:37
namespace ns_MovementPlannerAgentHorseControlsLoadScrapper_GetAgentType {
extern int anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_local_static_guard;
extern unsigned char anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_typeString[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_typeString();

void* MovementPlannerAgentHorseControlsLoadScrapper_GetAgentType()
{
    if ((anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_local_static_guard & 1) == 0)
    {
        anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_local_static_guard = anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_local_static_guard | 1;
        BSFixedString_ctor_char(anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_typeString, "Planner Horse Controls");
        atexit_atonexit(atexit_anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_typeString);
    }
    return anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_typeString;
}
}   // namespace ns_MovementPlannerAgentHorseControlsLoadScrapper_GetAgentType

// @f4 0x1409c3940  game/ai/movement/GameMovementAgentSaveLoadCompatibility.cpp:82
namespace ns_MovementPlannerAgentKeepOffsetLoadScrapper_GetAgentType {
extern int anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_local_static_guard;
extern unsigned char anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString();

void* MovementPlannerAgentKeepOffsetLoadScrapper_GetAgentType()
{
    if ((anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_local_static_guard & 1) == 0)
    {
        anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_local_static_guard = anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_local_static_guard | 1;
        BSFixedString_ctor_char(anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString, "Planner Keep Offset");
        atexit_atonexit(atexit_anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString);
    }
    return anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString;
}
}   // namespace ns_MovementPlannerAgentKeepOffsetLoadScrapper_GetAgentType

// @f4 0x1409c39a0  game/ai/movement/GameMovementAgentSaveLoadCompatibility.cpp:56
// Returns the null value.
int32_t MovementPlannerAgentHorseControlsLoadScrapper_GetPipelineStageInterface()
{
    return 0;
}

// @f4 0x1409c39b0  game/ai/movement/GameMovementAgentSaveLoadCompatibility.cpp:101
// Returns the null value.
int32_t MovementPlannerAgentKeepOffsetLoadScrapper_GetPipelineStageInterface()
{
    return 0;
}

// @f4 0x1409c39c0  game/ai/movement/GameMovementAgentSaveLoadCompatibility.cpp:60
// Does nothing (an empty override or callback).
void MovementPlannerAgentHorseControlsLoadScrapper_LoadGame()
{
}

// @f4 0x1409c39d0  game/ai/movement/GameMovementAgentSaveLoadCompatibility.cpp:105
namespace ns_MovementPlannerAgentKeepOffsetLoadScrapper_LoadGame {
struct BSPathingStreamRead
{
    virtual void vf0();
    virtual void Read(void* value);
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void* value);
};

namespace
{

struct MovementPlannerAgentKeepOffsetLoadScrapper
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void LoadGame(BSPathingStreamRead& arStream);
};

// src: PC_PDB_2019 0x1409c39d0
void MovementPlannerAgentKeepOffsetLoadScrapper::LoadGame(BSPathingStreamRead& arStream)
{
    uint32_t scrapActorFormID;
    uint32_t scrapOffsetParams[8];

    arStream.vf12(&scrapActorFormID);
    arStream.Read(&scrapOffsetParams[0]);
    arStream.Read(&scrapOffsetParams[1]);
    arStream.Read(&scrapOffsetParams[2]);
    arStream.Read(&scrapOffsetParams[3]);
    arStream.Read(&scrapOffsetParams[4]);
    arStream.Read(&scrapOffsetParams[5]);
    arStream.Read(&scrapOffsetParams[6]);
    arStream.Read(&scrapOffsetParams[7]);
}

}
}   // namespace ns_MovementPlannerAgentKeepOffsetLoadScrapper_LoadGame

// @f4 0x1409c3a80  game/ai/movement/GameMovementAgentSaveLoadCompatibility.cpp:30
namespace ns_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType {
extern int anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_local_static_guard;
extern unsigned char anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_typeString[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_typeString();

void* MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType()
{
    if ((anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_local_static_guard & 1) == 0)
    {
        anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_local_static_guard = anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_local_static_guard | 1;
        BSFixedString_ctor_char(anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_typeString, "Planner Horse Controls");
        atexit_atonexit(atexit_anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_typeString);
    }
    return anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_typeString;
}
}   // namespace ns_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType

// @f4 0x1409c3ae0  game/ai/movement/GameMovementAgentSaveLoadCompatibility.cpp:75
namespace ns_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType {

extern BSFixedString anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString;
extern uint32_t anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_local_static_guard; // initialisation flags of the function-local name object

void BSFixedString_ctor_char(BSFixedString* name, const char* text);
int atexit_atonexit(void (*function)());
void atexit_anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString_address();

BSFixedString* MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType()
{
    if (!(anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_local_static_guard & 1))
    {
        anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_local_static_guard |= 1;
        BSFixedString_ctor_char(&anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString, "Planner Keep Offset");
        atexit_atonexit(atexit_anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString_address);
    }
    return &anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString;
}
}   // namespace ns_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType

// @f4 0x142bc6180
namespace ns_atexit_GameMovementAgentSaveLoadCompatibility_InitSDM_autoRegisterMovementPlannerAgentHorseControlsLoadScrapper {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementPlannerAgentHorseControlsLoadScrapper;

void atexit_GameMovementAgentSaveLoadCompatibility_InitSDM_autoRegisterMovementPlannerAgentHorseControlsLoadScrapper()
{
    autoRegisterMovementPlannerAgentHorseControlsLoadScrapper = &IBSTCreator_MovementAgent_vftable;
}
}   // namespace ns_atexit_GameMovementAgentSaveLoadCompatibility_InitSDM_autoRegisterMovementPlannerAgentHorseControlsLoadScrapper

// @f4 0x142bc6190
namespace ns_atexit_GameMovementAgentSaveLoadCompatibility_InitSDM_autoRegisterMovementPlannerAgentKeepOffsetLoadScrapper {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementPlannerAgentKeepOffsetLoadScrapper;

void atexit_GameMovementAgentSaveLoadCompatibility_InitSDM_autoRegisterMovementPlannerAgentKeepOffsetLoadScrapper()
{
    autoRegisterMovementPlannerAgentKeepOffsetLoadScrapper = &IBSTCreator_MovementAgent_vftable;
}
}   // namespace ns_atexit_GameMovementAgentSaveLoadCompatibility_InitSDM_autoRegisterMovementPlannerAgentKeepOffsetLoadScrapper

// @f4 0x142bc61a0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_typeString;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_typeString() { BSFixedString_dtor(&anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_typeString); }

// @f4 0x142bc61b0
namespace ns_atexit_anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString() { BSFixedString_dtor(&anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString); }
}   // namespace ns_atexit_anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString
