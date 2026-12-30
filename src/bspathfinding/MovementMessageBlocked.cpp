// Functions of bspathfinding/MovementMessageBlocked in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include "NiPoint3.h"
#include "shared/Factory.h"
#include "shared/MovementMessage.h"
#include "MemoryManager.h"
#include "enums/BSCRC32.h"

// @f4 0x142536860  bspathfinding/MovementMessageBlocked.cpp:29
namespace ns_MovementMessageBlocked_ctor {
extern void* MovementMessageBlocked_vftable[];

void** MovementMessageBlocked_ctor(void** apThis)
{
	*reinterpret_cast<unsigned int*>(apThis + 1) = 0;
	*apThis = MovementMessageBlocked_vftable;
	return apThis;
}
}   // namespace ns_MovementMessageBlocked_ctor

// @f4 0x142536880  bspathfinding/MovementMessageBlocked.cpp:35
namespace ns_MovementMessageBlocked_dtor {
extern char MovementMessageBlocked_vftable;
void MovementMessage_dtor(void *object);

void MovementMessageBlocked_dtor(void *object) {
  *reinterpret_cast<char **>(object) = &MovementMessageBlocked_vftable;
  MovementMessage_dtor(object);
}
}   // namespace ns_MovementMessageBlocked_dtor

// @f4 0x1425368a0  bspathfinding/MovementMessageBlocked.cpp:42
namespace ns_MovementMessageBlocked_GetType {
extern int icrc_MovementMessageBlocked;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int MovementMessageBlocked_GetType()
{
    if (icrc_MovementMessageBlocked == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_MovementMessageBlocked, "MovementMessageBlocked", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_MovementMessageBlocked;
}
}   // namespace ns_MovementMessageBlocked_GetType

// @f4 0x1425368e0  bspathfinding/MovementMessageBlocked.cpp:50
extern int icrc_MovementMessageBlocked;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int MovementMessageBlocked_GetClassType()
{
    if (icrc_MovementMessageBlocked == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_MovementMessageBlocked, "MovementMessageBlocked", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_MovementMessageBlocked;
}

// @f4 0x142536920  bspathfinding/MovementMessageBlocked.cpp:61
namespace ns_MovementMessageBlocked_Write {
class MovementMessageBlocked;

void MovementMessageBlocked_Write(MovementMessageBlocked*)
{
}
}   // namespace ns_MovementMessageBlocked_Write

// @f4 0x142536930  bspathfinding/MovementMessageBlocked.cpp:69
namespace ns_MovementMessageBlocked_Read {
class MovementMessageBlocked;

void MovementMessageBlocked_Read(MovementMessageBlocked*)
{
}
}   // namespace ns_MovementMessageBlocked_Read

// @f4 0x142536940  bspathfinding/MovementMessageBlocked.cpp:77
namespace ns_MovementMessageBlocked_FixupNumericID {
class MovementMessageBlocked;

void MovementMessageBlocked_FixupNumericID(MovementMessageBlocked*)
{
}
}   // namespace ns_MovementMessageBlocked_FixupNumericID

// @f4 0x142536950  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementMessageBlocked {
struct AutoRegisterCreator_ctor_MovementMessageBlocked_Registrar {
    void** vtable;
};

struct AutoRegisterCreator_ctor_MovementMessageBlocked_Manager {
    uint8_t base[8];
    uint8_t factories[1];
};

AutoRegisterCreator_ctor_MovementMessageBlocked_Manager* BSTSingletonImplicit_QInstance_MovementMessage();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(void* factories, uint64_t id, AutoRegisterCreator_ctor_MovementMessageBlocked_Registrar** creator);

extern void* AutoRegisterFactory_vftable_MovementMessageBlocked[];
extern void* AutoRegisterCreator_vftable_MovementMessageBlocked[];

// Constructor: registers this creator with the factory manager under the given id, then installs the final vtable.
AutoRegisterCreator_ctor_MovementMessageBlocked_Registrar* AutoRegisterCreator_ctor_MovementMessageBlocked(AutoRegisterCreator_ctor_MovementMessageBlocked_Registrar* self, uint64_t arIdentifier)
{
    AutoRegisterCreator_ctor_MovementMessageBlocked_Registrar* creator = self;
    self->vtable = AutoRegisterFactory_vftable_MovementMessageBlocked;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(BSTSingletonImplicit_QInstance_MovementMessage()->factories, arIdentifier, &creator);
    self->vtable = AutoRegisterCreator_vftable_MovementMessageBlocked;
    return self;
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementMessageBlocked

// @f4 0x1425369a0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementMessageBlocked {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessageBlocked;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(uint32_t& key, IBSTCreator<MovementMessage>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementMessage();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementMessageBlocked, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<MovementMessage>* creator = this;
    BSTSingletonImplicit_QInstance_MovementMessage()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementMessageBlocked

// @f4 0x1425369f0  bspathfinding/bstpathingfactory.h:116
namespace ns_AutoRegisterPathing_ctor_MovementMessageBlocked {
extern const uint8_t AutoRegisterFactory_vftable_MovementMessageBlocked;
extern const uint8_t AutoRegisterPathing_vftable_MovementMessageBlocked;

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance_MovementMessage();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_MovementMessage_MovementMessageActorCollision(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_MovementMessage(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterPathing_ctor_MovementMessageBlocked(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_MovementMessageBlocked;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_MovementMessage()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_MovementMessage_MovementMessageActorCollision(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_MovementMessage(manager);
    }
    factory->vtable = &AutoRegisterPathing_vftable_MovementMessageBlocked;
    return factory;
}
}   // namespace ns_AutoRegisterPathing_ctor_MovementMessageBlocked

// @f4 0x142536b00
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementMessageBlocked {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_MovementMessageBlocked(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterCreator_scalar_deleting_dtor_MovementMessageBlocked(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementMessageBlocked

// @f4 0x142536b50
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementMessageBlocked {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementMessageBlocked(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterFactory_scalar_deleting_dtor_MovementMessageBlocked(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementMessageBlocked

// @f4 0x142536ba0
namespace ns_AutoRegisterPathing_scalar_deleting_dtor_MovementMessageBlocked {
extern "C" void MemoryManager_UpdateInitState(void *pool, int *state);
extern "C" void MemoryManager_Deallocate(void *pool, void *item, unsigned int mode);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" unsigned char MemoryManager_Instance_cbuffer[8];
extern "C" char IBSTCreator_MovementMessage_vftable;

struct CreatorStub
{
    // src: RTTI vtable ??_7?$IBSTCreator@VMovementMessage@@@@6B@ - restores the creator vtable, then frees the
    // block through the shared pool when the low bit of the flag asks for it.
    void *Destroy(unsigned char flag);
};

void *CreatorStub::Destroy(unsigned char flag)
{
    *(void **)this = &IBSTCreator_MovementMessage_vftable;

    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }

    return this;
}
}   // namespace ns_AutoRegisterPathing_scalar_deleting_dtor_MovementMessageBlocked

// @f4 0x142536bf0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementMessageBlocked {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* BSTDerivedCreator_scalar_deleting_dtor_MovementMessageBlocked(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::BSTDerivedCreator_scalar_deleting_dtor_MovementMessageBlocked(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementMessageBlocked

// @f4 0x142536c40
namespace ns_MovementMessageBlocked_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void MovementMessage_dtor(void* object);

// src: RTTI (MovementMessageBlocked, vtable slot 0 is its scalar deleting destructor)
class MovementMessageBlocked
{
public:
	virtual ~MovementMessageBlocked() { MovementMessage_dtor(this); }

	void* MovementMessageBlocked_scalar_deleting_dtor(unsigned int flags);
};

void* MovementMessageBlocked::MovementMessageBlocked_scalar_deleting_dtor(unsigned int flags)
{
	this->MovementMessageBlocked::~MovementMessageBlocked();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_MovementMessageBlocked_scalar_deleting_dtor

// @f4 0x142536ca0  bssystem/bstcreatefactory.h:110
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MovementMessageBlocked_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_MovementMessageBlocked_MovementMessage_Create(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = MovementMessageBlocked_vftable;
        return obj;
    }
    return nullptr;
}

// @f4 0x142536d00  bssystem/bstcreatefactory.h:111
#pragma push_macro("MovementMessage_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementMessage_DESTRUCTOR_DECLARED
#define MovementMessage_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_MovementMessageBlocked_MovementMessage_Destroy(void*, MovementMessage* product)
{
    delete product;
}
#pragma pop_macro("MovementMessage_DESTRUCTOR_DECLARED")

// @f4 0x142b3c550  bspathfinding/MovementMessageBlocked.cpp:23
namespace ns_init_autoRegisterMovementMessageBlocked {
extern int icrc_MovementMessageBlocked;
extern unsigned char autoRegisterMovementMessageBlocked[];
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void AutoRegisterPathing_ctor_MovementMessageBlocked(void*, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterMovementMessageBlocked();

void init_autoRegisterMovementMessageBlocked()
{
    if (icrc_MovementMessageBlocked == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_MovementMessageBlocked, "MovementMessageBlocked", BSCRC32::FORCE_CASE_NONE, 0);
    }
    AutoRegisterPathing_ctor_MovementMessageBlocked(autoRegisterMovementMessageBlocked, icrc_MovementMessageBlocked);
    atexit_atonexit(atexit_autoRegisterMovementMessageBlocked);
}
}   // namespace ns_init_autoRegisterMovementMessageBlocked

// @f4 0x142c03190
namespace ns_atexit_autoRegisterMovementMessageBlocked {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementMessage_vftable;
extern void* autoRegisterMovementMessageBlocked;

void atexit_autoRegisterMovementMessageBlocked()
{
    autoRegisterMovementMessageBlocked = &IBSTCreator_MovementMessage_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementMessageBlocked
