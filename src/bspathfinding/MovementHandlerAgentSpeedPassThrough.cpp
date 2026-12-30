// Functions of bspathfinding/MovementHandlerAgentSpeedPassThrough in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "shared/CreatorObject.h"
#include "shared/FactoryBase.h"
#include "shared/MovementAgent.h"
#include "BSFixedString.h"
#include "MemoryManager.h"

// @f4 0x142547a30  bspathfinding/MovementHandlerAgentSpeedPassThrough.cpp:24
namespace ns_MovementHandlerAgentSpeedPassThrough_ctor {
extern void* MovementHandlerAgentSpeedPassThrough_vftable_MovementAgent[];
extern void* MovementHandlerAgentSpeedPassThrough_vftable_IMovementHandlerAgent[];
void MovementHandlerAgent_ctor(void* apThis);

void** MovementHandlerAgentSpeedPassThrough_ctor(void** apThis)
{
	MovementHandlerAgent_ctor(apThis);
	apThis[0] = MovementHandlerAgentSpeedPassThrough_vftable_MovementAgent;
	apThis[3] = MovementHandlerAgentSpeedPassThrough_vftable_IMovementHandlerAgent;
	return apThis;
}
}   // namespace ns_MovementHandlerAgentSpeedPassThrough_ctor

// @f4 0x142547a70  bspathfinding/MovementHandlerAgentSpeedPassThrough.cpp:31
extern int S4_MovementHandlerAgentSpeedPassThrough;
extern unsigned char typeString_MovementHandlerAgentSpeedPassThrough[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementHandlerAgentSpeedPassThrough_QClassAgentType_typeString();

void* MovementHandlerAgentSpeedPassThrough_GetAgentType()
{
    if ((S4_MovementHandlerAgentSpeedPassThrough & 1) == 0)
    {
        S4_MovementHandlerAgentSpeedPassThrough = S4_MovementHandlerAgentSpeedPassThrough | 1;
        BSFixedString_ctor_char(typeString_MovementHandlerAgentSpeedPassThrough, "Speed Pass Through");
        atexit_atonexit(atexit_MovementHandlerAgentSpeedPassThrough_QClassAgentType_typeString);
    }
    return typeString_MovementHandlerAgentSpeedPassThrough;
}

// @f4 0x142547ad0  bspathfinding/MovementHandlerAgentSpeedPassThrough.cpp:39
namespace ns_MovementHandlerAgentSpeedPassThrough_QClassAgentType {
extern int S4_MovementHandlerAgentSpeedPassThrough;
extern unsigned char typeString_MovementHandlerAgentSpeedPassThrough[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementHandlerAgentSpeedPassThrough_QClassAgentType_typeString();

void* MovementHandlerAgentSpeedPassThrough_QClassAgentType()
{
    if ((S4_MovementHandlerAgentSpeedPassThrough & 1) == 0)
    {
        S4_MovementHandlerAgentSpeedPassThrough = S4_MovementHandlerAgentSpeedPassThrough | 1;
        BSFixedString_ctor_char(typeString_MovementHandlerAgentSpeedPassThrough, "Speed Pass Through");
        atexit_atonexit(atexit_MovementHandlerAgentSpeedPassThrough_QClassAgentType_typeString);
    }
    return typeString_MovementHandlerAgentSpeedPassThrough;
}
}   // namespace ns_MovementHandlerAgentSpeedPassThrough_QClassAgentType

// @f4 0x142547b30  bspathfinding/MovementHandlerAgentSpeedPassThrough.cpp:48
// Returns a fixed byte-sized constant.
unsigned char MovementHandlerAgentSpeedPassThrough_GetAgentSaveType() { return 7; }

// @f4 0x142547b40  bspathfinding/MovementHandlerAgentSpeedPassThrough.cpp:56
// Returns a fixed byte-sized constant.
unsigned char MovementHandlerAgentSpeedPassThrough_QClassAgentSaveType() { return 7; }

// @f4 0x142547b50  bspathfinding/MovementHandlerAgentSpeedPassThrough.cpp:65
class MovementHandlerAgentSpeedPassThrough;

// src: RTTI (slot 2 of MovementHandlerAgentSpeedPassThrough's vtable); the function's name is not known. Copies the
// 32-bit value at +0x90 of the context's first record into +0x20 of its second record.
void MovementHandlerAgentSpeedPassThrough_UpdateSmallDelta(MovementHandlerAgentSpeedPassThrough* object, char** context)
{
    *reinterpret_cast<unsigned int*>(context[1] + 0x20) = *reinterpret_cast<unsigned int*>(context[0] + 0x90);
}

// @f4 0x142547b70  bspathfinding/MovementHandlerAgentSpeedPassThrough.cpp:73
namespace ns_MovementHandlerAgentSpeedPassThrough_UpdateLargeDelta {
class MovementHandlerAgentSpeedPassThrough;

void MovementHandlerAgentSpeedPassThrough_UpdateLargeDelta(MovementHandlerAgentSpeedPassThrough*)
{
}
}   // namespace ns_MovementHandlerAgentSpeedPassThrough_UpdateLargeDelta

// @f4 0x142547b80  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentSpeedPassThrough {
class BSFixedString;

// Name-to-creator map of the movement agent factory manager.
struct MovementAgentCreatorMap
{
    void BSTScatterTableBase_SetAtImpl_MovementAgent(const BSFixedString& name, const void* const& creator);
};

// BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>.
struct MovementAgentFactoryManager
{
    const void* const* vtable;         // 00
    MovementAgentCreatorMap creators;  // 08
};

MovementAgentFactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();

// AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSpeedPassThrough, MovementAgent>, ...> vtable.
extern const void* AutoRegisterFactory_vftable_MovementHandlerAgentSpeedPassThrough[];
// AutoRegisterCreator<MovementHandlerAgentSpeedPassThrough, ...> vtable.
extern const void* AutoRegisterCreator_vftable_MovementHandlerAgentSpeedPassThrough[];

// Registers the MovementHandlerAgentSpeedPassThrough creator under its name.
const void** AutoRegisterCreator_MovementHandlerAgentSpeedPassThrough(const void** self, const BSFixedString& arIdentifier)  // src: RTTI
{
    *self = AutoRegisterFactory_vftable_MovementHandlerAgentSpeedPassThrough;
    const void* creator = self;
    BSTSingletonImplicit_QInstance_MovementAgent()->creators.BSTScatterTableBase_SetAtImpl_MovementAgent(arIdentifier, creator);
    *self = AutoRegisterCreator_vftable_MovementHandlerAgentSpeedPassThrough;
    return self;
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentSpeedPassThrough

// @f4 0x142547bd0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentSpeedPassThrough {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementHandlerAgentSpeedPassThrough;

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
AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSpeedPassThrough, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance_MovementAgent()->creators.BSTScatterTableBase_SetAtImpl_MovementAgent(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentSpeedPassThrough

// @f4 0x142547c20  bspathfinding/MovementAgent.h:166
// Vtables stored into the object during construction.
extern void* AutoRegisterFactory_vftable_MovementHandlerAgentSpeedPassThrough;
extern void* AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentSpeedPassThrough;

FactoryBase* BSTSingletonImplicit_QInstance_MovementAgent(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentSpeedPassThrough(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &AutoRegisterFactory_vftable_MovementHandlerAgentSpeedPassThrough;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementAgent(object);
    BSTScatterTableBase_SetAtImpl_MovementAgent(&base->field_08, manager, &self);
    object->vtable = &AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentSpeedPassThrough;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}

// @f4 0x142547d00
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentSpeedPassThrough {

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
//   AutoRegisterCreator<MovementHandlerAgentSpeedPassThrough, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementHandlerAgentSpeedPassThrough_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentSpeedPassThrough

// @f4 0x142547d50
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentSpeedPassThrough {

template <class Product>
struct IBSTCreator
{
    virtual ~IBSTCreator() {}
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

IBSTCreator<MovementAgent>* AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentSpeedPassThrough(IBSTCreator<MovementAgent>* creator, unsigned int flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentSpeedPassThrough

// @f4 0x142547da0
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentSpeedPassThrough {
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

	void* AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentSpeedPassThrough(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentSpeedPassThrough(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentSpeedPassThrough

// @f4 0x142547df0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentSpeedPassThrough {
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

	void* BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentSpeedPassThrough(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentSpeedPassThrough(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentSpeedPassThrough

// @f4 0x142547e40
namespace ns_MovementHandlerAgentSpeedPassThrough_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementHandlerAgent_dtor(void*, int);

void* MovementHandlerAgentSpeedPassThrough_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MovementHandlerAgent_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_MovementHandlerAgentSpeedPassThrough_scalar_deleting_dtor

// @f4 0x142547ea0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_MovementHandlerAgentSpeedPassThrough {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7MovementHandlerAgentSpeedPassThrough@@6B@
extern const void* const MovementHandlerAgentSpeedPassThrough_vftable_MovementAgent[];
// src: RTTI vtable ??_7MovementHandlerAgentSpeedPassThrough@@6BIMovementHandlerAgent@@@
extern const void* const MovementHandlerAgentSpeedPassThrough_vftable_IMovementHandlerAgent[];

// MovementHandlerAgentSpeedPassThrough (src: RTTI), 0x20 bytes
struct MovementHandlerAgentSpeedPassThrough {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
};

// base class constructor
void MovementHandlerAgent_ctor(MovementHandlerAgentSpeedPassThrough* object);

// src: RTTI (allocates and constructs a MovementHandlerAgentSpeedPassThrough)
MovementHandlerAgentSpeedPassThrough* CreateMovementHandlerAgentSpeedPassThrough()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MovementHandlerAgentSpeedPassThrough* object = static_cast<MovementHandlerAgentSpeedPassThrough*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(MovementHandlerAgentSpeedPassThrough), 0, false));
    if (object) {
        MovementHandlerAgent_ctor(object);
        object->vtable = MovementHandlerAgentSpeedPassThrough_vftable_MovementAgent;
        object->vtableIMovementHandlerAgent = MovementHandlerAgentSpeedPassThrough_vftable_IMovementHandlerAgent;
        return object;
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_MovementHandlerAgentSpeedPassThrough

// @f4 0x142547f10  bssystem/bstcreatefactory.h:111
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_MovementHandlerAgentSpeedPassThrough(void*, MovementAgent* product)
{
    delete product;
}
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142b3e1c0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_MovementHandlerAgentSpeedPassThrough {
extern float DEG_1_MovementHandlerAgentSpeedPassThrough;
extern float real_41700000;
extern float DEG_15_MovementHandlerAgentSpeedPassThrough;

void init_DEG_15_MovementHandlerAgentSpeedPassThrough()
{
	DEG_15_MovementHandlerAgentSpeedPassThrough = real_41700000 * DEG_1_MovementHandlerAgentSpeedPassThrough;
}
}   // namespace ns_init_DEG_15_MovementHandlerAgentSpeedPassThrough

// @f4 0x142b3e1e0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_MovementHandlerAgentSpeedPassThrough;
extern float DEG_1_MovementHandlerAgentSpeedPassThrough;

void init_DEG_1_MovementHandlerAgentSpeedPassThrough()
{
    DEG_1_MovementHandlerAgentSpeedPassThrough = DEG_TO_RAD_MovementHandlerAgentSpeedPassThrough;
}

// @f4 0x142b3e320  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentSpeedPassThrough {
extern float DEG_15_MovementHandlerAgentSpeedPassThrough;
extern float fMaxAngleToConsiderForwardC_MovementHandlerAgentSpeedPassThrough;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentSpeedPassThrough()
{
    fMaxAngleToConsiderForwardC_MovementHandlerAgentSpeedPassThrough = DEG_15_MovementHandlerAgentSpeedPassThrough;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentSpeedPassThrough

// @f4 0x142b3e340  bspathfinding/MovementDefines.h:205
extern float DEG_1_MovementHandlerAgentSpeedPassThrough;
extern float fSmallAngleS_MovementHandlerAgentSpeedPassThrough;

void init_Movement_Constants_fSmallAngleS_MovementHandlerAgentSpeedPassThrough()
{
    fSmallAngleS_MovementHandlerAgentSpeedPassThrough = DEG_1_MovementHandlerAgentSpeedPassThrough;
}

// @f4 0x142b3e360  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentSpeedPassThrough {
extern float DEG_1_MovementHandlerAgentSpeedPassThrough;
extern float fSmallAngleSpeedS_MovementHandlerAgentSpeedPassThrough;

void init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentSpeedPassThrough()
{
    fSmallAngleSpeedS_MovementHandlerAgentSpeedPassThrough = DEG_1_MovementHandlerAgentSpeedPassThrough;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentSpeedPassThrough

// @f4 0x142c039e0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementHandlerAgentSpeedPassThrough;

void atexit_autoRegisterMovementHandlerAgentSpeedPassThrough()
{
    autoRegisterMovementHandlerAgentSpeedPassThrough = &IBSTCreator_MovementAgent_vftable;
}

// @f4 0x142c039f0
namespace ns_atexit_MovementHandlerAgentSpeedPassThrough_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementHandlerAgentSpeedPassThrough;
void BSFixedString_dtor(void *object);

void atexit_MovementHandlerAgentSpeedPassThrough_QClassAgentType_typeString() { BSFixedString_dtor(&typeString_MovementHandlerAgentSpeedPassThrough); }
}   // namespace ns_atexit_MovementHandlerAgentSpeedPassThrough_QClassAgentType_typeString
