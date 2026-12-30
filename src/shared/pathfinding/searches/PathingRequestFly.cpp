// Functions of shared/pathfinding/searches/PathingRequestFly in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "shared/Factory.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "shared/BSPathingRequest.h"
#include "enums/BSCRC32.h"

// @f4 0x1407924b0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* PathingRequestFly_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1407924d0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool PathingRequestFly_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::PathingRequestFly_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140792510  shared/pathfinding/searches/PathingRequestFly.cpp:35
namespace ns_PathingRequestFly_ctor {
struct PathingRequestFly;

struct PathingRequestFly
{
	void** pVtable;
	char pad08[0xb2];
	unsigned short SearchParameters_uiFlags;
	char padbc[0x84];
	unsigned int hRef;
	char pad144[0x4];
	unsigned __int64 pIdle;
	unsigned __int64 u150;
	unsigned int fHeightOffsetMax;
	unsigned char bUseHeightOffset;
};

extern void* PathingRequestFly_vftable[];
void PathingRequest_ctor();

PathingRequestFly* PathingRequestFly_ctor(PathingRequestFly* apThis)
{
	PathingRequest_ctor();
	apThis->pVtable = PathingRequestFly_vftable;
	apThis->hRef = 0;
	apThis->pIdle = 0;
	apThis->u150 = 0;
	apThis->fHeightOffsetMax = 0;
	apThis->bUseHeightOffset = 0;
	apThis->SearchParameters_uiFlags = apThis->SearchParameters_uiFlags | 0x240;
	return apThis;
}
}   // namespace ns_PathingRequestFly_ctor

// @f4 0x140792570  shared/pathfinding/searches/PathingRequestFly.cpp:49
namespace ns_PathingRequestFly_ctor_2 {
// Base pathing request: vtable pointer followed by reserved storage through 0x140.
struct PathingRequest {
    const unsigned char* vftable;  // 0x000
    char reserved[0x138];          // 0x008
};

// Fly request fields appended by the derived class.
class TESIdleForm;
struct PathingRequestFly : PathingRequest {
    unsigned int hRef;              // 0x140
    const TESIdleForm* pIdle;              // 0x148
    float fIdleTargetSpeed;         // 0x150
    float fHeightOffsetMin;         // 0x154
    float fHeightOffsetMax;         // 0x158
    bool bUseHeightOffset;          // 0x15c
};

extern const unsigned char PathingRequestFly_vftable[];
extern void PathingRequest_ctor_2(PathingRequestFly* dest, const PathingRequestFly* source);

// PathingRequestFly copy constructor  // src: PDB 1.10.155
PathingRequestFly* PathingRequestFly_ctor_2(PathingRequestFly* dest, const PathingRequestFly& aRequest)
{
    PathingRequest_ctor_2(dest, &aRequest);
    dest->vftable = PathingRequestFly_vftable;
    dest->hRef = aRequest.hRef;
    dest->pIdle = aRequest.pIdle;
    dest->fIdleTargetSpeed = aRequest.fIdleTargetSpeed;
    dest->fHeightOffsetMin = aRequest.fHeightOffsetMin;
    dest->fHeightOffsetMax = aRequest.fHeightOffsetMax;
    dest->bUseHeightOffset = aRequest.bUseHeightOffset;
    return dest;
}
}   // namespace ns_PathingRequestFly_ctor_2

// @f4 0x1407925f0  shared/pathfinding/searches/PathingRequestFly.cpp:54
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apOut);
};

void* PathingRequestFly_operator_assign(void* apOut, Virtual3* apObject)
{
	apObject->F2(apOut);
	return apOut;
}

// @f4 0x140792620  shared/pathfinding/searches/PathingRequestFly.cpp:63
namespace ns_PathingRequestFly_CopyTo {
struct PathingRequestFly;
struct Arg1;

struct PathingRequestFly
{
	char pad00[0x140];
	unsigned int u140;
	char pad144[0x4];
	unsigned __int64 u148;
	unsigned int u150;
	unsigned int u154;
	unsigned int u158;
	unsigned char u15c;
};

struct Arg1
{
	char pad00[0x140];
	unsigned int u140;
	char pad144[0x4];
	unsigned __int64 u148;
	unsigned int u150;
	unsigned int u154;
	unsigned int u158;
	unsigned char u15c;
};

void BSPathingRequest_CopyTo();

void PathingRequestFly_CopyTo(const PathingRequestFly* apThis, Arg1* apDest)
{
	apDest->u140 = apThis->u140;
	apDest->u148 = apThis->u148;
	apDest->u150 = apThis->u150;
	apDest->u15c = (unsigned char)apThis->u15c;
	apDest->u154 = apThis->u154;
	apDest->u158 = apThis->u158;
	BSPathingRequest_CopyTo();
}
}   // namespace ns_PathingRequestFly_CopyTo

// @f4 0x140792680  shared/pathfinding/searches/PathingRequestFly.cpp:76
namespace ns_PathingRequestFly_GetType {
extern int icrc_PathingRequestFly;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingRequestFly_GetType()
{
    if (icrc_PathingRequestFly == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestFly, "PathingRequestFly", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_PathingRequestFly;
}
}   // namespace ns_PathingRequestFly_GetType

// @f4 0x1407926c0  shared/pathfinding/searches/PathingRequestFly.cpp:82
namespace ns_PathingRequestFly_GetClassType {
extern int icrc_PathingRequestFly;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingRequestFly_GetClassType()
{
    if (icrc_PathingRequestFly == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestFly, "PathingRequestFly", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_PathingRequestFly;
}
}   // namespace ns_PathingRequestFly_GetClassType

// @f4 0x140792820  shared/pathfinding/searches/PathingRequestFly.cpp:121
namespace ns_PathingRequestFly_Read {
class TESForm;
class TESObjectREFR;
class PathingRequestFly;

// A save-game stream as read here: slot 1 reads four bytes, slot 10 a bool, slot 12 a form id.
class BSPathingStreamRead {
public:
    virtual void Unk00();
    virtual void Read4(void* value);          // 1
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void ReadBool(bool* value);       // 10
    virtual void Unk11();
    virtual void ReadFormID(uint32_t* id);    // 12
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;  // the invalid handle

void PathingRequest_Read(PathingRequestFly* request, BSPathingStreamRead* stream);  // loads the base request
TESForm* TESForm_GetFormByNumericID(uint32_t formID);                                  // looks a form up by id
uint32_t* BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* handle, TESObjectREFR* ref);  // makes a handle for a reference

// The form as an actor (form type 0x41), or NULL.
inline TESObjectREFR* PathingFlyAsActor(TESForm* form)
{
    return reinterpret_cast<const uint8_t*>(form)[0x1A] == 0x41 ? reinterpret_cast<TESObjectREFR*>(form) : NULL;
}

// src: RTTI .?AVPathingRequestFly@@, virtual function slot 4; the real name is not known yet.
// Loads the fly request: the base request, the actor to fly (kept as a handle), the furniture form (type 0x51) and
// four more values.
void PathingRequestFly_Read(PathingRequestFly* request, BSPathingStreamRead& stream)
{
    PathingRequest_Read(request, &stream);
    char* self = reinterpret_cast<char*>(request);
    bool hasActor = false;
    stream.ReadBool(&hasActor);
    if (hasActor) {
        uint32_t formID;
        stream.ReadFormID(&formID);
        TESForm* form = TESForm_GetFormByNumericID(formID);
        TESObjectREFR* actor = NULL;
        if (form) {
            actor = PathingFlyAsActor(form);
        }
        uint32_t handle;
        if (actor && (*reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(actor) + 0x28) & 0x3FF) == 0) {
            handle = BSUntypedPointerHandle_21_5_hNull;
        } else {
            uint32_t made;
            BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&made, actor);
            handle = made;
        }
        *reinterpret_cast<uint32_t*>(self + 0x140) = handle;
    }
    bool hasFurniture = false;
    stream.ReadBool(&hasFurniture);
    if (hasFurniture) {
        uint32_t formID;
        stream.ReadFormID(&formID);
        TESForm* form = TESForm_GetFormByNumericID(formID);
        TESForm* furniture = NULL;
        if (form && reinterpret_cast<const uint8_t*>(form)[0x1A] == 0x51) {
            furniture = form;
        }
        *reinterpret_cast<TESForm**>(self + 0x148) = furniture;
    }
    stream.Read4(self + 0x150);
    stream.ReadBool(reinterpret_cast<bool*>(self + 0x15C));
    stream.Read4(self + 0x154);
    stream.Read4(self + 0x158);
}
}   // namespace ns_PathingRequestFly_Read

// @f4 0x140792950  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PathingRequestFly_lambda_09081b3f_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool PathingRequestFly_lambda_09081b3f_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_PathingRequestFly_lambda_09081b3f_operator_call

// @f4 0x1407929d0  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool PathingRequestFly_lambda_f72932e6_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x140792a60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PathingRequestFly_lambda_68625a15_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PathingRequestFly_lambda_68625a15_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PathingRequestFly_lambda_68625a15_operator_call

// @f4 0x140792ab0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PathingRequestFly_lambda_68625a15_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PathingRequestFly_lambda_68625a15_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PathingRequestFly_lambda_68625a15_helper_func_cdecl

// @f4 0x140792b30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PathingRequestFly_lambda_5d3de27a_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PathingRequestFly_lambda_5d3de27a_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PathingRequestFly_lambda_5d3de27a_operator_call

// @f4 0x140792b50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PathingRequestFly_lambda_5d3de27a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool PathingRequestFly_lambda_5d3de27a_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PathingRequestFly_lambda_5d3de27a_helper_func_cdecl

// @f4 0x140792b80  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_PathingRequestFly {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestFly;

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
class AutoRegisterFactory<BSTDerivedCreator<PathingRequestFly, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<PathingRequestFly, BSPathingRequest > {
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
class AutoRegisterCreator<PathingRequestFly, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<PathingRequestFly, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<PathingRequestFly, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<PathingRequestFly, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_PathingRequestFly

// @f4 0x140792bd0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_PathingRequestFly {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const AutoRegisterFactory_vftable_PathingRequestFly[];

struct Key {
    const void* data;
};

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();
// Register a creator under a key.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(void* factories, const Key& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct LocalAutoRegisterFactory {
    const void* const* vftable;

    LocalAutoRegisterFactory* AutoRegisterFactory_ctor_PathingRequestFly(const Key& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
LocalAutoRegisterFactory* LocalAutoRegisterFactory::AutoRegisterFactory_ctor_PathingRequestFly(const Key& aIdentifier)
{
    vftable = AutoRegisterFactory_vftable_PathingRequestFly;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(BSTSingletonImplicit_QInstance_BSPathingRequest()->factories, aIdentifier, self);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_PathingRequestFly

// @f4 0x140792c20  bspathfinding/bstpathingfactory.h:127
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFly {
extern const uint8_t AutoRegisterFactory_vftable_PathingRequestFly;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_PathingRequestFly;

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
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFly(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_PathingRequestFly;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_BSPathingRequest()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_BSPathingRequest_64(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_PathingRequestFly;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFly

// @f4 0x140792d40
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestFly {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_PathingRequestFly(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestFly

// @f4 0x140792d90
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestFly {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_PathingRequestFly(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestFly

// @f4 0x140792de0
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestFly {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestFly(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestFly

// @f4 0x140792e30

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
//   BSTDerivedCreator<PathingRequestFly, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestFly_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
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

// @f4 0x140792e80
namespace ns_PathingRequestFly_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PathingRequest_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PathingRequestFly_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_PathingRequestFly_scalar_deleting_dtor

// @f4 0x140792ee0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_PathingRequestFly_BSPathingRequest_Create {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0xb2];
	unsigned short uba;
	char padbc[0x84];
	unsigned int u140;
	char pad144[0x4];
	unsigned __int64 u148;
	unsigned __int64 u150;
	unsigned int u158;
	unsigned char u15c;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* PathingRequestFly_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void PathingRequest_ctor(Result1*);

Result1* BSTDerivedCreator_PathingRequestFly_BSPathingRequest_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x160, 0, false));
	if (r1)
	{
	PathingRequest_ctor(r1);
	r1->pVtable = PathingRequestFly_vftable;
	r1->u140 = 0;
	r1->u148 = 0;
	r1->u150 = 0;
	r1->u158 = 0;
	r1->u15c = 0;
	r1->uba = r1->uba | 0x240;
	return r1;
	}
	return r1;
}
}   // namespace ns_BSTDerivedCreator_PathingRequestFly_BSPathingRequest_Create

// @f4 0x140792f70  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_PathingRequestFly_BSPathingRequest_Destroy(void*, BSPathingRequest* product)
{
    delete product;
}
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x140792f90  shared/pathfinding/searches/PathingRequestFly.h:121
class TESIdleForm;
struct PathingRequestFly {
    char m_pad_0x0[0x148];
    TESIdleForm* pIdle;
    const TESIdleForm* QIdle();
};

const TESIdleForm* PathingRequestFly::QIdle() { return pIdle; }

// @f4 0x140792fa0  shared/pathfinding/searches/PathingRequestFly.h:107
namespace ns_PathingRequestFly_QRef {
    struct PathingRequestFly { char m_pad[1];
    PathingRequestFly* QRef();
};
PathingRequestFly* PathingRequestFly::QRef() { return (PathingRequestFly*)(this + 0x140); }
}   // namespace ns_PathingRequestFly_QRef

// @f4 0x140792fb0  bspathfinding/BSPathingRequest.h:122
// An object with 16-bit flags at +0xba.  src: reasoned name
struct Flags {
    char unknown000[0xba];
    uint16_t bits;

    void BSPathingRequest_SetMustQueue(bool on);
};

// Turns flag 0x40 on or off.
void Flags::BSPathingRequest_SetMustQueue(bool on)
{
    if (on)
        bits |= 0x40;
    else
        bits &= ~0x40;
}

// @f4 0x140792fd0  bspathfinding/BSPathingRequest.h:113
namespace ns_BSPathingRequest_SetProcessSynchronously {
// BSPathingRequest_SetProcessSynchronously: sets or clears flag 0x200 of the 16-bit flags at +0xBA.
// src: reasoned (name unknown)
struct BSPathingRequest {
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
    uint16_t SearchParameters_uiRetryCount;  // B8
    uint16_t SearchParameters_uiFlags;  // BA

    void BSPathingRequest_SetProcessSynchronously(bool a_set);
};

void BSPathingRequest::BSPathingRequest_SetProcessSynchronously(bool aRH)
{
    if (aRH) {
        SearchParameters_uiFlags |= 0x200;
    } else {
        SearchParameters_uiFlags &= ~0x200;
    }
}
}   // namespace ns_BSPathingRequest_SetProcessSynchronously

// @f4 0x142a66190  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PathingRequestFly[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PathingRequestFly()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PathingRequestFly, 0);
}

// @f4 0x142a661a0  shared/pathfinding/searches/PathingRequestFly.cpp:24
namespace ns_init_autoRegisterPathingRequestFly {
extern int icrc_PathingRequestFly;
extern unsigned char autoRegisterPathingRequestFly[];
void AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFly(void*, int);
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterPathingRequestFly();

void init_autoRegisterPathingRequestFly()
{
    if (icrc_PathingRequestFly == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestFly, "PathingRequestFly", BSCRC32::FORCE_CASE_NONE, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFly(autoRegisterPathingRequestFly, icrc_PathingRequestFly);
    atexit_atonexit(atexit_autoRegisterPathingRequestFly);
}
}   // namespace ns_init_autoRegisterPathingRequestFly

// @f4 0x142bbe3b0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bbe430
namespace ns_atexit_autoRegisterPathingRequestFly {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSPathingRequest_vftable;
extern void* autoRegisterPathingRequestFly;

void atexit_autoRegisterPathingRequestFly()
{
    autoRegisterPathingRequestFly = &IBSTCreator_BSPathingRequest_vftable;
}
}   // namespace ns_atexit_autoRegisterPathingRequestFly
