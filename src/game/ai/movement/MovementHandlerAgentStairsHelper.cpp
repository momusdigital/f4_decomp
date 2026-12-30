// Functions of game/ai/movement/MovementHandlerAgentStairsHelper in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "shared/CreatorObject.h"
#include "shared/FactoryBase.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/TwoPointers.h"
#include "BSFixedString.h"
#include "shared/MovementAgent.h"
#include "Actor.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/IMovementControllerRegisterInterface.h"

// @f4 0x140f3a780  bsmain/BSModelDB.h:365
TwoPointers* MovementHandlerAgentStairsHelper_lambda_3763db3e_ctor(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}

// @f4 0x140f3a7a0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool MovementHandlerAgentStairsHelper_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::MovementHandlerAgentStairsHelper_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140f3a7e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MovementHandlerAgentStairsHelper_lambda_3917b636_ctor {
// MovementHandlerAgentStairsHelper_lambda_3917b636_ctor: copy dword from arg2 to arg1, return arg1.
// src: reasoned â€” load/store/return-this shape (L42).
struct Self { int value; };
Self* MovementHandlerAgentStairsHelper_lambda_3917b636_ctor(Self* self, Self* _AeNewPriority) {
    self->value = _AeNewPriority->value;
    return self;
}
}   // namespace ns_MovementHandlerAgentStairsHelper_lambda_3917b636_ctor

// @f4 0x140f3a7f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MovementHandlerAgentStairsHelper_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool MovementHandlerAgentStairsHelper_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_MovementHandlerAgentStairsHelper_lambda_3917b636_operator_call

// @f4 0x140f3a840  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MovementHandlerAgentStairsHelper_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MovementHandlerAgentStairsHelper_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_MovementHandlerAgentStairsHelper_lambda_4b841932_operator_call

// @f4 0x140f3a890  game/ai/movement/MovementHandlerAgentStairsHelper.cpp:37
namespace ns_MovementHandlerAgentStairsHelper_ctor {
// MovementHandlerAgentStairsHelper: primary vtable at +0, IMovementHandlerAgent interface vtable at +0x18.  src: RTTI
struct MovementHandlerAgentStairsHelper {
    const void* const* vtable;
    uint8_t unk08[0x10];
    const void* const* interfaceVtable;
    Actor* pActor;
};

// vtables of MovementHandlerAgentStairsHelper and of its IMovementHandlerAgent subobject (src: RTTI)
extern const void* const MovementHandlerAgentStairsHelper_vftable_MovementAgent[];
extern const void* const MovementHandlerAgentStairsHelper_vftable_IMovementHandlerAgent[];
// base-class constructor
void MovementHandlerAgent_ctor(MovementHandlerAgentStairsHelper* object);

// src: RTTI: constructor of MovementHandlerAgentStairsHelper
MovementHandlerAgentStairsHelper* ConstructMovementHandlerAgentStairsHelper(MovementHandlerAgentStairsHelper* object)
{
    MovementHandlerAgent_ctor(object);
    object->vtable = MovementHandlerAgentStairsHelper_vftable_MovementAgent;
    object->interfaceVtable = MovementHandlerAgentStairsHelper_vftable_IMovementHandlerAgent;
    object->pActor = nullptr;
    return object;
}
}   // namespace ns_MovementHandlerAgentStairsHelper_ctor

// @f4 0x140f3a8f0  game/ai/movement/MovementHandlerAgentStairsHelper.cpp:50
namespace ns_MovementHandlerAgentStairsHelper_GetAgentType {
extern int S2_MovementHandlerAgentStairsHelper;
extern unsigned char typeString_MovementHandlerAgentStairsHelper[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementHandlerAgentStairsHelper_QClassAgentType_typeString();

void* MovementHandlerAgentStairsHelper_GetAgentType()
{
    if ((S2_MovementHandlerAgentStairsHelper & 1) == 0)
    {
        S2_MovementHandlerAgentStairsHelper = S2_MovementHandlerAgentStairsHelper | 1;
        BSFixedString_ctor_char(typeString_MovementHandlerAgentStairsHelper, "Stairs Helper");
        atexit_atonexit(atexit_MovementHandlerAgentStairsHelper_QClassAgentType_typeString);
    }
    return typeString_MovementHandlerAgentStairsHelper;
}
}   // namespace ns_MovementHandlerAgentStairsHelper_GetAgentType

// @f4 0x140f3a950  game/ai/movement/MovementHandlerAgentStairsHelper.cpp:58
namespace ns_MovementHandlerAgentStairsHelper_QClassAgentType {
extern int S2_MovementHandlerAgentStairsHelper;
extern unsigned char typeString_MovementHandlerAgentStairsHelper[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementHandlerAgentStairsHelper_QClassAgentType_typeString();

void* MovementHandlerAgentStairsHelper_QClassAgentType()
{
    if ((S2_MovementHandlerAgentStairsHelper & 1) == 0)
    {
        S2_MovementHandlerAgentStairsHelper = S2_MovementHandlerAgentStairsHelper | 1;
        BSFixedString_ctor_char(typeString_MovementHandlerAgentStairsHelper, "Stairs Helper");
        atexit_atonexit(atexit_MovementHandlerAgentStairsHelper_QClassAgentType_typeString);
    }
    return typeString_MovementHandlerAgentStairsHelper;
}
}   // namespace ns_MovementHandlerAgentStairsHelper_QClassAgentType

// @f4 0x140f3a9b0  game/ai/movement/MovementHandlerAgentStairsHelper.cpp:67
uint8_t MovementHandlerAgentStairsHelper_GetAgentSaveType()
{
    return 0x87;
}

// @f4 0x140f3a9c0  game/ai/movement/MovementHandlerAgentStairsHelper.cpp:75
uint8_t MovementHandlerAgentStairsHelper_QClassAgentSaveType()
{
    return 0x87;
}

// @f4 0x140f3a9d0  game/ai/movement/MovementHandlerAgentStairsHelper.cpp:83
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void MovementHandlerAgentStairsHelper_RegisterWithController(UnkObject* self, void* value) {
    self->unk28 = value;
}

// @f4 0x140f3a9e0  game/ai/movement/MovementHandlerAgentStairsHelper.cpp:91
namespace ns_MovementHandlerAgentStairsHelper_UnregisterWithController {
struct MovementHandlerAgentStairsHelper {
    void* f000; void* f008; void* f010; void* f018; void* f020;
    IMovementControllerRegisterInterface* pRegisterInterface;
};

// src: reasoned - field accessor at offset 0x28
void MovementHandlerAgentStairsHelper_UnregisterWithController(MovementHandlerAgentStairsHelper* self)
{
    self->pRegisterInterface = nullptr;
}
}   // namespace ns_MovementHandlerAgentStairsHelper_UnregisterWithController

// @f4 0x140f3a9f0  game/ai/movement/MovementHandlerAgentStairsHelper.cpp:99
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);

struct Cls {
    uint8_t unk00[0x10];
    void* obj10;
    uint8_t unk18[0x8];
    void* result20;
};

extern "C" void MovementHandlerAgentStairsHelper_Activate(Cls* self)
{
    void* obj = self->obj10;
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef uint32_t(__fastcall* Fn)(void*);
    uint32_t id = reinterpret_cast<Fn>(vtable[1])(obj);
    void* result = TESForm_GetFormByNumericID(id);
    if (result != nullptr && *(reinterpret_cast<uint8_t*>(result) + 0x1a) == 0x41) {
        self->result20 = result;
    } else {
        self->result20 = nullptr;
    }
}

// @f4 0x140f3aa40  game/ai/movement/MovementHandlerAgentStairsHelper.cpp:112
namespace ns_MovementHandlerAgentStairsHelper_UpdateSmallDelta {
extern char IMovementSetStaticAvoider_TypeString;
extern char IMovementQueryStaticAvoider_TypeString;
extern float fMinStairSpeedSC_uValue_str;
extern float real_40a00000;

class IMovementQueryStaticAvoider
{
public:
    virtual void v00();
    virtual void GetErrorTracker();
    virtual bool Query();               // +0x10
};

class IMovementSetStaticAvoider
{
public:
    virtual void v00();
    virtual void ResetErrorTracker();
    virtual void SetFlag(bool flag);    // +0x10
};

class IMovementState
{
public:
    virtual void v00();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void* GetInterface(const char* id);   // +0x18
};

struct Data
{
    char pad00[0x90];
    float f90;                          // 0x90
    char pad94[0xb4 - 0x94];
    float fb4;                          // 0xb4
};

struct Actor
{
    char pad00[0x41c];
    uint32_t id;                        // 0x41c
};

struct Target
{
    char pad00;
};

Actor* Actor_GetCharController(Target* target);
bool bhkUtilFunctions_GetMaterialIsStairs(uint32_t id);

class MovementHandlerAgentStairsHelper
{
public:
    virtual void v00();
    virtual void GetAgentType();
    virtual void UpdateSmallDelta(Data** data);

    bool IsActive()
    {
        if (target)
        {
            Actor* actor = Actor_GetCharController(target);
            if (actor && bhkUtilFunctions_GetMaterialIsStairs(actor->id))
                return true;
        }
        return false;
    }

    Target* target;           // 0x08
    IMovementState* owner;             // 0x10
};

void MovementHandlerAgentStairsHelper::UpdateSmallDelta(Data** arUpdateData)
{
    bool active = IsActive();
    if (owner)
    {
        IMovementSetStaticAvoider* a = (IMovementSetStaticAvoider*)owner->GetInterface(&IMovementSetStaticAvoider_TypeString);
        if (a)
            a->SetFlag(!active);
    }
    if (active)
    {
        float limit = fMinStairSpeedSC_uValue_str;
        float v = (*arUpdateData)->f90;
        if (v >= real_40a00000 && !(v >= limit))
            (*arUpdateData)->f90 = limit;
        if (owner)
        {
            IMovementQueryStaticAvoider* b = (IMovementQueryStaticAvoider*)owner->GetInterface(&IMovementQueryStaticAvoider_TypeString);
            if (b && b->Query())
            {
                if (limit > (*arUpdateData)->fb4)
                    (*arUpdateData)->fb4 = limit;
            }
        }
    }
}
}   // namespace ns_MovementHandlerAgentStairsHelper_UpdateSmallDelta

// @f4 0x140f3ab30  game/ai/movement/MovementHandlerAgentStairsHelper.cpp:153
namespace ns_MovementHandlerAgentStairsHelper_UpdateLargeDelta {
class MovementHandlerAgentStairsHelper;

// src: RTTI (slot 3 of MovementHandlerAgentStairsHelper's vtable); the function's name is not known. It does nothing (an empty virtual function).
void MovementHandlerAgentStairsHelper_UpdateLargeDelta(MovementHandlerAgentStairsHelper* object)
{
}
}   // namespace ns_MovementHandlerAgentStairsHelper_UpdateLargeDelta

// @f4 0x140f3ab40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MovementHandlerAgentStairsHelper_lambda_80a2d7c3_ctor {
// MovementHandlerAgentStairsHelper_lambda_80a2d7c3_ctor: copy dword from arg2 to arg1, return arg1.
// src: reasoned â€” load/store/return-this shape (L42).
struct Self { int value; };
Self* MovementHandlerAgentStairsHelper_lambda_80a2d7c3_ctor(Self* self, Self* _AeNewPriority) {
    self->value = _AeNewPriority->value;
    return self;
}
}   // namespace ns_MovementHandlerAgentStairsHelper_lambda_80a2d7c3_ctor

// @f4 0x140f3ab50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MovementHandlerAgentStairsHelper_lambda_80a2d7c3_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool MovementHandlerAgentStairsHelper_lambda_80a2d7c3_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_MovementHandlerAgentStairsHelper_lambda_80a2d7c3_operator_call

// @f4 0x140f3abd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MovementHandlerAgentStairsHelper_lambda_bb48f658_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool MovementHandlerAgentStairsHelper_lambda_bb48f658_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_MovementHandlerAgentStairsHelper_lambda_bb48f658_operator_call

// @f4 0x140f3ac60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MovementHandlerAgentStairsHelper_lambda_9fba8c49_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool MovementHandlerAgentStairsHelper_lambda_9fba8c49_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MovementHandlerAgentStairsHelper_lambda_9fba8c49_operator_call

// @f4 0x140f3ac80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MovementHandlerAgentStairsHelper_lambda_9fba8c49_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool MovementHandlerAgentStairsHelper_lambda_9fba8c49_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MovementHandlerAgentStairsHelper_lambda_9fba8c49_helper_func_cdecl

// @f4 0x140f3acd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MovementHandlerAgentStairsHelper_lambda_3a13a112_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MovementHandlerAgentStairsHelper_lambda_3a13a112_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_MovementHandlerAgentStairsHelper_lambda_3a13a112_operator_call

// @f4 0x140f3ad20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MovementHandlerAgentStairsHelper_lambda_3a13a112_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MovementHandlerAgentStairsHelper_lambda_3a13a112_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_MovementHandlerAgentStairsHelper_lambda_3a13a112_helper_func_cdecl

// @f4 0x140f3ad80  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentStairsHelper {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementHandlerAgentStairsHelper;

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
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent > {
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
class AutoRegisterCreator<MovementHandlerAgentStairsHelper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementHandlerAgentStairsHelper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentStairsHelper

// @f4 0x140f3add0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentStairsHelper {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentStairsHelper;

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
AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance_MovementAgent()->creators.BSTScatterTableBase_SetAtImpl_MovementAgent(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentStairsHelper

// @f4 0x140f3ae20  bspathfinding/MovementAgent.h:166
namespace ns_AutoRegisterMovementAgentCreator_MovementHandlerAgentStairsHelper_ctor {
// Vtables stored into the object during construction.
extern void* AutoRegisterFactory_vftable_MovementHandlerAgentStairsHelper;
extern void* AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentStairsHelper;

FactoryBase* BSTSingletonImplicit_QInstance_MovementAgent(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_MovementHandlerAgentStairsHelper_ctor(CreatorObject* object, void* arIdentifier, bool aucSaveType)
{
    object->vtable = &AutoRegisterFactory_vftable_MovementHandlerAgentStairsHelper;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementAgent(object);
    BSTScatterTableBase_SetAtImpl_MovementAgent(&base->field_08, arIdentifier, &self);
    object->vtable = &AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentStairsHelper;
    MovementAgent_RegisterSaveType(aucSaveType, arIdentifier);
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_MovementHandlerAgentStairsHelper_ctor

// @f4 0x140f3aef0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentStairsHelper {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementHandlerAgentStairsHelper;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentStairsHelper@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementHandlerAgentStairsHelper@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementHandlerAgentStairsHelper@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementHandlerAgentStairsHelper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<MovementHandlerAgentStairsHelper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<MovementHandlerAgentStairsHelper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<MovementHandlerAgentStairsHelper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentStairsHelper

// @f4 0x140f3af40
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentStairsHelper {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementHandlerAgentStairsHelper;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentStairsHelper@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementHandlerAgentStairsHelper@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentStairsHelper

// @f4 0x140f3af90
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentStairsHelper {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementHandlerAgentStairsHelper;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class T> struct AutoRegisterMovementAgentCreator;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentStairsHelper@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementHandlerAgentStairsHelper@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementHandlerAgentStairsHelper@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementHandlerAgentStairsHelper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterMovementAgentCreator@VMovementHandlerAgentStairsHelper@@@@)
template <>
struct AutoRegisterMovementAgentCreator<MovementHandlerAgentStairsHelper> : public AutoRegisterCreator<MovementHandlerAgentStairsHelper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterMovementAgentCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterMovementAgentCreator<MovementHandlerAgentStairsHelper>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterMovementAgentCreator<MovementHandlerAgentStairsHelper>* object, unsigned int flags)
{
    object->AutoRegisterMovementAgentCreator<MovementHandlerAgentStairsHelper>::~AutoRegisterMovementAgentCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentStairsHelper

// @f4 0x140f3afe0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentStairsHelper {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementAgent;

class MovementHandlerAgentStairsHelper;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentStairsHelper@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>* object, unsigned int flags)
{
    object->BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentStairsHelper

// @f4 0x140f3b030
namespace ns_MovementHandlerAgentStairsHelper_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// MovementHandlerAgentStairsHelper (src: RTTI)
struct MovementHandlerAgentStairsHelper {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
};

// src: RTTI vtable ??_7MovementHandlerAgentStairsHelper@@6B@
extern const void* const MovementHandlerAgentStairsHelper_vftable_MovementAgent[];
// src: RTTI vtable ??_7MovementHandlerAgentStairsHelper@@6BIMovementHandlerAgent@@@
extern const void* const MovementHandlerAgentStairsHelper_vftable_IMovementHandlerAgent[];
void MovementHandlerAgent_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the MovementHandlerAgentStairsHelper vtable)
MovementHandlerAgentStairsHelper* MovementHandlerAgentStairsHelper_ScalarDeletingDestructor(MovementHandlerAgentStairsHelper* object, uint32_t flags)
{
    object->vtable = MovementHandlerAgentStairsHelper_vftable_MovementAgent;
    object->vtableIMovementHandlerAgent = MovementHandlerAgentStairsHelper_vftable_IMovementHandlerAgent;
    MovementHandlerAgent_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_MovementHandlerAgentStairsHelper_scalar_deleting_dtor

// @f4 0x140f3b0a0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_MovementHandlerAgentStairsHelper_MovementAgent_Create {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

extern uint8_t MovementHandlerAgentStairsHelper_vftable_IMovementHandlerAgent[]; // the helper's default settings

class MovementHandlerAgentStairsHelper;
void MovementHandlerAgent_ctor(MovementHandlerAgentStairsHelper* helper) throw(); // base class constructor

// src: RTTI
class Actor;
class MovementHandlerAgentStairsHelper
{
public:
    // The base class constructor has no name to call it by yet, so this constructor installs the vtable and members.
    MovementHandlerAgentStairsHelper()
    {
        stairs = NULL;
        settings = MovementHandlerAgentStairsHelper_vftable_IMovementHandlerAgent;
    }
    virtual void unk00();

    uint8_t unk08[0x10];
    void*   settings; // 0x18
    Actor*   stairs;   // 0x20
    uint64_t pRegisterInterface;
};

// src: RTTI (BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>)
struct StairsHelperCreator
{
    virtual void Unk00();
    virtual MovementHandlerAgentStairsHelper* Create(); // slot 1
};

// Virtual slot 1: creates a stairs helper.
MovementHandlerAgentStairsHelper* StairsHelperCreator::Create()
{
    MovementHandlerAgentStairsHelper* helper =
        static_cast<MovementHandlerAgentStairsHelper*>(MemoryManager_Allocate(&MemoryManager::GetSingleton(), sizeof(MovementHandlerAgentStairsHelper), 0, false));
    if (helper)
    {
        MovementHandlerAgent_ctor(helper);
        helper->MovementHandlerAgentStairsHelper::MovementHandlerAgentStairsHelper();
        return helper;
    }
    return NULL;
}
}   // namespace ns_BSTDerivedCreator_MovementHandlerAgentStairsHelper_MovementAgent_Create

// @f4 0x140f3b120  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_MovementHandlerAgentStairsHelper_MovementAgent_Destroy {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementHandlerAgentStairsHelper;



// src: RTTI (.?AVMovementAgent@@)
class MovementAgent : public BSIntrusiveRefCounted {
public:
    virtual ~MovementAgent() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>* creator, MovementAgent* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_MovementHandlerAgentStairsHelper_MovementAgent_Destroy

// @f4 0x142aaf330  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentStairsHelper {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentStairsHelper();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentStairsHelper() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentStairsHelper);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentStairsHelper

// @f4 0x142aaf360  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MovementHandlerAgentStairsHelper()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142aaf370  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentStairsHelper {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentStairsHelper();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentStairsHelper()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentStairsHelper);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentStairsHelper

// @f4 0x142aaf380  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentStairsHelper {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentStairsHelper();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentStairsHelper()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentStairsHelper);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentStairsHelper

// @f4 0x142aaf390  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementHandlerAgentStairsHelper {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementHandlerAgentStairsHelper();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementHandlerAgentStairsHelper()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementHandlerAgentStairsHelper);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementHandlerAgentStairsHelper

// @f4 0x142aaf3a0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_MovementHandlerAgentStairsHelper {
extern float DEG_1_MovementHandlerAgentStairsHelper;
extern float real_41700000;
extern float DEG_15_MovementHandlerAgentStairsHelper;

void init_DEG_15_MovementHandlerAgentStairsHelper()
{
	DEG_15_MovementHandlerAgentStairsHelper = real_41700000 * DEG_1_MovementHandlerAgentStairsHelper;
}
}   // namespace ns_init_DEG_15_MovementHandlerAgentStairsHelper

// @f4 0x142aaf3c0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_MovementHandlerAgentStairsHelper {
extern float DEG_TO_RAD_MovementHandlerAgentStairsHelper;
extern float DEG_1_MovementHandlerAgentStairsHelper;

void init_DEG_1_MovementHandlerAgentStairsHelper()
{
    DEG_1_MovementHandlerAgentStairsHelper = DEG_TO_RAD_MovementHandlerAgentStairsHelper;
}
}   // namespace ns_init_DEG_1_MovementHandlerAgentStairsHelper

// @f4 0x142aaf3e0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_MovementHandlerAgentStairsHelper[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MovementHandlerAgentStairsHelper()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_MovementHandlerAgentStairsHelper, 0);
}

// @f4 0x142aaf510  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_MovementHandlerAgentStairsHelper {
extern float fHk2BSScaleSC_MovementHandlerAgentStairsHelper;
extern float fBS2HkScaleSC_MovementHandlerAgentStairsHelper;

float init_bhkConvert_fBS2HkScaleSC_MovementHandlerAgentStairsHelper()
{
    fBS2HkScaleSC_MovementHandlerAgentStairsHelper = 1.0f / fHk2BSScaleSC_MovementHandlerAgentStairsHelper;
    return 1.0f / fHk2BSScaleSC_MovementHandlerAgentStairsHelper;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_MovementHandlerAgentStairsHelper

// @f4 0x142aaf530  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentStairsHelper {
extern float DEG_15_MovementHandlerAgentStairsHelper;
extern float fMaxAngleToConsiderForwardC_MovementHandlerAgentStairsHelper;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentStairsHelper()
{
    fMaxAngleToConsiderForwardC_MovementHandlerAgentStairsHelper = DEG_15_MovementHandlerAgentStairsHelper;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentStairsHelper

// @f4 0x142aaf5c0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_MovementHandlerAgentStairsHelper {
extern float DEG_1_MovementHandlerAgentStairsHelper;
extern float fSmallAngleS_MovementHandlerAgentStairsHelper;

void init_Movement_Constants_fSmallAngleS_MovementHandlerAgentStairsHelper()
{
    fSmallAngleS_MovementHandlerAgentStairsHelper = DEG_1_MovementHandlerAgentStairsHelper;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementHandlerAgentStairsHelper

// @f4 0x142aaf5e0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentStairsHelper {
extern float DEG_1_MovementHandlerAgentStairsHelper;
extern float fSmallAngleSpeedS_MovementHandlerAgentStairsHelper;

void init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentStairsHelper()
{
    fSmallAngleSpeedS_MovementHandlerAgentStairsHelper = DEG_1_MovementHandlerAgentStairsHelper;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentStairsHelper

// @f4 0x142aaf600  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_MovementHandlerAgentStairsHelper {
extern float fBS2HkScaleSC_MovementHandlerAgentStairsHelper;
extern float vBS2HkScaleSC_MovementHandlerAgentStairsHelper;
extern float vBS2HkScaleSC_m128_f32_1_MovementHandlerAgentStairsHelper;
extern float vBS2HkScaleSC_m128_f32_2_MovementHandlerAgentStairsHelper;

void init_bhkConvert_vBS2HkScaleSC_MovementHandlerAgentStairsHelper()
{
	vBS2HkScaleSC_MovementHandlerAgentStairsHelper = fBS2HkScaleSC_MovementHandlerAgentStairsHelper;
	vBS2HkScaleSC_m128_f32_1_MovementHandlerAgentStairsHelper = fBS2HkScaleSC_MovementHandlerAgentStairsHelper;
	vBS2HkScaleSC_m128_f32_2_MovementHandlerAgentStairsHelper = fBS2HkScaleSC_MovementHandlerAgentStairsHelper;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_MovementHandlerAgentStairsHelper

// @f4 0x142aaf630  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_MovementHandlerAgentStairsHelper {
extern float fHk2BSScaleSC_MovementHandlerAgentStairsHelper;
extern float vHk2BSScaleSC_MovementHandlerAgentStairsHelper;
extern float vHk2BSScaleSC_m128_f32_1_MovementHandlerAgentStairsHelper;
extern float vHk2BSScaleSC_m128_f32_2_MovementHandlerAgentStairsHelper;

void init_bhkConvert_vHk2BSScaleSC_MovementHandlerAgentStairsHelper()
{
	vHk2BSScaleSC_MovementHandlerAgentStairsHelper = fHk2BSScaleSC_MovementHandlerAgentStairsHelper;
	vHk2BSScaleSC_m128_f32_1_MovementHandlerAgentStairsHelper = fHk2BSScaleSC_MovementHandlerAgentStairsHelper;
	vHk2BSScaleSC_m128_f32_2_MovementHandlerAgentStairsHelper = fHk2BSScaleSC_MovementHandlerAgentStairsHelper;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_MovementHandlerAgentStairsHelper

// @f4 0x142be53c0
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

// @f4 0x142be5420
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentStairsHelper {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentStairsHelper()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentStairsHelper

// @f4 0x142be5430
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentStairsHelper {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentStairsHelper()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentStairsHelper

// @f4 0x142be5440
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementHandlerAgentStairsHelper {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementHandlerAgentStairsHelper()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementHandlerAgentStairsHelper

// @f4 0x142be5450
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementHandlerAgentStairsHelper;

void atexit_autoRegisterMovementHandlerAgentStairsHelper()
{
    autoRegisterMovementHandlerAgentStairsHelper = &IBSTCreator_MovementAgent_vftable;
}

// @f4 0x142be54a0
namespace ns_atexit_MovementHandlerAgentStairsHelper_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementHandlerAgentStairsHelper;
void BSFixedString_dtor(void *object);

void atexit_MovementHandlerAgentStairsHelper_QClassAgentType_typeString() { BSFixedString_dtor(&typeString_MovementHandlerAgentStairsHelper); }
}   // namespace ns_atexit_MovementHandlerAgentStairsHelper_QClassAgentType_typeString
