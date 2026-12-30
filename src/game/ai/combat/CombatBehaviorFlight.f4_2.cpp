// Functions of game/ai/combat/CombatBehaviorFlight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "AITimer.h"
#include "TESObjectREFR.h"
#include "BSTArray_inst.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <new>
#include "Actor.h"
#include "shared/OpNot.h"
#include "NiPointer.h"
#include "types/CombatBehaviorOrbit.h"
#include "types/CombatBehaviorSequence.h"
#include "types/CombatBehaviorTakeoff.h"
#include "types/CombatBehaviorFlyingAttack.h"
#include "types/CombatBehaviorPerchAttack.h"
#include "types/ConditionalChildSelector.h"
#include "types/OpEquals.h"
#include "types/CombatBehaviorOrbitDistant.h"
#include "types/CombatBehaviorDiveBomb.h"

// @f4 0x141152c80  game/ai/combat/CombatBehaviorFlight.cpp:74
namespace ns_CombatBehaviorTreeFlight_Initialize {
// CombatBehaviorTreeFlight, virtual function slot 0: builds the flying combat behavior tree.
// src: RTTI (node, expression and behavior class names), strings in the executable (node names)

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

class BSFixedString {
public:
    BSFixedString(const char* text) throw();
    ~BSFixedString() throw();
    BSFixedString& BSFixedString_operator_assign_2(const BSFixedString& other) throw();
    const char* data;
};
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...) throw();

enum FLY_STATE { FLY_STATE_0, FLY_STATE_1, FLY_STATE_CRUISING, FLY_STATE_3, FLY_STATE_4, FLY_STATE_PERCHING };

class ActorState {
public:
    virtual void Unk00();
    FLY_STATE ActorState_GetFlyState() const;
    bool ActorState_GetFlying() const;
};
class ActorForm {
public:
    virtual void Unk00();
};

float CombatAIFormulas_CalcFlyingAttackChance(Actor* actor);
float CombatAIFormulas_CalcPerchAttackChance(Actor* actor);
float CombatAIFormulas_CalcDiveBombChance(Actor* actor);
float CombatAIFormulas_CalcHoverChance(Actor* actor);
float CombatAIFormulas_CalcGroundAttackChance(Actor* actor);
bool CanAttackTarget(Actor* attacker, Actor* target);
bool ShouldAttackerTakeOff(Actor* actor);
extern float fCombatLandingSearchDistance_uValue_str;
extern float fCombatLandingZoneDistance_uValue_str;

class CombatBehaviorTreeNode_ctor_;
void CombatBehaviorTreeNode_AddChild(CombatBehaviorTreeNode_ctor_* parent, CombatBehaviorTreeNode_ctor_* child) throw();

// The base tree node; its constructor is the function at 0x1410cb900.
class CombatBehaviorTreeNode_ctor_ {
public:
    CombatBehaviorTreeNode_ctor_() throw();
    virtual void Unk00();

    void* operator new(size_t size) throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }

    BSFixedString name;
    CombatBehaviorTreeNode_ctor_* parent;
    CombatBehaviorTreeNode_ctor_** children;
    uint32_t childCount;
    uint32_t childCapacity;
};
typedef CombatBehaviorTreeNode_ctor_ TreeNode;

class CombatBehaviorTree {
public:
    class CombatBehaviorAttacker {};
    class CombatBehaviorTarget {};
};

class CombatBehaviorLand;
class CombatBehaviorLandNearby;
class CombatBehaviorHover;
class CombatBehaviorGroundAttack;
class CombatBehaviorRepeat {
public:
    enum FLAGS { FLAG_0, FLAG_1, FLAG_2 };
};
class NextChildSelector;
class WeightedRandomChildSelector;
template <class S> class CombatBehaviorFallbackSelector;
template <class S> class CombatBehaviorDynamicSelector;

template <class C, class F>
class CombatBehaviorMemberFunc {
public:
    CombatBehaviorMemberFunc(F f) : func(f) {}
    F func;
};
template <class F, class A>
class CombatBehaviorFunc1 {
public:
    CombatBehaviorFunc1(F f) : func(f) {}
    F func;
    A arg;
};
template <class F, class A, class B>
class CombatBehaviorFunc2 {
public:
    CombatBehaviorFunc2(F f) : func(f) {}
    F func;
    A arg1;
    B arg2;
};
template <class E, class V, class Op>
class CombatBehaviorBinaryExpression {
public:
    CombatBehaviorBinaryExpression(const E& e, V v) : expr(e), value(v) {}
    E expr;
    V value;
};
template <class E, class Op>
class CombatBehaviorUnaryExpression {
public:
    CombatBehaviorUnaryExpression(const E& e) : expr(e) {}
    E expr;
};
template <class E>
class CombatBehaviorExpression : public E {
public:
    CombatBehaviorExpression(const E& e) : E(e) {}
};

template <class T>
class CombatBehaviorTreeNodeObject : public TreeNode {
public:
    CombatBehaviorTreeNodeObject() {}
    virtual void Unk00();
};
template <class T, class A>
class CombatBehaviorTreeNodeObject1 : public TreeNode {
public:
    CombatBehaviorTreeNodeObject1(A a) : arg(a) {}
    virtual void Unk00();
    A arg;
};
template <class E>
class CombatBehaviorTreeNodeCondition : public TreeNode {
public:
    CombatBehaviorTreeNodeCondition(E e) : expr(e) {}
    virtual void Unk00();
    E expr;
};
// The part of a value node that does not depend on the value type.
class CombatBehaviorTreeValueNode : public TreeNode {
public:
    CombatBehaviorTreeValueNode(TreeNode* c) : child(c) {}
    TreeNode* child;
};

template <class V, class E>
class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeValueNode {
public:
    CombatBehaviorTreeValueNodeT(TreeNode* c, E e) : CombatBehaviorTreeValueNode(c), expr(e) {}
    virtual void Unk00();
    E expr;
};
template <class E>
class CombatBehaviorTreeConditionalNode : public TreeNode {
public:
    CombatBehaviorTreeConditionalNode(E e, bool f) : expr(e), flag(f) {}
    virtual void Unk00();
    E expr;
    bool flag;
};

void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();

// A tree under construction: the node plus the children collected so far.
class TreeBuilder_CombatBehaviorTree_AddNode {
public:
    TreeBuilder_CombatBehaviorTree_AddNode(const char* name, TreeNode* node) throw();
    ~TreeBuilder_CombatBehaviorTree_AddNode() {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
    TreeBuilder_CombatBehaviorTree_AddNode& CombatBehaviorTree_TreeBuilder_operator_comma(const TreeBuilder_CombatBehaviorTree_AddNode& sibling) throw();
    TreeBuilder_CombatBehaviorTree_AddNode& CombatBehaviorTree_TreeBuilder_operator_index(const TreeBuilder_CombatBehaviorTree_AddNode& children) throw();
    TreeNode* CombatBehaviorTree_TreeBuilder_GetNode() throw();

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
typedef TreeBuilder_CombatBehaviorTree_AddNode TreeBuilder;
void CombatBehaviorTree_CreateTree(CombatBehaviorTree* tree, TreeNode* root) throw();

template <class T>
inline TreeNode* CreateObject() {
    return new CombatBehaviorTreeNodeObject<T>;
}

template <class E>
inline TreeBuilder CreateCondition(const char* name, const E& e) {
    TreeNode* node = new CombatBehaviorTreeNodeCondition<E>(e);
    return TreeBuilder(name, node);
}

template <class T, class V, class E>
inline TreeBuilder CreateValueNode(const char* name, const E& e, TreeNode* child) {
    TreeNode* node = new CombatBehaviorTreeValueNodeT<V, E>(child, e);
    child->name.BSFixedString_operator_assign_2(BSFixedString(name));
    char buffer[260];
    FormatTextBuffer(buffer, sizeof(buffer), "ValueNode - %s", name);
    return TreeBuilder(buffer, node);
}

template <class T, class E>
inline TreeBuilder CreateConditional(const char* name, const E& e, bool flag, TreeNode* child) {
    TreeNode* node = new CombatBehaviorTreeConditionalNode<E>(e, flag);
    char buffer[260];
    FormatTextBuffer(buffer, sizeof(buffer), "ConditionalNode - %s", name);
    node->name.BSFixedString_operator_assign_2(BSFixedString(buffer));
    CombatBehaviorTreeNode_AddChild(node, child);
    return TreeBuilder(name, child);
}

typedef CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const> FlyStateFunc;
typedef CombatBehaviorExpression<CombatBehaviorBinaryExpression<FlyStateFunc, FLY_STATE, OpEquals> > FlyStateEquals;
typedef CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const> > StateTest;
typedef CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const> > ActorTest;
typedef CombatBehaviorFunc1<float (*)(Actor*), CombatBehaviorTree::CombatBehaviorAttacker> AttackerFloatFunc;
typedef CombatBehaviorExpression<AttackerFloatFunc> AttackerFloat;
typedef CombatBehaviorFunc1<bool (*)(Actor*), CombatBehaviorTree::CombatBehaviorAttacker> AttackerBoolFunc;
typedef CombatBehaviorExpression<AttackerBoolFunc> AttackerBool;
typedef CombatBehaviorFunc2<bool (*)(Actor*, Actor*), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget> PairFunc;
typedef CombatBehaviorExpression<CombatBehaviorUnaryExpression<PairFunc, OpNot> > NotPair;


inline FlyStateEquals FlyStateIs(FLY_STATE state) {
    return CombatBehaviorBinaryExpression<FlyStateFunc, FLY_STATE, OpEquals>(FlyStateFunc(&ActorState::ActorState_GetFlyState), state);
}

class NodeHolder {
public:
    NodeHolder(TreeNode* n) : node(n) {}
    operator TreeNode*() const { return node; }
    TreeNode* node;
};

template <class T, class A>
inline NodeHolder CreateHeld1(A arg) {
    return NodeHolder(new CombatBehaviorTreeNodeObject1<T, A>(arg));
}

inline AttackerFloat AttackerValue(float (*func)(Actor*)) {
    return AttackerFloatFunc(func);
}

inline AttackerBool AttackerTest(bool (*func)(Actor*)) {
    return AttackerBoolFunc(func);
}

inline NotPair NotPairTest(bool (*func)(Actor*, Actor*)) {
    return CombatBehaviorUnaryExpression<PairFunc, OpNot>(PairFunc(func));
}

void CombatBehaviorTreeFlight_Initialize(CombatBehaviorTree* tree) {
    float landNearbyTime = fCombatLandingSearchDistance_uValue_str;
    float landTime = fCombatLandingZoneDistance_uValue_str;
    CombatBehaviorTree_CreateTree(tree,
        TreeBuilder("Flight Sequence", CreateObject<CombatBehaviorSequence >()).CombatBehaviorTree_TreeBuilder_operator_index(
            CreateConditional<CombatBehaviorTakeoff, AttackerBool>("Takeoff", AttackerTest(ShouldAttackerTakeOff), false, CreateObject<CombatBehaviorTakeoff >()).CombatBehaviorTree_TreeBuilder_operator_comma(
                TreeBuilder("!Flight Selector", CreateHeld1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>(1.0f)).CombatBehaviorTree_TreeBuilder_operator_index(
                    CreateValueNode<CombatBehaviorRepeat, unsigned int, ActorTest>("Flight Repeat", CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>(&Actor::CanFly), CreateObject<CombatBehaviorRepeat >()).CombatBehaviorTree_TreeBuilder_operator_index(
                        TreeBuilder("Attack Sequence Selector", CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>  >()).CombatBehaviorTree_TreeBuilder_operator_index(
                            CreateConditional<CombatBehaviorOrbitDistant, NotPair>("Orbit Distant", NotPairTest(CanAttackTarget), true, CreateObject<CombatBehaviorOrbitDistant >()).CombatBehaviorTree_TreeBuilder_operator_comma(
                                CreateConditional<CombatBehaviorSequence, FlyStateEquals>("Attack Sequence", FlyStateIs(FLY_STATE_CRUISING), true, CreateObject<CombatBehaviorSequence >()).CombatBehaviorTree_TreeBuilder_operator_index(
                                    TreeBuilder("Orbit", CreateObject<CombatBehaviorOrbit >()).CombatBehaviorTree_TreeBuilder_operator_comma(
                                        TreeBuilder("Attack Selector", CreateObject<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>  >()).CombatBehaviorTree_TreeBuilder_operator_index(
                                            CreateValueNode<CombatBehaviorGroundAttack, float, AttackerFloat>("Ground Attack", AttackerValue(CombatAIFormulas_CalcGroundAttackChance), CreateObject<CombatBehaviorGroundAttack >()).CombatBehaviorTree_TreeBuilder_operator_comma(
                                                CreateValueNode<CombatBehaviorHover, float, AttackerFloat>("Hover", AttackerValue(CombatAIFormulas_CalcHoverChance), CreateObject<CombatBehaviorHover >())).CombatBehaviorTree_TreeBuilder_operator_comma(
                                                CreateValueNode<CombatBehaviorDiveBomb, float, AttackerFloat>("Dive Bomb", AttackerValue(CombatAIFormulas_CalcDiveBombChance), CreateObject<CombatBehaviorDiveBomb >())).CombatBehaviorTree_TreeBuilder_operator_comma(
                                                CreateValueNode<CombatBehaviorPerchAttack, float, AttackerFloat>("Perch Attack", AttackerValue(CombatAIFormulas_CalcPerchAttackChance), CreateObject<CombatBehaviorPerchAttack >())).CombatBehaviorTree_TreeBuilder_operator_comma(
                                                CreateValueNode<CombatBehaviorFlyingAttack, float, AttackerFloat>("Flying Attack", AttackerValue(CombatAIFormulas_CalcFlyingAttackChance), CreateObject<CombatBehaviorFlyingAttack >()))))))))
                    .CombatBehaviorTree_TreeBuilder_operator_comma(
                        CreateValueNode<CombatBehaviorTakeoff, unsigned int, FlyStateEquals>("Leave Perch", FlyStateIs(FLY_STATE_PERCHING), CreateObject<CombatBehaviorTakeoff >()))
                    .CombatBehaviorTree_TreeBuilder_operator_comma(
                        CreateValueNode<CombatBehaviorSequence, unsigned int, StateTest>("Crash Land Sequence", CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>(&ActorState::ActorState_GetFlying), CreateObject<CombatBehaviorSequence >()).CombatBehaviorTree_TreeBuilder_operator_index(
                            TreeBuilder("Wait for Cruise Repeat", CreateHeld1<CombatBehaviorRepeat, CombatBehaviorRepeat::FLAGS>(CombatBehaviorRepeat::FLAG_2)).CombatBehaviorTree_TreeBuilder_operator_index(
                                CreateCondition<FlyStateEquals>("Wait for Cruise", FlyStateIs(FLY_STATE_CRUISING))).CombatBehaviorTree_TreeBuilder_operator_comma(
                                TreeBuilder("Land Selector", CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>  >()).CombatBehaviorTree_TreeBuilder_operator_index(
                                    TreeBuilder("Land", CreateHeld1<CombatBehaviorLand, float>(landTime)).CombatBehaviorTree_TreeBuilder_operator_comma(
                                        TreeBuilder("Land Nearby", CreateHeld1<CombatBehaviorLandNearby, float>(landNearbyTime))).CombatBehaviorTree_TreeBuilder_operator_comma(
                                        TreeBuilder("Land Far", CreateObject<CombatBehaviorLand >())).CombatBehaviorTree_TreeBuilder_operator_comma(
                                        TreeBuilder("Wait to Land", CreateObject<CombatBehaviorOrbit >())))))))))
        .CombatBehaviorTree_TreeBuilder_GetNode());
}
}   // namespace ns_CombatBehaviorTreeFlight_Initialize

// @f4 0x141154d20  bscore/BSTArray.inl:629
namespace ns_BSTArray_Actor_BSTSmallArrayHeapAllocator_1024_Add_CombatHandlePtr_Actor {
// src: PC_PDB_2019 0x141154d20



// A counted reference plus the raw pointer it was taken from.  src: PC_PDB_2019 (layout)
template <class T>
class CombatHandlePtr {
public:
    operator T*() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

// The small-buffer allocator: a 31-bit capacity, a flag for the in-place buffer, then the buffer.  src: PC_PDB_2019 (names)
class BSTSmallArrayHeapAllocatorCore {
public:
    void* QBuffer() { return uiUsingInternalBuffer ? &pBuffer : pBuffer; }

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    void* pBuffer;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    uint32_t QAllocSize() const { return ExtendedBuffer.Core.uiAllocSize; }

    union {
        BSTSmallArrayHeapAllocatorCore Core;
        char cStorage[N + sizeof(uint64_t)];
    } ExtendedBuffer;
};

// The engine's dynamic array.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(Allocator::QBuffer()); }

    template <class P0>
    unsigned int Add(P0 aP0);

private:
    template <class P0>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0)
    {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0);
        }
    }
};

// Appends an element built in place from aP0; returns its index, or -1.  src: PC_PDB_2019 0x141154d20
template <>
template <>
unsigned int BSTArray<Actor*, BSTSmallArrayHeapAllocator<1024> >::Add<CombatHandlePtr<Actor> >(CombatHandlePtr<Actor> aP0)
{
    unsigned int uiCapacity = QAllocSize();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024> > functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(Actor*));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<CombatHandlePtr<Actor> >(uiIndex, 1, aP0);
    }
    return uiIndex;
}
}   // namespace ns_BSTArray_Actor_BSTSmallArrayHeapAllocator_1024_Add_CombatHandlePtr_Actor

// @f4 0x141154e00  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_1024_PlayerCharacter {
// src: PC_PDB_2019 0x141154e00

class PlayerCharacter : public Actor {};


// The small-buffer allocator: a 31-bit capacity, a flag for the in-place buffer, then the buffer.  src: PC_PDB_2019 (names)
class BSTSmallArrayHeapAllocatorCore {
public:
    void* QBuffer() { return uiUsingInternalBuffer ? &pBuffer : pBuffer; }

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    void* pBuffer;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    uint32_t QAllocSize() const { return ExtendedBuffer.Core.uiAllocSize; }

    union {
        BSTSmallArrayHeapAllocatorCore Core;
        char cStorage[N + sizeof(uint64_t)];
    } ExtendedBuffer;
};

// The engine's dynamic array.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(Allocator::QBuffer()); }

    template <class P0>
    unsigned int Add(P0 aP0);

private:
    template <class P0>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0)
    {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0);
        }
    }
};

// Appends an element built in place from aP0; returns its index, or -1.  src: PC_PDB_2019 0x141154e00
template <>
template <>
unsigned int BSTArray<Actor*, BSTSmallArrayHeapAllocator<1024> >::Add<NiPointer<PlayerCharacter> >(NiPointer<PlayerCharacter> aP0)
{
    unsigned int uiCapacity = QAllocSize();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024> > functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(Actor*));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<NiPointer<PlayerCharacter> >(uiIndex, 1, aP0);
    }
    return uiIndex;
}
}   // namespace ns_BSTArray_Add_1024_PlayerCharacter
