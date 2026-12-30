// Functions of bspathfinding/MovementMessageWarpToLocation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "BSTArray.h"
#include <cstdint>
#include "shared/Factory.h"
#include "shared/MovementMessage.h"
#include "BSPathingLocation.h"
#include "enums/BSCRC32.h"

// @f4 0x142535720  bspathfinding/MovementMessageWarpToLocation.cpp:32
namespace ns_MovementMessageWarpToLocation_ctor {
// src: PC_PDB_2019 0x142535720

// Stand-in for the base class (not in include/).
class MovementMessage {
public:
    MovementMessage() { m_field08 = 0; }

    int m_field08;
    int m_pad0C;
};

// Location is a BSPathingLocation member at +0x10 (its constructor is BSPathingLocation_ctor).
void BSPathingLocation_ctor(void *self);

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

class MovementMessageWarpToLocation : public MovementMessage {
public:
    MovementMessageWarpToLocation();
    virtual void Unk0() {}

    unsigned char Location[0x30];
    float EulerAngles[3];
};

MovementMessageWarpToLocation::MovementMessageWarpToLocation()
{
    BSPathingLocation_ctor(Location);
    EulerAngles[0] = NiPoint3_ZERO;
    EulerAngles[1] = NiPoint3_ZERO_y;
    EulerAngles[2] = NiPoint3_ZERO_z;
}
}   // namespace ns_MovementMessageWarpToLocation_ctor

// @f4 0x142535780  bspathfinding/MovementMessageWarpToLocation.cpp:43
namespace ns_MovementMessageWarpToLocation_ctor_BSPathingLocation {
struct Header
{
    Header() throw() : unk08(0) {}
    uint32_t unk08;
    uint32_t pad0c;
};

class BSPathingLocation
{
public:
    BSPathingLocation() throw();
    char pad[0x30];
};

struct Vec3 { float x, y, z; };

// src: RTTI (class name)
class MovementMessageWarpToLocation : public Header
{
public:
    MovementMessageWarpToLocation(void* unused, const Vec3* pos) throw();
    virtual void v0();

    BSPathingLocation member;    // 0x10
    float x;                        // 0x40
    float y;
    float z;
};

MovementMessageWarpToLocation::MovementMessageWarpToLocation(void* arLocation, const Vec3* arEulerAngles) throw()
{
    x = arEulerAngles->x;
    y = arEulerAngles->y;
    z = arEulerAngles->z;
}
}   // namespace ns_MovementMessageWarpToLocation_ctor_BSPathingLocation

// @f4 0x1425357d0  bspathfinding/MovementMessageWarpToLocation.cpp:49
namespace ns_MovementMessageWarpToLocation_dtor {

struct MovementMessageWarpToLocation
{
	void** pVtable;
	char pad08[0x8];
	BSPathingLocation Location;
};
extern void* MovementMessageWarpToLocation_vftable[];
void BSPathingLocation_dtor(void* apThis);
void MovementMessage_dtor(MovementMessageWarpToLocation* apThis);

void MovementMessageWarpToLocation_dtor(MovementMessageWarpToLocation* apThis)
{
	apThis->pVtable = MovementMessageWarpToLocation_vftable;
	BSPathingLocation_dtor(&apThis->Location);
	MovementMessage_dtor(apThis);
}
}   // namespace ns_MovementMessageWarpToLocation_dtor

// @f4 0x142535800  bspathfinding/MovementMessageWarpToLocation.cpp:56
namespace ns_MovementMessageWarpToLocation_GetType {
extern uint32_t icrc_MovementMessageWarpToLocation;
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* typeId, const char* name, uint32_t flags, uint32_t version);

uint32_t MovementMessageWarpToLocation_GetType()
{
    uint32_t typeId = icrc_MovementMessageWarpToLocation;
    if (typeId == 0) {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_MovementMessageWarpToLocation, "MovementMessageWarpToLocation", BSCRC32::FORCE_CASE_NONE, 0);
        typeId = icrc_MovementMessageWarpToLocation;
    }
    return typeId;
}
}   // namespace ns_MovementMessageWarpToLocation_GetType

// @f4 0x142535840  bspathfinding/MovementMessageWarpToLocation.cpp:64
extern int icrc_MovementMessageWarpToLocation;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int MovementMessageWarpToLocation_GetClassType()
{
    if (icrc_MovementMessageWarpToLocation == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_MovementMessageWarpToLocation, "MovementMessageWarpToLocation", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_MovementMessageWarpToLocation;
}

// @f4 0x142535880  bspathfinding/MovementMessageWarpToLocation.cpp:75
uint64_t BSPathingLocation_Write(uint64_t);
class DispatchInterface_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_32 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_4a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};

uint64_t MovementMessageWarpToLocation_Write(uint64_t self, uint64_t arStream)
{
    BSPathingLocation_Write((self + 16));
    const float value3 = *reinterpret_cast<const float*>(self + 0x40);
    reinterpret_cast<DispatchInterface_24*>(arStream)->Invoke(value3);
    const float value6 = *reinterpret_cast<const float*>(self + 0x44);
    reinterpret_cast<DispatchInterface_32*>(arStream)->Invoke(value6);
    const float value9 = *reinterpret_cast<const float*>(self + 0x48);
    return reinterpret_cast<DispatchInterface_4a*>(arStream)->Invoke(value9);
}

// @f4 0x1425358e0  bspathfinding/MovementMessageWarpToLocation.cpp:84
uint64_t BSPathingLocation_Read(uint64_t);
class DispatchInterface_23 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_30 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_47 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t MovementMessageWarpToLocation_Read(uint64_t self, uint64_t arStream)
{
    BSPathingLocation_Read((self + 16));
    reinterpret_cast<DispatchInterface_23*>(arStream)->Invoke(self + 0x40);
    reinterpret_cast<DispatchInterface_30*>(arStream)->Invoke(self + 0x44);
    return reinterpret_cast<DispatchInterface_47*>(arStream)->Invoke(self + 0x48);
}

// @f4 0x142535940  bspathfinding/MovementMessageWarpToLocation.cpp:93
namespace ns_MovementMessageWarpToLocation_FixupNumericID {
class MovementMessageWarpToLocation;

void MovementMessageWarpToLocation_FixupNumericID(MovementMessageWarpToLocation*)
{
}
}   // namespace ns_MovementMessageWarpToLocation_FixupNumericID

// @f4 0x142535950  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementMessageWarpToLocation {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessageWarpToLocation;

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
class AutoRegisterFactory<BSTDerivedCreator<MovementMessageWarpToLocation, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > : public BSTDerivedCreator<MovementMessageWarpToLocation, MovementMessage > {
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
class AutoRegisterCreator<MovementMessageWarpToLocation, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementMessageWarpToLocation, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementMessageWarpToLocation, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementMessageWarpToLocation, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementMessageWarpToLocation

// @f4 0x1425359a0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementMessageWarpToLocation {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessageWarpToLocation;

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
AutoRegisterFactory<BSTDerivedCreator<MovementMessageWarpToLocation, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<MovementMessage>* creator = this;
    BSTSingletonImplicit_QInstance_MovementMessage()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementMessageWarpToLocation

// @f4 0x1425359f0  bspathfinding/bstpathingfactory.h:116
namespace ns_AutoRegisterPathing_ctor_MovementMessageWarpToLocation {
extern const uint8_t AutoRegisterFactory_vftable_MovementMessageWarpToLocation;
extern const uint8_t AutoRegisterPathing_vftable_MovementMessageWarpToLocation;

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
Factory* AutoRegisterPathing_ctor_MovementMessageWarpToLocation(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_MovementMessageWarpToLocation;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_MovementMessage()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_MovementMessage_MovementMessageActorCollision(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_MovementMessage(manager);
    }
    factory->vtable = &AutoRegisterPathing_vftable_MovementMessageWarpToLocation;
    return factory;
}
}   // namespace ns_AutoRegisterPathing_ctor_MovementMessageWarpToLocation

// @f4 0x142535b00
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementMessageWarpToLocation {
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

	void* AutoRegisterCreator_scalar_deleting_dtor_MovementMessageWarpToLocation(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterCreator_scalar_deleting_dtor_MovementMessageWarpToLocation(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementMessageWarpToLocation

// @f4 0x142535b50
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementMessageWarpToLocation {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementMessageWarpToLocation(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterFactory_scalar_deleting_dtor_MovementMessageWarpToLocation(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementMessageWarpToLocation

// @f4 0x142535ba0
namespace ns_AutoRegisterPathing_scalar_deleting_dtor_MovementMessageWarpToLocation {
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

	void* AutoRegisterPathing_scalar_deleting_dtor_MovementMessageWarpToLocation(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterPathing_scalar_deleting_dtor_MovementMessageWarpToLocation(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterPathing_scalar_deleting_dtor_MovementMessageWarpToLocation

// @f4 0x142535bf0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementMessageWarpToLocation {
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

	void* BSTDerivedCreator_scalar_deleting_dtor_MovementMessageWarpToLocation(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::BSTDerivedCreator_scalar_deleting_dtor_MovementMessageWarpToLocation(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementMessageWarpToLocation

// @f4 0x142535c40
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MovementMessageWarpToLocation_vftable[];
void BSPathingLocation_dtor(void* ptr);
void MovementMessage_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* MovementMessageWarpToLocation_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = MovementMessageWarpToLocation_vftable;
    BSPathingLocation_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    MovementMessage_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x142535cb0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_MovementMessageWarpToLocation_MovementMessage_Create {
struct MsgWarp {
    void* vtable;
    uint32_t a;
    uint8_t pad_c[4];
    uint8_t sub[0x30];
    float x;
    float y;
    float z;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern char MovementMessageWarpToLocation_vftable[];
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
void BSPathingLocation_ctor(void*);
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, size_t, int, bool);

void* BSTDerivedCreator_MovementMessageWarpToLocation_MovementMessage_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MsgWarp* obj = (MsgWarp*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x50, 0, false);
    if (obj)
    {
        obj->a = 0;
        ((void**)obj)[0] = MovementMessageWarpToLocation_vftable;
        BSPathingLocation_ctor(obj->sub);
        obj->x = NiPoint3_ZERO;
        obj->y = NiPoint3_ZERO_y;
        obj->z = NiPoint3_ZERO_z;
        return obj;
    }
    return obj;
}
}   // namespace ns_BSTDerivedCreator_MovementMessageWarpToLocation_MovementMessage_Create

// @f4 0x142535d40  bssystem/bstcreatefactory.h:111
#pragma push_macro("MovementMessage_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementMessage_DESTRUCTOR_DECLARED
#define MovementMessage_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_MovementMessageWarpToLocation_MovementMessage_Destroy(void*, MovementMessage* product)
{
    delete product;
}
#pragma pop_macro("MovementMessage_DESTRUCTOR_DECLARED")

// @f4 0x142b3c4b0  bspathfinding/MovementMessageWarpToLocation.cpp:24
extern int icrc_MovementMessageWarpToLocation;
extern unsigned char autoRegisterMovementMessageWarpToLocation[];
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void AutoRegisterPathing_ctor_MovementMessageWarpToLocation(void*, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterMovementMessageWarpToLocation();

void init_autoRegisterMovementMessageWarpToLocation()
{
    if (icrc_MovementMessageWarpToLocation == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_MovementMessageWarpToLocation, "MovementMessageWarpToLocation", BSCRC32::FORCE_CASE_NONE, 0);
    }
    AutoRegisterPathing_ctor_MovementMessageWarpToLocation(autoRegisterMovementMessageWarpToLocation, icrc_MovementMessageWarpToLocation);
    atexit_atonexit(atexit_autoRegisterMovementMessageWarpToLocation);
}

// @f4 0x142c03170
namespace ns_atexit_autoRegisterMovementMessageWarpToLocation {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementMessage_vftable;
extern void* autoRegisterMovementMessageWarpToLocation;

void atexit_autoRegisterMovementMessageWarpToLocation()
{
    autoRegisterMovementMessageWarpToLocation = &IBSTCreator_MovementMessage_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementMessageWarpToLocation
