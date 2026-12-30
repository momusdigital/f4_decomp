// Functions of bspathfinding/MovementMessageSetStaticPath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "shared/DispatchObject.h"
#include "shared/Factory.h"
#include "shared/MovementMessage.h"
#include "enums/BSCRC32.h"

// @f4 0x142538500  bspathfinding/MovementMessageSetStaticPath.cpp:31
namespace ns_MovementMessageSetStaticPath_ctor {
extern void* MovementMessageSetStaticPath_vftable[];

void** MovementMessageSetStaticPath_ctor(void** apThis)
{
	*reinterpret_cast<unsigned int*>(apThis + 1) = 0;
	*apThis = MovementMessageSetStaticPath_vftable;
	return apThis;
}
}   // namespace ns_MovementMessageSetStaticPath_ctor

// @f4 0x142538520  bspathfinding/MovementMessageSetStaticPath.cpp:40
namespace ns_MovementMessageSetStaticPath_ctor_bool {
struct MovementMessageSetStaticPath;

struct MovementMessageSetStaticPath
{
	void** pVtable;
	unsigned int uiRefCount;
	char pad0c[0x4];
	unsigned char bStaticPath;
};

extern void* MovementMessageSetStaticPath_vftable[];

MovementMessageSetStaticPath* MovementMessageSetStaticPath_ctor_bool(MovementMessageSetStaticPath* apThis, bool abStaticPath)
{
	apThis->uiRefCount = 0;
	apThis->bStaticPath = (unsigned char)abStaticPath;
	apThis->pVtable = MovementMessageSetStaticPath_vftable;
	return apThis;
}
}   // namespace ns_MovementMessageSetStaticPath_ctor_bool

// @f4 0x142538540  bspathfinding/MovementMessageSetStaticPath.cpp:46
extern const char MovementMessageSetStaticPath_vftable[];
void MovementMessage_dtor(DispatchObject* self);

void MovementMessageSetStaticPath_dtor(DispatchObject* self)
{
    self->dispatch = MovementMessageSetStaticPath_vftable;
    MovementMessage_dtor(self);
}

// @f4 0x142538560  bspathfinding/MovementMessageSetStaticPath.cpp:53
namespace ns_MovementMessageSetStaticPath_GetType {
extern int icrc_MovementMessageSetStaticPath;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int MovementMessageSetStaticPath_GetType()
{
    if (icrc_MovementMessageSetStaticPath == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_MovementMessageSetStaticPath, "MovementMessageSetStaticPath", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_MovementMessageSetStaticPath;
}
}   // namespace ns_MovementMessageSetStaticPath_GetType

// @f4 0x1425385a0  bspathfinding/MovementMessageSetStaticPath.cpp:61
extern int icrc_MovementMessageSetStaticPath;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int MovementMessageSetStaticPath_GetClassType()
{
    if (icrc_MovementMessageSetStaticPath == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_MovementMessageSetStaticPath, "MovementMessageSetStaticPath", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_MovementMessageSetStaticPath;
}

// @f4 0x1425385e0  bspathfinding/MovementMessageSetStaticPath.cpp:72
// The first argument: a byte flag sits at offset 0x10.
class FlagHolder
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned char flag;
};

// The second argument: a virtual object with the setter in slot 10 (0x50).
class VirtualTarget
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10(unsigned char value);
};

// src: reasoned name (forwards the holder's flag to the target's virtual setter).
void MovementMessageSetStaticPath_Write(FlagHolder* self, VirtualTarget* target)
{
    target->Slot10(self->flag);
}

// @f4 0x142538600  bspathfinding/MovementMessageSetStaticPath.cpp:80
namespace ns_MovementMessageSetStaticPath_Read {
class MovementMessageSetStaticPath;

struct BSPathingStreamRead {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Receive(void* path);
};

// src: RTTI (slot 4 of MovementMessageSetStaticPath's vtable); the function's name is not known. Hands the message's
// path (at +0x10) to the receiver it is given (the receiver's eleventh virtual function).
void MovementMessageSetStaticPath_Read(MovementMessageSetStaticPath* object, BSPathingStreamRead& arStream)
{
    arStream.Receive(reinterpret_cast<char*>(object) + 0x10);
}
}   // namespace ns_MovementMessageSetStaticPath_Read

// @f4 0x142538620  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementMessageSetStaticPath {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessageSetStaticPath;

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
class AutoRegisterFactory<BSTDerivedCreator<MovementMessageSetStaticPath, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > : public BSTDerivedCreator<MovementMessageSetStaticPath, MovementMessage > {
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
class AutoRegisterCreator<MovementMessageSetStaticPath, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementMessageSetStaticPath, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementMessageSetStaticPath, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementMessageSetStaticPath, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementMessageSetStaticPath

// @f4 0x142538670  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementMessageSetStaticPath {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessageSetStaticPath;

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
AutoRegisterFactory<BSTDerivedCreator<MovementMessageSetStaticPath, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<MovementMessage>* creator = this;
    BSTSingletonImplicit_QInstance_MovementMessage()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementMessageSetStaticPath

// @f4 0x1425386c0  bspathfinding/bstpathingfactory.h:116
namespace ns_AutoRegisterPathing_ctor_MovementMessageSetStaticPath {
extern const uint8_t AutoRegisterFactory_vftable_MovementMessageSetStaticPath;
extern const uint8_t AutoRegisterPathing_vftable_MovementMessageSetStaticPath;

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
Factory* AutoRegisterPathing_ctor_MovementMessageSetStaticPath(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_MovementMessageSetStaticPath;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_MovementMessage()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_MovementMessage_MovementMessageActorCollision(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_MovementMessage(manager);
    }
    factory->vtable = &AutoRegisterPathing_vftable_MovementMessageSetStaticPath;
    return factory;
}
}   // namespace ns_AutoRegisterPathing_ctor_MovementMessageSetStaticPath

// @f4 0x1425387d0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementMessageSetStaticPath {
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

	void* AutoRegisterCreator_scalar_deleting_dtor_MovementMessageSetStaticPath(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterCreator_scalar_deleting_dtor_MovementMessageSetStaticPath(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementMessageSetStaticPath

// @f4 0x142538820
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementMessageSetStaticPath {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementMessageSetStaticPath(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterFactory_scalar_deleting_dtor_MovementMessageSetStaticPath(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementMessageSetStaticPath

// @f4 0x142538870
namespace ns_AutoRegisterPathing_scalar_deleting_dtor_MovementMessageSetStaticPath {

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


// Creator interface for objects of type T.  src: RTTI
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Auto-registered creator of a movement message type.
class MovementMessageCreator : public IBSTCreator<MovementMessage>
{
public:
    MovementMessageCreator* AutoRegisterPathing_scalar_deleting_dtor_MovementMessageSetStaticPath(uint32_t flags);
};

// Deleting destructor: tears down to the creator interface and frees the object when asked to.
MovementMessageCreator* MovementMessageCreator::AutoRegisterPathing_scalar_deleting_dtor_MovementMessageSetStaticPath(uint32_t flags)
{
    this->IBSTCreator<MovementMessage>::~IBSTCreator();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_AutoRegisterPathing_scalar_deleting_dtor_MovementMessageSetStaticPath

// @f4 0x1425388c0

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
//   BSTDerivedCreator<MovementMessageSetStaticPath, MovementMessage>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementMessage>* BSTDerivedCreator_MovementMessageSetStaticPath_ScalarDeletingDestructor(IBSTCreator<MovementMessage>* creator, uint32_t flags)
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

// @f4 0x142538910
namespace ns_MovementMessageSetStaticPath_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void MovementMessage_dtor(void* object);

// src: RTTI (MovementMessageSetStaticPath, vtable slot 0 is its scalar deleting destructor)
class MovementMessageSetStaticPath
{
public:
	virtual ~MovementMessageSetStaticPath() { MovementMessage_dtor(this); }

	void* MovementMessageSetStaticPath_scalar_deleting_dtor(unsigned int flags);
};

void* MovementMessageSetStaticPath::MovementMessageSetStaticPath_scalar_deleting_dtor(unsigned int flags)
{
	this->MovementMessageSetStaticPath::~MovementMessageSetStaticPath();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_MovementMessageSetStaticPath_scalar_deleting_dtor

// @f4 0x142538970  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_MovementMessageSetStaticPath_MovementMessage_Create {
struct MovementMessageSetStaticPath {
    void* vtable;
    uint32_t uiRefCount;
    uint8_t pad0C[12];
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MovementMessageSetStaticPath_vftable;

void MemoryManager_UpdateInitState(void* heap, int32_t* guard);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, uint32_t flags);

MovementMessageSetStaticPath* BSTDerivedCreator_MovementMessageSetStaticPath_MovementMessage_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MovementMessageSetStaticPath* message =
        (MovementMessageSetStaticPath*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, 0);
    if (message != nullptr) {
        message->uiRefCount = 0;
        message->vtable = &MovementMessageSetStaticPath_vftable;
        return message;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_MovementMessageSetStaticPath_MovementMessage_Create

// @f4 0x1425389d0  bssystem/bstcreatefactory.h:111
#pragma push_macro("MovementMessage_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementMessage_DESTRUCTOR_DECLARED
#define MovementMessage_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_MovementMessageSetStaticPath_MovementMessage_Destroy(void*, MovementMessage* product)
{
    delete product;
}
#pragma pop_macro("MovementMessage_DESTRUCTOR_DECLARED")

// @f4 0x142b3c700  bspathfinding/MovementMessageSetStaticPath.cpp:25
extern int icrc_MovementMessageSetStaticPath;
extern unsigned char autoRegisterMovementMessageSetStaticPath[];
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void AutoRegisterPathing_ctor_MovementMessageSetStaticPath(void*, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterMovementMessageSetStaticPath();

void init_autoRegisterMovementMessageSetStaticPath()
{
    if (icrc_MovementMessageSetStaticPath == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_MovementMessageSetStaticPath, "MovementMessageSetStaticPath", BSCRC32::FORCE_CASE_NONE, 0);
    }
    AutoRegisterPathing_ctor_MovementMessageSetStaticPath(autoRegisterMovementMessageSetStaticPath, icrc_MovementMessageSetStaticPath);
    atexit_atonexit(atexit_autoRegisterMovementMessageSetStaticPath);
}

// @f4 0x142c031f0
namespace ns_atexit_autoRegisterMovementMessageSetStaticPath {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementMessage_vftable;
extern void* autoRegisterMovementMessageSetStaticPath;

void atexit_autoRegisterMovementMessageSetStaticPath()
{
    autoRegisterMovementMessageSetStaticPath = &IBSTCreator_MovementMessage_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementMessageSetStaticPath
