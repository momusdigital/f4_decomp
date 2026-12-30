// Functions of bspathfinding/MovementHandlerAgentStrafing in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include <DirectXMath.h>
#include <intrin.h>
#include "shared/CreatorObject.h"
#include "shared/FactoryBase.h"
#include "shared/MovementAgent.h"
#include "BSFixedString.h"
#include "MemoryManager.h"

// @f4 0x142548ad0  bspathfinding/MovementHandlerAgentStrafing.cpp:20
namespace ns_MovementHandlerAgentStrafing_ctor {
extern void* MovementHandlerAgentStrafing_vftable_MovementAgent[];
extern void* MovementHandlerAgentStrafing_vftable_IMovementHandlerAgent[];
void MovementHandlerAgent_ctor(void* apThis);

void** MovementHandlerAgentStrafing_ctor(void** apThis)
{
	MovementHandlerAgent_ctor(apThis);
	apThis[0] = MovementHandlerAgentStrafing_vftable_MovementAgent;
	apThis[3] = MovementHandlerAgentStrafing_vftable_IMovementHandlerAgent;
	return apThis;
}
}   // namespace ns_MovementHandlerAgentStrafing_ctor

// @f4 0x142548b10  bspathfinding/MovementHandlerAgentStrafing.cpp:28
namespace ns_MovementHandlerAgentStrafing_GetAgentType {
class BSFixedString;

void BSFixedString_ctor_char(BSFixedString* string, const char* text); // constructor
void atexit_MovementHandlerAgentStrafing_QClassAgentType_typeString_address();                                         // exit-time destructor of the name
int  atexit_atonexit(void (*function)());                       // atexit

// The function's static name and its "initialised" flag, written out because a static local cannot be
// bound to these addresses by name.
extern BSFixedString typeString_MovementHandlerAgentStrafing;
extern uint32_t      S4_MovementHandlerAgentStrafing;

// src: RTTI
class MovementHandlerAgentStrafing
{
public:
    const BSFixedString& GetAgentType();
};

// Returns the agent's name, "Strafing Controller".
const BSFixedString& MovementHandlerAgentStrafing::GetAgentType()
{
    if (!(S4_MovementHandlerAgentStrafing & 1))
    {
        S4_MovementHandlerAgentStrafing |= 1;
        BSFixedString_ctor_char(&typeString_MovementHandlerAgentStrafing, "Strafing Controller");
        atexit_atonexit(atexit_MovementHandlerAgentStrafing_QClassAgentType_typeString_address);
    }
    return typeString_MovementHandlerAgentStrafing;
}
}   // namespace ns_MovementHandlerAgentStrafing_GetAgentType

// @f4 0x142548b70  bspathfinding/MovementHandlerAgentStrafing.cpp:36
extern int S4_MovementHandlerAgentStrafing;
extern unsigned char typeString_MovementHandlerAgentStrafing[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementHandlerAgentStrafing_QClassAgentType_typeString();

void* MovementHandlerAgentStrafing_QClassAgentType()
{
    if ((S4_MovementHandlerAgentStrafing & 1) == 0)
    {
        S4_MovementHandlerAgentStrafing = S4_MovementHandlerAgentStrafing | 1;
        BSFixedString_ctor_char(typeString_MovementHandlerAgentStrafing, "Strafing Controller");
        atexit_atonexit(atexit_MovementHandlerAgentStrafing_QClassAgentType_typeString);
    }
    return typeString_MovementHandlerAgentStrafing;
}

// @f4 0x142548bd0  bspathfinding/MovementHandlerAgentStrafing.cpp:45
// Returns a fixed byte-sized constant.
unsigned char MovementHandlerAgentStrafing_GetAgentSaveType() { return 8; }

// @f4 0x142548be0  bspathfinding/MovementHandlerAgentStrafing.cpp:53
// Returns a fixed byte-sized constant.
unsigned char MovementHandlerAgentStrafing_QClassAgentSaveType() { return 8; }

// @f4 0x142548bf0  bspathfinding/MovementHandlerAgentStrafing.cpp:62
namespace ns_MovementHandlerAgentStrafing_UpdateSmallDelta {
class MovementHandlerAgentStrafing;

void MovementHandlerAgentStrafing_UpdateSmallDelta(MovementHandlerAgentStrafing*)
{
}
}   // namespace ns_MovementHandlerAgentStrafing_UpdateSmallDelta

// @f4 0x142548c00  bspathfinding/MovementHandlerAgentStrafing.cpp:70
class MovementHandlerAgentStrafing;

void MovementHandlerAgentStrafing_UpdateLargeDelta(MovementHandlerAgentStrafing*)
{
}

// @f4 0x142548c10  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentStrafing {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementHandlerAgentStrafing;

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
    bool BSTScatterTableBase_SetAtImpl_MovementAgent(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStrafing, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementHandlerAgentStrafing, MovementAgent > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementAgent>* creator = this;
        BSTSingletonImplicit_QInstance_MovementAgent()->creators.BSTScatterTableBase_SetAtImpl_MovementAgent(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementHandlerAgentStrafing, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStrafing, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementHandlerAgentStrafing, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStrafing, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentStrafing

// @f4 0x142548c60  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentStrafing {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentStrafing;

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
    bool BSTScatterTableBase_SetAtImpl_MovementAgent(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStrafing, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance_MovementAgent()->creators.BSTScatterTableBase_SetAtImpl_MovementAgent(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentStrafing

// @f4 0x142548cb0  bspathfinding/MovementAgent.h:166
namespace ns_AutoRegisterMovementAgentCreator_MovementHandlerAgentStrafing_ctor {
// Vtables stored into the object during construction.
extern void* AutoRegisterFactory_vftable_MovementHandlerAgentStrafing;
extern void* AutoRegisterMovementAgentCreator_MovementHandlerAgentStrafing_vftable;

FactoryBase* BSTSingletonImplicit_QInstance_MovementAgent(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_MovementHandlerAgentStrafing_ctor(CreatorObject* object, void* arIdentifier, bool aucSaveType)
{
    object->vtable = &AutoRegisterFactory_vftable_MovementHandlerAgentStrafing;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementAgent(object);
    BSTScatterTableBase_SetAtImpl_MovementAgent(&base->field_08, arIdentifier, &self);
    object->vtable = &AutoRegisterMovementAgentCreator_MovementHandlerAgentStrafing_vftable;
    MovementAgent_RegisterSaveType(aucSaveType, arIdentifier);
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_MovementHandlerAgentStrafing_ctor

// @f4 0x142548d90
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentStrafing {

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
//   AutoRegisterCreator<MovementHandlerAgentStrafing, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementHandlerAgentStrafing_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentStrafing

// @f4 0x142548de0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentStrafing {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentStrafing(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentStrafing(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentStrafing

// @f4 0x142548e30
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentStrafing {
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

	void* AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentStrafing(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentStrafing(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentStrafing

// @f4 0x142548e80
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentStrafing {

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
//   BSTDerivedCreator<MovementHandlerAgentStrafing, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementHandlerAgentStrafing_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentStrafing

// @f4 0x142548ed0
// Scalar deleting destructor: runs the destructor, then releases the object's storage.
// src: RTTI (virtual function slot 0 of MovementHandlerAgentStrafing)
void MovementHandlerAgent_dtor(void* object);
void MemoryManager_UpdateInitState(void* heap, void* owner);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MovementHandlerAgentStrafing_scalar_deleting_dtor(void* object, uint32_t flags)
{
    MovementHandlerAgent_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x142548f30  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_MovementHandlerAgentStrafing_MovementAgent_Create {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7MovementHandlerAgentStrafing@@6B@
extern const void* const MovementHandlerAgentStrafing_vftable_MovementAgent[];
// src: RTTI vtable ??_7MovementHandlerAgentStrafing@@6BIMovementHandlerAgent@@@
extern const void* const MovementHandlerAgentStrafing_vftable_IMovementHandlerAgent[];

// MovementHandlerAgentStrafing (src: RTTI), 0x20 bytes
struct MovementHandlerAgentStrafing {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
};

// base class constructor
void MovementHandlerAgent_ctor(MovementHandlerAgentStrafing* object);

// src: RTTI (allocates and constructs a MovementHandlerAgentStrafing)
MovementHandlerAgentStrafing* CreateMovementHandlerAgentStrafing()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MovementHandlerAgentStrafing* object = static_cast<MovementHandlerAgentStrafing*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(MovementHandlerAgentStrafing), 0, false));
    if (object) {
        MovementHandlerAgent_ctor(object);
        object->vtable = MovementHandlerAgentStrafing_vftable_MovementAgent;
        object->vtableIMovementHandlerAgent = MovementHandlerAgentStrafing_vftable_IMovementHandlerAgent;
        return object;
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_MovementHandlerAgentStrafing_MovementAgent_Create

// @f4 0x142548fa0  bssystem/bstcreatefactory.h:111
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_MovementHandlerAgentStrafing_MovementAgent_Destroy(void*, MovementAgent* product)
{
    delete product;
}
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142c03a40
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementHandlerAgentStrafing;

void atexit_autoRegisterMovementHandlerAgentStrafing()
{
    autoRegisterMovementHandlerAgentStrafing = &IBSTCreator_MovementAgent_vftable;
}

// @f4 0x142c03a50
namespace ns_atexit_MovementHandlerAgentStrafing_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementHandlerAgentStrafing;
void BSFixedString_dtor(void *object);

void atexit_MovementHandlerAgentStrafing_QClassAgentType_typeString() { BSFixedString_dtor(&typeString_MovementHandlerAgentStrafing); }
}   // namespace ns_atexit_MovementHandlerAgentStrafing_QClassAgentType_typeString
