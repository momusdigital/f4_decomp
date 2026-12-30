// Functions of shared/pathfinding/searches/PathingRequestHide in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "shared/Factory.h"
#include "shared/FixedString.h"
#include "shared/PolymorphicObject.h"
#include "shared/BSPathingRequest.h"
#include "shared/IBSTCreator.h"
#include "BSPathingLocation.h"
#include "enums/BSCRC32.h"

// @f4 0x1407965d0  shared/pathfinding/searches/PathingRequestHide.cpp:25
namespace ns_PathingRequestHide_ctor {
extern const void* const PathingRequestHide_vftable[];


struct PathingRequestHide
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t Start_Location_pNavMesh;
    uint64_t Start_Location_pNavMeshes;
    uint64_t Start_Location_spCell;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t Goal_Location_pNavMesh;
    uint64_t Goal_Location_pNavMeshes;
    uint64_t Goal_Location_spCell;
    uint16_t Goal_Location_usTriangle;
    uint8_t Goal_Location_uiFlags;
    uint8_t Goal_Location_uiClientData;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t Restrictions_spAvoidNodeArray;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t ActorAttributes_spLockData;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t ActorAvoidanceParameters_Actors_ExtendedBuffer_Core_Buffer;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t spDefaultParameters;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t OptionalStartArray_pBuffer;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    BSPathingLocation ThreatLocation;
    uint32_t fMinHideDistance;
};

void PathingRequest_ctor(PathingRequestHide* object);
void BSPathingLocation_ctor(BSPathingLocation* part);

PathingRequestHide* PathingRequestHide_ctor(PathingRequestHide* object)
{
    PathingRequest_ctor(object);
    object->vtable = PathingRequestHide_vftable;
    BSPathingLocation_ctor(&object->ThreatLocation);
    uint32_t* valueSlot = &object->fMinHideDistance;
    *valueSlot = 0x43000000;
    object->Goal_Location_uiFlags |= 2;
    return object;
}
}   // namespace ns_PathingRequestHide_ctor

// @f4 0x140796620  shared/pathfinding/searches/PathingRequestHide.cpp:34
namespace ns_PathingRequestHide_ctor_2 {
// Stand-in for the PathingRequest base copy constructor (PathingRequest_ctor_2).
class PathingRequestBase_PathingRequest_ctor_2
{
public:
    PathingRequestBase_PathingRequest_ctor_2(const PathingRequestBase_PathingRequest_ctor_2& other) throw();
    virtual void Dummy0();

    char pad08[0x82 - 8];
    uint8_t flags;                  // 0x82
    char pad83[0x140 - 0x83];
};

struct BSPathingLocation
{
    BSPathingLocation() throw();
    char data[0x30];
};

void BSPathingLocation_operator_assign(BSPathingLocation* dst, const BSPathingLocation& src) throw();

class PathingRequestHide : public PathingRequestBase_PathingRequest_ctor_2
{
public:
    PathingRequestHide(const PathingRequestHide& other);
    virtual void GetType();

    BSPathingLocation location;     // 0x140
    uint32_t extra;                             // 0x170
};

PathingRequestHide::PathingRequestHide(const PathingRequestHide& aRequest)
    : PathingRequestBase_PathingRequest_ctor_2(aRequest)
{
    BSPathingLocation_operator_assign(&location, aRequest.location);
    uint32_t* p = &extra;
    *p = aRequest.extra;
    flags |= 2;
}
}   // namespace ns_PathingRequestHide_ctor_2

// @f4 0x140796690  shared/pathfinding/searches/PathingRequestHide.cpp:43
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apOut);
};

void* PathingRequestHide_operator_assign(void* apOut, Virtual3* apObject)
{
	apObject->F2(apOut);
	return apOut;
}

// @f4 0x1407966c0  shared/pathfinding/searches/PathingRequestHide.cpp:53
namespace ns_PathingRequestHide_CopyTo {
struct PathingRequestHide;
struct Arg1;


struct PathingRequestHide
{
	char pad00[0x140];
	BSPathingLocation k140;
	unsigned int fMinHideDistance;
};

struct Member140_Arg1
{
	char data[0x30];
};

struct Arg1
{
	char pad00[0x140];
	Member140_Arg1 k140;
	unsigned int u170;
};

void BSPathingRequest_CopyTo();
void BSPathingLocation_operator_assign(void*, void*);

void PathingRequestHide_CopyTo(PathingRequestHide* apThis, Arg1* apDest)
{
	BSPathingRequest_CopyTo();
	BSPathingLocation_operator_assign(&apDest->k140, &apThis->k140);
	unsigned int u1702 = apThis->fMinHideDistance;
	apDest->u170 = u1702;
}
}   // namespace ns_PathingRequestHide_CopyTo

// @f4 0x140796710  shared/pathfinding/searches/PathingRequestHide.cpp:64
namespace ns_PathingRequestHide_GetType {
extern int icrc_PathingRequestHide;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingRequestHide_GetType()
{
    if (icrc_PathingRequestHide == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestHide, "PathingRequestHide", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_PathingRequestHide;
}
}   // namespace ns_PathingRequestHide_GetType

// @f4 0x140796750  shared/pathfinding/searches/PathingRequestHide.cpp:71
namespace ns_PathingRequestHide_GetClassType {
extern int icrc_PathingRequestHide;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingRequestHide_GetClassType()
{
    if (icrc_PathingRequestHide == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestHide, "PathingRequestHide", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_PathingRequestHide;
}
}   // namespace ns_PathingRequestHide_GetClassType

// @f4 0x140796790  shared/pathfinding/searches/PathingRequestHide.cpp:82
namespace ns_PathingRequestHide_Write {
struct PathingRequestHide;
class BSPathingStreamWrite;

struct BSPathingLocation
{
	char data[0x30];
};

struct PathingRequestHide
{
	char pad00[0x140];
	BSPathingLocation ThreatLocation;
	float fMinHideDistance;
};

class BSPathingStreamWrite
{

public:
	virtual void V0();
	virtual void V1(float);
};

void PathingRequest_Write();
void BSPathingLocation_Write(void*, BSPathingStreamWrite*);

void PathingRequestHide_Write(PathingRequestHide* apThis, BSPathingStreamWrite* arStream)
{
	PathingRequest_Write();
	BSPathingLocation_Write(&apThis->ThreatLocation, arStream);
	arStream->V1(apThis->fMinHideDistance);
}
}   // namespace ns_PathingRequestHide_Write

// @f4 0x1407967e0  shared/pathfinding/searches/PathingRequestHide.cpp:95
namespace ns_PathingRequestHide_Read {
struct PathingRequestHide;
class BSPathingStreamRead;


struct Member170_Object
{
	char data[0x8];
};

struct PathingRequestHide
{
	char pad00[0x140];
	BSPathingLocation ThreatLocation;
	Member170_Object k170;
};

class BSPathingStreamRead
{

public:
	virtual void V0();
	virtual void V1(void*);
};

void PathingRequest_Read();
void BSPathingLocation_Read(void*, BSPathingStreamRead*);

void PathingRequestHide_Read(PathingRequestHide* apThis, BSPathingStreamRead& arStream)
{
	PathingRequest_Read();
	BSPathingLocation_Read(&apThis->ThreatLocation, &arStream);
	arStream.V1(&apThis->k170);
}
}   // namespace ns_PathingRequestHide_Read

// @f4 0x140796820  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_PathingRequestHide {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_PathingRequestHide[];
extern const void* const AutoRegisterCreator_vftable_PathingRequestHide[];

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

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_PathingRequestHide(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_PathingRequestHide(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_PathingRequestHide;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(BSTSingletonImplicit_QInstance_BSPathingRequest()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_PathingRequestHide;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_PathingRequestHide

// @f4 0x140796870  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_PathingRequestHide {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestHide;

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
AutoRegisterFactory<BSTDerivedCreator<PathingRequestHide, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_PathingRequestHide

// @f4 0x1407968c0  bspathfinding/bstpathingfactory.h:127
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestHide {
extern const uint8_t AutoRegisterFactory_vftable_PathingRequestHide;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_PathingRequestHide;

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
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestHide(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_PathingRequestHide;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_BSPathingRequest()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_BSPathingRequest_64(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_PathingRequestHide;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestHide

// @f4 0x1407969d0
namespace ns_PathingRequestHide_dtor {
// PathingRequestHide_dtor: runs BSPathingLocation_dtor on its part at +0x140, then PathingRequest_dtor on itself.
// src: reasoned (name unknown)
struct BSPathingLocation {
    uint64_t unk00;  // 00

    void BSPathingLocation_dtor();
};

struct PathingRequestHide {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t Start_Location_pNavMesh;  // 20
    uint64_t Start_Location_pNavMeshes;  // 28
    uint64_t Start_Location_spCell;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t Goal_Location_pNavMesh;  // 68
    uint64_t Goal_Location_pNavMeshes;  // 70
    uint64_t Goal_Location_spCell;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t Restrictions_spAvoidNodeArray;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t ActorAttributes_spLockData;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t ActorAvoidanceParameters_Actors_ExtendedBuffer_Core_Buffer;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t spDefaultParameters;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t OptionalStartArray_pBuffer;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    BSPathingLocation part;  // 140

    void PathingRequest_dtor();
    void PathingRequestHide_dtor();
};

void PathingRequestHide::PathingRequestHide_dtor()
{
    part.BSPathingLocation_dtor();
    PathingRequest_dtor();
}
}   // namespace ns_PathingRequestHide_dtor

// @f4 0x140796a00
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestHide {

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
//   AutoRegisterCreator<PathingRequestHide, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* AutoRegisterCreator_PathingRequestHide_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestHide

// @f4 0x140796a50
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestHide {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_PathingRequestHide(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestHide

// @f4 0x140796aa0
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestHide {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestHide(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestHide

// @f4 0x140796af0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PathingRequestHide {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTDerivedCreator_scalar_deleting_dtor_PathingRequestHide(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PathingRequestHide

// @f4 0x140796b40
namespace ns_PathingRequestHide_scalar_deleting_dtor {
extern "C" void BSPathingLocation_dtor(void* self);
extern "C" void PathingRequest_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

extern "C" void* PathingRequestHide_scalar_deleting_dtor(void* self, uint32_t flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSPathingLocation_dtor(p + 0x140);
    PathingRequest_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_PathingRequestHide_scalar_deleting_dtor

// @f4 0x140796bb0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_PathingRequestHide_BSPathingRequest_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

class BSNavmeshInfo;
class BSPathingCell;
struct BSPathingLocation {
    float location[3];
    const BSNavmeshInfo* navMesh;
    void* cell;
    BSPathingCell* worldSpace;
    unsigned short triangle;
    unsigned char flags, state;
    void SetUnused() { flags |= 2; }
};

class __declspec(novtable) BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    unsigned refCount;
    BSPathingLocation origin;
    unsigned char originParameters[0x18];
    BSPathingLocation destination;
    unsigned char requestParameters[0xb8];
};

class PathingRequest;
extern void PathingRequest_ctor(PathingRequest*) throw();
extern void BSPathingLocation_ctor(BSPathingLocation*) throw();

class __declspec(novtable) PathingRequest : public BSPathingRequest {
public:
    PathingRequest() { PathingRequest_ctor(this); }
};

class PathingRequestHide : public PathingRequest {
    BSPathingLocation ThreatLocation;
    float fMinHideDistance;
public:
    PathingRequestHide() {
        BSPathingLocation_ctor(&ThreatLocation);
        fMinHideDistance = 128.0f;
        destination.SetUnused();
    }
    virtual ~PathingRequestHide();
};


template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x140796bb0
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template BSPathingRequest* BSTDerivedCreator<PathingRequestHide, BSPathingRequest>::Create() const;
}   // namespace ns_BSTDerivedCreator_PathingRequestHide_BSPathingRequest_Create

// @f4 0x140796c30  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_PathingRequestHide_BSPathingRequest_Destroy(void*, BSPathingRequest* product)
{
    delete product;
}
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x140796c50  shared/pathfinding/searches/PathingRequestHide.h:42
struct Obj { char m_pad[1]; };
Obj* PathingRequestHide_GetThreatLocation(Obj* self) { return (Obj*)(self + 0x140); }

// @f4 0x142a66460  shared/pathfinding/searches/PathingRequestHide.cpp:19
extern int icrc_PathingRequestHide;
extern unsigned char autoRegisterPathingRequestHide[];
void AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestHide(void*, int);
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterPathingRequestHide();

void init_autoRegisterPathingRequestHide()
{
    if (icrc_PathingRequestHide == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestHide, "PathingRequestHide", BSCRC32::FORCE_CASE_NONE, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestHide(autoRegisterPathingRequestHide, icrc_PathingRequestHide);
    atexit_atonexit(atexit_autoRegisterPathingRequestHide);
}

// @f4 0x142bbe590
namespace ns_atexit_autoRegisterPathingRequestHide {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSPathingRequest_vftable;
extern void* autoRegisterPathingRequestHide;

void atexit_autoRegisterPathingRequestHide()
{
    autoRegisterPathingRequestHide = &IBSTCreator_BSPathingRequest_vftable;
}
}   // namespace ns_atexit_autoRegisterPathingRequestHide
