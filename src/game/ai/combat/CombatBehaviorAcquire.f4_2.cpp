// Functions of game/ai/combat/CombatBehaviorAcquire in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <float.h>
#include <intrin.h>
#include "NiPointer.h"
#include "shared/CombatBehaviorTree.h"
#include "shared/CombatBehaviorIdle.h"
#include "shared/CombatBehaviorFunc1.h"
#include "shared/BGSSaveGameBuffer.h"
#include "shared/CombatRange.h"
#include "shared/IBSTCreator.h"
#include "types/CombatAcquireObject.h"
#include "AIProcess.h"
#include "types/CombatBehaviorAcquireFurniture.h"
#include "types/CombatBehaviorFollowPath.h"
#include "types/CombatBehaviorSequence.h"
#include "types/CombatBehaviorRepeat.h"
#include "types/OpEquals.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/BGSLoadGameBuffer.h"

// @f4 0x1410d0fe0  game/ai/combat/CombatBehaviorAcquire.cpp:99
namespace ns_CombatBehaviorTreeAcquireObject_Initialize {
// Acquire-object combat behavior tree, virtual function slot 0: builds the acquire-object behavior tree.
// src: RTTI (node, expression and behavior class names), strings in the executable (node names)

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

class BSFixedString {
public:
    BSFixedString(const char* text) throw();
    BSFixedString(const BSFixedString& other) throw();
    ~BSFixedString() throw();
    BSFixedString& BSFixedString_operator_assign_2(const BSFixedString& other) throw();
    const char* data;
};
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...) throw();

class CombatPath;


class CombatBehaviorContextAcquireObject {
public:
    bool CombatBehaviorContextAcquireObject_IsFurniture();
    bool CombatBehaviorContextAcquireObject_QHasSecondaryObject() const;
    const CombatAcquireObject& CombatBehaviorContextAcquireObject_QObject() const;
    const CombatAcquireObject& CombatBehaviorContextAcquireObject_QSecondaryObject() const;
    NiPointer<CombatPath> RetrievePath();
};

class CombatBehaviorResource {
public:
    enum PRIORITY { PRIORITY_0, PRIORITY_1, PRIORITY_2, PRIORITY_3 };
};

class CombatBehaviorAcquireResource {
public:
    enum FLAGS { FLAGS_0, FLAGS_1, FLAGS_2, FLAGS_3, FLAGS_4 };
};

extern BSFixedString CombatActionResource;
extern BSFixedString CombatMovementResource;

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


class CombatBehaviorAcquireItem;
class CombatBehaviorFindObject;
class CombatBehaviorUseTurret;
class IndexChildSelector;
template <class S> class CombatBehaviorChildSelector;

template <class C, class F, class A>
class CombatBehaviorMemberFunc1 {
public:
    CombatBehaviorMemberFunc1(F f) : func(f) {}
    F func;
    A arg;
};
template <class E, class V, class Op>
class CombatBehaviorBinaryExpression {
public:
    CombatBehaviorBinaryExpression(const E& e, V v) : expr(e), value(v) {}
    E expr;
    V value;
};
template <class C, class F>
class CombatBehaviorMemberFunc {
public:
    CombatBehaviorMemberFunc(F f) : func(f) {}
    F func;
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
template <class T, class A, class B>
class CombatBehaviorTreeNodeObject2 : public TreeNode {
public:
    CombatBehaviorTreeNodeObject2(const A& a, B b) : arg1(a), arg2(b) {}
    virtual void Unk00();
    A arg1;
    B arg2;
};
template <class T, class A, class B, class C>
class CombatBehaviorTreeNodeObject3 : public TreeNode {
public:
    CombatBehaviorTreeNodeObject3(const A& a, B b, C c) : arg1(a), arg2(b), arg3(c) {}
    virtual void Unk00();
    A arg1;
    B arg2;
    C arg3;
};
template <class C>
class CombatBehaviorTreeCreateContextNode : public TreeNode {
public:
    CombatBehaviorTreeCreateContextNode() {}
    virtual void Unk00();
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
    CombatBehaviorTreeConditionalNode(const E& e, bool f) : expr(e), flag(f) {}
    virtual void Unk00();
    E expr;
    bool flag;
};

void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();

// A tree under construction: the node plus the children collected so far.
// Its constructor is the function at 0x1410c95a0.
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
TreeNode* CombatBehaviorTree_CreateLink(const char* name) throw();

template <class T>
inline TreeNode* CreateObject() {
    return new CombatBehaviorTreeNodeObject<T>;
}

template <class C>
inline TreeNode* CreateContext() {
    return new CombatBehaviorTreeCreateContextNode<C>;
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

template <class T, class A, class B>
inline NodeHolder CreateHeld2(const A& arg1, B arg2) {
    return NodeHolder(new CombatBehaviorTreeNodeObject2<T, A, B>(arg1, arg2));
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

typedef CombatBehaviorContextAcquireObject Context;
typedef CombatBehaviorMemberFunc<Context, bool (Context::*)()> ContextFunc;
typedef CombatBehaviorBinaryExpression<ContextFunc, bool, OpEquals> ContextEqualsOp;
typedef CombatBehaviorExpression<ContextEqualsOp> ContextEquals;
typedef CombatBehaviorMemberFunc<Context, bool (Context::*)() const> ContextConstFunc;
typedef CombatBehaviorExpression<ContextConstFunc> ContextTest;
typedef CombatBehaviorMemberFunc<AIProcess, bool (AIProcess::*)() const> ProcessFunc;
typedef CombatBehaviorExpression<ProcessFunc> ProcessTest;
typedef CombatBehaviorMemberFunc<Context, const CombatAcquireObject& (Context::*)() const> ObjectFunc;
typedef CombatBehaviorExpression<ObjectFunc> ObjectValue;
typedef CombatBehaviorMemberFunc<Context, NiPointer<CombatPath> (Context::*)()> PathFunc;
typedef CombatBehaviorExpression<PathFunc> PathValue;
typedef CombatBehaviorChildSelector<IndexChildSelector> IndexSelector;

template <class T, class A>
inline NodeHolder CreateHeldRef1(const A& arg) {
    return NodeHolder(new CombatBehaviorTreeNodeObject1<T, A>(arg));
}

template <class T, class A, class B, class C>
inline NodeHolder CreateHeld3(const A& arg1, B arg2, C arg3) {
    return NodeHolder(new CombatBehaviorTreeNodeObject3<T, A, B, C>(arg1, arg2, arg3));
}

inline ContextEquals ContextIs(bool (Context::*func)(), bool value) {
    return ContextEqualsOp(ContextFunc(func), value);
}

inline ContextTest ContextCall(bool (Context::*func)() const) {
    return ContextConstFunc(func);
}

inline ProcessTest ProcessCall(bool (AIProcess::*func)() const) {
    return ProcessFunc(func);
}

inline ObjectValue ObjectCall(const CombatAcquireObject& (Context::*func)() const) {
    return ObjectFunc(func);
}

inline PathValue PathCall(NiPointer<CombatPath> (Context::*func)()) {
    return PathFunc(func);
}

void CombatBehaviorTreeAcquireObject_Initialize(CombatBehaviorTree* tree) {
    CombatBehaviorTree_CreateTree(tree,
        TreeBuilder("!Acquire Object Repeat", CreateHeld1<CombatBehaviorRepeat, float>(0.25f)).CombatBehaviorTree_TreeBuilder_operator_index(
            TreeBuilder("Acquire Object Context", CreateContext<Context>()).CombatBehaviorTree_TreeBuilder_operator_index(
                TreeBuilder("Find Object Sequence", CreateObject<CombatBehaviorSequence>()).CombatBehaviorTree_TreeBuilder_operator_index(
                    TreeBuilder("Find Object", CreateObject<CombatBehaviorFindObject>()).CombatBehaviorTree_TreeBuilder_operator_comma(
                        TreeBuilder("Acquire Movement Resource", CreateHeld3<CombatBehaviorAcquireResource, BSFixedString, CombatBehaviorResource::PRIORITY, CombatBehaviorAcquireResource::FLAGS>(CombatMovementResource, CombatBehaviorResource::PRIORITY_3, CombatBehaviorAcquireResource::FLAGS_4)).CombatBehaviorTree_TreeBuilder_operator_index(
                            CreateValueNode<IndexSelector, unsigned int, ContextEquals>("Acquire Object Selector", ContextIs(&Context::CombatBehaviorContextAcquireObject_IsFurniture, true), CreateObject<IndexSelector>()).CombatBehaviorTree_TreeBuilder_operator_index(
                                TreeBuilder("Acquire Weapon Sequence", CreateObject<CombatBehaviorSequence>()).CombatBehaviorTree_TreeBuilder_operator_index(
                                    TreeBuilder("Move to Weapon", CreateHeldRef1<CombatBehaviorFollowPath, PathValue>(PathCall(&Context::RetrievePath))).CombatBehaviorTree_TreeBuilder_operator_comma(
                                        TreeBuilder("Acquire Action Resource", CreateHeld3<CombatBehaviorAcquireResource, BSFixedString, CombatBehaviorResource::PRIORITY, CombatBehaviorAcquireResource::FLAGS>(CombatActionResource, CombatBehaviorResource::PRIORITY_3, CombatBehaviorAcquireResource::FLAGS_4)).CombatBehaviorTree_TreeBuilder_operator_index(
                                            TreeBuilder("Acquire Weapon/Ammo Sequence", CreateObject<CombatBehaviorSequence>()).CombatBehaviorTree_TreeBuilder_operator_index(
                                                TreeBuilder("Acquire Weapon", CreateHeldRef1<CombatBehaviorAcquireItem, ObjectValue>(ObjectCall(&Context::CombatBehaviorContextAcquireObject_QObject))).CombatBehaviorTree_TreeBuilder_operator_comma(
                                                    CreateConditional<CombatBehaviorAcquireItem, ContextTest>("Acquire Ammo", ContextCall(&Context::CombatBehaviorContextAcquireObject_QHasSecondaryObject), false, CreateHeldRef1<CombatBehaviorAcquireItem, ObjectValue>(ObjectCall(&Context::CombatBehaviorContextAcquireObject_QSecondaryObject)))).CombatBehaviorTree_TreeBuilder_operator_comma(
                                                    TreeBuilder("Acquire Idle", CreateHeld1<CombatBehaviorIdle, float>(0.01f)))))))
                                .CombatBehaviorTree_TreeBuilder_operator_comma(
                                    TreeBuilder("Acquire Furniture Sequence", CreateObject<CombatBehaviorSequence>()).CombatBehaviorTree_TreeBuilder_operator_index(
                                        CreateConditional<CombatBehaviorAcquireItem, ContextTest>("Acquire Furniture Object", ContextCall(&Context::CombatBehaviorContextAcquireObject_QHasSecondaryObject), false, CreateHeldRef1<CombatBehaviorAcquireItem, ObjectValue>(ObjectCall(&Context::CombatBehaviorContextAcquireObject_QSecondaryObject))).CombatBehaviorTree_TreeBuilder_operator_comma(
                                            TreeBuilder("Acquire Furniture", CreateHeldRef1<CombatBehaviorAcquireFurniture, ObjectValue>(ObjectCall(&Context::CombatBehaviorContextAcquireObject_QObject)))).CombatBehaviorTree_TreeBuilder_operator_comma(
                                            CreateConditional<CombatBehaviorUseTurret, ProcessTest>("Use Turret", ProcessCall(&AIProcess::IsInCombatFurniture), false, CreateObject<CombatBehaviorUseTurret>())).CombatBehaviorTree_TreeBuilder_operator_comma(
                                            TreeBuilder("Acquire Idle", CreateHeld1<CombatBehaviorIdle, float>(0.01f)))))))))))
        .CombatBehaviorTree_TreeBuilder_GetNode());
}
}   // namespace ns_CombatBehaviorTreeAcquireObject_Initialize

// @f4 0x1410d76a0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatAcquireSearchDebugData_CombatObjectBase_Create {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned* apuiInitFence);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

extern long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

template<class T, class Manager, class Save, class Load>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);

template<class T, class A>
class BSTArray {
    A allocator;
    BSTArrayBase elements;
public:
    ~BSTArray();
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&elements);
    }
};

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};
extern const NiPoint3 NiPoint3_ZERO;
extern const CombatRange CombatRange_ZERO;

class Actor {
public:
    const NiPoint3& GetPosition() const;
};

class CombatAcquireSearchDebugData : public CombatObject {
public:
    virtual ~CombatAcquireSearchDebugData();
    struct ObjectData;
    BSTArray<ObjectData, BSTArrayHeapAllocator> ObjectDataArray;
    NiPoint3 AttackerLocation, TargetLocation;
    CombatRange AcquireRange;
    CombatAcquireSearchDebugData(Actor* apAttacker = 0, Actor* apTarget = 0,
                                const CombatRange& arAcquireRange = CombatRange_ZERO)
        : AttackerLocation(apAttacker ? apAttacker->GetPosition() : NiPoint3_ZERO),
          TargetLocation(apTarget ? apTarget->GetPosition() : NiPoint3_ZERO), AcquireRange(arAcquireRange) {}
};


template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<>
// src: PC_PDB_2019 0x1410d76a0
CombatObjectBase* BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), sizeof(CombatAcquireSearchDebugData), 0, false);
    return new (storage) CombatAcquireSearchDebugData;
}
}   // namespace ns_BSTDerivedCreator_CombatAcquireSearchDebugData_CombatObjectBase_Create
