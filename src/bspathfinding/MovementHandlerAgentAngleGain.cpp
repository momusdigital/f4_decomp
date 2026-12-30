// Functions of bspathfinding/MovementHandlerAgentAngleGain in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <atomic>
#include "BSScrapArray.h"
#include <new>
#include <float.h>
#include "NiPoint3.h"
#include <intrin.h>
#include "shared/CreatorObject.h"
#include "shared/FactoryBase.h"
#include "shared/MovementAgent.h"
#include "BSFixedString.h"
#include "MemoryManager.h"

// @f4 0x142546f70  bspathfinding/MovementHandlerAgentAngleGain.cpp:74
namespace ns_MovementHandlerAgentAngleGain_ctor {
extern void* MovementHandlerAgentAngleGain_vftable_MovementAgent[];
extern void* MovementHandlerAgentAngleGain_vftable_IMovementHandlerAgent[];
void MovementHandlerAgent_ctor(void* apThis);

void** MovementHandlerAgentAngleGain_ctor(void** apThis)
{
	MovementHandlerAgent_ctor(apThis);
	apThis[0] = MovementHandlerAgentAngleGain_vftable_MovementAgent;
	apThis[3] = MovementHandlerAgentAngleGain_vftable_IMovementHandlerAgent;
	return apThis;
}
}   // namespace ns_MovementHandlerAgentAngleGain_ctor

// @f4 0x142546fb0  bspathfinding/MovementHandlerAgentAngleGain.cpp:81
namespace ns_MovementHandlerAgentAngleGain_GetAgentType {
// MovementHandlerAgentAngleGain: returns the lazily created "Angle Gain" handler name.
// src: RTTI, virtual function slot 1.
inline void* operator new(size_t, void* aPlace) { return aPlace; }
inline void operator delete(void*, void*) {}

struct BSFixedString {
    __declspec(nothrow) BSFixedString(const char* aText);
};

extern "C" {
extern BSFixedString typeString_MovementHandlerAgentAngleGain;
extern int S4_MovementHandlerAgentAngleGain;
extern char atexit_MovementHandlerAgentAngleGain_QClassAgentType_typeString;
void atexit_atonexit(char* aRegistry);
}

BSFixedString& MovementHandlerAgentAngleGain()
{
    const int guard = S4_MovementHandlerAgentAngleGain;
    if ((guard & 1) == 0) {
        S4_MovementHandlerAgentAngleGain = guard | 1;
        new (&typeString_MovementHandlerAgentAngleGain) BSFixedString("Angle Gain");
        atexit_atonexit(&atexit_MovementHandlerAgentAngleGain_QClassAgentType_typeString);
    }
    return typeString_MovementHandlerAgentAngleGain;
}
}   // namespace ns_MovementHandlerAgentAngleGain_GetAgentType

// @f4 0x142547010  bspathfinding/MovementHandlerAgentAngleGain.cpp:89
namespace ns_MovementHandlerAgentAngleGain_QClassAgentType {
extern int S4_MovementHandlerAgentAngleGain;
extern unsigned char typeString_MovementHandlerAgentAngleGain[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementHandlerAgentAngleGain_QClassAgentType_typeString();

void* MovementHandlerAgentAngleGain_QClassAgentType()
{
    if ((S4_MovementHandlerAgentAngleGain & 1) == 0)
    {
        S4_MovementHandlerAgentAngleGain = S4_MovementHandlerAgentAngleGain | 1;
        BSFixedString_ctor_char(typeString_MovementHandlerAgentAngleGain, "Angle Gain");
        atexit_atonexit(atexit_MovementHandlerAgentAngleGain_QClassAgentType_typeString);
    }
    return typeString_MovementHandlerAgentAngleGain;
}
}   // namespace ns_MovementHandlerAgentAngleGain_QClassAgentType

// @f4 0x142547070  bspathfinding/MovementHandlerAgentAngleGain.cpp:98
unsigned char MovementHandlerAgentAngleGain_GetAgentSaveType()
{
    return 3;
}

// @f4 0x142547080  bspathfinding/MovementHandlerAgentAngleGain.cpp:106
// Returns a fixed byte-sized constant.
unsigned char MovementHandlerAgentAngleGain_QClassAgentSaveType() { return 3; }

// @f4 0x1425473b0  bspathfinding/MovementHandlerAgentAngleGain.cpp:204
namespace ns_MovementHandlerAgentAngleGain_UpdateLargeDelta {
class MovementHandlerAgentAngleGain;

void MovementHandlerAgentAngleGain_UpdateLargeDelta(MovementHandlerAgentAngleGain*)
{
}
}   // namespace ns_MovementHandlerAgentAngleGain_UpdateLargeDelta

// @f4 0x142547680  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentAngleGain {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementHandlerAgentAngleGain;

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
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAngleGain, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementHandlerAgentAngleGain, MovementAgent > {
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
class AutoRegisterCreator<MovementHandlerAgentAngleGain, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAngleGain, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementHandlerAgentAngleGain, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAngleGain, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentAngleGain

// @f4 0x1425476d0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentAngleGain {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentAngleGain;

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
AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAngleGain, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance_MovementAgent()->creators.BSTScatterTableBase_SetAtImpl_MovementAgent(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentAngleGain

// @f4 0x142547720  bspathfinding/MovementAgent.h:166
namespace ns_AutoRegisterMovementAgentCreator_MovementHandlerAgentAngleGain_ctor {
// Vtables stored into the object during construction.
extern void* AutoRegisterFactory_vftable_MovementHandlerAgentAngleGain;
extern void* AutoRegisterMovementAgentCreator_MovementHandlerAgentAngleGain_vftable;

FactoryBase* BSTSingletonImplicit_QInstance_MovementAgent(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_MovementHandlerAgentAngleGain_ctor(CreatorObject* object, void* arIdentifier, bool aucSaveType)
{
    object->vtable = &AutoRegisterFactory_vftable_MovementHandlerAgentAngleGain;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementAgent(object);
    BSTScatterTableBase_SetAtImpl_MovementAgent(&base->field_08, arIdentifier, &self);
    object->vtable = &AutoRegisterMovementAgentCreator_MovementHandlerAgentAngleGain_vftable;
    MovementAgent_RegisterSaveType(aucSaveType, arIdentifier);
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_MovementHandlerAgentAngleGain_ctor

// @f4 0x142547800
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentAngleGain {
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

	void* AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentAngleGain(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentAngleGain(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentAngleGain

// @f4 0x142547850
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentAngleGain {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentAngleGain(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentAngleGain(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentAngleGain

// @f4 0x1425478a0
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentAngleGain {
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

	void* AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentAngleGain(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentAngleGain(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentAngleGain

// @f4 0x1425478f0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentAngleGain {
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

	void* BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentAngleGain(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentAngleGain(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentAngleGain

// @f4 0x142547940
namespace ns_MovementHandlerAgentAngleGain_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementHandlerAgent_dtor(void*, int);

void* MovementHandlerAgentAngleGain_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_MovementHandlerAgentAngleGain_scalar_deleting_dtor

// @f4 0x1425479a0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_MovementHandlerAgentAngleGain_MovementAgent_Create {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7MovementHandlerAgentAngleGain@@6B@
extern const void* const MovementHandlerAgentAngleGain_vftable_MovementAgent[];
// src: RTTI vtable ??_7MovementHandlerAgentAngleGain@@6BIMovementHandlerAgent@@@
extern const void* const MovementHandlerAgentAngleGain_vftable_IMovementHandlerAgent[];

// MovementHandlerAgentAngleGain (src: RTTI), 0x20 bytes
struct MovementHandlerAgentAngleGain {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
};

// base class constructor
void MovementHandlerAgent_ctor(MovementHandlerAgentAngleGain* object);

// src: RTTI (allocates and constructs a MovementHandlerAgentAngleGain)
MovementHandlerAgentAngleGain* CreateMovementHandlerAgentAngleGain()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MovementHandlerAgentAngleGain* object = static_cast<MovementHandlerAgentAngleGain*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(MovementHandlerAgentAngleGain), 0, false));
    if (object) {
        MovementHandlerAgent_ctor(object);
        object->vtable = MovementHandlerAgentAngleGain_vftable_MovementAgent;
        object->vtableIMovementHandlerAgent = MovementHandlerAgentAngleGain_vftable_IMovementHandlerAgent;
        return object;
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_MovementHandlerAgentAngleGain_MovementAgent_Create

// @f4 0x142547a10  bssystem/bstcreatefactory.h:111
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_MovementHandlerAgentAngleGain_MovementAgent_Destroy(void*, MovementAgent* product)
{
    delete product;
}
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142b3dec0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_MovementHandlerAgentAngleGain {
extern float DEG_1_MovementHandlerAgentAngleGain;
extern float real_41700000;
extern float DEG_15_MovementHandlerAgentAngleGain;

void init_DEG_15_MovementHandlerAgentAngleGain()
{
	DEG_15_MovementHandlerAgentAngleGain = real_41700000 * DEG_1_MovementHandlerAgentAngleGain;
}
}   // namespace ns_init_DEG_15_MovementHandlerAgentAngleGain

// @f4 0x142b3dee0  bscore/bscoremath.h:56
namespace ns_init_DEG_180_MovementHandlerAgentAngleGain {
extern float DEG_1_MovementHandlerAgentAngleGain;
extern float real_43340000;
extern float DEG_180_MovementHandlerAgentAngleGain;

void init_DEG_180_MovementHandlerAgentAngleGain()
{
	DEG_180_MovementHandlerAgentAngleGain = real_43340000 * DEG_1_MovementHandlerAgentAngleGain;
}
}   // namespace ns_init_DEG_180_MovementHandlerAgentAngleGain

// @f4 0x142b3df00  bscore/bscoremath.h:44
namespace ns_init_DEG_1_MovementHandlerAgentAngleGain {
extern float DEG_TO_RAD_MovementHandlerAgentAngleGain;
extern float DEG_1_MovementHandlerAgentAngleGain;

void init_DEG_1_MovementHandlerAgentAngleGain()
{
    DEG_1_MovementHandlerAgentAngleGain = DEG_TO_RAD_MovementHandlerAgentAngleGain;
}
}   // namespace ns_init_DEG_1_MovementHandlerAgentAngleGain

// @f4 0x142b3df20  bscore/bscoremath.h:58
extern float DEG_1_MovementHandlerAgentAngleGain;
extern float real_43b40000;
extern float DEG_360_MovementHandlerAgentAngleGain;

void init_DEG_360_MovementHandlerAgentAngleGain()
{
	DEG_360_MovementHandlerAgentAngleGain = real_43b40000 * DEG_1_MovementHandlerAgentAngleGain;
}

// @f4 0x142b3df40  bscore/bscoremath.h:52
namespace ns_init_DEG_90_MovementHandlerAgentAngleGain {
extern float DEG_1_MovementHandlerAgentAngleGain;
extern float real_42b40000;
extern float DEG_90_MovementHandlerAgentAngleGain;

void init_DEG_90_MovementHandlerAgentAngleGain()
{
	DEG_90_MovementHandlerAgentAngleGain = real_42b40000 * DEG_1_MovementHandlerAgentAngleGain;
}
}   // namespace ns_init_DEG_90_MovementHandlerAgentAngleGain

// @f4 0x142b3df60  bspathfinding/MovementHandlerAgentAngleGain.cpp:21
namespace ns_init_autoRegisterMovementHandlerAgentAngleGain {
extern "C" char typeString_MovementHandlerAgentAngleGain;
extern "C" unsigned int S4_MovementHandlerAgentAngleGain;
extern "C" void* autoRegisterMovementHandlerAgentAngleGain;
extern "C" char AutoRegisterFactory_vftable_MovementHandlerAgentAngleGain;
extern "C" char AutoRegisterMovementAgentCreator_MovementHandlerAgentAngleGain_vftable;
extern "C" char str_Angle_Gain;
extern "C" char atexit_MovementHandlerAgentAngleGain_QClassAgentType_typeString;
extern "C" char atexit_autoRegisterMovementHandlerAgentAngleGain;
extern "C" void BSFixedString_ctor_char(void* str, const char* text);
extern "C" void atexit_atonexit(void (*fn)());
extern "C" void* BSTSingletonImplicit_QInstance_MovementAgent();
extern "C" void BSCRC32_GenerateCRC_uint64(unsigned int* crc, unsigned __int64 value, int mode);
extern "C" bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive(void* table, void* entries, unsigned int crc, const void* key, void** value, void* functor);
extern "C" void BSTScatterTableBase_Rehash_MovementAgent(void* table);
extern "C" void MovementAgent_RegisterSaveType(unsigned char flags, const void* name);

void init_autoRegisterMovementHandlerAgentAngleGain()
{
	unsigned int guard = S4_MovementHandlerAgentAngleGain;
	if ((guard & 1) == 0)
	{
		S4_MovementHandlerAgentAngleGain = guard | 1;
		BSFixedString_ctor_char(&typeString_MovementHandlerAgentAngleGain, &str_Angle_Gain);
		atexit_atonexit((void (*)())&atexit_MovementHandlerAgentAngleGain_QClassAgentType_typeString);
	}

	void* factory = &AutoRegisterFactory_vftable_MovementHandlerAgentAngleGain;
	autoRegisterMovementHandlerAgentAngleGain = factory;
	{
		void* factoryObj = &autoRegisterMovementHandlerAgentAngleGain;
		void* table;
		{
			void* mgr = BSTSingletonImplicit_QInstance_MovementAgent();
			table = (char*)mgr + 8;
		}
		unsigned int crc;
		BSCRC32_GenerateCRC_uint64(&crc, *(unsigned __int64*)&typeString_MovementHandlerAgentAngleGain, 0);
		unsigned int crcVal = crc;
		char functor;
		void** valueSlot = &factoryObj;
		while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive(table, *(void**)((char*)table + 0x618), crcVal, &typeString_MovementHandlerAgentAngleGain, valueSlot, &functor))
			BSTScatterTableBase_Rehash_MovementAgent(table);
	}

	void* vt2 = &AutoRegisterMovementAgentCreator_MovementHandlerAgentAngleGain_vftable;
	autoRegisterMovementHandlerAgentAngleGain = vt2;
	MovementAgent_RegisterSaveType(3, &typeString_MovementHandlerAgentAngleGain);
	atexit_atonexit((void (*)())&atexit_autoRegisterMovementHandlerAgentAngleGain);
}
}   // namespace ns_init_autoRegisterMovementHandlerAgentAngleGain

// @f4 0x142b3e160  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentAngleGain {
extern float DEG_15_MovementHandlerAgentAngleGain;
extern float fMaxAngleToConsiderForwardC_MovementHandlerAgentAngleGain;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentAngleGain()
{
    fMaxAngleToConsiderForwardC_MovementHandlerAgentAngleGain = DEG_15_MovementHandlerAgentAngleGain;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentAngleGain

// @f4 0x142b3e180  bspathfinding/MovementDefines.h:205
extern float DEG_1_MovementHandlerAgentAngleGain;
extern float fSmallAngleS_MovementHandlerAgentAngleGain;

void init_Movement_Constants_fSmallAngleS_MovementHandlerAgentAngleGain()
{
    fSmallAngleS_MovementHandlerAgentAngleGain = DEG_1_MovementHandlerAgentAngleGain;
}

// @f4 0x142b3e1a0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentAngleGain {
extern float DEG_1_MovementHandlerAgentAngleGain;
extern float fSmallAngleSpeedS_MovementHandlerAgentAngleGain;

void init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentAngleGain()
{
    fSmallAngleSpeedS_MovementHandlerAgentAngleGain = DEG_1_MovementHandlerAgentAngleGain;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentAngleGain

// @f4 0x142c03940
namespace ns_atexit_autoRegisterMovementHandlerAgentAngleGain {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementHandlerAgentAngleGain;

void atexit_autoRegisterMovementHandlerAgentAngleGain()
{
    autoRegisterMovementHandlerAgentAngleGain = &IBSTCreator_MovementAgent_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementHandlerAgentAngleGain

// @f4 0x142c039d0
namespace ns_atexit_MovementHandlerAgentAngleGain_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementHandlerAgentAngleGain;
void BSFixedString_dtor(void *object);

void atexit_MovementHandlerAgentAngleGain_QClassAgentType_typeString() { BSFixedString_dtor(&typeString_MovementHandlerAgentAngleGain); }
}   // namespace ns_atexit_MovementHandlerAgentAngleGain_QClassAgentType_typeString
