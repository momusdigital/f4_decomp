// Functions of shared/pathfinding/searches/PathingRequestFlyTakeOff in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "shared/PolymorphicObject.h"
#include "shared/VtableObject.h"
#include "shared/BSPathingRequest.h"
#include "enums/BSCRC32.h"

// @f4 0x1407960a0  shared/pathfinding/searches/PathingRequestFlyTakeOff.cpp:23
namespace ns_PathingRequestFlyTakeOff_ctor {
extern char PathingRequestFlyTakeOff_vftable;

void PathingRequestFly_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* PathingRequestFlyTakeOff_ctor(VtableObject* object)
{
    PathingRequestFly_ctor(object);
    object->vtable = &PathingRequestFlyTakeOff_vftable;
    return object;
}
}   // namespace ns_PathingRequestFlyTakeOff_ctor

// @f4 0x1407960d0  shared/pathfinding/searches/PathingRequestFlyTakeOff.cpp:29
namespace ns_PathingRequestFlyTakeOff_ctor_2 {
extern char PathingRequestFlyTakeOff_vftable;

void PathingRequestFly_ctor_2(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* PathingRequestFlyTakeOff_ctor_2(VtableObject* object)
{
    PathingRequestFly_ctor_2(object);
    object->vtable = &PathingRequestFlyTakeOff_vftable;
    return object;
}
}   // namespace ns_PathingRequestFlyTakeOff_ctor_2

// @f4 0x140796100  shared/pathfinding/searches/PathingRequestFlyTakeOff.cpp:34
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apOut);
};

void* PathingRequestFlyTakeOff_operator_assign(void* apOut, Virtual3* apObject)
{
	apObject->F2(apOut);
	return apOut;
}

// @f4 0x140796130  shared/pathfinding/searches/PathingRequestFlyTakeOff.cpp:42
void PathingRequestFly_CopyTo();

void PathingRequestFlyTakeOff_CopyTo(void)
{
    PathingRequestFly_CopyTo();
    return;
}

// @f4 0x140796140  shared/pathfinding/searches/PathingRequestFlyTakeOff.cpp:49
extern int icrc_PathingRequestFlyTakeOff;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingRequestFlyTakeOff_GetType()
{
    if (icrc_PathingRequestFlyTakeOff == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestFlyTakeOff, "PathingRequestFlyTakeOff", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_PathingRequestFlyTakeOff;
}

// @f4 0x140796180  shared/pathfinding/searches/PathingRequestFlyTakeOff.cpp:55
namespace ns_PathingRequestFlyTakeOff_GetClassType {
extern int icrc_PathingRequestFlyTakeOff;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingRequestFlyTakeOff_GetClassType()
{
    if (icrc_PathingRequestFlyTakeOff == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestFlyTakeOff, "PathingRequestFlyTakeOff", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_PathingRequestFlyTakeOff;
}
}   // namespace ns_PathingRequestFlyTakeOff_GetClassType

// @f4 0x1407961c0  shared/pathfinding/searches/PathingRequestFlyTakeOff.cpp:65
void PathingRequestFly_Write();

void PathingRequestFlyTakeOff_Write(void)
{
    PathingRequestFly_Write();
    return;
}

// @f4 0x1407961d0  shared/pathfinding/searches/PathingRequestFlyTakeOff.cpp:72
void PathingRequestFly_Read();

void PathingRequestFlyTakeOff_Read(void)
{
    PathingRequestFly_Read();
    return;
}

// @f4 0x1407961e0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_PathingRequestFlyTakeOff {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestFlyTakeOff;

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
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyTakeOff, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<PathingRequestFlyTakeOff, BSPathingRequest > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingRequest>* creator = this;
        BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<PathingRequestFlyTakeOff, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyTakeOff, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<PathingRequestFlyTakeOff, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyTakeOff, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_PathingRequestFlyTakeOff

// @f4 0x140796230  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_PathingRequestFlyTakeOff {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestFlyTakeOff;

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
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyTakeOff, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_PathingRequestFlyTakeOff

// @f4 0x140796280  bspathfinding/bstpathingfactory.h:127
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlyTakeOff {
struct PathRequestCreator
{
    const void* const* dispatch;
};

struct FactoryEntry
{
    uint32_t typeId;
    PathRequestCreator* creator;
    FactoryEntry* next;
};

struct FactoryTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    FactoryEntry* endOfChain;
    FactoryEntry inlineEntries[64];
    FactoryEntry* entries;
};

struct FactoryManager
{
    uint64_t field00;
    FactoryTable table;
};

struct InsertionPolicy {};

extern const void* const AutoRegisterFactory_vftable_PathingRequestFlyTakeOff[];
extern const void* const AutoRegisterSmartPtrDerivedPathingType_vftable_PathingRequestFlyTakeOff[];

FactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t typeId, uint32_t seed);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest(FactoryTable* table, FactoryEntry* entries, uint32_t hash,
                   const uint32_t* typeId, PathRequestCreator* const* creator,
                   const InsertionPolicy* policy);
void BSTScatterTableBase_Rehash_BSPathingRequest_64(FactoryTable* table);

PathRequestCreator* AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlyTakeOff(PathRequestCreator* factory, uint32_t aiIdentifier)
{
    factory->dispatch = AutoRegisterFactory_vftable_PathingRequestFlyTakeOff;
    PathRequestCreator* creator = factory;
    const uint32_t requestedType = aiIdentifier;
    FactoryTable& table = BSTSingletonImplicit_QInstance_BSPathingRequest()->table;

    uint32_t computedHash;
    BSCRC32_GenerateCRC_2(&computedHash, requestedType, 0);
    const uint32_t hash = computedHash;
    InsertionPolicy policy;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(&table, table.entries, hash, &aiIdentifier, &creator, &policy))
        BSTScatterTableBase_Rehash_BSPathingRequest_64(&table);

    factory->dispatch = AutoRegisterSmartPtrDerivedPathingType_vftable_PathingRequestFlyTakeOff;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlyTakeOff

// @f4 0x1407963a0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestFlyTakeOff {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_PathingRequestFlyTakeOff(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_BSPathingRequest_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestFlyTakeOff

// @f4 0x1407963f0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestFlyTakeOff {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_PathingRequestFlyTakeOff(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_BSPathingRequest_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestFlyTakeOff

// @f4 0x140796440
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestFlyTakeOff {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestFlyTakeOff(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_BSPathingRequest_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestFlyTakeOff

// @f4 0x140796490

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
//   BSTDerivedCreator<PathingRequestFlyTakeOff, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestFlyTakeOff_BSPathingRequest_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* object, uint32_t flags)
{
    object->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x1407964e0
namespace ns_PathingRequestFlyTakeOff_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PathingRequest_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PathingRequestFlyTakeOff_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    PathingRequest_dtor(apArg1, apArg2);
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
}   // namespace ns_PathingRequestFlyTakeOff_scalar_deleting_dtor

// @f4 0x140796540  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_PathingRequestFlyTakeOff_BSPathingRequest_Create {
struct BSPathingRequest;

struct BSPathingRequest
{
	void** pVtable;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* PathingRequestFlyTakeOff_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void PathingRequestFly_ctor(BSPathingRequest*);

BSPathingRequest* BSTDerivedCreator_PathingRequestFlyTakeOff_BSPathingRequest_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	BSPathingRequest* r1 = static_cast<BSPathingRequest*>(MemoryManager_Instance_cbuffer.Allocate(0x160, 0, false));
	if (r1)
	{
	PathingRequestFly_ctor(r1);
	r1->pVtable = PathingRequestFlyTakeOff_vftable;
	return r1;
	}
	return r1;
}
}   // namespace ns_BSTDerivedCreator_PathingRequestFlyTakeOff_BSPathingRequest_Create

// @f4 0x1407965b0  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_PathingRequestFlyTakeOff_BSPathingRequest_Destroy(void*, BSPathingRequest* product)
{
    delete product;
}
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x142a66410  shared/pathfinding/searches/PathingRequestFlyTakeOff.cpp:18
extern int icrc_PathingRequestFlyTakeOff;
extern unsigned char autoRegisterPathingRequestFlyTakeOff[];
void AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlyTakeOff(void*, int);
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterPathingRequestFlyTakeOff();

void init_autoRegisterPathingRequestFlyTakeOff()
{
    if (icrc_PathingRequestFlyTakeOff == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestFlyTakeOff, "PathingRequestFlyTakeOff", BSCRC32::FORCE_CASE_NONE, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlyTakeOff(autoRegisterPathingRequestFlyTakeOff, icrc_PathingRequestFlyTakeOff);
    atexit_atonexit(atexit_autoRegisterPathingRequestFlyTakeOff);
}

// @f4 0x142bbe580
namespace ns_atexit_autoRegisterPathingRequestFlyTakeOff {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSPathingRequest_vftable;
extern void* autoRegisterPathingRequestFlyTakeOff;

void atexit_autoRegisterPathingRequestFlyTakeOff()
{
    autoRegisterPathingRequestFlyTakeOff = &IBSTCreator_BSPathingRequest_vftable;
}
}   // namespace ns_atexit_autoRegisterPathingRequestFlyTakeOff
