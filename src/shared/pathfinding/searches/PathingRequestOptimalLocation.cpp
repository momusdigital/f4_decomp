// Functions of shared/pathfinding/searches/PathingRequestOptimalLocation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"
#include "shared/Factory.h"
#include "shared/PolymorphicObject.h"
#include "shared/BSPathingRequest.h"
#include "enums/BSCRC32.h"

// @f4 0x140797970  shared/pathfinding/searches/PathingRequestOptimalLocation.cpp:25
namespace ns_PathingRequestOptimalLocation_ctor {
struct PathingRequestOptimalLocation
{
	void** pVtable;
	char pad08[0x138];
	unsigned int fMinDistance;
	unsigned int fMaxDistance;
	unsigned int fAbsoluteMinDistance;
	unsigned int fAbsoluteMaxDistance;
};
extern void* PathingRequestOptimalLocation_vftable[];
void PathingRequest_ctor(PathingRequestOptimalLocation* apThis);

PathingRequestOptimalLocation* PathingRequestOptimalLocation_ctor(PathingRequestOptimalLocation* apThis)
{
	PathingRequest_ctor(apThis);
	apThis->pVtable = PathingRequestOptimalLocation_vftable;
	apThis->fMinDistance = 0x43000000;
	apThis->fMaxDistance = 0x45000000;
	apThis->fAbsoluteMinDistance = 0x43000000;
	apThis->fAbsoluteMaxDistance = 0x45000000;
	return apThis;
}
}   // namespace ns_PathingRequestOptimalLocation_ctor

// @f4 0x1407979c0  shared/pathfinding/searches/PathingRequestOptimalLocation.cpp:36
namespace ns_PathingRequestOptimalLocation_ctor_2 {
struct PathingRequestOptimalLocation
{
	void** pVtable;
	char pad08[0x138];
	unsigned int fMinDistance;
	unsigned int fMaxDistance;
	unsigned int fAbsoluteMinDistance;
	unsigned int fAbsoluteMaxDistance;
};

struct Source
{
	char pad00[0x140];
	unsigned int u140;
	unsigned int u144;
	unsigned int u148;
	unsigned int u14c;
};

void PathingRequest_ctor_2(PathingRequestOptimalLocation* apThis, Source* apOther);
extern void* PathingRequestOptimalLocation_vftable[];

PathingRequestOptimalLocation* PathingRequestOptimalLocation_ctor_2(PathingRequestOptimalLocation* apThis, Source* aRequest)
{
	PathingRequest_ctor_2(apThis, aRequest);
	apThis->pVtable = PathingRequestOptimalLocation_vftable;
	apThis->fMinDistance = aRequest->u140;
	apThis->fMaxDistance = aRequest->u144;
	apThis->fAbsoluteMinDistance = aRequest->u148;
	apThis->fAbsoluteMaxDistance = aRequest->u14c;
	return apThis;
}
}   // namespace ns_PathingRequestOptimalLocation_ctor_2

// @f4 0x140797a30  shared/pathfinding/searches/PathingRequestOptimalLocation.cpp:46
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apOut);
};

void* PathingRequestOptimalLocation_operator_assign(void* apOut, Virtual3* apObject)
{
	apObject->F2(apOut);
	return apOut;
}

// @f4 0x140797a60  shared/pathfinding/searches/PathingRequestOptimalLocation.cpp:56
namespace ns_PathingRequestOptimalLocation_CopyTo {
// The base of every pathing request (0x140 bytes; its fields are not known here).
class BSNavmeshInfo;
class BSPathingCell;
class BSPathingAvoidNodeArray;
class BSPathingLockData;
class IMovementParameters;
struct PathingRequest
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	BSNavmeshInfo* Start_Location_pNavMesh;
	void* Start_Location_pNavMeshes;
	BSPathingCell* Start_Location_spCell_pPtr;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	BSNavmeshInfo* Goal_Location_pNavMesh;
	void* Goal_Location_pNavMeshes;
	BSPathingCell* Goal_Location_spCell_pPtr;
	void* unk80;
	void* unk88;
	void* unk90;
	BSPathingAvoidNodeArray* Restrictions_spAvoidNodeArray_m_pObject;
	void* unkA0;
	void* unkA8;
	void* unkB0;
	void* unkB8;
	void* unkC0;
	void* unkC8;
	BSPathingLockData* ActorAttributes_spLockData_pPtr;
	void* unkD8;
	void* unkE0;
	void* unkE8;
	void* unkF0;
	void* unkF8;
	IMovementParameters* spDefaultParameters_pPtr;
	void* unk108;
	void* unk110;
	void* unk118;
	void* OptionalStartArray_pBuffer;
	void* unk128;
	void* unk130;
	void* unk138;

	void BSPathingRequest_CopyTo(PathingRequest* a_target);
};

// A request for the best location near a target.
struct PathingRequestOptimalLocation : PathingRequest
{
	uint32_t fMinDistance;  // 140
	uint32_t fMaxDistance;  // 144
	uint32_t fAbsoluteMinDistance;  // 148
	uint32_t fAbsoluteMaxDistance;  // 14C

	void CopyTo(PathingRequestOptimalLocation* a_target);
};

// Copies the request into a_target (virtual slot 2): the base part through the base's copy, then this class's fields.
void PathingRequestOptimalLocation::CopyTo(PathingRequestOptimalLocation* apDest)
{
	PathingRequest::BSPathingRequest_CopyTo(apDest);
	apDest->fMinDistance = fMinDistance;
	apDest->fMaxDistance = fMaxDistance;
	apDest->fAbsoluteMinDistance = fAbsoluteMinDistance;
	apDest->fAbsoluteMaxDistance = fAbsoluteMaxDistance;
}
}   // namespace ns_PathingRequestOptimalLocation_CopyTo

// @f4 0x140797ac0  shared/pathfinding/searches/PathingRequestOptimalLocation.cpp:69
namespace ns_PathingRequestOptimalLocation_GetType {
extern int icrc_PathingRequestOptimalLocation;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingRequestOptimalLocation_GetType()
{
    if (icrc_PathingRequestOptimalLocation == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestOptimalLocation, "PathingRequestOptimalLocation", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_PathingRequestOptimalLocation;
}
}   // namespace ns_PathingRequestOptimalLocation_GetType

// @f4 0x140797b00  shared/pathfinding/searches/PathingRequestOptimalLocation.cpp:76
namespace ns_PathingRequestOptimalLocation_GetClassType {
extern int icrc_PathingRequestOptimalLocation;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingRequestOptimalLocation_GetClassType()
{
    if (icrc_PathingRequestOptimalLocation == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestOptimalLocation, "PathingRequestOptimalLocation", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_PathingRequestOptimalLocation;
}
}   // namespace ns_PathingRequestOptimalLocation_GetClassType

// @f4 0x140797b40  shared/pathfinding/searches/PathingRequestOptimalLocation.cpp:87
uint64_t PathingRequest_Write();
class DispatchInterface_23 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_45 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_60 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};

uint64_t PathingRequestOptimalLocation_Write(uint64_t self, uint64_t arStream)
{
    PathingRequest_Write();
    const float value3 = *reinterpret_cast<const float*>(self + 0x140);
    reinterpret_cast<DispatchInterface_23*>(arStream)->Invoke(value3);
    const float value6 = *reinterpret_cast<const float*>(self + 0x144);
    reinterpret_cast<DispatchInterface_34*>(arStream)->Invoke(value6);
    const float value9 = *reinterpret_cast<const float*>(self + 0x148);
    reinterpret_cast<DispatchInterface_45*>(arStream)->Invoke(value9);
    const float value12 = *reinterpret_cast<const float*>(self + 0x14c);
    return reinterpret_cast<DispatchInterface_60*>(arStream)->Invoke(value12);
}

// @f4 0x140797bb0  shared/pathfinding/searches/PathingRequestOptimalLocation.cpp:102
uint64_t PathingRequest_Read();
class DispatchInterface_22 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_32 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_42 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_5c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t PathingRequestOptimalLocation_Read(uint64_t self, uint64_t arStream)
{
    PathingRequest_Read();
    reinterpret_cast<DispatchInterface_22*>(arStream)->Invoke(self + 0x140);
    reinterpret_cast<DispatchInterface_32*>(arStream)->Invoke(self + 0x144);
    reinterpret_cast<DispatchInterface_42*>(arStream)->Invoke(self + 0x148);
    return reinterpret_cast<DispatchInterface_5c*>(arStream)->Invoke(self + 0x14c);
}

// @f4 0x140797c10  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_PathingRequestOptimalLocation {
struct PathingFactoryDispatch;
struct PathingFactoryTable;
struct OptimalLocationFactory;

struct PathingFactoryManager {
    void* dispatch;

    PathingFactoryTable& GetTable() {
        return *reinterpret_cast<PathingFactoryTable*>(this + 1);
    }
};

extern const PathingFactoryDispatch AutoRegisterFactory_vftable_PathingRequestOptimalLocation;
extern const PathingFactoryDispatch AutoRegisterCreator_vftable_PathingRequestOptimalLocation;
extern PathingFactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();
extern void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(PathingFactoryTable* table, const uint32_t& key,
                        OptimalLocationFactory* const& factory);

struct OptimalLocationFactory {
    const PathingFactoryDispatch* dispatch;

    OptimalLocationFactory* AutoRegisterCreator_ctor_PathingRequestOptimalLocation(const uint32_t& key);
};

OptimalLocationFactory* OptimalLocationFactory::AutoRegisterCreator_ctor_PathingRequestOptimalLocation(const uint32_t& arIdentifier) {
    dispatch = &AutoRegisterFactory_vftable_PathingRequestOptimalLocation;
    OptimalLocationFactory* registeredFactory = this;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(&BSTSingletonImplicit_QInstance_BSPathingRequest()->GetTable(), arIdentifier, registeredFactory);
    dispatch = &AutoRegisterCreator_vftable_PathingRequestOptimalLocation;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_PathingRequestOptimalLocation

// @f4 0x140797c60  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_PathingRequestOptimalLocation {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestOptimalLocation;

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
AutoRegisterFactory<BSTDerivedCreator<PathingRequestOptimalLocation, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_PathingRequestOptimalLocation

// @f4 0x140797cb0  bspathfinding/bstpathingfactory.h:127
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestOptimalLocation {
extern const uint8_t AutoRegisterFactory_vftable_PathingRequestOptimalLocation;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_PathingRequestOptimalLocation;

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
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestOptimalLocation(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_PathingRequestOptimalLocation;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_BSPathingRequest()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_BSPathingRequest_64(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_PathingRequestOptimalLocation;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestOptimalLocation

// @f4 0x140797dc0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestOptimalLocation {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_PathingRequestOptimalLocation(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestOptimalLocation

// @f4 0x140797e10
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestOptimalLocation {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_PathingRequestOptimalLocation(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestOptimalLocation

// @f4 0x140797e60
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestOptimalLocation {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestOptimalLocation(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestOptimalLocation

// @f4 0x140797eb0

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
//   BSTDerivedCreator<PathingRequestOptimalLocation, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestOptimalLocation_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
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

// @f4 0x140797f00
namespace ns_PathingRequestOptimalLocation_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PathingRequest_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PathingRequestOptimalLocation_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_PathingRequestOptimalLocation_scalar_deleting_dtor

// @f4 0x140797f60  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_PathingRequestOptimalLocation_BSPathingRequest_Create {
extern uint8_t PathingRequestOptimalLocation_vftable[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
void PathingRequest_ctor(uint64_t);

uint64_t * BSTDerivedCreator_PathingRequestOptimalLocation_BSPathingRequest_Create(void)

{
  uint64_t *destination1;

  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
  }
  destination1 = (uint64_t *)MemoryManager_Allocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(0x150),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != (uint64_t *)0x0) {
    PathingRequest_ctor((uint64_t)(destination1));
    *(uint32_t *)(destination1 + 0x28) = 0x43000000;
    *destination1 = (uint64_t)PathingRequestOptimalLocation_vftable;
    *(uint32_t *)((int64_t)destination1 + 0x144) = 0x45000000;
    *(uint32_t *)(destination1 + 0x29) = 0x43000000;
    *(uint32_t *)((int64_t)destination1 + 0x14c) = 0x45000000;
    return destination1;
  }
  return (uint64_t *)0x0;
}
}   // namespace ns_BSTDerivedCreator_PathingRequestOptimalLocation_BSPathingRequest_Create

// @f4 0x140797ff0  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_PathingRequestOptimalLocation_BSPathingRequest_Destroy(void*, BSPathingRequest* product)
{
    delete product;
}
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x140798010  shared/pathfinding/searches/PathingRequestOptimalLocation.h:40
// src: reasoned name (a small helper whose real name is not known yet). Returns the float member at offset 0x14C.
float PathingRequestOptimalLocation_GetAbsoluteMaxDistance(void* object)
{
    return *reinterpret_cast<float*>(static_cast<char*>(object) + 0x14C);
}

// @f4 0x140798020  shared/pathfinding/searches/PathingRequestOptimalLocation.h:39
// src: reasoned name (a small helper whose real name is not known yet). Returns the float member at offset 0x148.
float PathingRequestOptimalLocation_GetAbsoluteMinDistance(void* object)
{
    return *reinterpret_cast<float*>(static_cast<char*>(object) + 0x148);
}

// @f4 0x140798030  shared/pathfinding/searches/PathingRequestOptimalLocation.h:38
// src: reasoned name (a small helper whose real name is not known yet). Returns the float member at offset 0x144.
float PathingRequestOptimalLocation_GetMaxDistance(void* object)
{
    return *reinterpret_cast<float*>(static_cast<char*>(object) + 0x144);
}

// @f4 0x140798040  shared/pathfinding/searches/PathingRequestOptimalLocation.h:37
// src: reasoned name (a small helper whose real name is not known yet). Returns the float member at offset 0x140.
float PathingRequestOptimalLocation_GetMinDistance(void* object)
{
    return *reinterpret_cast<float*>(static_cast<char*>(object) + 0x140);
}

// @f4 0x140798050  shared/pathfinding/searches/PathingRequestOptimalLocation.h:34
void PathingRequestOptimalLocation_SetAbsoluteMaxDistance(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x14c) = value;
}

// @f4 0x140798060  shared/pathfinding/searches/PathingRequestOptimalLocation.h:33
void PathingRequestOptimalLocation_SetAbsoluteMinDistance(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x148) = value;
}

// @f4 0x140798070  shared/pathfinding/searches/PathingRequestOptimalLocation.h:32
void PathingRequestOptimalLocation_SetMaxDistance(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x144) = value;
}

// @f4 0x140798080  shared/pathfinding/searches/PathingRequestOptimalLocation.h:31
void PathingRequestOptimalLocation_SetMinDistance(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x140) = value;
}

// @f4 0x142a66500  shared/pathfinding/searches/PathingRequestOptimalLocation.cpp:19
namespace ns_init_autoRegisterPathingRequestOptimalLocation {
extern int icrc_PathingRequestOptimalLocation;
extern unsigned char autoRegisterPathingRequestOptimalLocation[];
void AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestOptimalLocation(void*, int);
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterPathingRequestOptimalLocation();

void init_autoRegisterPathingRequestOptimalLocation()
{
    if (icrc_PathingRequestOptimalLocation == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestOptimalLocation, "PathingRequestOptimalLocation", BSCRC32::FORCE_CASE_NONE, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestOptimalLocation(autoRegisterPathingRequestOptimalLocation, icrc_PathingRequestOptimalLocation);
    atexit_atonexit(atexit_autoRegisterPathingRequestOptimalLocation);
}
}   // namespace ns_init_autoRegisterPathingRequestOptimalLocation

// @f4 0x142bbe5b0
namespace ns_atexit_autoRegisterPathingRequestOptimalLocation {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSPathingRequest_vftable;
extern void* autoRegisterPathingRequestOptimalLocation;

void atexit_autoRegisterPathingRequestOptimalLocation()
{
    autoRegisterPathingRequestOptimalLocation = &IBSTCreator_BSPathingRequest_vftable;
}
}   // namespace ns_atexit_autoRegisterPathingRequestOptimalLocation
