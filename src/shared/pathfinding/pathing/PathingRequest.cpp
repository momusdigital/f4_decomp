// Functions of shared/pathfinding/pathing/PathingRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include <windows.h>
#include <cstdint>
#include "shared/DispatchObject.h"
#include "shared/Factory.h"
#include "shared/PolymorphicObject.h"
#include "shared/VtableObject.h"
#include "shared/BSPathingRequest.h"
#include "shared/BSTDerivedCreator.h"
#include "enums/BSCRC32.h"

// @f4 0x14077b570  shared/pathfinding/pathing/PathingRequest.cpp:27
namespace ns_PathingRequest_ctor {
extern char PathingRequest_vftable;

void BSPathingRequest_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* PathingRequest_ctor(VtableObject* object)
{
    BSPathingRequest_ctor(object);
    object->vtable = &PathingRequest_vftable;
    return object;
}
}   // namespace ns_PathingRequest_ctor

// @f4 0x14077b5a0  shared/pathfinding/pathing/PathingRequest.cpp:33
namespace ns_PathingRequest_dtor {
extern const char PathingRequest_vftable[];
void BSPathingRequest_dtor(DispatchObject* self);

void PathingRequest_dtor(DispatchObject* self)
{
    self->dispatch = PathingRequest_vftable;
    BSPathingRequest_dtor(self);
}
}   // namespace ns_PathingRequest_dtor

// @f4 0x14077b5c0  shared/pathfinding/pathing/PathingRequest.cpp:39
namespace ns_PathingRequest_ctor_2 {
class PathingRequest;
extern "C" void BSPathingRequest_ctor(void* self);
extern "C" void BSPathingRequest_CopyTo(void* self, void* arg);
extern "C" void* PathingRequest_vftable;

extern "C" void* PathingRequest_ctor_2(PathingRequest* self, void* aRequest)
{
    BSPathingRequest_ctor(self);
    *(void**)self = &PathingRequest_vftable;
    BSPathingRequest_CopyTo(aRequest, self);
    return self;
}
}   // namespace ns_PathingRequest_ctor_2

// @f4 0x14077b600  shared/pathfinding/pathing/PathingRequest.cpp:47
namespace ns_PathingRequest_GetType {
extern int icrc_PathingRequest;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingRequest_GetType()
{
    if (icrc_PathingRequest == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequest, "PathingRequest", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_PathingRequest;
}
}   // namespace ns_PathingRequest_GetType

// @f4 0x14077b640  shared/pathfinding/pathing/PathingRequest.cpp:54
namespace ns_PathingRequest_GetClassType {
extern int icrc_PathingRequest;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingRequest_GetClassType()
{
    if (icrc_PathingRequest == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequest, "PathingRequest", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_PathingRequest;
}
}   // namespace ns_PathingRequest_GetClassType

// @f4 0x14077b680  shared/pathfinding/pathing/PathingRequest.cpp:65
void BSPathingRequest_Write();

void PathingRequest_Write(void)
{
    BSPathingRequest_Write();
    return;
}

// @f4 0x14077b690  shared/pathfinding/pathing/PathingRequest.cpp:73
void BSPathingRequest_Read();

void PathingRequest_Read(void)
{
    BSPathingRequest_Read();
    return;
}

// @f4 0x14077b6a0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_PathingRequest {
class PathingRequest;


// Registry that maps keys to the factories creating pathing requests.
template <class Product, int Buckets>
class BSTSmartPointerPathingFactoryManager
{
public:
    // Hash map from key to factory.
    class FactoryMap
    {
    public:
        void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(const uint32_t& key, void* const& factory);
    };

    static BSTSmartPointerPathingFactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();

    void* vtable;
    FactoryMap factories;
};

// Factory that registers itself with the manager under its key when constructed.
template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const uint32_t& key)
    {
        Manager::BSTSingletonImplicit_QInstance_BSPathingRequest()->factories.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, this);
    }
};

template <class Product, class Manager>
class AutoRegisterCreator
    : public AutoRegisterFactory<BSTDerivedCreator<Product, BSPathingRequest>, Manager>
{
public:
    virtual ~AutoRegisterCreator() {}

    AutoRegisterCreator(const uint32_t& key)
        : AutoRegisterFactory<BSTDerivedCreator<Product, BSPathingRequest>, Manager>(key)
    {
    }

    AutoRegisterCreator* AutoRegisterCreator_ctor_PathingRequest(const uint32_t& key);
};

typedef AutoRegisterCreator<PathingRequest, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64> >
    PathingRequestCreator;

// Constructs the creator for pathing requests and registers it under key.
template <>
PathingRequestCreator* PathingRequestCreator::AutoRegisterCreator_ctor_PathingRequest(const uint32_t& arIdentifier)
{
    this->AutoRegisterCreator::AutoRegisterCreator(arIdentifier);
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_PathingRequest

// @f4 0x14077b6f0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_PathingRequest {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequest;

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
AutoRegisterFactory<BSTDerivedCreator<PathingRequest, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_PathingRequest

// @f4 0x14077b740  bspathfinding/bstpathingfactory.h:127
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequest {
extern const uint8_t AutoRegisterFactory_vftable_PathingRequest;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_PathingRequest;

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
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequest(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_PathingRequest;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_BSPathingRequest()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_BSPathingRequest_64(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_PathingRequest;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequest

// @f4 0x14077b850
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequest {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_PathingRequest(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequest

// @f4 0x14077b8a0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequest {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeCreator(void* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, creator, false);
}


template<class Request>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual Request* Create() = 0;

    IBSTCreator* AutoRegisterFactory_scalar_deleting_dtor_PathingRequest(uint32_t flags);
};

template<>
IBSTCreator<BSPathingRequest>* IBSTCreator<BSPathingRequest>::AutoRegisterFactory_scalar_deleting_dtor_PathingRequest(uint32_t flags)
{
    this->IBSTCreator::~IBSTCreator();
    if (flags & 1)
        FreeCreator(this);
    return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequest

// @f4 0x14077b8f0
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequest {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequest(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequest

// @f4 0x14077b940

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
//   BSTDerivedCreator<PathingRequest, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequest_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}

// @f4 0x14077b990
namespace ns_PathingRequest_scalar_deleting_dtor {
struct PathingRequest
{
    const void* const* vtable;
};

struct MemoryManager;
extern const void* const PathingRequest_vftable[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSPathingRequest_dtor(PathingRequest* request);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

PathingRequest* PathingRequest_scalar_deleting_dtor(PathingRequest* request, uint32_t deletionFlags)
{
    request->vtable = PathingRequest_vftable;
    BSPathingRequest_dtor(request);
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, request, false);
    }
    return request;
}
}   // namespace ns_PathingRequest_scalar_deleting_dtor

// @f4 0x14077b9f0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_PathingRequest_BSPathingRequest_Create {
struct BSPathingRequest;

struct BSPathingRequest
{
	void** pVtable;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* PathingRequest_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void BSPathingRequest_ctor(BSPathingRequest*);

BSPathingRequest* BSTDerivedCreator_PathingRequest_BSPathingRequest_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	BSPathingRequest* r1 = static_cast<BSPathingRequest*>(MemoryManager_Instance_cbuffer.Allocate(0x140, 0, false));
	if (r1)
	{
	BSPathingRequest_ctor(r1);
	r1->pVtable = PathingRequest_vftable;
	return r1;
	}
	return r1;
}
}   // namespace ns_BSTDerivedCreator_PathingRequest_BSPathingRequest_Create

// @f4 0x14077ba60  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_PathingRequest_BSPathingRequest_Destroy(void*, BSPathingRequest* product)
{
    delete product;
}
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x142a65a80  shared/pathfinding/pathing/PathingRequest.cpp:21
namespace ns_init_autoRegisterPathingRequest {
struct PathingTypeRegistration;

extern uint32_t icrc_PathingRequest;
extern PathingTypeRegistration autoRegisterPathingRequest;
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* name, uint32_t length, uint32_t seed);
void AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequest(PathingTypeRegistration* registration, uint32_t typeHash);
void atexit_autoRegisterPathingRequest();
int atexit_atonexit(void (*cleanup)());

void init_autoRegisterPathingRequest()
{
    if (icrc_PathingRequest == 0)
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequest, "PathingRequest", BSCRC32::FORCE_CASE_NONE, 0);

    AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequest(&autoRegisterPathingRequest, icrc_PathingRequest);
    atexit_atonexit(atexit_autoRegisterPathingRequest);
}
}   // namespace ns_init_autoRegisterPathingRequest

// @f4 0x142bbe230
namespace ns_atexit_autoRegisterPathingRequest {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSPathingRequest_vftable;
extern void* autoRegisterPathingRequest;

void atexit_autoRegisterPathingRequest()
{
    autoRegisterPathingRequest = &IBSTCreator_BSPathingRequest_vftable;
}
}   // namespace ns_atexit_autoRegisterPathingRequest
