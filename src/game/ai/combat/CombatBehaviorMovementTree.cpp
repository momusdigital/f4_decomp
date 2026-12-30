// Functions of game/ai/combat/CombatBehaviorMovementTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include <stdint.h>
#include "TESObjectREFR.h"
#include <string.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BehaviorThread.h"
#include "shared/Collector.h"
#include "shared/CombatBehaviorExpression.h"
#include "shared/CombatBehaviorFunc1.h"
#include "shared/CombatBlackboardMemberBase.h"
#include "shared/ConstructedObject.h"
#include "shared/HandleOwner.h"
#include "shared/InstancePool.h"
#include "shared/KeyObject.h"
#include "shared/ManagedObject.h"
#include "shared/PoolState.h"
#include "shared/Form.h"
#include "MagicTarget.h"
#include "shared/CombatBehaviorIdle.h"
#include "NiPointer.h"
#include "shared/FixedString.h"
#include "ActorState.h"
#include "Actor.h"
#include "BSTArray_inst.h"
#include "shared/CombatState.h"
#include "fields/CombatBehaviorThread.h"
#include "types/CombatBehaviorMovementIdle.h"
#include "AITimeStamp.h"
#include "types/OpNotEquals.h"
#include "types/OpOr.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/CombatBehaviorTreeWrapperNode.h"
#include "shared/CombatBehaviorAttacker.h"
#include "enums/BSContainer.h"

// @f4 0x141184510  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* CombatBehaviorMovementTree_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x141184530  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool CombatBehaviorMovementTree_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::CombatBehaviorMovementTree_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x141184570  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* CombatBehaviorMovementTree_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x141184580  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorMovementTree_lambda_3917b636_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool CombatBehaviorMovementTree_lambda_3917b636_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_CombatBehaviorMovementTree_lambda_3917b636_operator_call

// @f4 0x1411845d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorMovementTree_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorMovementTree_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorMovementTree_lambda_4b841932_operator_call

// @f4 0x141184660  game/ai/AIProcess.h:1380
namespace ns_CombatBehaviorMovementTree_lambda_1ec0991d_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* target);

int32_t CombatBehaviorMovementTree_lambda_1ec0991d_operator_call(void** owner)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_CombatBehaviorMovementTree_lambda_1ec0991d_operator_call

// @f4 0x141184690  game/ai/AIProcess.h:1395
namespace ns_CombatBehaviorMovementTree_lambda_40449e88_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* target);

int32_t CombatBehaviorMovementTree_lambda_40449e88_operator_call(void** owner)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_CombatBehaviorMovementTree_lambda_40449e88_operator_call

// @f4 0x141184b20  game/ai/combat/CombatBehaviorMovementTree.cpp:95
namespace ns_IsEquippingItem {
struct AIProcess;
struct Actor;
bool AIProcess_IsItemQueued(AIProcess *);
bool AIProcess_CurrentlyLoadingWeaponSet(AIProcess *);
bool Actor_CanDrawWeapon(Actor *);

// src: CommonLibF4 Actor::currentProcess and ActorState::weaponState.
struct EquipActorView {
  uint8_t referenceAndActorInterfaces[0x128];
  const void *stateVtable;
  uint32_t movementFlags;
  uint32_t equipmentFlags;
  uint8_t eventInterfacesAndActorData[0x300 - 0x138];
  AIProcess *currentProcess;
  bool WantsToDraw() const { return (equipmentFlags & 0x0eu) == 2; }
};
static_assert(offsetof(EquipActorView, currentProcess) == 0x300,
              "Actor process");

// src: callback negated by the combat movement tree's Wait for Equip node.
bool ShouldWaitForEquip(Actor *apActor) {
  const EquipActorView *state = reinterpret_cast<const EquipActorView *>(apActor);
  return AIProcess_IsItemQueued(state->currentProcess) ||
         AIProcess_CurrentlyLoadingWeaponSet(state->currentProcess) ||
         (state->WantsToDraw() && Actor_CanDrawWeapon(apActor));
}
}   // namespace ns_IsEquippingItem

// @f4 0x141185ca0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorMovementTree_lambda_3f0b0e5c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorMovementTree_lambda_3f0b0e5c_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorMovementTree_lambda_3f0b0e5c_operator_call

// @f4 0x141185d20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorMovementTree_lambda_12aaaba1_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorMovementTree_lambda_12aaaba1_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorMovementTree_lambda_12aaaba1_operator_call

// @f4 0x141185db0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorMovementTree_lambda_b7713add_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatBehaviorMovementTree_lambda_b7713add_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorMovementTree_lambda_b7713add_operator_call

// @f4 0x141185dd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorMovementTree_lambda_b7713add_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool CombatBehaviorMovementTree_lambda_b7713add_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorMovementTree_lambda_b7713add_helper_func_cdecl

// @f4 0x141185e20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorMovementTree_lambda_3ca133da_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorMovementTree_lambda_3ca133da_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorMovementTree_lambda_3ca133da_operator_call

// @f4 0x141185e70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorMovementTree_lambda_3ca133da_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorMovementTree_lambda_3ca133da_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorMovementTree_lambda_3ca133da_helper_func_cdecl

// @f4 0x141185f10  game/ai/AIProcess.h:1441
namespace ns_CombatBehaviorMovementTree_lambda_e0529cda_operator_call {
// src: modding community (TESForm, formType at 0x1A)
struct TESForm
{
    uint64_t vtable;
    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t formType;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* array, TESForm* const& form);

struct FormTypeFilter
{
    const uint8_t* formType;
    void** array;
};

uint32_t CombatBehaviorMovementTree_lambda_e0529cda_operator_call(const FormTypeFilter* filter, TESForm* const& arEquippedItem)
{
    if (arEquippedItem->formType == *filter->formType)
    {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*filter->array, arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorMovementTree_lambda_e0529cda_operator_call

// @f4 0x141185f50  game/ai/AIProcess.h:1453
namespace ns_CombatBehaviorMovementTree_lambda_aa75edd0_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int CombatBehaviorMovementTree_lambda_aa75edd0_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorMovementTree_lambda_aa75edd0_operator_call

// @f4 0x141185f90  game/ai/AIProcess.h:1441
namespace ns_CombatBehaviorMovementTree_lambda_f086e321_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t CombatBehaviorMovementTree_lambda_f086e321_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_CombatBehaviorMovementTree_lambda_f086e321_operator_call

// @f4 0x141185fc0  game/ai/combat/CombatBehavior.h:113
namespace ns_CombatBehaviorComposite_ctor_CombatBehaviorTrackTarget_float {
uint64_t CombatBehaviorIdle_ctor(uint64_t, float);
uint64_t CombatBehaviorTrackTarget_ctor(uint64_t, float, uint8_t);

extern float real_7f7fffff;

uint64_t CombatBehaviorComposite_ctor_CombatBehaviorTrackTarget_float(uint64_t self, uint64_t arArg)
{
    const float value1 = *reinterpret_cast<const float*>(arArg);
    CombatBehaviorIdle_ctor(self, value1);
    const float value3 = real_7f7fffff;
    CombatBehaviorTrackTarget_ctor(self + 0x8, value3, 1);
    return self;
}
}   // namespace ns_CombatBehaviorComposite_ctor_CombatBehaviorTrackTarget_float

// @f4 0x141185ff0  game/ai/combat/CombatBehaviorExpression.h:68
namespace ns_CombatBehaviorExpression_operator_ne {
enum FLY_STATE {
    kFlyStateNone = 0
};

struct MemberFuncExpr {
    void* pFunc;
};

struct BinaryExpr {
    MemberFuncExpr kLeft;
    FLY_STATE eRight;

    BinaryExpr(const MemberFuncExpr& arLeft, const FLY_STATE& arRight)
        : kLeft(arLeft), eRight(arRight) {}
};

struct BinaryExprWrapper {
    BinaryExpr kExpr;

    explicit BinaryExprWrapper(const BinaryExpr& arExpr) : kExpr(arExpr) {}
};

struct MemberExprWrapper {
    MemberFuncExpr kExpr;

    BinaryExprWrapper CombatBehaviorExpression_operator_ne(const FLY_STATE& arValue) const;
};

BinaryExprWrapper MemberExprWrapper::CombatBehaviorExpression_operator_ne(const FLY_STATE& arValue1) const {
    return BinaryExprWrapper(BinaryExpr(kExpr, arValue1));
}
}   // namespace ns_CombatBehaviorExpression_operator_ne

// @f4 0x141186020  game/ai/combat/CombatBehaviorExpression.h:37
namespace ns_CombatBehaviorBinaryExpression_operator_cast_unsigned_int_unsigned_int_OpNotEquals_OpOr {
class __single_inheritance ActorState
{
public:
    virtual ~ActorState();
};

class __multiple_inheritance Actor : public TESObjectREFR, public MagicTarget, public ActorState {};

enum FLY_STATE
{
};

class CombatBehaviorController
{
protected:
    static Actor* GetCurrentAttacker();
    template <class T, class F> friend class CombatBehaviorMemberFunc;
};

template <class T, class F>
class CombatBehaviorMemberFunc
{
public:
    F func;
    template <class R>
    R Evaluate() const
    {
        return (CombatBehaviorController::GetCurrentAttacker()->*func)();
    }
};

template<> template<> inline FLY_STATE
CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>::Evaluate<FLY_STATE>() const
{
    Actor* actor = CombatBehaviorController::GetCurrentAttacker();
    ActorState* state = actor ? reinterpret_cast<ActorState*>(reinterpret_cast<char*>(actor) + 0x128) : 0;
    return (state->*func)();
}
struct OpNotEquals
{
    template <class A, class B>
    static bool Eval(const A& a, const B& b) { return a != b; }
};

struct OpOr
{
    template <class A, class B>
    static bool Eval(const A& a, const B& b) { return a || b; }
};

template <class L, class R, class Op>
class CombatBehaviorBinaryExpression
{
public:
    L left;
    R right;
    bool Evaluate() const { return Op::Eval(left, right); }
    template<class T> operator T() const { return static_cast<T>(Evaluate()); }
};

template <class E>
class CombatBehaviorExpression
{
public:
    E expr;
    template <class T>
    operator T() const { return (T)expr.Evaluate(); }
};

typedef CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals> > FlyExpr;
typedef CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, FlyExpr, OpOr> > OrExpr;

template <>
inline bool CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals>::Evaluate() const
{
    return left.Evaluate<FLY_STATE>() != right;
}

template <>
inline bool CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, FlyExpr, OpOr>::Evaluate() const
{
    return left.Evaluate<bool>() || right.expr.Evaluate();
}

// src: PC_PDB_2019 0x141186020
typedef CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, FlyExpr, OpOr> OrNode;
template OrNode::operator unsigned int() const;
}   // namespace ns_CombatBehaviorBinaryExpression_operator_cast_unsigned_int_unsigned_int_OpNotEquals_OpOr

// @f4 0x141186080  game/ai/combat/CombatBehaviorExpression.h:37
namespace ns_CombatBehaviorBinaryExpression_operator_cast_unsigned_int_unsigned_int_FLY_STATE_OpNotEquals {
// Returns the current context.  src: reasoned name
extern "C" void* CombatBehaviorController_GetCurrentAttacker();

// The object.  src: reasoned name
struct Self
{
    int (*m_pfn0)(void* aArg);  // 0x00
    int m_u8;                   // 0x08
};

// Reports whether the call result differs from the stored value.
// src: reasoned name
int CombatBehaviorBinaryExpression_operator_cast_unsigned_int_unsigned_int_OpNotEquals(Self* self)
{
    void* p = CombatBehaviorController_GetCurrentAttacker();
    void* arg = p != NULL ? (char*)p + 0x128 : NULL;
    int result = self->m_pfn0(arg);
    return result != self->m_u8;
}
}   // namespace ns_CombatBehaviorBinaryExpression_operator_cast_unsigned_int_unsigned_int_FLY_STATE_OpNotEquals

// @f4 0x1411860c0  game/ai/combat/CombatBehaviorExpression.h:37
namespace ns_CombatBehaviorBinaryExpression_operator_cast_unsigned_int_unsigned_int_CombatInventory {
class CallbackInput;

// src: reasoned layout from this function: a value callback first, a limit at +8
struct FloatLimitOwner {
    float (*value)(CallbackInput* input);   // 00
    float limit;                             // 08
};

CallbackInput* CombatBehaviorController_GetCurrentCombatInventory(FloatLimitOwner* owner);   // the input for the callback

// src: the function's name is not known. Says whether the callback's value for CombatBehaviorController_GetCurrentCombatInventory(owner) exceeds the limit.
uint32_t CombatBehaviorBinaryExpression_operator_cast_unsigned_int_unsigned_int_CombatInventory(FloatLimitOwner* owner)
{
    return owner->value(CombatBehaviorController_GetCurrentCombatInventory(owner)) > owner->limit;
}
}   // namespace ns_CombatBehaviorBinaryExpression_operator_cast_unsigned_int_unsigned_int_CombatInventory

// @f4 0x1411860f0  game/ai/combat/CombatBehaviorExpression.h:37
namespace ns_CombatBehaviorBinaryExpression_operator_cast_unsigned_int_unsigned_int_CombatState_OpOr {
class CombatState {};
class __multiple_inheritance Actor;

extern "C" CombatState* CombatBehaviorController_GetCurrentCombatState();

template <class Object, class Member>
class CombatBehaviorMemberFunc;

class CombatBehaviorController {
protected:
    static Actor* GetCurrentAttacker();

    template <class Object, class Member>
    friend class CombatBehaviorMemberFunc;
};

template <class Object, class Member>
class CombatBehaviorMemberFunc {
public:
    bool operator()() const
    {
        const Object* object = GetObject(static_cast<Object*>(0));
        return (object->*function)();
    }

private:
    static const CombatState* GetObject(CombatState*) { return CombatBehaviorController_GetCurrentCombatState(); }
    static const Actor* GetObject(Actor*) { return CombatBehaviorController::GetCurrentAttacker(); }

    Member function;
};

template <class Value>
class CombatBehaviorExpression {
public:
    bool operator()() const { return value(); }

private:
    Value value;
};

struct OpOr {
    template <class Result, class Left, class Right>
    static bool Apply(const Left& left, const Right& right)
    {
        return left() || right();
    }
};

template <class Left, class Right, class Operation>
class CombatBehaviorBinaryExpression {
public:
    template <class Result>
    operator Result() const;

private:
    Left left;
    Right right;
};

typedef CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const> StateMember;
typedef CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const> ActorMember;
typedef CombatBehaviorBinaryExpression<StateMember, CombatBehaviorExpression<ActorMember>, OpOr> EitherPredicate;

// src: PC_PDB_2019 0x1411860f0
template <>
template <>
EitherPredicate::operator unsigned() const
{
    return OpOr::Apply<unsigned>(left, right);
}
}   // namespace ns_CombatBehaviorBinaryExpression_operator_cast_unsigned_int_unsigned_int_CombatState_OpOr

// @f4 0x141186140  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_OpNotEquals_OpOr {
class __single_inheritance ActorState
{
public:
    virtual ~ActorState();
};

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    uint8_t referenceData[0x120];
};

class __multiple_inheritance Actor : public TESObjectREFR, public ActorState
{
};

enum FLY_STATE
{
};

class CombatBehaviorController
{
protected:
    static Actor* GetCurrentAttacker();
    template <class T, class F> friend class CombatBehaviorMemberFunc;
};

template <class T, class F>
class CombatBehaviorMemberFunc
{
public:
    F func;
    template <class R>
    R Evaluate() const
    {
        return (CombatBehaviorController::GetCurrentAttacker()->*func)();
    }
};

struct OpNotEquals
{
    template <class A, class B>
    static bool Eval(const A& a, const B& b) { return a != b; }
};

struct OpOr
{
    template <class A, class B>
    static bool Eval(const A& a, const B& b) { return a || b; }
};

template <class L, class R, class Op>
class CombatBehaviorBinaryExpression
{
public:
    L left;
    R right;
    bool Evaluate() const { return Op::Eval(left, right); }
};

template <class E>
class CombatBehaviorExpression
{
public:
    E expr;
    template <class T>
    operator T() const { return (T)expr.Evaluate(); }
};

typedef CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals> > FlyExpr;
typedef CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, FlyExpr, OpOr> > OrExpr;

template <>
inline bool CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals>::Evaluate() const
{
    return left.Evaluate<FLY_STATE>() != right;
}

template <>
inline bool CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, FlyExpr, OpOr>::Evaluate() const
{
    return left.Evaluate<bool>() || right.expr.Evaluate();
}

// src: PC_PDB_2019 0x141186140
template OrExpr::operator unsigned int() const;
}   // namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_OpNotEquals_OpOr

// @f4 0x1411861a0  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_FLY_STATE_OpNotEquals {
char *CombatBehaviorController_GetCurrentAttacker(void *object);

struct Handler {
  int32_t (*callback)(char *value);
  int32_t expected;
};

int32_t CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_OpNotEquals(Handler *object) {
  char *result = CombatBehaviorController_GetCurrentAttacker(object);
  char *value = result ? result + 0x128 : nullptr;
  return object->callback(value) != object->expected;
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_FLY_STATE_OpNotEquals

// @f4 0x1411861e0  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_OpGreaterThan {
class CallbackInput;

// src: reasoned layout from this function: a value callback first, a limit at +8
struct FloatLimitOwner {
    float (*value)(CallbackInput* input);   // 00
    float limit;                             // 08
};

CallbackInput* CombatBehaviorController_GetCurrentCombatInventory(FloatLimitOwner* owner);   // the input for the callback

// src: the function's name is not known. Says whether the callback's value for CombatBehaviorController_GetCurrentCombatInventory(owner) exceeds the limit.
uint32_t CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_OpGreaterThan(FloatLimitOwner* owner)
{
    return owner->value(CombatBehaviorController_GetCurrentCombatInventory(owner)) > owner->limit;
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_OpGreaterThan

// @f4 0x141186210  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatState_OpOr {
struct Context;

Context* CombatBehaviorController_GetCurrentCombatState();
char* CombatBehaviorController_GetCurrentAttacker();

// A pair of predicates: the first is tested against the current context, the
// second against an object found at a stored offset from the current target.
struct Checker
{
    bool (*test)(Context*);
    bool (*testTarget)(void*);
    int targetOffset;

    int CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_OpOr();
};

// Returns 1 when either predicate passes, 0 otherwise.
int Checker::CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_OpOr()
{
    return (bool)((test(CombatBehaviorController_GetCurrentCombatState()) || testTarget(CombatBehaviorController_GetCurrentAttacker() + targetOffset)) ? 1 : 0);
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatState_OpOr

// @f4 0x141186260  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorFunc1 {
class CallbackInput;

// src: reasoned layout from this function: a test callback first, the object it is given at +8
struct SubjectCallbackOwner {
    bool (*test)(CallbackInput* input);   // 00
    uint8_t subject[8];                    // 08
};

CallbackInput* CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(void* subject);   // the input for the test

// src: the function's name is not known. Returns the owner's callback applied to CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(owner + 8).
uint32_t CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorFunc1(SubjectCallbackOwner* owner)
{
    return owner->test(CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(owner->subject));
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorFunc1

// @f4 0x141186280  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorUnaryExpression_CombatBehaviorFunc1 {
class CallbackInput;

// src: reasoned layout from this function: a test callback first, the object it is given at +8
struct NegatedSubjectOwner {
    bool (*test)(CallbackInput* input);   // 00
    uint8_t subject[8];                    // 08
};

CallbackInput* CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(void* subject);   // the input for the test

// src: the function's name is not known. Returns 1 when the owner's callback fails for CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(owner + 8), else 0.
uint32_t CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorUnaryExpression_CombatBehaviorFunc1(NegatedSubjectOwner* owner)
{
    return owner->test(CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(owner->subject)) ? 0 : 1;
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorUnaryExpression_CombatBehaviorFunc1

// @f4 0x1411862b0  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorUnaryExpression_OpNot {
// src: reasoned layout from this function: a test callback first, then the offset into CombatBehaviorController_GetCurrentAttacker's result it is given
struct NegatedOffsetOwner {
    bool (*test)(uint8_t* input);   // 00
    int32_t offset;                  // 08
};

uint8_t* CombatBehaviorController_GetCurrentAttacker(NegatedOffsetOwner* owner);   // the base the offset applies to

// src: the function's name is not known. Returns 1 when the owner's callback fails for CombatBehaviorController_GetCurrentAttacker(owner) plus the
// owner's offset, else 0.
uint32_t CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorUnaryExpression_OpNot(NegatedOffsetOwner* owner)
{
    return owner->test(CombatBehaviorController_GetCurrentAttacker(owner) + owner->offset) ? 0 : 1;
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorUnaryExpression_OpNot

// @f4 0x1411862e0  game/ai/combat/CombatBehaviorExpression.h:99
namespace ns_CombatBehaviorFunc1_operator_cast_unsigned_int_unsigned_int_bool {
class CallbackInput;

// src: reasoned layout from this function: a test callback first, the object it is given at +8
struct SubjectCallbackOwner {
    bool (*test)(CallbackInput* input);   // 00
    uint8_t subject[8];                    // 08
};

CallbackInput* CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(void* subject);   // the input for the test

// src: the function's name is not known. Returns the owner's callback applied to CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(owner + 8).
uint32_t CombatBehaviorFunc1_operator_cast_unsigned_int_unsigned_int(SubjectCallbackOwner* owner)
{
    return owner->test(CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(owner->subject));
}
}   // namespace ns_CombatBehaviorFunc1_operator_cast_unsigned_int_unsigned_int_bool

// @f4 0x141186300  game/ai/combat/CombatBehaviorExpression.h:50
namespace ns_CombatBehaviorUnaryExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorFunc1 {
class CallbackInput;

// src: reasoned layout from this function: a test callback first, the object it is given at +8
struct NegatedSubjectOwner {
    bool (*test)(CallbackInput* input);   // 00
    uint8_t subject[8];                    // 08
};

CallbackInput* CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(void* subject);   // the input for the test

// src: the function's name is not known. Returns 1 when the owner's callback fails for CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(owner + 8), else 0.
uint32_t CombatBehaviorUnaryExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorFunc1(NegatedSubjectOwner* owner)
{
    return owner->test(CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(owner->subject)) ? 0 : 1;
}
}   // namespace ns_CombatBehaviorUnaryExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorFunc1

// @f4 0x141186330  game/ai/combat/CombatBehaviorExpression.h:50
namespace ns_CombatBehaviorUnaryExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorMemberFunc_Actor {
// src: reasoned layout from this function: a test callback first, then the offset into CombatBehaviorController_GetCurrentAttacker's result it is given
struct NegatedOffsetOwner {
    bool (*test)(uint8_t* input);   // 00
    int32_t offset;                  // 08
};

uint8_t* CombatBehaviorController_GetCurrentAttacker(NegatedOffsetOwner* owner);   // the base the offset applies to

// src: the function's name is not known. Returns 1 when the owner's callback fails for CombatBehaviorController_GetCurrentAttacker(owner) plus the
// owner's offset, else 0.
uint32_t CombatBehaviorUnaryExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorMemberFunc_Actor(NegatedOffsetOwner* owner)
{
    return owner->test(CombatBehaviorController_GetCurrentAttacker(owner) + owner->offset) ? 0 : 1;
}
}   // namespace ns_CombatBehaviorUnaryExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorMemberFunc_Actor

// @f4 0x141186360  game/ai/combat/CombatBehaviorExpression.h:144
namespace ns_CombatBehaviorMemberFunc_operator_cast_float_float {
void* CombatBehaviorController_GetCurrentCombatInventory(void* apArg1);

void CombatBehaviorMemberFunc_operator_cast_float_float(void* apArg1)
{
    void* result = CombatBehaviorController_GetCurrentCombatInventory(apArg1);
    void* (*funcPtr)(void*) = reinterpret_cast<void*(*)(void*)>(*reinterpret_cast<void**>(apArg1));
    funcPtr(result);
}
}   // namespace ns_CombatBehaviorMemberFunc_operator_cast_float_float

// @f4 0x141186380  game/ai/combat/CombatBehaviorExpression.h:70
namespace ns_CombatBehaviorExpression_operator_gt_CombatInventory {
struct ValueField
{
    float value;
    uint8_t unknown004[4];
};

struct Value
{
    uint64_t unknown000;
    ValueField value008;
};

Value* CombatBehaviorExpression_operator_gt(Value* object, Value* output, const float* arValue1)
{
    Value result;
    result.unknown000 = object->unknown000;
    result.value008.value = *arValue1;
    output->unknown000 = result.unknown000;
    output->value008 = result.value008;
    return output;
}
}   // namespace ns_CombatBehaviorExpression_operator_gt_CombatInventory

// @f4 0x141186400  game/ai/combat/CombatBehaviorTree.h:72
void CombatBehaviorTree_AddValueNodeT_OpNotEquals(void* apThis);

void* CombatBehaviorTree_AddValueNode_OpNotEquals(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_OpNotEquals(apThis);
	return apThis;
}

// @f4 0x141186420  game/ai/combat/CombatBehaviorTree.h:72
void CombatBehaviorTree_AddValueNodeT_CombatInventory(void* apThis);

void* CombatBehaviorTree_AddValueNode_CombatInventory(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_CombatInventory(apThis);
	return apThis;
}

// @f4 0x141186440  game/ai/combat/CombatBehaviorTree.h:72
void CombatBehaviorTree_AddValueNodeT_CombatState_OpOr(void* apThis);

void* CombatBehaviorTree_AddValueNode_CombatState_OpOr(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_CombatState_OpOr(apThis);
	return apThis;
}

// @f4 0x141186460  game/ai/combat/CombatBehaviorTree.h:72
void CombatBehaviorTree_AddValueNodeT_CombatBehaviorFunc1_Actor_CombatBehaviorAttacker(void* apThis);

void* CombatBehaviorTree_AddValueNode_CombatBehaviorFunc1_Actor_CombatBehaviorAttacker(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_CombatBehaviorFunc1_Actor_CombatBehaviorAttacker(apThis);
	return apThis;
}

// @f4 0x141186480  game/ai/combat/CombatBehaviorTree.h:72
void CombatBehaviorTree_AddValueNodeT_uint_CombatBehaviorUnaryExpression(void* apThis);

void* CombatBehaviorTree_AddValueNode_CombatBehaviorUnaryExpression(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_uint_CombatBehaviorUnaryExpression(apThis);
	return apThis;
}

// @f4 0x1411864a0  game/ai/combat/CombatBehaviorTree.h:72
void CombatBehaviorTree_AddValueNodeT_CombatBehaviorUnaryExpression_OpNot(void* apThis);

void* CombatBehaviorTree_AddValueNode_CombatBehaviorUnaryExpression_OpNot(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_CombatBehaviorUnaryExpression_OpNot(apThis);
	return apThis;
}

// @f4 0x141186ad0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorMovementTree {
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t CombatBehaviorIdle_ctor(uint64_t, float);
uint64_t CombatBehaviorTrackTarget_ctor(uint64_t, float, uint8_t);

extern float real_3e800000;
extern float real_7f7fffff;

uint64_t CombatBehaviorStack_Allocate_CombatBehaviorMovementTree(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    CombatBehaviorStack_CheckBuffer(arg1, (value1 + 16));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (value1 + 16);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value3;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value3) + value7) == 0) {
        return arg2;
    }
    const float value8 = real_3e800000;
    CombatBehaviorIdle_ctor((static_cast<uint64_t>(value3) + value7), value8);
    const float value10 = real_7f7fffff;
    CombatBehaviorTrackTarget_ctor((static_cast<uint64_t>(value3) + value7) + 0x8, value10, 1);
    return arg2;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorMovementTree

// @f4 0x141186b40  game/ai/combat/CombatBehaviorStack.inl:86
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorComposite_CombatBehaviorMovementIdle_CombatBehaviorTrackTarget_float {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorIdle_ctor(void* self, float value);
extern "C" void CombatBehaviorTrackTarget_ctor(void* self, float value, bool flag);
extern "C" float real_7f7fffff;

struct Cls {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" void* CombatBehaviorStack_Allocate_CombatBehaviorComposite_CombatBehaviorMovementIdle_CombatBehaviorTrackTarget_float(Cls* self, void** out, float* arData1)
{
    uint32_t old = self->unk0c;
    uint32_t newSize = old + 0x10;
    CombatBehaviorStack_CheckBuffer(self, newSize);
    uint32_t prev = self->unk0c;
    self->unk0c = newSize;
    *out = self;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(out) + 8) = prev;
    uint8_t* ptr = static_cast<uint8_t*>(self->data) + prev;
    if (ptr != nullptr) {
        CombatBehaviorIdle_ctor(ptr, *arData1);
        CombatBehaviorTrackTarget_ctor(ptr + 8, real_7f7fffff, true);
    }
    return out;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorComposite_CombatBehaviorMovementIdle_CombatBehaviorTrackTarget_float

// @f4 0x141186bc0  game/ai/combat/CombatBehaviorStack.inl:86
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorIdle_SettingT {
struct Buf
{
    char* data;     // 0x00
    uint32_t pad8;  // 0x08
    uint32_t size;  // 0x0c
};

struct Ref
{
    Buf* buf;
    uint32_t offset;
};

struct Source
{
    float (*get)(void* ctx);
    void* ctx;
};

void CombatBehaviorStack_CheckBuffer(Buf* buf, uint32_t newSize);
void CombatBehaviorIdle_ctor(void* dst, float value);

Ref* CombatBehaviorStack_Allocate_CombatBehaviorIdle(Buf* buf, Ref* out, Source* arData1)
{
    uint32_t newSize = buf->size + 8;
    CombatBehaviorStack_CheckBuffer(buf, newSize);
    uint32_t oldSize = buf->size;
    buf->size = newSize;
    out->buf = buf;
    out->offset = oldSize;
    char* dst = buf->data + oldSize;
    if (dst)
        CombatBehaviorIdle_ctor(dst, arData1->get(arData1->ctx));
    return out;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorIdle_SettingT

// @f4 0x141186c30  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorWaitForCondition {
void CombatBehaviorStack_CheckBuffer(void* object, int value);

struct Object
{
    uint8_t unknown000[0xc];
    int unknown00c;
};

struct Record
{
    Object* object;
    int unknown008;
};

Record* CombatBehaviorStack_Allocate_CombatBehaviorWaitForCondition(Object* object, Record* record)
{
    int nextValue = object->unknown00c + 4;
    CombatBehaviorStack_CheckBuffer(object, nextValue);
    int oldValue = object->unknown00c;
    record->object = object;
    record->unknown008 = oldValue;
    object->unknown00c = nextValue;
    return record;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorWaitForCondition

// @f4 0x141186c80  game/ai/combat/CombatBehaviorExpression.h:27
namespace ns_OpOr_Apply_CombatBehaviorBinaryExpression {
char* CombatBehaviorController_GetCurrentAttacker() throw();

struct Predicate
{
    bool (*test)(void* target);     // 0x00
    int adjust;                     // 0x08

    bool OpOr_Apply_CombatBehaviorBinaryExpression(struct Compare* other);
};

struct Compare
{
    int (*get)(void* target);       // 0x00
    int expected;                   // 0x08
};

bool Predicate::OpOr_Apply_CombatBehaviorBinaryExpression(Compare* arValue2)
{
    char* base = CombatBehaviorController_GetCurrentAttacker();
    if (!test(base + adjust))
    {
        char* actor = CombatBehaviorController_GetCurrentAttacker();
        void* target = actor ? actor + 0x128 : 0;
        if (arValue2->get(target) == arValue2->expected)
            return false;
    }
    return true;
}
}   // namespace ns_OpOr_Apply_CombatBehaviorBinaryExpression

// @f4 0x141186ce0  game/ai/combat/CombatBehaviorExpression.h:23
namespace ns_OpNotEquals_Apply {
struct Data
{
    uint8_t unk000[0x128];
    uint8_t value[8]; // 0x128
};

struct Object;
Data* CombatBehaviorController_GetCurrentAttacker(Object* object, const int32_t* key);

// A predicate: compares a computed value against the key.
struct Object
{
    bool OpNotEquals_Apply(const int32_t* key);

    int32_t (*compute)(void* value); // 0x00
};

bool Object::OpNotEquals_Apply(const int32_t* arValue2)
{
    Data* data = CombatBehaviorController_GetCurrentAttacker(this, arValue2);
    return compute(data ? data->value : NULL) != *arValue2;
}
}   // namespace ns_OpNotEquals_Apply

// @f4 0x141186d30  game/ai/combat/CombatBehaviorExpression.h:25
namespace ns_OpGreaterThan_Apply_CombatInventory {
// Returns the argument for the callback.  src: reasoned name
extern "C" void* CombatBehaviorController_GetCurrentCombatInventory(void* aSelf);

// The object holding the callback.  src: reasoned name
struct Self
{
    float (*m_pfn0)(void* aArg);  // 0x00
};

// Reports whether the callback's value exceeds the threshold.
// src: reasoned name
bool OpGreaterThan_Apply_CombatInventory(Self* arValue1, float* arValue2)
{
    void* arg = CombatBehaviorController_GetCurrentCombatInventory(arValue1);
    float result = arValue1->m_pfn0(arg);
    return result > *arValue2;
}
}   // namespace ns_OpGreaterThan_Apply_CombatInventory

// @f4 0x141186d60  game/ai/combat/CombatBehaviorExpression.h:27
namespace ns_OpOr_Apply_CombatState {
class __single_inheritance FirstSource;
class __multiple_inheritance SecondSource;

typedef bool (FirstSource::*FirstPredicate)();
typedef bool (SecondSource::*SecondPredicate)();

FirstSource* CombatBehaviorController_GetCurrentCombatState();
SecondSource* CombatBehaviorController_GetCurrentAttacker();

bool OpOr_Apply_CombatState(const FirstPredicate& arValue1, const SecondPredicate& arValue2)
{
    if ((CombatBehaviorController_GetCurrentCombatState()->*arValue1)() || (CombatBehaviorController_GetCurrentAttacker()->*arValue2)())
        return true;
    return false;
}
}   // namespace ns_OpOr_Apply_CombatState

// @f4 0x141186dc0  game/ai/combat/CombatBehaviorTree.inl:109
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorMovementIdle_CombatBehaviorTrackTarget {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
// Vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorIdle, float>.
extern char CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorTrackTarget;

// A behaviour-tree node: its vtable and the value copied from the caller.
struct CombatBehaviorTreeNode {
    const void* vtable;
    uint8_t gap_08[0x20];
    uint32_t value;
};

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool aligned);
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* node);

// Allocates a 0x30-byte node, runs the base initialiser on it, installs the node's vtable and copies a value.
CombatBehaviorTreeNode* CombatBehaviorTree_CreateObject_CombatBehaviorTrackTarget(const uint32_t* arData1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    CombatBehaviorTreeNode* node = static_cast<CombatBehaviorTreeNode*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false));
    if (node != 0)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorTrackTarget;
        node->value = *arData1;
        return node;
    }

    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorMovementIdle_CombatBehaviorTrackTarget

// @f4 0x141186e40  game/ai/combat/CombatBehaviorTree.inl:109
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorIdle_SettingT {
struct MemoryManager;
struct IdleBehavior;
struct FloatSetting;

struct IdleDurationExpression
{
    float (*readSetting)(FloatSetting* setting);
    FloatSetting* setting;
};

struct BehaviorNode
{
    const void* vtable;
    BehaviorNode* parent;
    BehaviorNode* sibling;
    IdleBehavior* behavior;
    uint64_t nodeState;
    IdleDurationExpression duration;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorIdle_SettingT[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void CombatBehaviorTreeNode_ctor(BehaviorNode* node);

inline void* AllocateNode(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

BehaviorNode* CombatBehaviorTree_CreateObject_CombatBehaviorIdle(const IdleDurationExpression& arData1)
{
    BehaviorNode* node = static_cast<BehaviorNode*>(AllocateNode(sizeof(BehaviorNode)));
    if (node)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorIdle_SettingT;
        node->duration.readSetting = arData1.readSetting;
        node->duration.setting = arData1.setting;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorIdle_SettingT

// @f4 0x141186ed0  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorWaitForCondition {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorWaitForCondition;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorWaitForCondition>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorWaitForCondition

// @f4 0x141186f40  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorComposite {

class CombatTrackTargetAimController;

class CombatBehaviorTrackTarget {
public:
    ~CombatBehaviorTrackTarget();

private:
    CombatTrackTargetAimController* aimController;
};

template <class First, class Second>
class CombatBehaviorComposite {
    First first;
    Second second;
};

class CombatBehaviorStack {
public:
    template <class Object>
    void Deallocate();

private:
    char* buffer;
    uint32_t capacity;
    uint32_t used;
};

typedef CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget> IdleAndTrack;

// src: PC_PDB_2019 0x141186f40
template <>
void CombatBehaviorStack::Deallocate<IdleAndTrack>()
{
    const uint32_t size = sizeof(IdleAndTrack);
    reinterpret_cast<IdleAndTrack*>(buffer + (used - size))->~IdleAndTrack();
    used -= size;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorComposite

// @f4 0x141186fe0  game/ai/combat/CombatBlackboard.inl:126
namespace ns_CombatBlackboard_Remove_AITimeStamp {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};


// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};


typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};

// src: PC_PDB_2019
class CombatBehaviorStack
{
public:
    // Address of the value stored at auiOffset.  src: reasoned name
    void* GetData(uint32_t auiOffset) const { return pBuffer + auiOffset; }

    char* pBuffer;              // 00
    uint32_t uiSize;            // 08
    uint32_t uiCapacity;        // 0c
};

// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    void Remove(const CombatBlackboardKey<T>& arKey);

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    BSReadWriteLock Lock;           // 40
    uint32_t uiFlags;               // 48
};

// src: PC_PDB_2019 0x141186fe0
template <>
void CombatBlackboard::Remove<AITimeStamp>(const CombatBlackboardKey<AITimeStamp>& arKey)
{
    BSAutoWriteLock lock(&Lock);
    uint32_t uiOffset;
    if (Map.m_table.GetAt(&arKey, uiOffset)) {
        if (!(uiOffset & 0xf0000000)) {
            arKey.Destroy(Stack.GetData(uiOffset));
            Map.m_table.SetAt(&arKey, uiOffset | 0xf0000000);
        }
    }
    lock.Release();
}
}   // namespace ns_CombatBlackboard_Remove_AITimeStamp

// @f4 0x1411871c0  game/ai/combat/CombatBehavior.h:112
namespace ns_CombatBehaviorComposite_ctor_CombatBehaviorTrackTarget {
uint64_t CombatBehaviorIdle_ctor(uint64_t, float);
uint64_t CombatBehaviorTrackTarget_ctor(uint64_t, float, uint8_t);

extern float real_3e800000;
extern float real_7f7fffff;

uint64_t CombatBehaviorComposite_ctor_CombatBehaviorTrackTarget(uint64_t self)
{
    const float value1 = real_3e800000;
    CombatBehaviorIdle_ctor(self, value1);
    const float value3 = real_7f7fffff;
    CombatBehaviorTrackTarget_ctor(self + 0x8, value3, 1);
    return self;
}
}   // namespace ns_CombatBehaviorComposite_ctor_CombatBehaviorTrackTarget

// @f4 0x1411872f0  game/ai/combat/CombatBehaviorTreeNode.h:110
namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorTrackTarget {
// CombatBehaviorTreeNodeObject1<T, float>: a behavior tree node object holding one float argument.  src: RTTI CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>
struct CombatBehaviorTreeNodeObject1_CombatBehaviorComposite_CombatBehaviorMovementIdle_CombatBehaviorTrackTarget_float {
    const void* const* vtable;
    uint8_t node[0x20];
    float arg1;
};

// vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (src: RTTI)
extern const void* const CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorTrackTarget[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (base node, own vtable, the float argument)
CombatBehaviorTreeNodeObject1_CombatBehaviorComposite_CombatBehaviorMovementIdle_CombatBehaviorTrackTarget_float* ConstructCombatBehaviorTreeNodeObject1_CombatBehaviorComposite_CombatBehaviorMovementIdle_CombatBehaviorTrackTarget_float(CombatBehaviorTreeNodeObject1_CombatBehaviorComposite_CombatBehaviorMovementIdle_CombatBehaviorTrackTarget_float* object, const float& arData1)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorTrackTarget;
    object->arg1 = arData1;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorTrackTarget

// @f4 0x141187330  game/ai/combat/CombatBehaviorTreeNode.h:110
namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorIdle_SettingT {
struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
};

struct Source
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void CombatBehaviorTreeNode_ctor(Object* apThis, Source* apOther);
extern void* CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorIdle_SettingT[];

Object* CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorIdle_SettingT(Object* apThis, Source* arData1)
{
	CombatBehaviorTreeNode_ctor(apThis, arData1);
	apThis->pVtable = CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorIdle_SettingT;
	apThis->u28 = arData1->u0;
	apThis->u30 = arData1->u8;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorIdle_SettingT

// @f4 0x141187370
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorWaitForCondition_ctor {
// Base constructor of the object.
void CombatBehaviorTreeNode_ctor(ConstructedObject* object);

extern const char CombatBehaviorTreeNodeObject_CombatBehaviorWaitForCondition_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* CombatBehaviorTreeNodeObject_CombatBehaviorWaitForCondition_ctor(ConstructedObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObject_CombatBehaviorWaitForCondition_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorWaitForCondition_ctor

// @f4 0x1411873a0
namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorTrackTarget {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorTrackTarget[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorTrackTarget();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorTrackTarget()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorTrackTarget;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorTrackTarget

// @f4 0x1411873d0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitForCondition_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitForCondition_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitForCondition_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitForCondition_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitForCondition_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitForCondition_ctor

// @f4 0x141187400  game/ai/combat/CombatBehaviorTreeNode.h:281
namespace ns_CombatBehaviorTreeValueNodeT_ctor_OpNotEquals {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned __int64 u48;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
};

extern void* CombatBehaviorTreeValueNodeT_vftable_OpNotEquals[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeValueNodeT_ctor_FLY_STATE(Object* apThis, Arg1* arValue, unsigned __int64 apNode)
{
	CombatBehaviorTreeNode_ctor();
	apThis->u28 = apNode;
	apThis->pVtable = CombatBehaviorTreeValueNodeT_vftable_OpNotEquals;
	apThis->u30 = arValue->u0;
	apThis->u38 = arValue->u8;
	apThis->u40 = arValue->u10;
	apThis->u48 = arValue->u18;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_ctor_OpNotEquals

// @f4 0x141187460  game/ai/combat/CombatBehaviorTreeNode.h:281
namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatInventory {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc16 {
    void* function;
    uintptr_t adjustor;
};
struct LocalCombatBehaviorTreeValueNodeT {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc16 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const CombatBehaviorTreeValueNodeT_vftable_CombatInventory[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$CombatBehaviorMemberFunc@VCombatInventory@@P81@EBAMXZ@@MUOpGreaterThan@@@@@@@@6B@
LocalCombatBehaviorTreeValueNodeT* ConstructCombatBehaviorTreeValueNodeT(LocalCombatBehaviorTreeValueNodeT* object, const CombatBehaviorExpressionMemberFunc16& arValue, void* apNode)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = apNode;
    object->vtable = CombatBehaviorTreeValueNodeT_vftable_CombatInventory;
    object->expression = arValue;
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatInventory

// @f4 0x1411874b0  game/ai/combat/CombatBehaviorTreeNode.h:281
namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatState_OpOr {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};

extern void* CombatBehaviorTreeValueNodeT_vftable_CombatState_OpOr[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeValueNodeT_ctor_CombatState_Actor(Object* apThis, Arg1* arValue, unsigned __int64 apNode)
{
	CombatBehaviorTreeNode_ctor();
	apThis->u28 = apNode;
	apThis->pVtable = CombatBehaviorTreeValueNodeT_vftable_CombatState_OpOr;
	apThis->u30 = arValue->u0;
	apThis->u38 = arValue->u8;
	apThis->u40 = arValue->u10;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatState_OpOr

// @f4 0x141187510  game/ai/combat/CombatBehaviorTreeNode.h:281
namespace ns_CombatBehaviorTreeValueNodeT_ctor_uint_CombatBehaviorFunc1 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc16 {
    void* function;
    uintptr_t adjustor;
};
struct LocalCombatBehaviorTreeValueNodeT {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc16 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const CombatBehaviorTreeValueNodeT_vftable_uint_CombatBehaviorExpression_CombatBehaviorFunc1[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NPEAVActor@@@ZVCombatBehaviorAttacker@CombatBehaviorTree@@@@@@@@6B@
LocalCombatBehaviorTreeValueNodeT* ConstructCombatBehaviorTreeValueNodeT(LocalCombatBehaviorTreeValueNodeT* object, const CombatBehaviorExpressionMemberFunc16& arValue, void* apNode)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = apNode;
    object->vtable = CombatBehaviorTreeValueNodeT_vftable_uint_CombatBehaviorExpression_CombatBehaviorFunc1;
    object->expression = arValue;
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_ctor_uint_CombatBehaviorFunc1

// @f4 0x141187560  game/ai/combat/CombatBehaviorTreeNode.h:281
namespace ns_CombatBehaviorTreeValueNodeT_ctor_uint_CombatBehaviorUnaryExpression {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc16 {
    void* function;
    uintptr_t adjustor;
};
struct LocalCombatBehaviorTreeValueNodeT {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc16 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const CombatBehaviorTreeValueNodeT_vftable_uint_CombatBehaviorExpression_CombatBehaviorUnaryExpression[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorUnaryExpression@V?$CombatBehaviorFunc1@P6A_NPEAVActor@@@ZVCombatBehaviorAttacker@CombatBehaviorTree@@@@UOpNot@@@@@@@@6B@
LocalCombatBehaviorTreeValueNodeT* ConstructCombatBehaviorTreeValueNodeT(LocalCombatBehaviorTreeValueNodeT* object, const CombatBehaviorExpressionMemberFunc16& arValue, void* apNode)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = apNode;
    object->vtable = CombatBehaviorTreeValueNodeT_vftable_uint_CombatBehaviorExpression_CombatBehaviorUnaryExpression;
    object->expression = arValue;
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_ctor_uint_CombatBehaviorUnaryExpression

// @f4 0x1411875b0  game/ai/combat/CombatBehaviorTreeNode.h:281
namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorUnaryExpression_OpNot {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc16 {
    void* function;
    uintptr_t adjustor;
};
struct LocalCombatBehaviorTreeValueNodeT {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc16 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorUnaryExpression_OpNot[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorUnaryExpression@V?$CombatBehaviorMemberFunc@VActor@@P81@EBA_NXZ@@UOpNot@@@@@@@@6B@
LocalCombatBehaviorTreeValueNodeT* ConstructCombatBehaviorTreeValueNodeT(LocalCombatBehaviorTreeValueNodeT* object, const CombatBehaviorExpressionMemberFunc16& arValue, void* apNode)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = apNode;
    object->vtable = CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorUnaryExpression_OpNot;
    object->expression = arValue;
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorUnaryExpression_OpNot

// @f4 0x141187640  game/ai/combat/CombatBehaviorMovementTree.cpp:104
namespace ns_CombatBehaviorTreeMovement_ctor {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeMovement {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeMovement (src: RTTI)
extern const void* const CombatBehaviorTreeMovement_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "Movement": constructor of CombatBehaviorTreeMovement
CombatBehaviorTreeMovement* ConstructCombatBehaviorTreeMovement(CombatBehaviorTreeMovement* tree)
{
    CombatBehaviorTree_ctor(tree, "Movement");
    tree->vtable = CombatBehaviorTreeMovement_vftable;
    return tree;
}
}   // namespace ns_CombatBehaviorTreeMovement_ctor

// @f4 0x141187780
namespace ns_CombatBehaviorComposite_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void CombatBehaviorTrackTarget_dtor(void*, int);

void* CombatBehaviorComposite_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorTrackTarget_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_CombatBehaviorComposite_scalar_deleting_dtor

// @f4 0x1411877e0
namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorTrackTarget {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorMovementIdle;

class CombatBehaviorTrackTarget;

template <class T0, class T1> class CombatBehaviorComposite;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject1<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>, float>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>, float>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>, float>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@V?$CombatBehaviorComposite@VCombatBehaviorMovementIdle@@VCombatBehaviorTrackTarget@@@@M@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>, float>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorTrackTarget

// @f4 0x141187840
namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorIdle_SettingT {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorIdle;

class GameSettingCollection;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorFunc1;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

template <class T> class SettingT;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject1<CombatBehaviorIdle, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*>>>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorIdle, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorIdle, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*>>>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorIdle@@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6AMPEAV?$SettingT@VGameSettingCollection@@@@@ZPEAV1@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorIdle, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorIdle_SettingT

// @f4 0x1411878a0
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorWaitForCondition {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorWaitForCondition;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorWaitForCondition>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorWaitForCondition>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorWaitForCondition>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorWaitForCondition@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorWaitForCondition>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorWaitForCondition

// @f4 0x141187900
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorMovementTree {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorMovementIdle;

class CombatBehaviorTrackTarget;

template <class T0, class T1> class CombatBehaviorComposite;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@V?$CombatBehaviorComposite@VCombatBehaviorMovementIdle@@VCombatBehaviorTrackTarget@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorMovementTree

// @f4 0x141187960
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorWaitForCondition {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorWaitForCondition;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForCondition>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForCondition>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForCondition>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorWaitForCondition@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForCondition>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorWaitForCondition

// @f4 0x1411879c0
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_OpNotEquals {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class ActorState;

enum FLY_STATE : int;

struct OpNotEquals;

struct OpOr;

template <class T0, class T1, class T2> class CombatBehaviorBinaryExpression;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals>>, OpOr>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals>>, OpOr>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals>>, OpOr>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$CombatBehaviorMemberFunc@VActor@@P81@EBA_NXZ@@V?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$CombatBehaviorMemberFunc@VActor@@P8ActorState@@EBA?AW4FLY_STATE@@XZ@@W4FLY_STATE@@UOpNotEquals@@@@@@UOpOr@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpNotEquals>>, OpOr>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_OpNotEquals

// @f4 0x141187a20
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatInventory {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventory;

struct OpGreaterThan;

template <class T0, class T1, class T2> class CombatBehaviorBinaryExpression;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>, float, OpGreaterThan>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>, float, OpGreaterThan>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>, float, OpGreaterThan>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$CombatBehaviorMemberFunc@VCombatInventory@@P81@EBAMXZ@@MUOpGreaterThan@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const>, float, OpGreaterThan>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatInventory

// @f4 0x141187a80
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatState_OpOr {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class CombatState;

struct OpOr;

template <class T0, class T1, class T2> class CombatBehaviorBinaryExpression;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>, OpOr>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>, OpOr>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>, OpOr>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$CombatBehaviorMemberFunc@VCombatState@@P81@EBA_NXZ@@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VActor@@P81@EBA_NXZ@@@@UOpOr@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>, OpOr>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatState_OpOr

// @f4 0x141187ae0
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorExpression_CombatBehaviorFunc1 {
// CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorFunc1_Actor: deleting destructor. Runs the destructor body, then returns the object to its pool when bit 0 of
// a_flags asks for it, setting the pool up first if that has not happened yet.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

class CombatValueNode
{
public:
    virtual CombatValueNode* CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorFunc1_Actor(unsigned int a_flags);

    void CombatBehaviorTreeNode_dtor();
};

CombatValueNode* CombatValueNode::CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorFunc1_Actor(unsigned int a_flags)
{
    CombatBehaviorTreeNode_dtor();
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorExpression_CombatBehaviorFunc1

// @f4 0x141187b40
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorMovementTree {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorUnaryExpression_CombatBehaviorFunc1(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorMovementTree

// @f4 0x141187ba0
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorUnaryExpression_OpNot {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

struct OpNot;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

template <class T0, class T1> class CombatBehaviorUnaryExpression;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, OpNot>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, OpNot>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, OpNot>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorUnaryExpression@V?$CombatBehaviorMemberFunc@VActor@@P81@EBA_NXZ@@UOpNot@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, OpNot>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorUnaryExpression_OpNot

// @f4 0x141187c00  game/ai/combat/CombatBehavior.inl:39
namespace ns_CombatBehaviorComposite_Abort_CombatBehaviorTrackTarget {
// CombatBehaviorComposite_Abort_CombatBehaviorTrackTarget: runs CombatBehaviorThread_Ascend on the thread's current context, and once more when that context's state at
// +0x14C is 1. The context is a thread-local placeholder global; its type is a private stand-in.

struct ThreadContext
{
    uint8_t unknown000[0x14C];
    int32_t state;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(ThreadContext* context);

void CombatBehaviorComposite_Abort_CombatBehaviorTrackTarget()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    if (CombatBehaviorController_pCurrentThread->state == 1)
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorComposite_Abort_CombatBehaviorTrackTarget

// @f4 0x141187c50  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorTrackTarget {
struct CombatTask;

struct CombatContext
{
    uint64_t behaviorState[39];
    CombatTask* activeTask;
    CombatTask* previousTask;
    uint32_t flags;
    uint32_t taskState;
};

extern __declspec(thread) CombatContext* CombatBehaviorController_pCurrentThread;
void CombatBehaviorThread_Ascend(CombatContext* context);

void CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorTrackTarget()
{
    CombatContext*& context = CombatBehaviorController_pCurrentThread;
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    if (context->taskState == 1)
        return CombatBehaviorThread_Ascend(context);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorTrackTarget

// @f4 0x141187ca0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitForCondition_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorWaitForCondition;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForCondition>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForCondition>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitForCondition_Abort

// @f4 0x141187cd0  game/ai/combat/CombatBehavior.inl:17
namespace ns_CombatBehaviorComposite_Enter_CombatBehaviorTrackTarget {
void CombatBehaviorMovementIdle_Enter();

void CombatBehaviorComposite_Enter_CombatBehaviorTrackTarget(void)
{
    CombatBehaviorMovementIdle_Enter();
    return;
}
}   // namespace ns_CombatBehaviorComposite_Enter_CombatBehaviorTrackTarget

// @f4 0x141187ce0  game/ai/combat/CombatBehaviorTreeNode.inl:107
namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorTrackTarget {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorIdle_ctor(void* self, float value);
extern "C" void CombatBehaviorTrackTarget_ctor(void* self, float value, bool flag);
extern "C" void CombatBehaviorMovementIdle_Enter(void* self);
extern "C" float real_7f7fffff;

struct CombatBehaviorThread {
    void* Stack_pBuffer;
    uint8_t unk08[4];
    uint32_t Stack_uiSize;
    uint8_t unk10[0x110];
    uint32_t uiStackPosition;
};

struct Cls_b {
    uint8_t unk00[0x28];
    float unk28;
};

extern "C" void CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorTrackTarget(Cls_b* self, CombatBehaviorThread* apThread)
{
    uint32_t ebx = apThread->Stack_uiSize + 0x10;
    CombatBehaviorStack_CheckBuffer(apThread, ebx);
    uint32_t eax = apThread->Stack_uiSize;
    apThread->Stack_uiSize = ebx;
    uint8_t* rbx = reinterpret_cast<uint8_t*>(apThread->Stack_pBuffer) + eax;
    if (rbx != nullptr) {
        CombatBehaviorIdle_ctor(rbx, self->unk28);
        CombatBehaviorTrackTarget_ctor(rbx + 8, real_7f7fffff, true);
    }
    CombatBehaviorMovementIdle_Enter(reinterpret_cast<uint8_t*>(apThread->Stack_pBuffer) + apThread->uiStackPosition);
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorTrackTarget

// @f4 0x141187d50  game/ai/combat/CombatBehaviorTreeNode.inl:107
// Appends the value produced by a node's expression to that node's value array.
// src: RTTI (CombatBehaviorTreeNodeObject1<CombatBehaviorIdle,
//   CombatBehaviorExpression<CombatBehaviorFunc1<SettingT<GameSettingCollection>*(void)>>>),
//   virtual slot 2
struct CombatBehaviorNode {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    float (*const evaluate)(void* context); // 0x28
    void* const context;                    // 0x30
};

struct ValueArray {
    void* data;        // 0x00
    uint32_t capacity; // 0x08
    uint32_t size;     // 0x0c
};

extern "C" {
void CombatBehaviorStack_CheckBuffer(ValueArray* array, uint32_t needed);
void CombatBehaviorIdle_ctor(void* slot, float value);
}

void AppendEvaluatedValue(CombatBehaviorNode* self, ValueArray* array)
{
    uint32_t newSize = array->size + 8;
    CombatBehaviorStack_CheckBuffer(array, newSize);
    uint32_t index = array->size;
    array->size = newSize;
    void* slot = (char*)array->data + index;
    if (slot) {
        float value = self->evaluate(self->context);
        CombatBehaviorIdle_ctor(slot, value);
    }
}

// @f4 0x141187db0  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorWaitForCondition_Enter {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObject_CombatBehaviorWaitForCondition_Enter(void* apArg1, void* apThread)
{
    int offset = *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize;
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apThread, offset);
    *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorWaitForCondition_Enter

// @f4 0x141187df0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorTrackTarget {


// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
};

// src: RTTI (class key)
class CombatBehaviorMovementIdle {
};

// A behavior that keeps watching a target.  src: RTTI (name); layout src: reasoned (8 bytes)
class CombatBehaviorTrackTarget {
public:
    ~CombatBehaviorTrackTarget() { CombatBehaviorTrackTarget_dtor(); }

    // CombatBehaviorTrackTarget::~CombatBehaviorTrackTarget(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorTrackTarget_dtor();

    uint64_t data;
};

// Two behaviors run together.  src: RTTI (name); layout src: reasoned (the second behavior at +8)
template <class First, class Second>
class CombatBehaviorComposite {
public:
    First first;
    uint8_t pad[8 - sizeof(First)];
    Second second;
};

// The part of a behavior tree node that keeps its behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the node: destroys its behavior object on top of the thread's stack.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>::Exit(CombatBehaviorThread* apThread)
{
    CombatBehaviorStack& stack = apThread->stack;
    reinterpret_cast<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>*>(stack.buffer + (stack.size - static_cast<uint32_t>(sizeof(CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>))))->~CombatBehaviorComposite();
    stack.size -= sizeof(CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorTrackTarget

// @f4 0x141187e20  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitForCondition_Exit {
// The byte buffer the combat behavior tree evaluates expressions on: a
// growable block of values with its capacity and used size in bytes.
struct CombatBehaviorValueStack {
    void* data;
    uint32_t capacity;
    uint32_t size;
};

class CombatBehaviorWaitForCondition;

// src: RTTI (CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForCondition>)
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    virtual void Exit(CombatBehaviorValueStack* stack);
};

// Discards the four-byte value on top of the evaluation stack.
template <class T>
void CombatBehaviorTreeNodeObjectBase<T>::Exit(CombatBehaviorValueStack* apThread) {
    apThread->size -= 4;
}

template class CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForCondition>;
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitForCondition_Exit

// @f4 0x141187e30  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorTrackTarget {

extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard;
extern FixedString CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorComposite_CombatBehaviorTrackTarget;

void BSFixedString_ctor_char(FixedString* string, const char* text);
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorComposite_CombatBehaviorTrackTarget();
void atexit_atonexit(void (*cleanup)());

const FixedString* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorTrackTarget()
{
    FixedString* nodeName = &CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorComposite_CombatBehaviorTrackTarget;
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard & 1))
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard |= 1;
        BSFixedString_ctor_char(nodeName, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorComposite_CombatBehaviorTrackTarget);
    }
    return nodeName;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorTrackTarget

// @f4 0x141187e90  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorWaitForCondition {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWaitForCondition;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitForCondition[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitForCondition();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorWaitForCondition()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWaitForCondition & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWaitForCondition = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWaitForCondition | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitForCondition, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitForCondition);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitForCondition;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorWaitForCondition

// @f4 0x141187ef0  game/ai/combat/CombatBehaviorFlowControl.inl:277
namespace ns_CombatBehaviorDynamicSelector_ConditionalChildSelector_GetSelectedNode {
class CombatBehaviorTreeNode;
class ConditionalChildSelector;
template <class T> class CombatBehaviorDynamicSelector {
public:
    static const CombatBehaviorTreeNode* GetSelectedNode();
};
extern __declspec(thread) void* CombatBehaviorController_pCurrentThread;
struct NodeArray {
    void* first;
    void* second;
    unsigned int flags;
    CombatBehaviorTreeNode** nodes;
};
// src: PC_PDB_2019 0x141187ef0
template <> const CombatBehaviorTreeNode* CombatBehaviorDynamicSelector<ConditionalChildSelector>::GetSelectedNode()
{
    char* context = static_cast<char*>(CombatBehaviorController_pCurrentThread);
    if (*reinterpret_cast<int*>(context + 0x190)) {
        NodeArray* array = *(*reinterpret_cast<unsigned*>(context + 0x168) & 0x80000000 ? reinterpret_cast<NodeArray**>(context + 0x170) : *reinterpret_cast<NodeArray***>(context + 0x170));
        return *(array->flags & 0x80000000 ? reinterpret_cast<CombatBehaviorTreeNode**>(&array->nodes) : array->nodes);
    }
    return 0;
}
}   // namespace ns_CombatBehaviorDynamicSelector_ConditionalChildSelector_GetSelectedNode

// @f4 0x141187f50  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorTrackTarget {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorComposite_CombatBehaviorTrackTarget[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorComposite_CombatBehaviorTrackTarget();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorTrackTarget()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard = CombatBehaviorTreeNodeObjectBase_local_static_guard | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorComposite_CombatBehaviorTrackTarget, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorComposite_CombatBehaviorTrackTarget);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorComposite_CombatBehaviorTrackTarget;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorTrackTarget

// @f4 0x141187fb0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitForCondition_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWaitForCondition;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitForCondition[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitForCondition();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitForCondition_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWaitForCondition & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWaitForCondition = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWaitForCondition | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitForCondition, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitForCondition);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitForCondition;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitForCondition_GetType

// @f4 0x141188010  game/ai/combat/CombatBehaviorTreeNode.h:283
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_OpNotEquals {




// src: PC_PDB_2019 0x1410c0ca0
class CombatBehaviorController
{
    template <class Object, class Member> friend class CombatBehaviorMemberFunc;

protected:
    static Actor* GetCurrentAttacker();
};

// src: PC_PDB_2019 0x141188010
enum FLY_STATE : int;

template <class Object, class Member>
class CombatBehaviorMemberFunc;

template <class Object, class Result, class MemberClass>
class CombatBehaviorMemberFunc<Object, Result (MemberClass::*)() const>
{
public:
    Result (MemberClass::*function)() const; // src: reasoned from the stored member function call

    Result Evaluate() const // src: reasoned from evaluation against the current attacker
    {
        Object* attacker = CombatBehaviorController::GetCurrentAttacker();
        MemberClass* receiver = attacker ? &static_cast<MemberClass&>(*attacker) : nullptr;
        return (receiver->*function)();
    }
};

template <class Left, class Right, class Operation>
class CombatBehaviorBinaryExpression
{
public:
    Left left;   // src: reasoned from operand evaluation order
    Right right;
};


class CombatBehaviorTreeNode
{
protected:
    virtual ~CombatBehaviorTreeNode();

    CombatBehaviorTreeNode* parent;
    BSFixedString name;
    BSTArray<CombatBehaviorTreeNode*, BSTArrayHeapAllocator> children;
};

template <class Value, class Expression>
class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeNode
{
public:
    virtual Value GetValue() const;

private:
    Expression valueExpression; // src: reasoned from the expression stored on the node
};

typedef CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const> AttackerPredicate;
typedef CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const> AttackerFlyState;
typedef CombatBehaviorExpression<CombatBehaviorBinaryExpression<AttackerFlyState, FLY_STATE, OpNotEquals>> FlyStateComparison;
typedef CombatBehaviorExpression<CombatBehaviorBinaryExpression<AttackerPredicate, FlyStateComparison, OpOr>> MovementCondition;

// src: PC_PDB_2019 0x141188010
template <>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, MovementCondition>::GetValue() const
{
    const MovementCondition& condition = valueExpression;
    const AttackerPredicate& predicate = condition.expression.left;
    const FlyStateComparison& flyState = condition.expression.right;

    int result;
    if (predicate.Evaluate() || flyState.expression.left.Evaluate() != flyState.expression.right)
        result = 1;
    else
        result = 0;

    // Q14: The expression result is narrowed before conversion to the node's value type.
    return static_cast<uint8_t>(result);
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_OpNotEquals

// @f4 0x141188070  game/ai/combat/CombatBehaviorTreeNode.h:283
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatInventory {
// A behavior-tree value node evaluates a member function on the owning
// combat inventory and compares its floating-point result to a stored
// threshold (OpGreaterThan).  src: RTTI (template name, virtual slot 10)
struct CombatBehaviorTreeValueNode {
    char state[0x30];                       // base / expression state
    float (__cdecl *evaluate)(void* obj);   // +0x30: bound member-function thunk
    float threshold;                        // +0x38: comparison operand
};

// Resolves the inventory the node reads from.  src: callee symbol CombatBehaviorController_GetCurrentCombatInventory
void* CombatBehaviorController_GetCurrentCombatInventory(CombatBehaviorTreeValueNode* node);

int CombatBehaviorTreeValueNodeT_GetValue_CombatInventory(CombatBehaviorTreeValueNode* node)
{
    void* owner = CombatBehaviorController_GetCurrentCombatInventory(node);
    float value = node->evaluate(owner);
    return value > node->threshold;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatInventory

// @f4 0x1411880a0  game/ai/combat/CombatBehaviorTreeNode.h:283
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatState_OpOr {
class __multiple_inheritance Actor;

extern "C" CombatState* CombatBehaviorController_GetCurrentCombatState();

template <class Object, class Member>
class CombatBehaviorMemberFunc;

class CombatBehaviorController {
protected:
    static Actor* GetCurrentAttacker();

    template <class Object, class Member>
    friend class CombatBehaviorMemberFunc;
};

template <class Object, class Member>
class CombatBehaviorMemberFunc {
public:
    bool operator()() const
    {
        const Object* object = GetObject(static_cast<Object*>(0));
        return (object->*function)();
    }

private:
    static const CombatState* GetObject(CombatState*) { return CombatBehaviorController_GetCurrentCombatState(); }
    static const Actor* GetObject(Actor*) { return CombatBehaviorController::GetCurrentAttacker(); }

    Member function;
};

template <class Value>
class CombatBehaviorExpression {
public:
    bool operator()() const { return value(); }

private:
    Value value;
};

struct OpOr {
    template <class Result, class Left, class Right>
    static bool Apply(const Left& left, const Right& right)
    {
        return left() || right();
    }
};

template <class Left, class Right, class Operation>
class CombatBehaviorBinaryExpression {
public:
    bool operator()() const { return Operation::template Apply<unsigned>(left, right); }

private:
    Left left;
    Right right;
};



template <class Result>
class CombatBehaviorTreeValueNode : public CombatBehaviorTreeWrapperNode {
public:
    virtual Result GetValue() const = 0;
};

template <class Result, class Expression>
class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeValueNode<Result> {
public:
    Result GetValue() const override;

private:
    Expression expression;
};

typedef CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const> StateMember;
typedef CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const> ActorMember;
typedef CombatBehaviorBinaryExpression<StateMember, CombatBehaviorExpression<ActorMember>, OpOr> EitherPredicate;
typedef CombatBehaviorExpression<EitherPredicate> EitherExpression;

// src: PC_PDB_2019 0x1411880a0
template <>
unsigned CombatBehaviorTreeValueNodeT<unsigned, EitherExpression>::GetValue() const
{
    return expression();
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatState_OpOr

// @f4 0x1411880f0  game/ai/combat/CombatBehaviorTreeNode.h:283
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_uint_CombatBehaviorExpression_CombatBehaviorFunc1 {
class __single_inheritance CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorFunc1_CombatBehaviorTree_Target;
typedef bool (CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorFunc1_CombatBehaviorTree_Target::*CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorFunc1_CombatBehaviorTree_Method)();

CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorFunc1_CombatBehaviorTree_Target* CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(CombatBehaviorAttacker* ref);

// Reasoned: a bound member call; invokes the method (0x30) on the referenced target (0x38).
struct CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorFunc1_CombatBehaviorTree_Call
{
    uint32_t CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorFunc1_CombatBehaviorTree();

    uint8_t              unk00[0x30];
    CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorFunc1_CombatBehaviorTree_Method method; // 0x30
    CombatBehaviorAttacker    target; // 0x38
};

uint32_t CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorFunc1_CombatBehaviorTree_Call::CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorFunc1_CombatBehaviorTree()
{
    return (CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(&target)->*method)();
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_uint_CombatBehaviorExpression_CombatBehaviorFunc1

// @f4 0x141188120  game/ai/combat/CombatBehaviorTreeNode.h:283
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_uint_CombatBehaviorExpression_CombatBehaviorUnaryExpression {
// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is CombatBehaviorTreeNode_ctor.
class CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor
{
public:
    CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor() throw();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor();

    char pad08[0x28 - 0x8];
};

class Actor;

namespace CombatBehaviorTree
{
    class CombatBehaviorAttacker
    {
    public:
        void* data;
    };
}

Actor* CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(CombatBehaviorTree::CombatBehaviorAttacker* attacker);

struct OpNot;

template <class Expression, class Op>
class CombatBehaviorUnaryExpression
{
public:
    Expression expression;
};

struct ValueContext { void* pad; };

template <class T, class Value>
class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor
{
public:
    virtual ~CombatBehaviorTreeValueNodeT();
    virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual int GetValue();

    ValueContext* context;    // 0x28
    Value value;                        // 0x30
};

typedef CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc1<bool (*)(Actor*), CombatBehaviorTree::CombatBehaviorAttacker>, OpNot> > NotExpression;

template <>
int CombatBehaviorTreeValueNodeT<bool, NotExpression>::GetValue()
{
    return !value.expression.expression.function(CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(&value.expression.expression.argument));
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_uint_CombatBehaviorExpression_CombatBehaviorUnaryExpression

// @f4 0x141188150  game/ai/combat/CombatBehaviorTreeNode.h:283
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorUnaryExpression_OpNot {
// Returns the base address for the offset.  src: reasoned name
extern "C" void* CombatBehaviorController_GetCurrentAttacker(void* aSelf);

// The object being queried.  src: reasoned name
struct Self
{
    char pad000[0x30];
    bool (*m_pfn30)(void* aArg);  // 0x30
    int m_i38;                    // 0x38
};

// Reports whether the callback rejected the offset address.
// src: reasoned name
int CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorUnaryExpression_OpNot(Self* self)
{
    void* base = CombatBehaviorController_GetCurrentAttacker(self);
    void* address = (char*)base + self->m_i38;
    bool ok = self->m_pfn30(address);
    return ok == 0;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorUnaryExpression_OpNot

// @f4 0x141188180  game/ai/combat/CombatBehavior.inl:68
namespace ns_CombatBehaviorComposite_LoadGame_CombatBehaviorTrackTarget {
void CombatBehaviorIdle_LoadGame(void* apThis);
void CombatBehaviorTrackTarget_LoadGame(void* apThis, void* apArg);

void CombatBehaviorComposite_LoadGame_CombatBehaviorTrackTarget(char* apThis, void* apLoadGameBuffer)
{
	CombatBehaviorIdle_LoadGame(apThis);
	CombatBehaviorTrackTarget_LoadGame(apThis + 8, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorComposite_LoadGame_CombatBehaviorTrackTarget

// @f4 0x1411881b0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorTrackTarget {
extern float real_3e800000;
extern float real_7f7fffff;

void CombatBehaviorStack_CheckBuffer(void* context, uint32_t size);
void CombatBehaviorIdle_ctor(void* object, float scale);
void CombatBehaviorTrackTarget_ctor(void* object, float value, bool flag);
void CombatBehaviorIdle_LoadGame(void* object, void* data);
void CombatBehaviorTrackTarget_LoadGame(void* object, void* data);

struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;
    uint8_t unk08[4];
    uint32_t Stack_uiSize;
    uint8_t unk10[0x110];
    uint32_t uiStackPosition;
};

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorTrackTarget(void* context, CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    uint32_t newCount = apThread->Stack_uiSize + 0x10;
    CombatBehaviorStack_CheckBuffer(apThread, newCount);
    uint32_t oldCount = apThread->Stack_uiSize;
    apThread->Stack_uiSize = newCount;

    uint8_t* slot = oldCount + apThread->Stack_pBuffer;
    if (slot != 0) {
        CombatBehaviorIdle_ctor(slot, real_3e800000);
        CombatBehaviorTrackTarget_ctor(slot + 8, real_7f7fffff, true);
    }

    uint8_t* other = apThread->uiStackPosition + apThread->Stack_pBuffer;
    CombatBehaviorIdle_LoadGame(other, apLoadGameBuffer);
    CombatBehaviorTrackTarget_LoadGame(other + 8, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorTrackTarget

// @f4 0x141188240  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitForCondition_LoadGame {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitForCondition_LoadGame(void* apArg1, void* apThread)
{
    int offset = *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize;
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apThread, offset);
    *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitForCondition_LoadGame

// @f4 0x141188280  game/ai/combat/CombatBehavior.inl:59
namespace ns_CombatBehaviorComposite_SaveGame_CombatBehaviorTrackTarget {
void CombatBehaviorIdle_SaveGame(void* apThis);
void CombatBehaviorTrackTarget_SaveGame(void* apThis, void* apArg);

void CombatBehaviorComposite_SaveGame_CombatBehaviorTrackTarget(char* apThis, void* apSaveGameBuffer)
{
	CombatBehaviorIdle_SaveGame(apThis);
	CombatBehaviorTrackTarget_SaveGame(apThis + 8, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorComposite_SaveGame_CombatBehaviorTrackTarget

// @f4 0x1411882b0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorTrackTarget {
uint64_t CombatBehaviorIdle_SaveGame(uint64_t, uint64_t);
uint64_t CombatBehaviorTrackTarget_SaveGame(uint64_t, uint64_t);

uint64_t CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorTrackTarget(uint64_t self, uint64_t apThread, uint64_t apSaveGameBuffer)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(apThread + 0x120);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(apThread);
    CombatBehaviorIdle_SaveGame((static_cast<uint64_t>(value1) + value2), apSaveGameBuffer);
    return CombatBehaviorTrackTarget_SaveGame((static_cast<uint64_t>(value1) + value2) + 0x8, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorTrackTarget

// @f4 0x1411882f0  game/ai/combat/CombatBehaviorTreeNode.inl:59
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitForCondition_SaveGame()
{
}

// @f4 0x141188300  game/ai/combat/CombatBehavior.inl:28
namespace ns_CombatBehaviorComposite_Update_CombatBehaviorTrackTarget {
void CombatBehaviorIdle_Update();

void CombatBehaviorComposite_Update_CombatBehaviorTrackTarget(void)
{
    CombatBehaviorIdle_Update();
    return;
}
}   // namespace ns_CombatBehaviorComposite_Update_CombatBehaviorTrackTarget

// @f4 0x141188310  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorTrackTarget {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorIdle_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorTrackTarget(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorTrackTarget(BehaviorThread* apThread)
{
    CombatBehaviorIdle_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorTrackTarget

// @f4 0x141188320  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitForCondition_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorWaitForCondition_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitForCondition_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitForCondition_Update(BehaviorThread* apThread)
{
    CombatBehaviorWaitForCondition_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitForCondition_Update

// @f4 0x141188330  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorTrackTarget {
class CombatBehaviorMovementIdle;

class CombatBehaviorTrackTarget;

template <class T0, class T1> class CombatBehaviorComposite;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorTrackTarget(CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorTrackTarget

// @f4 0x141188340  game/ai/combat/CombatBehaviorTreeNode.h:89
extern void CombatBehaviorWaitForCondition_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitForCondition_Validate(void*, void* value)
{
    CombatBehaviorWaitForCondition_Validate(value);
}

// @f4 0x142abebc0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMovementTree {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMovementTree();
void atexit_atonexit(void (*function)());

struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

extern Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMovementTree()
{
    int count = 0x1fffff;
    Entry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject;
    do
    {
        --count;
        entry->value = 0;
        ++entry;
    } while (count >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMovementTree);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMovementTree

// @f4 0x142abebf0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorMovementTree()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142abec00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMovementTree {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMovementTree();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMovementTree()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMovementTree);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMovementTree

// @f4 0x142abec10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMovementTree {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMovementTree();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMovementTree()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMovementTree);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMovementTree

// @f4 0x142abec20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorMovementTree {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorMovementTree();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorMovementTree()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorMovementTree);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorMovementTree

// @f4 0x142abec30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMovementTree {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMovementTree();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMovementTree()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMovementTree);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMovementTree

// @f4 0x142abec40  game/ai/combat/CombatBehaviorMovementTree.cpp:29
namespace ns_init_CombatMovementResource {
class BSFixedString;

extern BSFixedString CombatMovementResource;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_CombatMovementResource();

// src: The initializer's string literal supplies the name.
void InitializeMovementFixedString()
{
    BSFixedString_ctor_char(&CombatMovementResource, "Movement");
    atexit_atonexit(atexit_CombatMovementResource);
}
}   // namespace ns_init_CombatMovementResource

// @f4 0x142abec70  game/ai/combat/CombatBehaviorMovementTree.cpp:31
namespace ns_init_CombatOffNavmeshTimeStampKey {
extern char str_CombatOffNavmeshTimeStamp;

extern KeyObject CombatOffNavmeshTimeStampKey;
extern char CombatBlackboardKey_AITimeStamp_vftable;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_CombatOffNavmeshTimeStampKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CombatOffNavmeshTimeStampKey() {
    CombatBlackboardMemberBase_ctor(&CombatOffNavmeshTimeStampKey, &str_CombatOffNavmeshTimeStamp);
    CombatOffNavmeshTimeStampKey.vtable = &CombatBlackboardKey_AITimeStamp_vftable;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &CombatOffNavmeshTimeStampKey);
    etMemContextS = saved;
    return atexit_atonexit(atexit_CombatOffNavmeshTimeStampKey);
}
}   // namespace ns_init_CombatOffNavmeshTimeStampKey

// @f4 0x142abecf0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatBehaviorMovementTree {
extern float DEG_1_CombatBehaviorMovementTree;
extern float DEG_15_CombatBehaviorMovementTree;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorMovementTree()
{
    DEG_15_CombatBehaviorMovementTree = DEG_1_CombatBehaviorMovementTree * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatBehaviorMovementTree

// @f4 0x142abed10  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatBehaviorMovementTree {
extern float DEG_TO_RAD_CombatBehaviorMovementTree;
extern float DEG_1_CombatBehaviorMovementTree;

void init_DEG_1_CombatBehaviorMovementTree()
{
    DEG_1_CombatBehaviorMovementTree = DEG_TO_RAD_CombatBehaviorMovementTree;
}
}   // namespace ns_init_DEG_1_CombatBehaviorMovementTree

// @f4 0x142abed30  bsanimation/BSSubGraphDataTypes.h:71
extern char EmptyIdentifierSC_CombatBehaviorMovementTree;
void SubgraphIdentifier_ctor_uint64(void *object, int value);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorMovementTree() { SubgraphIdentifier_ctor_uint64(&EmptyIdentifierSC_CombatBehaviorMovementTree, 0); }

// @f4 0x142abed40  game/ai/combat/CombatBehaviorMovementTree.cpp:143
namespace ns_init_MovementTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeMovement {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeMovement MovementTree;
// vtable of CombatBehaviorTreeMovement (src: RTTI)
extern const void* const CombatBehaviorTreeMovement_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_MovementTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "Movement": dynamic initializer of the global CombatBehaviorTreeMovement
void InitCombatBehaviorTreeMovement()
{
    CombatBehaviorTree_ctor(&MovementTree, "Movement");
    MovementTree.vtable = CombatBehaviorTreeMovement_vftable;
    atexit_atonexit(atexit_MovementTree);
}
}   // namespace ns_init_MovementTree

// @f4 0x142abed80  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorMovementTree {
extern float fHk2BSScaleSC_CombatBehaviorMovementTree;
extern float fBS2HkScaleSC_CombatBehaviorMovementTree;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorMovementTree()
{
    fBS2HkScaleSC_CombatBehaviorMovementTree = 1.0f / fHk2BSScaleSC_CombatBehaviorMovementTree;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorMovementTree

// @f4 0x142abeda0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorMovementTree {
extern float DEG_15_CombatBehaviorMovementTree;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorMovementTree;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorMovementTree()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorMovementTree = DEG_15_CombatBehaviorMovementTree;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorMovementTree

// @f4 0x142abedc0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorMovementTree {
extern float DEG_15_CombatBehaviorMovementTree;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorMovementTree;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorMovementTree()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorMovementTree = DEG_15_CombatBehaviorMovementTree;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorMovementTree

// @f4 0x142abede0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorMovementTree {
extern float DEG_1_CombatBehaviorMovementTree;
extern float fSmallAngleS_CombatBehaviorMovementTree;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorMovementTree()
{
    fSmallAngleS_CombatBehaviorMovementTree = DEG_1_CombatBehaviorMovementTree;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorMovementTree

// @f4 0x142abee00  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorMovementTree {
extern float DEG_1_CombatBehaviorMovementTree;
extern float fSmallAngleSpeedS_CombatBehaviorMovementTree;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorMovementTree()
{
    fSmallAngleSpeedS_CombatBehaviorMovementTree = DEG_1_CombatBehaviorMovementTree;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorMovementTree

// @f4 0x142abee20  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorMovementTree {
extern float fBS2HkScaleSC_CombatBehaviorMovementTree;
extern float vBS2HkScaleSC_CombatBehaviorMovementTree;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorMovementTree;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorMovementTree;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorMovementTree()
{
	vBS2HkScaleSC_CombatBehaviorMovementTree = fBS2HkScaleSC_CombatBehaviorMovementTree;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorMovementTree = fBS2HkScaleSC_CombatBehaviorMovementTree;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorMovementTree = fBS2HkScaleSC_CombatBehaviorMovementTree;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorMovementTree

// @f4 0x142abee50  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorMovementTree {
extern float fHk2BSScaleSC_CombatBehaviorMovementTree;
extern float vHk2BSScaleSC_CombatBehaviorMovementTree;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorMovementTree;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorMovementTree;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorMovementTree()
{
	vHk2BSScaleSC_CombatBehaviorMovementTree = fHk2BSScaleSC_CombatBehaviorMovementTree;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorMovementTree = fHk2BSScaleSC_CombatBehaviorMovementTree;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorMovementTree = fHk2BSScaleSC_CombatBehaviorMovementTree;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorMovementTree

// @f4 0x142becd40
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMovementTree {
// Object whose reference count is kept in the low ten bits of a flags word.
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;  // 0x08

    void DecRef()
    {
        if (((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

// One slot of the global table.
struct TableSlot
{
    NiRefObject* object;
    uint64_t data;

    ~TableSlot()
    {
        if (object)
            object->DecRef();
    }
};

extern TableSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// Releases the global table's slots at exit, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMovementTree()
{
    int i = 0x1fffff;
    TableSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --slot;
        slot->~TableSlot();
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMovementTree

// @f4 0x142becda0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMovementTree {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMovementTree()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMovementTree

// @f4 0x142becdb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMovementTree {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMovementTree()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMovementTree

// @f4 0x142becdc0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorMovementTree {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorMovementTree()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorMovementTree

// @f4 0x142becdd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMovementTree {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMovementTree()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMovementTree

// @f4 0x142becde0
namespace ns_atexit_CombatMovementResource {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatMovementResource;
void BSFixedString_dtor(void *object);

void atexit_CombatMovementResource() { BSFixedString_dtor(&CombatMovementResource); }
}   // namespace ns_atexit_CombatMovementResource

// @f4 0x142becdf0
namespace ns_atexit_CombatOffNavmeshTimeStampKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatOffNavmeshTimeStampKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_CombatOffNavmeshTimeStampKey() { CombatBlackboardMemberBase_dtor(&CombatOffNavmeshTimeStampKey); }
}   // namespace ns_atexit_CombatOffNavmeshTimeStampKey

// @f4 0x142bece00
namespace ns_atexit_MovementTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MovementTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_MovementTree() { CombatBehaviorTree_dtor(&MovementTree); }
}   // namespace ns_atexit_MovementTree

// @f4 0x142bece10
namespace ns_atexit_HasInvalidLocation_findValidLocationLinkName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char findValidLocationLinkName;
void BSFixedString_dtor(void *object);

void atexit_HasInvalidLocation_findValidLocationLinkName() { BSFixedString_dtor(&findValidLocationLinkName); }
}   // namespace ns_atexit_HasInvalidLocation_findValidLocationLinkName

// @f4 0x142bece20
namespace ns_atexit_CheckShouldSearch_searchLinkName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char searchLinkName;
void BSFixedString_dtor(void *object);

void atexit_CheckShouldSearch_searchLinkName() { BSFixedString_dtor(&searchLinkName); }
}   // namespace ns_atexit_CheckShouldSearch_searchLinkName

// @f4 0x142bece30
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorComposite_CombatBehaviorTrackTarget {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorComposite_CombatBehaviorTrackTarget;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorComposite_CombatBehaviorTrackTarget() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorComposite_CombatBehaviorTrackTarget); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorComposite_CombatBehaviorTrackTarget

// @f4 0x142bece40
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitForCondition {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitForCondition;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitForCondition() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitForCondition); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitForCondition
