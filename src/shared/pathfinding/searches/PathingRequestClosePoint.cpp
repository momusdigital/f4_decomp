// Functions of shared/pathfinding/searches/PathingRequestClosePoint in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <cstdint>
#include "shared/Factory.h"
#include "shared/PolymorphicObject.h"
#include "shared/RefCounted.h"
#include "shared/RefObject.h"
#include "shared/BSPathingRequest.h"
#include "shared/BSTDerivedCreator.h"
#include "types/IValidateGoalFunctor.h"
#include "enums/BSCRC32.h"

// @f4 0x14078e5e0  shared/pathfinding/searches/PathingRequestClosePoint.cpp:35
namespace ns_PathingRequestClosePoint_ctor {

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : _ptr(0) {}

    T* _ptr;
};

// src: PC_PDB_2019 0x142488da0
class BSPathingLocation
{
public:
    BSPathingLocation();

    uint64_t unk00;             // 00
    uint64_t unk08;             // 08
    uint64_t pNavMesh;             // 10
    uint64_t pNavMeshes;             // 18
    uint64_t spCell_pPtr;             // 20
    uint16_t usTriangle;             // 28
    uint8_t unk2A_0 : 1;        // 2A
    uint8_t bPreferred : 1;
    uint8_t unk2A_2 : 6;
    uint8_t uiClientData;              // 2B
    uint32_t unk2C;             // 2C
};

// src: PC_PDB_2019 0x14077b570
class PathingRequest
{
public:
    PathingRequest();
    virtual void Unk00();

    uint8_t unk08[0x7A];        // 08
    uint8_t unk82_0 : 1;        // 82
    uint8_t bClosePoint : 1;
    uint8_t unk82_2 : 6;
    uint8_t unk83[0xBD];        // 83
};

class PathingRequestClosePoint : public PathingRequest
{
public:
    PathingRequestClosePoint();
    virtual void Unk00();

    BSTSmartPointer<IValidateGoalFunctor> spValidGoalFunc;  // 140
    BSPathingLocation MinDistLoc;                           // 148
    float fMinDistance;                                     // 178
    float fMaxDistance;                                     // 17C
    bool bPreferredTrisOnly;                                // 180
    bool NonPreferredTrisOnly;                              // 181
    bool bStochastic;                                       // 182
    bool bSucceeded;                                        // 183
};

// src: PC_PDB_2019 0x14078e5e0
PathingRequestClosePoint::PathingRequestClosePoint() :
    fMinDistance(128.0f),
    fMaxDistance(2048.0f),
    bPreferredTrisOnly(false),
    NonPreferredTrisOnly(false),
    bStochastic(false),
    bSucceeded(false)
{
    BSPathingLocation* location = &MinDistLoc;
    location->bPreferred = 1;
    PathingRequest* request = this;
    request->bClosePoint = 1;
}
}   // namespace ns_PathingRequestClosePoint_ctor

// @f4 0x14078e650  shared/pathfinding/searches/PathingRequestClosePoint.cpp:55
extern "C" void PathingRequest_ctor_2(void* self, void* other);
extern "C" void BSPathingLocation_ctor_2(void* dst, void* src);
extern "C" void* PathingRequestClosePoint_vftable;

struct Cls {
    uint8_t unk00[0x140];
    void* unk140;
    uint8_t unk148[0x30];
    uint32_t unk178;
    uint32_t unk17c;
    uint8_t unk180;
    uint8_t unk181;
    uint8_t unk182;
    uint8_t unk183;
};

extern "C" Cls* PathingRequestClosePoint_ctor_2(Cls* self, Cls* other)
{
    PathingRequest_ctor_2(self, other);
    *reinterpret_cast<void**>(self) = &PathingRequestClosePoint_vftable;
    self->unk140 = other->unk140;
    void* rax = other->unk140;
    if (rax != nullptr) {
        _InterlockedIncrement(&reinterpret_cast<RefCounted*>(rax)->refCount);
    }
    BSPathingLocation_ctor_2(&self->unk148, &other->unk148);
    self->unk178 = other->unk178;
    self->unk17c = other->unk17c;
    self->unk180 = other->unk180;
    self->unk181 = other->unk181;
    self->unk182 = other->unk182;
    self->unk183 = other->unk183;
    return self;
}

// @f4 0x14078e700  shared/pathfinding/searches/PathingRequestClosePoint.cpp:64
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

template <class T>
struct NiPointer {
    __forceinline NiPointer& operator=(const NiPointer& rhs) {
        T* other = rhs.object;
        T* old = object;
        if (other != old) {
            if (other) {
                _InterlockedIncrement(&other->refCount);
            }
            object = other;
            if (old && !_InterlockedDecrement(&old->refCount)) {
                delete old;
            }
        }
        return *this;
    }

    T* object;
};

struct AnimState {
    void BSPathingLocation_operator_assign(const AnimState& other);

    uint8_t data[0x30];
};

struct GraphBase {
    void BSPathingRequest_CopyTo(GraphBase* target);

    uint8_t unk00[0x140];
};

struct GraphData : GraphBase {
    void PathingRequestClosePoint_CopyTo(GraphData* target);

    __forceinline void SetFirst(bool value) {
        first = value;
        if (value) {
            second = false;
        }
    }
    __forceinline void SetSecond(bool value) {
        second = value;
        if (value) {
            first = false;
        }
    }

    NiPointer<NiRefObject> graph;
    AnimState state;
    uint32_t value178;
    uint32_t value17c;
    bool first;
    bool second;
    bool flag182;
    bool flag183;
};

// Copies this graph's data into another.
void GraphData::PathingRequestClosePoint_CopyTo(GraphData* target) {
    BSPathingRequest_CopyTo(target);
    target->graph = graph;
    target->state.BSPathingLocation_operator_assign(state);
    target->value178 = value178;
    target->value17c = value17c;
    target->SetFirst(first);
    target->SetSecond(second);
    target->flag182 = flag182;
    target->flag183 = flag183;
}

// @f4 0x14078e7e0  shared/pathfinding/searches/PathingRequestClosePoint.cpp:138
class PathingRequestClosePoint_ValidateGoal_Check
{
public:
    virtual void Unk00();
    virtual bool Passes(); // 0x08
};

// Reasoned: the check at 0x140 (true without one).
struct PathingRequestClosePoint_ValidateGoal_Owner
{
    bool PathingRequestClosePoint_ValidateGoal();

    uint8_t               unk000[0x140];
    PathingRequestClosePoint_ValidateGoal_Check* check; // 0x140
};

bool PathingRequestClosePoint_ValidateGoal_Owner::PathingRequestClosePoint_ValidateGoal()
{
    if (check)
        return check->Passes();
    return true;
}

// @f4 0x14078e800  shared/pathfinding/searches/PathingRequestClosePoint.cpp:83
namespace ns_PathingRequestClosePoint_GetType {
extern int icrc_PathingRequestClosePoint;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingRequestClosePoint_GetType()
{
    if (icrc_PathingRequestClosePoint == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestClosePoint, "PathingRequestClosePoint", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_PathingRequestClosePoint;
}
}   // namespace ns_PathingRequestClosePoint_GetType

// @f4 0x14078e840  shared/pathfinding/searches/PathingRequestClosePoint.cpp:90
namespace ns_PathingRequestClosePoint_GetClassType {
extern int icrc_PathingRequestClosePoint;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingRequestClosePoint_GetClassType()
{
    if (icrc_PathingRequestClosePoint == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestClosePoint, "PathingRequestClosePoint", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_PathingRequestClosePoint;
}
}   // namespace ns_PathingRequestClosePoint_GetClassType

// @f4 0x14078e880  shared/pathfinding/searches/PathingRequestClosePoint.cpp:101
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
class DispatchInterface_44 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface_54 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t BSPathingLocation_Write(uint64_t, uint64_t);
class DispatchInterface_73 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface_8d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t PathingRequestClosePoint_Write(uint64_t self, uint64_t arStream)
{
    PathingRequest_Write();
    const float value3 = *reinterpret_cast<const float*>(self + 0x178);
    reinterpret_cast<DispatchInterface_23*>(arStream)->Invoke(value3);
    const float value6 = *reinterpret_cast<const float*>(self + 0x17c);
    reinterpret_cast<DispatchInterface_34*>(arStream)->Invoke(value6);
    const uint8_t value9 = *reinterpret_cast<const uint8_t*>(self + 0x180);
    reinterpret_cast<DispatchInterface_44*>(arStream)->Invoke(static_cast<uint32_t>(value9));
    const uint8_t value12 = *reinterpret_cast<const uint8_t*>(self + 0x181);
    reinterpret_cast<DispatchInterface_54*>(arStream)->Invoke(static_cast<uint32_t>(value12));
    BSPathingLocation_Write(self + 0x148, arStream);
    const uint8_t value16 = *reinterpret_cast<const uint8_t*>(self + 0x182);
    reinterpret_cast<DispatchInterface_73*>(arStream)->Invoke(static_cast<uint32_t>(value16));
    const uint8_t value19 = *reinterpret_cast<const uint8_t*>(self + 0x183);
    return reinterpret_cast<DispatchInterface_8d*>(arStream)->Invoke(static_cast<uint32_t>(value19));
}

// @f4 0x14078e920  shared/pathfinding/searches/PathingRequestClosePoint.cpp:119
class Arg1;
struct Object;
class Type2_140;

class Arg1
{

public:
	virtual void V0();
	virtual void V1(void*);
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10(void*);
};

struct Member148_Object
{
	char data[0x30];
};

struct Member178_Object
{
	char data[0x4];
};

struct Member17c_Object
{
	char data[0x4];
};

struct Member180_Object
{
	char data[0x1];
};

struct Member181_Object
{
	char data[0x1];
};

struct Member182_Object
{
	char data[0x1];
};

struct Member183_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x140];
	Type2_140* p140;
	Member148_Object k148;
	Member178_Object k178;
	Member17c_Object k17c;
	Member180_Object k180;
	Member181_Object k181;
	Member182_Object k182;
	Member183_Object k183;
};

class Type2_140
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

void PathingRequest_Read();
void BSPathingLocation_Read(void*, Arg1*);

void PathingRequestClosePoint_Read(Object* apThis, Arg1* apArg1)
{
	PathingRequest_Read();
	Type2_140* p1402 = apThis->p140;
	if (p1402)
	{
	apThis->p140 = 0;
	if (!_InterlockedDecrement(&p1402->u8))
	{
	p1402->V0(1);
	}
	}
	apArg1->V1(&apThis->k178);
	apArg1->V1(&apThis->k17c);
	apArg1->V10(&apThis->k180);
	apArg1->V10(&apThis->k181);
	BSPathingLocation_Read(&apThis->k148, apArg1);
	apArg1->V10(&apThis->k182);
	apArg1->V10(&apThis->k183);
}

// @f4 0x14078e9e0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_PathingRequestClosePoint {
class PathingRequestClosePoint;

template<class Goal, class Search> class CombatPathingRequestGeneric;

struct CreatorTable {};
struct PathingFactoryManager
{
    void* dispatch;
    CreatorTable creators;
};

template<class Request, unsigned Capacity> class BSTSmartPointerPathingFactoryManager;

PathingFactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();

template<class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual BSPathingRequest* Create();

    explicit AutoRegisterFactory(const uint32_t& type)
    {
        AutoRegisterFactory* factory = this;
        BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(&BSTSingletonImplicit_QInstance_BSPathingRequest()->creators, &type, &factory);
    }

private:
    friend void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(CreatorTable*, const uint32_t*, AutoRegisterFactory**);
};

template<class Request, class Manager>
struct AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<Request, BSPathingRequest>, Manager>
{
    typedef AutoRegisterFactory<BSTDerivedCreator<Request, BSPathingRequest>, Manager> Base;
public:
    virtual BSPathingRequest* Create();
    explicit AutoRegisterCreator(const uint32_t& type) : Base(type) {}
};

typedef BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64> PathingManager;
typedef AutoRegisterCreator<PathingRequestClosePoint, PathingManager> ClosePointCreator;

ClosePointCreator* AutoRegisterCreator_ctor_PathingRequestClosePoint(ClosePointCreator* creator, const uint32_t& arIdentifier)
{
    creator->ClosePointCreator::AutoRegisterCreator(arIdentifier);
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_PathingRequestClosePoint

// @f4 0x14078ea30  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_PathingRequestClosePoint {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestClosePoint;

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
AutoRegisterFactory<BSTDerivedCreator<PathingRequestClosePoint, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_PathingRequestClosePoint

// @f4 0x14078ea80  bspathfinding/bstpathingfactory.h:127
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestClosePoint {
extern const uint8_t AutoRegisterFactory_vftable_PathingRequestClosePoint;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_PathingRequestClosePoint;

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
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestClosePoint(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_PathingRequestClosePoint;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_BSPathingRequest()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_BSPathingRequest_64(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_PathingRequestClosePoint;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestClosePoint

// @f4 0x14078ebd0  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_PathingRequestClosePoint {
// A reference-counted object; slot 0 is its deleting destructor.
struct IValidateGoalFunctor {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer {
    IValidateGoalFunctor* object;

    SmartPointer* BSTSmartPointer_operator_assign_PathingRequestClosePoint(const SmartPointer& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer* SmartPointer::BSTSmartPointer_operator_assign_PathingRequestClosePoint(const SmartPointer& aRhs)
{
    IValidateGoalFunctor* newObject = aRhs.object;
    IValidateGoalFunctor* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->uiRefCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->uiRefCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_PathingRequestClosePoint

// @f4 0x14078ec10  bssystem/BSTSmartPointer.h:175
// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_PathingRequestClosePoint_2(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_PathingRequestClosePoint_2(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}

// @f4 0x14078ec90
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestClosePoint {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_PathingRequestClosePoint(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestClosePoint

// @f4 0x14078ece0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestClosePoint {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_PathingRequestClosePoint(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestClosePoint

// @f4 0x14078ed30
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestClosePoint {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestClosePoint(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestClosePoint

// @f4 0x14078ed80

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
//   BSTDerivedCreator<PathingRequestClosePoint, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestClosePoint_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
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

// @f4 0x14078edd0
namespace ns_PathingRequestClosePoint_scalar_deleting_dtor {
extern "C" void BSPathingLocation_dtor(void* self);
extern "C" void PathingRequest_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct PathingRequestClosePoint_scalar_deleting_dtor_Ref {
    void* vtable;
    volatile long refCount;
};

extern "C" void* PathingRequestClosePoint_scalar_deleting_dtor(void* self, uint32_t flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSPathingLocation_dtor(p + 0x148);

    PathingRequestClosePoint_scalar_deleting_dtor_Ref* ref = *reinterpret_cast<PathingRequestClosePoint_scalar_deleting_dtor_Ref**>(p + 0x140);
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            typedef void (*ReleaseFn)(PathingRequestClosePoint_scalar_deleting_dtor_Ref*, int);
            ReleaseFn fn = *reinterpret_cast<ReleaseFn*>(ref->vtable);
            fn(ref, 1);
        }
    }

    PathingRequest_dtor(self);

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }

    return self;
}
}   // namespace ns_PathingRequestClosePoint_scalar_deleting_dtor

// @f4 0x14078ee70  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_PathingRequestClosePoint_BSPathingRequest_Create {
class MemoryManager;
class PathingRequestClosePoint;
class BSPathingRequest;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern PathingRequestClosePoint* PathingRequestClosePoint_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<PathingRequestClosePoint, BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator();
    virtual PathingRequestClosePoint* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
PathingRequestClosePoint* BSTDerivedCreator<PathingRequestClosePoint, BSPathingRequest>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x188;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return PathingRequestClosePoint_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_PathingRequestClosePoint_BSPathingRequest_Create

// @f4 0x14078eec0  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_PathingRequestClosePoint_BSPathingRequest_Destroy(void*, BSPathingRequest* product)
{
    delete product;
}
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x14078eee0  shared/pathfinding/searches/PathingRequestClosePoint.h:67

extern "C" void PathingRequestClosePoint_SetValidateGoalFunctor(uint8_t* self, RefCounted** src)
{
    RefCounted* incoming = *src;
    RefCounted* current = *reinterpret_cast<RefCounted**>(self + 0x140);
    if (incoming == current) {
        return;
    }
    if (incoming != nullptr) {
        _InterlockedIncrement(&incoming->refCount);
    }
    *reinterpret_cast<RefCounted**>(self + 0x140) = incoming;
    if (current != nullptr) {
        if (_InterlockedDecrement(&current->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(current);
            typedef void (*ReleaseFunc)(RefCounted*, int);
            ReleaseFunc release = reinterpret_cast<ReleaseFunc>(vtbl[0]);
            release(current, 1);
        }
    }
}

// @f4 0x142a65e50  shared/pathfinding/searches/PathingRequestClosePoint.cpp:19
extern int icrc_PathingRequestClosePoint;
extern unsigned char autoRegisterPathingRequestClosePoint[];
void AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestClosePoint(void*, int);
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterPathingRequestClosePoint();

void init_autoRegisterPathingRequestClosePoint()
{
    if (icrc_PathingRequestClosePoint == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestClosePoint, "PathingRequestClosePoint", BSCRC32::FORCE_CASE_NONE, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestClosePoint(autoRegisterPathingRequestClosePoint, icrc_PathingRequestClosePoint);
    atexit_atonexit(atexit_autoRegisterPathingRequestClosePoint);
}

// @f4 0x142bbe340
namespace ns_atexit_autoRegisterPathingRequestClosePoint {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSPathingRequest_vftable;
extern void* autoRegisterPathingRequestClosePoint;

void atexit_autoRegisterPathingRequestClosePoint()
{
    autoRegisterPathingRequestClosePoint = &IBSTCreator_BSPathingRequest_vftable;
}
}   // namespace ns_atexit_autoRegisterPathingRequestClosePoint
