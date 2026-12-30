// Functions of bspathfinding/MovementMessageAnimationGraphControl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <stdint.h>
#include <new>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <type_traits>
#include "shared/DispatchObject.h"
#include "shared/Factory.h"
#include "shared/MovementMessage.h"
#include "MemoryManager.h"
#include "enums/BSCRC32.h"

// @f4 0x1424f5f30  bspathfinding/MovementMessageAnimationGraphControl.cpp:39
namespace ns_MovementMessageFreezeDirection_ctor {
// src: RTTI (MovementMessageFreezeDirection derives from MovementMessage; the word at +08 is a reference count)
struct BSIntrusiveRefCounted
{
    uint32_t refCount;   // 08

    BSIntrusiveRefCounted() : refCount(0) {}
};

// src: RTTI
class MovementMessage : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementMessage();
};

// src: RTTI
class MovementMessageFreezeDirection : public MovementMessage
{
public:
    MovementMessageFreezeDirection(uint32_t direction, float duration);

    uint32_t direction;   // 10
    float duration;       // 14
};

MovementMessageFreezeDirection::MovementMessageFreezeDirection(uint32_t direction, float duration)
    : direction(direction), duration(duration)
{
}
}   // namespace ns_MovementMessageFreezeDirection_ctor

// @f4 0x1424f5f60  bspathfinding/MovementMessageAnimationGraphControl.cpp:45
namespace ns_MovementMessageFreezeDirection_dtor {
extern const char MovementMessageFreezeDirection_vftable[];
void MovementMessage_dtor(DispatchObject* self);

void MovementMessageFreezeDirection_dtor(DispatchObject* self)
{
    self->dispatch = MovementMessageFreezeDirection_vftable;
    MovementMessage_dtor(self);
}
}   // namespace ns_MovementMessageFreezeDirection_dtor

// @f4 0x1424f5f80  bspathfinding/MovementMessageAnimationGraphControl.cpp:52
extern int icrc_MovementMessageAnimationGraphControl;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int MovementMessageFreezeDirection_GetType()
{
    if (icrc_MovementMessageAnimationGraphControl == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_MovementMessageAnimationGraphControl, "MovementMessageFreezeDirection", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_MovementMessageAnimationGraphControl;
}

// @f4 0x1424f5fc0  bspathfinding/MovementMessageAnimationGraphControl.cpp:60
namespace ns_MovementMessageFreezeDirection_GetClassType {
extern int icrc_MovementMessageAnimationGraphControl;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int MovementMessageFreezeDirection_GetClassType()
{
    if (icrc_MovementMessageAnimationGraphControl == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_MovementMessageAnimationGraphControl, "MovementMessageFreezeDirection", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_MovementMessageAnimationGraphControl;
}
}   // namespace ns_MovementMessageFreezeDirection_GetClassType

// @f4 0x1424f6000  bspathfinding/MovementMessageAnimationGraphControl.cpp:71
struct Target
{
    virtual void v0();
    virtual void SetSpeed(float f);
    virtual void v2(); virtual void v3();
    virtual void SetValue(int v);
};

struct MovementMessageFreezeDirection_Write_
{
    char pad[0x10];
    int value;
    float speed;
    void MovementMessageFreezeDirection_Write(Target* t)
    {
        t->SetValue(value);
        t->SetSpeed(speed);
    }
};

void Use(MovementMessageFreezeDirection_Write_* m, Target* t) { m->MovementMessageFreezeDirection_Write(t); }

// @f4 0x1424f6040  bspathfinding/MovementMessageAnimationGraphControl.cpp:80
class DispatchInterface_23 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_43 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t MovementMessageFreezeDirection_Read(uint64_t self, uint64_t arStream)
{
    uint32_t outputValue1;
    outputValue1 = 0;
    reinterpret_cast<DispatchInterface_23*>(arStream)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value381 = outputValue1;
    *reinterpret_cast<uint32_t*>(self + 0x10) = value381;
    if (!(value381 != 3)) {
        *reinterpret_cast<uint32_t*>(self + 0x10) = 0;
    }
    const uint64_t callResult671 = reinterpret_cast<DispatchInterface_43*>(arStream)->Invoke(self + 0x14);
    return callResult671;
}

// @f4 0x1424f60a0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementMessageFreezeDirection {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessageFreezeDirection;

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

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementMessageFreezeDirection, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > : public BSTDerivedCreator<MovementMessageFreezeDirection, MovementMessage > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<MovementMessage>* creator = this;
        BSTSingletonImplicit_QInstance_MovementMessage()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementMessageFreezeDirection, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementMessageFreezeDirection, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementMessageFreezeDirection, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementMessageFreezeDirection, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementMessageFreezeDirection

// @f4 0x1424f60f0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementMessageFreezeDirection {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessageFreezeDirection;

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
AutoRegisterFactory<BSTDerivedCreator<MovementMessageFreezeDirection, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<MovementMessage>* creator = this;
    BSTSingletonImplicit_QInstance_MovementMessage()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementMessageFreezeDirection

// @f4 0x1424f6140  bspathfinding/bstpathingfactory.h:116
namespace ns_AutoRegisterPathing_ctor_MovementMessageFreezeDirection {
extern const uint8_t AutoRegisterFactory_vftable_MovementMessageFreezeDirection;
extern const uint8_t AutoRegisterPathing_vftable_MovementMessageFreezeDirection;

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
Factory* AutoRegisterPathing_ctor_MovementMessageFreezeDirection(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_MovementMessageFreezeDirection;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_MovementMessage()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_MovementMessage_MovementMessageActorCollision(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_MovementMessage(manager);
    }
    factory->vtable = &AutoRegisterPathing_vftable_MovementMessageFreezeDirection;
    return factory;
}
}   // namespace ns_AutoRegisterPathing_ctor_MovementMessageFreezeDirection

// @f4 0x1424f6250
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementMessageFreezeDirection {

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
//   AutoRegisterCreator<MovementMessageFreezeDirection, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementMessage>* AutoRegisterCreator_MovementMessageFreezeDirection_ScalarDeletingDestructor(IBSTCreator<MovementMessage>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementMessage>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementMessageFreezeDirection

// @f4 0x1424f62a0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementMessageFreezeDirection {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementMessageFreezeDirection(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterFactory_scalar_deleting_dtor_MovementMessageFreezeDirection(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementMessageFreezeDirection

// @f4 0x1424f62f0
namespace ns_AutoRegisterPathing_scalar_deleting_dtor_MovementMessageFreezeDirection {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Factory interface that creates objects of type T.  src: RTTI (struct key)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator() {}
};

// The registered creator for the freeze-direction movement message.
struct FreezeDirectionCreator : IBSTCreator<MovementMessage>
{
    FreezeDirectionCreator* AutoRegisterPathing_scalar_deleting_dtor_MovementMessageFreezeDirection(uint32_t flags);
};

// Deleting destructor: tears down to the creator interface and frees the object when asked to.
FreezeDirectionCreator* FreezeDirectionCreator::AutoRegisterPathing_scalar_deleting_dtor_MovementMessageFreezeDirection(uint32_t flags)
{
    this->IBSTCreator<MovementMessage>::~IBSTCreator();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_AutoRegisterPathing_scalar_deleting_dtor_MovementMessageFreezeDirection

// @f4 0x1424f6340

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
//   BSTDerivedCreator<MovementMessageFreezeDirection, MovementMessage>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementMessage>* BSTDerivedCreator_MovementMessageFreezeDirection_ScalarDeletingDestructor(IBSTCreator<MovementMessage>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementMessage>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}

// @f4 0x1424f6390
namespace ns_MovementMessageFreezeDirection_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void MovementMessage_dtor(void* object);

// src: RTTI (MovementMessageFreezeDirection, vtable slot 0 is its scalar deleting destructor)
class MovementMessageFreezeDirection
{
public:
	virtual ~MovementMessageFreezeDirection() { MovementMessage_dtor(this); }

	void* MovementMessageFreezeDirection_scalar_deleting_dtor(unsigned int flags);
};

void* MovementMessageFreezeDirection::MovementMessageFreezeDirection_scalar_deleting_dtor(unsigned int flags)
{
	this->MovementMessageFreezeDirection::~MovementMessageFreezeDirection();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_MovementMessageFreezeDirection_scalar_deleting_dtor

// @f4 0x1424f63f0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_MovementMessageFreezeDirection_MovementMessage_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    unsigned refCount;
};

class MovementMessage : public BSIntrusiveRefCounted {
public:
    virtual ~MovementMessage();
};

class MovementMessageFreezeDirection : public MovementMessage {
public:
    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    MovementMessageFreezeDirection() : direction(1), duration(0.0f) {}
    virtual ~MovementMessageFreezeDirection();
    int direction;
    float duration;
};

template <class Derived, class Base>
class BSTDerivedCreator {
public:
    virtual Base* Create() const;
};

template <>
// src: PC_PDB_2019 0x1424f63f0
MovementMessage* BSTDerivedCreator<MovementMessageFreezeDirection, MovementMessage>::Create() const
{
    return new MovementMessageFreezeDirection;
}
}   // namespace ns_BSTDerivedCreator_MovementMessageFreezeDirection_MovementMessage_Create

// @f4 0x1424f6450  bssystem/bstcreatefactory.h:111
#pragma push_macro("MovementMessage_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementMessage_DESTRUCTOR_DECLARED
#define MovementMessage_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_MovementMessageFreezeDirection_MovementMessage_Destroy(void*, MovementMessage* product)
{
    delete product;
}
#pragma pop_macro("MovementMessage_DESTRUCTOR_DECLARED")

// @f4 0x142b3a010  bspathfinding/MovementMessageAnimationGraphControl.cpp:23
namespace ns_init_autoRegisterMovementMessageFreezeDirection {
struct MovementMessageRegistration;

extern MovementMessageRegistration autoRegisterMovementMessageFreezeDirection;
extern uint32_t icrc_MovementMessageAnimationGraphControl;

void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* type, const char* name, uint32_t seed, bool reserved);
void AutoRegisterPathing_ctor_MovementMessageFreezeDirection(MovementMessageRegistration* registration, uint32_t type);
int atexit_atonexit(void (*cleanup)());
void atexit_autoRegisterMovementMessageFreezeDirection();

void init_autoRegisterMovementMessageFreezeDirection()
{
    uint32_t type = icrc_MovementMessageAnimationGraphControl;
    if (!type)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_MovementMessageAnimationGraphControl, "MovementMessageFreezeDirection", BSCRC32::FORCE_CASE_NONE, false);
        type = icrc_MovementMessageAnimationGraphControl;
    }
    AutoRegisterPathing_ctor_MovementMessageFreezeDirection(&autoRegisterMovementMessageFreezeDirection, type);
    atexit_atonexit(atexit_autoRegisterMovementMessageFreezeDirection);
}
}   // namespace ns_init_autoRegisterMovementMessageFreezeDirection

// @f4 0x142c025a0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementMessage_vftable;
extern void* autoRegisterMovementMessageFreezeDirection;

void atexit_autoRegisterMovementMessageFreezeDirection()
{
    autoRegisterMovementMessageFreezeDirection = &IBSTCreator_MovementMessage_vftable;
}
