// Functions of shared/pathfinding/searches/PathingRequestFlee in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <stddef.h>
#include "MemoryManager.h"
#include "shared/Factory.h"
#include "shared/FixedString.h"
#include "shared/PolymorphicObject.h"
#include "shared/BSPathingRequest.h"
#include "enums/BSCRC32.h"

// @f4 0x140791ee0  shared/pathfinding/searches/PathingRequestFlee.cpp:26
namespace ns_PathingRequestFlee_ctor {
struct PathingRequestFlee
{
	void** pVtable;
	char pad08[0x138];
	unsigned int fMinFleeDistance;
};
extern void* PathingRequestFlee_vftable[];
void PathingRequest_ctor(PathingRequestFlee* apThis);

PathingRequestFlee* PathingRequestFlee_ctor(PathingRequestFlee* apThis)
{
	PathingRequest_ctor(apThis);
	apThis->pVtable = PathingRequestFlee_vftable;
	apThis->fMinFleeDistance = 0x43000000;
	return apThis;
}
}   // namespace ns_PathingRequestFlee_ctor

// @f4 0x140791f20  shared/pathfinding/searches/PathingRequestFlee.cpp:34
namespace ns_PathingRequestFlee_ctor_2 {
struct PathingRequestFlee
{
	void** pVtable;
	char pad08[0x138];
	unsigned int fMinFleeDistance;
};

struct Source
{
	char pad00[0x140];
	unsigned int u140;
};

void PathingRequest_ctor_2(PathingRequestFlee* apThis, Source* apOther);
extern void* PathingRequestFlee_vftable[];

PathingRequestFlee* PathingRequestFlee_ctor_2(PathingRequestFlee* apThis, Source* aRequest)
{
	PathingRequest_ctor_2(apThis, aRequest);
	apThis->pVtable = PathingRequestFlee_vftable;
	apThis->fMinFleeDistance = aRequest->u140;
	return apThis;
}
}   // namespace ns_PathingRequestFlee_ctor_2

// @f4 0x140791f60  shared/pathfinding/searches/PathingRequestFlee.cpp:40
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apOut);
};

void* PathingRequestFlee_operator_assign(void* apOut, Virtual3* apObject)
{
	apObject->F2(apOut);
	return apOut;
}

// @f4 0x140791f90  shared/pathfinding/searches/PathingRequestFlee.cpp:50
namespace ns_PathingRequestFlee_CopyTo {
// Copies the request's members to another request of the same kind: as any pathing request, then the value at +0x140.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (PathingRequest)
class PathingRequest
{
public:
    virtual ~PathingRequest();
    void BSPathingRequest_CopyTo(PathingRequest& destination) const;   // the pathing request's own CopyMembers
};

// src: RTTI (PathingRequestFlee); the value is named by its offset
class PathingRequestFlee : public PathingRequest
{
public:
    void CopyTo(PathingRequestFlee& destination) const;

    unsigned char unknown008[0x138];
    float fMinFleeDistance;   // 140
};

void PathingRequestFlee::CopyTo(PathingRequestFlee& apDest) const
{
    PathingRequest::BSPathingRequest_CopyTo(apDest);
    apDest.fMinFleeDistance = fMinFleeDistance;
}
}   // namespace ns_PathingRequestFlee_CopyTo

// @f4 0x140791fd0  shared/pathfinding/searches/PathingRequestFlee.cpp:60
namespace ns_PathingRequestFlee_GetType {
extern int icrc_PathingRequestFlee;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingRequestFlee_GetType()
{
    if (icrc_PathingRequestFlee == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestFlee, "PathingRequestFlee", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_PathingRequestFlee;
}
}   // namespace ns_PathingRequestFlee_GetType

// @f4 0x140792010  shared/pathfinding/searches/PathingRequestFlee.cpp:67
namespace ns_PathingRequestFlee_GetClassType {
extern int icrc_PathingRequestFlee;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingRequestFlee_GetClassType()
{
    if (icrc_PathingRequestFlee == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestFlee, "PathingRequestFlee", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_PathingRequestFlee;
}
}   // namespace ns_PathingRequestFlee_GetClassType

// @f4 0x140792050  shared/pathfinding/searches/PathingRequestFlee.cpp:78
namespace ns_PathingRequestFlee_Write {
class BSPathingStreamWrite;
struct PathingRequestFlee;

class BSPathingStreamWrite
{

public:
	virtual void V0();
	virtual void V1(float);
};

struct PathingRequestFlee
{
	char pad00[0x140];
	float fMinFleeDistance;
};

void PathingRequest_Write();

void PathingRequestFlee_Write(const PathingRequestFlee* apThis, BSPathingStreamWrite& arStream)
{
	PathingRequest_Write();
	arStream.V1(apThis->fMinFleeDistance);
}
}   // namespace ns_PathingRequestFlee_Write

// @f4 0x140792090  shared/pathfinding/searches/PathingRequestFlee.cpp:90
namespace ns_PathingRequestFlee_Read {
class BSPathingStreamRead;
struct PathingRequestFlee;

class BSPathingStreamRead
{

public:
	virtual void V0();
	virtual void V1(void*);
};

struct Member140_Object
{
	char data[0x8];
};

struct PathingRequestFlee
{
	char pad00[0x140];
	Member140_Object k140;
};

void PathingRequest_Read();

void PathingRequestFlee_Read(PathingRequestFlee* apThis, BSPathingStreamRead& arStream)
{
	PathingRequest_Read();
	arStream.V1(&apThis->k140);
}
}   // namespace ns_PathingRequestFlee_Read

// @f4 0x1407920c0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_PathingRequestFlee {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_PathingRequestFlee[];
extern const void* const AutoRegisterCreator_vftable_PathingRequestFlee[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_PathingRequestFlee(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_PathingRequestFlee(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_PathingRequestFlee;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(BSTSingletonImplicit_QInstance_BSPathingRequest()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_PathingRequestFlee;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_PathingRequestFlee

// @f4 0x140792110  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_PathingRequestFlee {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestFlee;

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
AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlee, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_PathingRequestFlee

// @f4 0x140792160  bspathfinding/bstpathingfactory.h:127
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlee {
extern const uint8_t AutoRegisterFactory_vftable_PathingRequestFlee;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_PathingRequestFlee;

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance_BSPathingRequest();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_BSPathingRequest_64(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlee(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_PathingRequestFlee;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_BSPathingRequest()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_BSPathingRequest_64(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_PathingRequestFlee;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlee

// @f4 0x140792280
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestFlee {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_PathingRequestFlee(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestFlee

// @f4 0x1407922d0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestFlee {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_PathingRequestFlee(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestFlee

// @f4 0x140792320
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestFlee {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestFlee(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestFlee

// @f4 0x140792370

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
//   BSTDerivedCreator<PathingRequestFlee, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestFlee_BSPathingRequest_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* object, uint32_t flags)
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

// @f4 0x1407923c0
namespace ns_PathingRequestFlee_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PathingRequest_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PathingRequestFlee_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_PathingRequestFlee_scalar_deleting_dtor

// @f4 0x140792420  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_PathingRequestFlee_BSPathingRequest_Create {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x138];
	unsigned int u140;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* PathingRequestFlee_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void PathingRequest_ctor(Result1*);

Result1* BSTDerivedCreator_PathingRequestFlee_BSPathingRequest_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x148, 0, false));
	if (r1)
	{
	PathingRequest_ctor(r1);
	r1->u140 = 0x43000000;
	r1->pVtable = PathingRequestFlee_vftable;
	return r1;
	}
	return r1;
}
}   // namespace ns_BSTDerivedCreator_PathingRequestFlee_BSPathingRequest_Create

// @f4 0x140792490  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_PathingRequestFlee_BSPathingRequest_Destroy(void*, BSPathingRequest* product)
{
    delete product;
}
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x142a660e0  shared/pathfinding/searches/PathingRequestFlee.cpp:19
extern int icrc_PathingRequestFlee;
extern unsigned char autoRegisterPathingRequestFlee[];
void AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlee(void*, int);
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterPathingRequestFlee();

void init_autoRegisterPathingRequestFlee()
{
    if (icrc_PathingRequestFlee == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestFlee, "PathingRequestFlee", BSCRC32::FORCE_CASE_NONE, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlee(autoRegisterPathingRequestFlee, icrc_PathingRequestFlee);
    atexit_atonexit(atexit_autoRegisterPathingRequestFlee);
}

// @f4 0x142bbe3a0
namespace ns_atexit_autoRegisterPathingRequestFlee {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSPathingRequest_vftable;
extern void* autoRegisterPathingRequestFlee;

void atexit_autoRegisterPathingRequestFlee()
{
    autoRegisterPathingRequestFlee = &IBSTCreator_BSPathingRequest_vftable;
}
}   // namespace ns_atexit_autoRegisterPathingRequestFlee
