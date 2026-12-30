// Functions of shared/pathfinding/searches/PathingRequestRotate in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "shared/Factory.h"
#include "shared/PolymorphicObject.h"
#include "shared/VtableObject.h"
#include "shared/BSPathingRequest.h"
#include "enums/BSCRC32.h"

// @f4 0x140798090  shared/pathfinding/searches/PathingRequestRotate.cpp:24
namespace ns_PathingRequestRotate_ctor {
// Constructs the base request.  src: reasoned name
extern "C" void* PathingRequest_ctor(void* aSelf);

// The PathingRequestRotate virtual table.  src: symbol map
extern "C" char PathingRequestRotate_vftable[];

// The object being constructed.  src: reasoned name
struct PathingRequestRotate
{
    void* m_pVtbl;              // 0x00
    char pad008[0xd0];
    unsigned int ActorAttributes_uiData;    // 0xD8
};

// Constructs the rotate pathing request.  src: reasoned name
PathingRequestRotate* PathingRequestRotate_ctor(PathingRequestRotate* self)
{
    PathingRequest_ctor(self);
    void** pVtbl = &self->m_pVtbl;
    *pVtbl = PathingRequestRotate_vftable;
    self->ActorAttributes_uiData |= 0x200;
    return self;
}
}   // namespace ns_PathingRequestRotate_ctor

// @f4 0x1407980d0  shared/pathfinding/searches/PathingRequestRotate.cpp:39
namespace ns_PathingRequestRotate_ctor_BSPathingFaceTarget {
class PathingRequestRotate;
extern "C" void PathingRequest_ctor(void* self, void* arg);
extern "C" void BSPathingGoal_SetFaceTarget(void* self, void* arg);
extern "C" void* PathingRequestRotate_vftable;

extern "C" void* PathingRequestRotate_ctor_BSPathingFaceTarget(PathingRequestRotate* self, void* arFaceTarget)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    PathingRequest_ctor(self, arFaceTarget);
    *reinterpret_cast<void**>(p) = &PathingRequestRotate_vftable;
    BSPathingGoal_SetFaceTarget(p + 0x48, arFaceTarget);
    return self;
}
}   // namespace ns_PathingRequestRotate_ctor_BSPathingFaceTarget

// @f4 0x140798110  shared/pathfinding/searches/PathingRequestRotate.cpp:31
namespace ns_PathingRequestRotate_ctor_2 {
extern char PathingRequestRotate_vftable;

void PathingRequest_ctor_2(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* PathingRequestRotate_ctor_2(VtableObject* object)
{
    PathingRequest_ctor_2(object);
    object->vtable = &PathingRequestRotate_vftable;
    return object;
}
}   // namespace ns_PathingRequestRotate_ctor_2

// @f4 0x140798140  shared/pathfinding/searches/PathingRequestRotate.cpp:46
namespace ns_PathingRequestRotate_GetType {
extern int icrc_PathingRequestRotate;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingRequestRotate_GetType()
{
    if (icrc_PathingRequestRotate == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestRotate, "PathingRequestRotate", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_PathingRequestRotate;
}
}   // namespace ns_PathingRequestRotate_GetType

// @f4 0x140798180  shared/pathfinding/searches/PathingRequestRotate.cpp:53
extern int icrc_PathingRequestRotate;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingRequestRotate_GetClassType()
{
    if (icrc_PathingRequestRotate == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestRotate, "PathingRequestRotate", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_PathingRequestRotate;
}

// @f4 0x1407981c0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_PathingRequestRotate {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestRotate;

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
class AutoRegisterFactory<BSTDerivedCreator<PathingRequestRotate, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<PathingRequestRotate, BSPathingRequest > {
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
class AutoRegisterCreator<PathingRequestRotate, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<PathingRequestRotate, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<PathingRequestRotate, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<PathingRequestRotate, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_PathingRequestRotate

// @f4 0x140798210  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_PathingRequestRotate {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestRotate;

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
AutoRegisterFactory<BSTDerivedCreator<PathingRequestRotate, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_PathingRequestRotate

// @f4 0x140798260  bspathfinding/bstpathingfactory.h:127
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestRotate {
extern const uint8_t AutoRegisterFactory_vftable_PathingRequestRotate;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_PathingRequestRotate;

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
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestRotate(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_PathingRequestRotate;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_BSPathingRequest()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_BSPathingRequest_64(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_PathingRequestRotate;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestRotate

// @f4 0x140798380
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestRotate {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_PathingRequestRotate(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestRotate

// @f4 0x1407983d0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestRotate {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_PathingRequestRotate(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestRotate

// @f4 0x140798420
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestRotate {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestRotate(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestRotate

// @f4 0x140798470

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
//   BSTDerivedCreator<PathingRequestRotate, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestRotate_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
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

// @f4 0x1407984c0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PathingRequest_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PathingRequestRotate_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x140798520  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_PathingRequestRotate_BSPathingRequest_Create {
// src: PC_PDB_2019 0x140798520 (declaration types; members are read and written at byte offsets)

extern uint8_t PathingRequestRotate_vftable[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
uint8_t* MemoryManager_Allocate(uint8_t*, uint64_t, uint32_t, bool);
void PathingRequest_ctor(uint8_t*);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

uint8_t* BSTDerivedCreator_PathingRequestRotate_BSPathingRequest_Create(uint8_t* self)
{
    uint8_t* allocate;
    if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
    }
    allocate = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, (uint64_t)0x140, 0, false);
    if (((uint64_t)allocate != (uint64_t)0)) {
        PathingRequest_ctor(allocate);
        *(uint64_t*)(allocate) = (uint64_t)PathingRequestRotate_vftable;
        *(uint32_t*)(allocate + 0xd8) = (((uint32_t*)(allocate + 0xd8))[0] | 0x200);
        return allocate;
    } else {
        return 0;
    }
}
}   // namespace ns_BSTDerivedCreator_PathingRequestRotate_BSPathingRequest_Create

// @f4 0x140798590  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_PathingRequestRotate_BSPathingRequest_Destroy(void*, BSPathingRequest* product)
{
    delete product;
}
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x1407985b0  bspathfinding/BSPathingActorAttributes.h:186
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt18Mask200(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[6] |= 0x200;
    } else {
        fields[6] &= ~0x200;
    }
}

// @f4 0x1407985d0  bspathfinding/BSPathingRequest.h:319
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAtD8Mask200(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[54] |= 0x200;
    } else {
        fields[54] &= ~0x200;
    }
}

// @f4 0x142a66550  shared/pathfinding/searches/PathingRequestRotate.cpp:18
namespace ns_init_autoRegisterPathingRequestRotate {
extern int icrc_PathingRequestRotate;
extern unsigned char autoRegisterPathingRequestRotate[];
void AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestRotate(void*, int);
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterPathingRequestRotate();

void init_autoRegisterPathingRequestRotate()
{
    if (icrc_PathingRequestRotate == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestRotate, "PathingRequestRotate", BSCRC32::FORCE_CASE_NONE, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestRotate(autoRegisterPathingRequestRotate, icrc_PathingRequestRotate);
    atexit_atonexit(atexit_autoRegisterPathingRequestRotate);
}
}   // namespace ns_init_autoRegisterPathingRequestRotate

// @f4 0x142bbe5c0
namespace ns_atexit_autoRegisterPathingRequestRotate {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSPathingRequest_vftable;
extern void* autoRegisterPathingRequestRotate;

void atexit_autoRegisterPathingRequestRotate()
{
    autoRegisterPathingRequestRotate = &IBSTCreator_BSPathingRequest_vftable;
}
}   // namespace ns_atexit_autoRegisterPathingRequestRotate
