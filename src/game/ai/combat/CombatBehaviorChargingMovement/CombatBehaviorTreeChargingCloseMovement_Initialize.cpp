#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "MemoryManager.h"
#include "Actor.h"
#include "shared/CombatBehaviorFunc.h"
#include "shared/CombatBehaviorIdle.h"
#include "types/CombatBehaviorThread.h"
#include "types/CombatBehaviorFallback.h"
#include "types/CombatBehaviorSequence.h"
#include "types/CombatBehaviorContextCloseMovement.h"
#include "types/CombatBehaviorContextChargingMovement.h"
#include "types/CombatAIFormulas.h"
#include "types/CombatBehaviorBackoff.h"
#include "types/CombatBehaviorSurround.h"
#include "types/ConditionalChildSelector.h"

// src: PC_PDB_2019 0x14084ff80
// CombatBehaviorTreeChargingCloseMovement::Initialize
// Unit: Game/AI/Combat/CombatBehaviorChargingMovement.cpp (CombatBehaviorChargingMovement.obj)

inline void* operator new(size_t, void* apWhere) { return apWhere; }
inline void operator delete(void*, void*) { }

// src: PC_PDB_2019 BSFixedString
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    BSFixedString& operator=(BSFixedString&& arOther);
    ~BSFixedString();

    const char* pString;
};

// "Fallback", by address: as a literal its text is the same, but the alignment padding after it differs in this object.
extern "C" const char str_Fallback[];

int FormatTextBuffer(char* apBuffer, size_t auiSize, const char* apFormat, ...);


// game/ai/combat/combatbehaviortree.h
class CombatBehaviorTreeNode
{
public:
    CombatBehaviorTreeNode();
    virtual ~CombatBehaviorTreeNode();
    virtual void Validate() const;
    virtual void Enter(CombatBehaviorThread* apThread) const;

    void AddChild(CombatBehaviorTreeNode* apNode);

    BSFixedString Name;
    CombatBehaviorTreeNode* pChildData;
    unsigned int uiChildCapacity;
    unsigned int uiPad1c;
    unsigned int uiChildCount;
    unsigned int uiPad24;
};


class CombatBehaviorTree
{
public:
    // the stand-in for the attacker of the thread being built: an actor handle the
    // expression resolves when the node runs
    class CombatBehaviorAttacker
    {
    public:
        operator Actor*() const;
    };

    class TreeBuilder : public BSTArrayHeapAllocator, public BSTArrayBase
    {
    public:
        __forceinline ~TreeBuilder()
        {
            if (data != 0)
            {
                Deallocate();
                size = 0;
            }
        }

        TreeBuilder& operator,(const TreeBuilder& arOther);
        TreeBuilder& operator[](const TreeBuilder& arOther);
        CombatBehaviorTreeNode* GetNode() const;
    };

    virtual void Initialize();

    static TreeBuilder AddNode(const char* apName, CombatBehaviorTreeNode* apNode);

protected:
    void CreateTree(CombatBehaviorTreeNode* apNode);

    CombatBehaviorTreeNode* pRoot;
    unsigned int uiNodeCount;
    unsigned int uiPad14;
};

// game/ai/combat/combatbehaviorexpression.h
template <class TExpression>
class CombatBehaviorExpression
{
public:
    CombatBehaviorExpression(const TExpression& arExpression) : kExpression(arExpression) { }

    template <class T> operator T() const;

    TExpression kExpression;
};


template <class TFunc, class TArg1>
class CombatBehaviorFunc1
{
public:
    CombatBehaviorFunc1(TFunc aFunc, const TArg1& arArg1) : pFunc(aFunc), kArg1(arArg1) { }

    TFunc pFunc;
    TArg1 kArg1;
};

template <class TContext, class TMemberFunc>
class CombatBehaviorMemberFunc
{
public:
    CombatBehaviorMemberFunc(TMemberFunc aFunc) : pFunc(aFunc) { }

    TMemberFunc pFunc;
};

template <class TContext, class TMemberFunc, class TArg1>
class CombatBehaviorMemberFunc1
{
public:
    CombatBehaviorMemberFunc1(TMemberFunc aFunc, const TArg1& arArg1) : pFunc(aFunc), kArg1(arArg1) { }

    TMemberFunc pFunc;
    TArg1 kArg1;
};

// game/ai/combat/combatbehaviortree.h â€” the node templates
template <class TObject>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode
{
};

template <class TObject>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<TObject>
{
};

template <class TObject, class TArg1>
class CombatBehaviorTreeNodeObject1 : public CombatBehaviorTreeNodeObjectBase<TObject>
{
public:
    CombatBehaviorTreeNodeObject1(const TArg1& arArg1) : kArg1(arArg1) { }

    TArg1 kArg1;
};

class CombatBehaviorTreeValueNodeBase : public CombatBehaviorTreeNode
{
public:
    CombatBehaviorTreeValueNodeBase(void* apNode) : pNode(apNode) { }

    void* pNode;
};

template <class TValue, class TExpression>
class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeValueNodeBase
{
public:
    CombatBehaviorTreeValueNodeT(const TExpression& arExpression, void* apNode)
        : CombatBehaviorTreeValueNodeBase(apNode), kExpression(arExpression)
    {
    }

    TExpression kExpression;
};

template <class TExpression>
class CombatBehaviorTreeConditionalNode : public CombatBehaviorTreeNode
{
public:
    CombatBehaviorTreeConditionalNode(const TExpression& arExpression, bool abInvert)
        : kExpression(arExpression), bInvert(abInvert)
    {
    }

    TExpression kExpression;
    bool bInvert;
};

template <class TExpression>
class CombatBehaviorTreeNodeExecuteFunction : public CombatBehaviorTreeNode
{
public:
    CombatBehaviorTreeNodeExecuteFunction(const TExpression& arExpression) : kExpression(arExpression) { }

    TExpression kExpression;
};

// game/ai/combat/combatbehaviormisc.h â€” the behaviours the nodes run
class CombatBehaviorCircle;
class CombatBehaviorReposition;
class CombatBehaviorAdvance;
class CombatBehaviorChargePast;
class CombatBehaviorForceFail;
class NextChildSelector;
class RandomChanceChildSelector;
template <class TSelector> class CombatBehaviorChildSelector;
template <class TSelector> class CombatBehaviorFallbackSelector;
template <class TSelector> class CombatBehaviorDynamicSelector;


class CombatBehaviorContextMovementBase
{
public:
    unsigned int uiState;
};



bool RandomBoolChance(float afChance);
extern "C" float CombatAIFormulas_CalcBackoffChance();

class CombatBehaviorTreeChargingCloseMovement : public CombatBehaviorTree
{
public:
    virtual void Initialize();
};

typedef CombatBehaviorTreeNodeObject1<CombatBehaviorIdle, float> IdleNode;
typedef CombatBehaviorTreeNodeObject<CombatBehaviorBackoff> BackoffNode;
typedef CombatBehaviorExpression<CombatBehaviorFunc<float (*)()> > BackoffChanceExpression;
typedef CombatBehaviorFunc1<bool (*)(float), BackoffChanceExpression> BackoffChanceFunc;
typedef CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<BackoffChanceFunc> > BackoffChanceNode;
typedef CombatBehaviorTreeNodeObject<CombatBehaviorCircle> CircleNode;
typedef CombatBehaviorTreeNodeObject<CombatBehaviorFallback> FallbackNode;
typedef CombatBehaviorFunc1<float (*)(Actor*), CombatBehaviorTree::CombatBehaviorAttacker> ActorChanceFunc;
typedef CombatBehaviorExpression<ActorChanceFunc> ActorChanceExpression;
typedef CombatBehaviorTreeValueNodeT<float, ActorChanceExpression> ActorChanceValueNode;
typedef CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<RandomChanceChildSelector> > RandomSelectorNode;
typedef CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<NextChildSelector> > SelectorNode;
typedef CombatBehaviorTreeValueNodeT<unsigned int, int> IndexValueNode;
typedef CombatBehaviorTreeNodeObject<CombatBehaviorSurround> SurroundNode;
typedef CombatBehaviorTreeNodeObject<CombatBehaviorReposition> RepositionNode;
typedef CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextChargingMovement,
    bool (CombatBehaviorContextCloseMovement::*)() const> > CloseStateExpression;
typedef CombatBehaviorTreeValueNodeT<unsigned int, CloseStateExpression> CloseStateValueNode;
typedef CombatBehaviorTreeNodeObject<CombatBehaviorAdvance> AdvanceNode;
typedef CombatBehaviorTreeNodeObject1<CombatBehaviorChargePast, bool> ChargePastNode;
typedef CombatBehaviorTreeNodeObject<CombatBehaviorForceFail> ForceFailNode;
typedef CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextChargingMovement,
    void (CombatBehaviorContextChargingMovement::*)()> > ActionExpression;
typedef CombatBehaviorTreeNodeExecuteFunction<ActionExpression> ActionNode;
typedef CombatBehaviorTreeNodeObject<CombatBehaviorSequence> SequenceNode;
typedef CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextChargingMovement,
    bool (CombatBehaviorContextChargingMovement::*)() const> > ChargingStateExpression;
typedef CombatBehaviorTreeValueNodeT<unsigned int, ChargingStateExpression> ChargingStateValueNode;
typedef CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBehaviorContextChargingMovement,
    bool (CombatBehaviorContextChargingMovement::*)(bool), bool> > ChargingToggleExpression;
typedef CombatBehaviorTreeValueNodeT<unsigned int, ChargingToggleExpression> ChargingToggleValueNode;
typedef CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> DynamicSelectorNode;


template <class TNode>
static inline CombatBehaviorTreeNode* CreateObject()
{
    void* pMemory = MemoryManager::Instance().Allocate(sizeof(TNode), 0, false);
    return pMemory ? new (pMemory) TNode() : 0;
}

template <class TNode, class TArg1>
static inline CombatBehaviorTreeNode* CreateObject(const TArg1& arArg1)
{
    void* pMemory = MemoryManager::Instance().Allocate(sizeof(TNode), 0, false);
    return pMemory ? new (pMemory) TNode(arArg1) : 0;
}

template <class TExpression>
static inline CombatBehaviorTreeNode* CreateConditionalNode(const TExpression& arExpression, bool abInvert)
{
    typedef CombatBehaviorTreeConditionalNode<TExpression> Node;
    void* pMemory = MemoryManager::Instance().Allocate(sizeof(Node), 0, false);
    return pMemory ? new (pMemory) Node(arExpression, abInvert) : 0;
}

template <class TValue, class TExpression>
static inline CombatBehaviorTreeNode* CreateValueNode(const TExpression& arExpression, void* apNode)
{
    typedef CombatBehaviorTreeValueNodeT<TValue, TExpression> Node;
    void* pMemory = MemoryManager::Instance().Allocate(sizeof(Node), 0, false);
    return pMemory ? new (pMemory) Node(arExpression, apNode) : 0;
}

template <class TValue, class TExpression>
static inline CombatBehaviorTree::TreeBuilder AddValueNode(const char* apName, const TExpression& arExpression, CombatBehaviorTreeNode* apNode)
{
    CombatBehaviorTreeNode* pValueNode = CreateValueNode<TValue>(arExpression, apNode);
    apNode->Name = BSFixedString(apName);
    char acBuffer[260];
    FormatTextBuffer(acBuffer, sizeof(acBuffer), "ValueNode - %s", apName);
    return CombatBehaviorTree::AddNode(acBuffer, pValueNode);
}

template <class TExpression>
static inline CombatBehaviorTree::TreeBuilder AddRandomNode(const char* apName, const TExpression& arExpression, bool abInvert, CombatBehaviorTreeNode* apNode)
{
    CombatBehaviorTreeNode* pChanceNode = CreateConditionalNode(arExpression, abInvert);
    char acBuffer[260];
    FormatTextBuffer(acBuffer, sizeof(acBuffer), "RandomNode - %s", apName);
    pChanceNode->Name = BSFixedString(acBuffer);
    pChanceNode->AddChild(apNode);
    return CombatBehaviorTree::AddNode(apName, apNode);
}

void CombatBehaviorTreeChargingCloseMovement::Initialize()
{
    CreateTree((AddNode("Action Selector", CreateObject<SelectorNode>())
    [
        AddNode("Charging Movement Dynamic Selector", CreateObject<DynamicSelectorNode>(1.0f))
        [
            AddValueNode<unsigned int>("Abort Dynamic Movement to Flip-Throw Nearby Dynamic Object", ChargingToggleExpression(CombatBehaviorMemberFunc1<CombatBehaviorContextChargingMovement, bool (CombatBehaviorContextChargingMovement::*)(bool), bool>(&CombatBehaviorContextChargingMovement::CheckShouldFlipThrow, true)), CreateObject<ForceFailNode>()),
            AddValueNode<unsigned int>("Disengage From Standard Close Actions; Return to Charging Actions", ChargingStateExpression(CombatBehaviorMemberFunc<CombatBehaviorContextChargingMovement, bool (CombatBehaviorContextChargingMovement::*)() const>(&CombatBehaviorContextChargingMovement::CheckDisengage)), CreateObject<SequenceNode>())
            [
                AddNode("Reset Timer", CreateObject<ActionNode>(ActionExpression(CombatBehaviorMemberFunc<CombatBehaviorContextChargingMovement, void (CombatBehaviorContextChargingMovement::*)()>(&CombatBehaviorContextChargingMovement::ResetDisengageTimer)))),
                AddNode("Return to charging actions", CreateObject<ForceFailNode>())
            ],
            AddValueNode<unsigned int>("Out of Range Movement Selector", CloseStateExpression(CombatBehaviorMemberFunc<CombatBehaviorContextChargingMovement, bool (CombatBehaviorContextCloseMovement::*)() const>(&CombatBehaviorContextCloseMovement::CheckOutOfRange)), CreateObject<SelectorNode>())
            [
                AddNode("Sprint Back Into Range", CreateObject<ChargePastNode>(true)),
                AddNode("Advance", CreateObject<AdvanceNode>()),
                AddNode("Surround", CreateObject<SurroundNode>()),
                AddNode("Charging Movement Idle", CreateObject<IdleNode>(0.25f))
            ],
            AddValueNode<unsigned int>("Out of Position Movement Selector", CloseStateExpression(CombatBehaviorMemberFunc<CombatBehaviorContextChargingMovement, bool (CombatBehaviorContextCloseMovement::*)() const>(&CombatBehaviorContextCloseMovement::CheckOutOfPosition)), CreateObject<SelectorNode>())
            [
                AddNode("Reposition", CreateObject<RepositionNode>()),
                AddNode("Surround", CreateObject<SurroundNode>()),
                AddNode("Charging Movement Idle", CreateObject<IdleNode>(0.25f))
            ],
            AddValueNode<unsigned int>("In Range Movement Selector", 1, CreateObject<SelectorNode>())
            [
                AddNode("Fallback/Circle Selector", CreateObject<RandomSelectorNode>())
                [
                    AddValueNode<float>(str_Fallback, ActorChanceExpression(ActorChanceFunc(CombatAIFormulas::CalcFallbackChance, CombatBehaviorAttacker())), CreateObject<FallbackNode>()),
                    AddValueNode<float>("Circle", ActorChanceExpression(ActorChanceFunc(CombatAIFormulas::CalcCircleChance, CombatBehaviorAttacker())), CreateObject<CircleNode>())
                ],
                AddRandomNode("Backoff", CombatBehaviorExpression<BackoffChanceFunc>(BackoffChanceFunc(RandomBoolChance, BackoffChanceExpression(CombatBehaviorFunc<float (*)()>(CombatAIFormulas_CalcBackoffChance)))), true, CreateObject<BackoffNode>()),
                AddNode("Charging Movement Idle", CreateObject<IdleNode>(0.25f))
            ]
        ]
    ]).GetNode());
}
