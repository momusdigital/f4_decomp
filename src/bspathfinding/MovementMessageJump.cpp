// Functions of bspathfinding/MovementMessageJump in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>
#include <type_traits>
#include "shared/Factory.h"
#include "shared/IPathFollowerAction.h"
#include "shared/MovementMessage.h"
#include "shared/IBSTCreator.h"
#include "Setting.h"
#include "enums/BSCRC32.h"

// @f4 0x1425389f0  bspathfinding/MovementMessageJump.cpp:36
namespace ns_MovementMessageJump_ctor {
// src: RTTI (MovementMessage subclasses; the word at +08 is a reference count)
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
class MovementMessageJump : public MovementMessage, public IPathFollowerAction
{
public:
    MovementMessageJump();
    explicit MovementMessageJump(float height);

    float height;   // 18
};

MovementMessageJump::MovementMessageJump() : height(0)
{
}
}   // namespace ns_MovementMessageJump_ctor

// @f4 0x142538a20  bspathfinding/MovementMessageJump.cpp:43
namespace ns_MovementMessageJump_ctor_float {
// src: RTTI (MovementMessage subclasses; the word at +08 is a reference count)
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
class MovementMessageJump : public MovementMessage, public IPathFollowerAction
{
public:
    MovementMessageJump();
    explicit MovementMessageJump(float height);

    float height;   // 18
};

MovementMessageJump::MovementMessageJump(float height) : height(height)
{
}
}   // namespace ns_MovementMessageJump_ctor_float

// @f4 0x142538a50  bspathfinding/MovementMessageJump.cpp:49
namespace ns_MovementMessageJump_ctor_bool {
// src: RTTI. MovementMessageJump is a MovementMessage with an IPathFollowerAction
// base; the constructor stores the movement message vftables and the jump's float
// and byte parameters. The plain-data Base sets the shared field8 first; the
// vtable class (MovementMessage) then gets its vptr, and the derived constructor
// layers the second base and the jump fields on top.
//   ??_7MovementMessageJump@@6BMovementMessage@@@  (MovementMessage base vftable)
//   ??_7MovementMessageJump@@6BIPathFollowerAction@@@  (IPathFollowerAction base vftable)
class Base
{
public:
    int field8;  // 0x08
    Base()
    {
        field8 = 0;
    }
};

class MovementMessage : public Base
{
public:
    int pad0C;  // 0x0C
    virtual void Placeholder();
    MovementMessage();
};

MovementMessage::MovementMessage() : Base()
{
}


class MovementMessageJump : public MovementMessage, public IPathFollowerAction
{
public:
    float jumpHeight;      // 0x18
    unsigned char flags;   // 0x1C

    MovementMessageJump(float jumpHeight, unsigned char flags);
};

MovementMessageJump::MovementMessageJump(float afJumpHeight, unsigned char abClampJumpDistance)
    : MovementMessage()
{
    this->jumpHeight = afJumpHeight;
    this->flags = abClampJumpDistance;
}
}   // namespace ns_MovementMessageJump_ctor_bool

// @f4 0x142538a80  bspathfinding/MovementMessageJump.cpp:55
namespace ns_MovementMessageJump_dtor {
struct MovementMessageJump
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
};
extern void* MovementMessageJump_vftable_MovementMessage[];
extern void* MovementMessageJump_vftable_IPathFollowerAction[];
void IPathFollowerAction_dtor(void* apThis);
void MovementMessage_dtor(MovementMessageJump* apThis);

void MovementMessageJump_dtor(MovementMessageJump* apThis)
{
	apThis->pVtable = MovementMessageJump_vftable_MovementMessage;
	apThis->pVtable10 = MovementMessageJump_vftable_IPathFollowerAction;
	IPathFollowerAction_dtor(&apThis->pVtable10);
	MovementMessage_dtor(apThis);
}
}   // namespace ns_MovementMessageJump_dtor

// @f4 0x142538ac0  bspathfinding/MovementMessageJump.cpp:62
namespace ns_MovementMessageJump_GetType {
extern uint32_t icrc_MovementMessageJump;
extern uint32_t S4_MovementMessageJump;

uint32_t BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* id, const char* name, uint32_t flags, void* context);

uint32_t MovementMessageJump_GetType()
{
    uint32_t initializationFlags = S4_MovementMessageJump;
    if ((initializationFlags & 1) == 0)
    {
        S4_MovementMessageJump = initializationFlags | 1;
        icrc_MovementMessageJump = BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_MovementMessageJump, "MovementMessageJump", BSCRC32::FORCE_CASE_NONE, 0);
        return icrc_MovementMessageJump;
    }
    return icrc_MovementMessageJump;
}
}   // namespace ns_MovementMessageJump_GetType

// @f4 0x142538b10  bspathfinding/MovementMessageJump.cpp:70
namespace ns_MovementMessageJump_GetClassType {
extern uint32_t icrc_MovementMessageJump;
extern uint32_t S4_MovementMessageJump;

uint32_t BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

uint32_t MovementMessageJump_GetClassType()
{
    if ((S4_MovementMessageJump & 1) == 0) {
        S4_MovementMessageJump |= 1;
        icrc_MovementMessageJump = BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_MovementMessageJump, "MovementMessageJump", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_MovementMessageJump;
}
}   // namespace ns_MovementMessageJump_GetClassType

// @f4 0x142538b60  bspathfinding/MovementMessageJump.cpp:79
// Virtual interface so Slot1 sits at vtable+8 and Slot10 at +0x50 (Q5 flagged).
class LocalV {
public:
    virtual void Slot0();
    virtual void Slot1(float);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10(uint32_t);
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    float f18;
    uint8_t f1c;

    void MovementMessageJump_Write(LocalV* p2);
};

void Cls::MovementMessageJump_Write(LocalV* self)
{
    self->Slot1(f18);
    self->Slot10((uint32_t)f1c);
}

// @f4 0x142538ba0  bspathfinding/MovementMessageJump.cpp:88
// The object whose virtual slots are driven here.  src: reasoned name
struct Target {
    virtual void s0();
    virtual void s1(void* data);
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10(void* data);   // +0x50
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual uint32_t s19();         // +0x98
};

// The owner whose two state blocks are registered.  src: reasoned name
struct Owner {
    char pad00[0x18];
    char state18;      // +0x18
    char pad19[3];
    char state1c;      // +0x1c
};

// Registers the owner's state blocks with the target.  src: reasoned name
void MovementMessageJump_Read(Owner* self, Target* target)
{
    target->s1((char*)self + 0x18);

    if (target->s19() >= 0x13)
        target->s10((char*)self + 0x1c);
}

// @f4 0x142538bf0  bspathfinding/MovementMessageJump.cpp:97
struct Obj {
    char m_pad[1];
};
Obj* MovementMessageJump_GetPathFollowerActionInterface(Obj* self) { return self ? (Obj*)(self + 0x10) : 0; }

// @f4 0x142538c10  bspathfinding/MovementMessageJump.cpp:107
// The object reached through the message's path data; its second virtual
// returns the current float value.  src: reasoned name
struct IMovementValue {
    virtual void Unused0();
    virtual float GetValue();        // slot 1, offset 0x08
};

// The holder at message+0x20, with the value source at +0x100.
// src: reasoned name
struct MovementPathData {
    unsigned char pad00[0x100];
    IMovementValue* source;          // 0x100
};

// The message object this virtual is called on.  src: reasoned name
struct MovementMessageJumpData {
    unsigned char pad00[0x20];
    MovementPathData* pathData;      // 0x20
    void* field28;                   // 0x28
    void* actor;                     // 0x30
};

extern "C" float IMovementState_DenormalizeSpeed(void* apActor, float aValue);

// Returns the jump's current value through the result pointer.
// src: reasoned name (MovementMessageJump virtual, vtable slot 10)
bool MovementMessageJump_Prepare(void* self, MovementMessageJumpData* msg, float* result)
{
    (void)self;

    IMovementValue* valueSource = *(IMovementValue**)((char*)msg->pathData + 0x100);
    float value = valueSource->GetValue();
    *result = IMovementState_DenormalizeSpeed(msg->actor, value);
    return true;
}

// @f4 0x142538dc0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementMessageJump {
// BSTFactoryManager<unsigned int, IBSTCreator<MovementMessage>, 64, BSTSingletonImplicit>  // src: PDB 1.10.155
struct FactoryManager
{
    void* singletonData;     // +0
    char factories[1];       // +8 scatter table
};

// AutoRegisterCreator<MovementMessageJump, BSTSmartPointerPathingFactoryManager<MovementMessage,64> >  // src: PDB 1.10.155
struct Creator
{
    const void* vftable;     // +0
};

extern const unsigned char AutoRegisterFactory_vftable_MovementMessageJump[];  // AutoRegisterFactory vftable  // src: PDB 1.10.155
extern const unsigned char AutoRegisterCreator_vftable_MovementMessageJump[];  // AutoRegisterCreator vftable  // src: PDB 1.10.155

extern "C" FactoryManager* BSTSingletonImplicit_QInstance_MovementMessage();  // QInstance  // src: PDB 1.10.155
extern "C" void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(void* table, unsigned int* id, Creator** outCreator);  // SetAtImpl  // src: PDB 1.10.155

// AutoRegisterCreator<MovementMessageJump, BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::AutoRegisterCreator  // src: PDB 1.10.155
Creator* AutoRegisterCreator_ctor_MovementMessageJump(Creator* thisObj, unsigned int* arIdentifier)
{
    thisObj->vftable = AutoRegisterFactory_vftable_MovementMessageJump;
    Creator* registeredCreator = thisObj;
    FactoryManager* instance = BSTSingletonImplicit_QInstance_MovementMessage();
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(&instance->factories, arIdentifier, &registeredCreator);
    thisObj->vftable = AutoRegisterCreator_vftable_MovementMessageJump;
    return thisObj;
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementMessageJump

// @f4 0x142538e10  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementMessageJump {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessageJump;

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
AutoRegisterFactory<BSTDerivedCreator<MovementMessageJump, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<MovementMessage>* creator = this;
    BSTSingletonImplicit_QInstance_MovementMessage()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementMessageJump

// @f4 0x142538e60  bspathfinding/bstpathingfactory.h:116
namespace ns_AutoRegisterPathing_ctor_MovementMessageJump {
extern const uint8_t AutoRegisterFactory_vftable_MovementMessageJump;
extern const uint8_t AutoRegisterPathing_vftable_MovementMessageJump;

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
Factory* AutoRegisterPathing_ctor_MovementMessageJump(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_MovementMessageJump;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_MovementMessage()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_MovementMessage_MovementMessageActorCollision(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_MovementMessage(manager);
    }
    factory->vtable = &AutoRegisterPathing_vftable_MovementMessageJump;
    return factory;
}
}   // namespace ns_AutoRegisterPathing_ctor_MovementMessageJump

// @f4 0x142538f80
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementMessageJump {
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

	void* AutoRegisterCreator_scalar_deleting_dtor_MovementMessageJump(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterCreator_scalar_deleting_dtor_MovementMessageJump(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementMessageJump

// @f4 0x142538fd0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementMessageJump {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementMessageJump(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterFactory_scalar_deleting_dtor_MovementMessageJump(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementMessageJump

// @f4 0x142539020
namespace ns_AutoRegisterPathing_scalar_deleting_dtor_MovementMessageJump {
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

	void* AutoRegisterPathing_scalar_deleting_dtor_MovementMessageJump(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterPathing_scalar_deleting_dtor_MovementMessageJump(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterPathing_scalar_deleting_dtor_MovementMessageJump

// @f4 0x142539070
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementMessageJump {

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
//   BSTDerivedCreator<MovementMessageJump, MovementMessage>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementMessage>* BSTDerivedCreator_MovementMessageJump_ScalarDeletingDestructor(IBSTCreator<MovementMessage>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementMessageJump

// @f4 0x1425390c0
namespace ns_MovementMessageJump_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// MovementMessageJump (src: RTTI)
struct MovementMessageJump {
    const void* const* vtable;
    char unknown08[0x08];
    const void* const* vtableIPathFollowerAction;
};

// src: RTTI vtable ??_7MovementMessageJump@@6B@
extern const void* const MovementMessageJump_vftable_MovementMessage[];
// src: RTTI vtable ??_7MovementMessageJump@@6BIPathFollowerAction@@@
extern const void* const MovementMessageJump_vftable_IPathFollowerAction[];
void IPathFollowerAction_dtor(void* object);
void MovementMessage_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the MovementMessageJump vtable)
MovementMessageJump* MovementMessageJump_ScalarDeletingDestructor(MovementMessageJump* object, uint32_t flags)
{
    object->vtable = MovementMessageJump_vftable_MovementMessage;
    object->vtableIPathFollowerAction = MovementMessageJump_vftable_IPathFollowerAction;
    IPathFollowerAction_dtor(&object->vtableIPathFollowerAction);
    MovementMessage_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_MovementMessageJump_scalar_deleting_dtor

// @f4 0x142539140  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_MovementMessageJump_MovementMessage_Create {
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

class MovementMessageJump : public MovementMessage, public IPathFollowerAction {
public:
    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    MovementMessageJump() : jumpState(0) {}
    virtual ~MovementMessageJump();
    unsigned jumpState;
};


template <class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template <>
// src: PC_PDB_2019 0x142539140
MovementMessage* BSTDerivedCreator<MovementMessageJump, MovementMessage>::Create() const
{
    return new MovementMessageJump;
}
}   // namespace ns_BSTDerivedCreator_MovementMessageJump_MovementMessage_Create

// @f4 0x1425391b0  bssystem/bstcreatefactory.h:111
#pragma push_macro("MovementMessage_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementMessage_DESTRUCTOR_DECLARED
#define MovementMessage_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_MovementMessageJump_MovementMessage_Destroy(void*, MovementMessage* product)
{
    delete product;
}
#pragma pop_macro("MovementMessage_DESTRUCTOR_DECLARED")

// @f4 0x142b3c750  bscore/bscoremath.h:47
extern float DEG_1_MovementMessageJump;
extern float real_41700000;
extern float DEG_15_MovementMessageJump;

void init_DEG_15_MovementMessageJump()
{
	DEG_15_MovementMessageJump = real_41700000 * DEG_1_MovementMessageJump;
}

// @f4 0x142b3c770  bscore/bscoremath.h:44
namespace ns_init_DEG_1_MovementMessageJump {
extern float DEG_TO_RAD_MovementMessageJump;
extern float DEG_1_MovementMessageJump;

void init_DEG_1_MovementMessageJump()
{
    DEG_1_MovementMessageJump = DEG_TO_RAD_MovementMessageJump;
}
}   // namespace ns_init_DEG_1_MovementMessageJump

// @f4 0x142b3c790  bspathfinding/MovementMessageJump.cpp:27
namespace ns_init_autoRegisterMovementMessageJump {
extern unsigned char autoRegisterMovementMessageJump[];
extern uint32_t icrc_MovementMessageJump;
extern uint32_t S4_MovementMessageJump;

void AutoRegisterPathing_ctor_MovementMessageJump(void*, uint32_t);
uint32_t BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterMovementMessageJump();

void init_autoRegisterMovementMessageJump()
{
    if ((S4_MovementMessageJump & 1) == 0) {
        S4_MovementMessageJump |= 1;
        icrc_MovementMessageJump = BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_MovementMessageJump, "MovementMessageJump", BSCRC32::FORCE_CASE_NONE, 0);
    }
    AutoRegisterPathing_ctor_MovementMessageJump(autoRegisterMovementMessageJump, icrc_MovementMessageJump);
    atexit_atonexit(atexit_autoRegisterMovementMessageJump);
}
}   // namespace ns_init_autoRegisterMovementMessageJump

// @f4 0x142b3c860  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementMessageJump {
extern float DEG_15_MovementMessageJump;
extern float fMaxAngleToConsiderForwardC_MovementMessageJump;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementMessageJump()
{
    fMaxAngleToConsiderForwardC_MovementMessageJump = DEG_15_MovementMessageJump;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementMessageJump

// @f4 0x142b3c880  bspathfinding/MovementDefines.h:205
extern float DEG_1_MovementMessageJump;
extern float fSmallAngleS_MovementMessageJump;

void init_Movement_Constants_fSmallAngleS_MovementMessageJump()
{
    fSmallAngleS_MovementMessageJump = DEG_1_MovementMessageJump;
}

// @f4 0x142b3c8a0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementMessageJump {
extern float DEG_1_MovementMessageJump;
extern float fSmallAngleSpeedS_MovementMessageJump;

void init_Movement_Constants_fSmallAngleSpeedS_MovementMessageJump()
{
    fSmallAngleSpeedS_MovementMessageJump = DEG_1_MovementMessageJump;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementMessageJump

// @f4 0x142c03200
namespace ns_atexit_autoRegisterMovementMessageJump {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementMessage_vftable;
extern void* autoRegisterMovementMessageJump;

void atexit_autoRegisterMovementMessageJump()
{
    autoRegisterMovementMessageJump = &IBSTCreator_MovementMessage_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementMessageJump

// @f4 0x142c03210


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fDropDownLedgeMaxXYJumpDistance;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fDropDownLedgeMaxXYJumpDistance:Pathfinding" (the key of the setting at fDropDownLedgeMaxXYJumpDistance)
void DestroyINISetting_fDropDownLedgeMaxXYJumpDistance_Pathfinding()
{
	fDropDownLedgeMaxXYJumpDistance = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fDropDownLedgeMaxXYJumpDistance));
	Setting_dtor(&fDropDownLedgeMaxXYJumpDistance);
}
