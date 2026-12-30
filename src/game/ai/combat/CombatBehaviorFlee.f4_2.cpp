// Functions of game/ai/combat/CombatBehaviorFlee in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "ActorValueOwner.h"
#include "BSIntrusiveRefCounted.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "shared/BSPrecisionTimer.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "shared/CombatBehaviorFunc.h"
#include "shared/CombatBehaviorTree.h"
#include "TESObjectREFR.h"
#include "ActorState.h"
#include "shared/CombatPathBuilder.h"
#include "shared/AStarNode.h"
#include "shared/AStarSearchBase.h"

// @f4 0x14113e460  game/ai/combat/CombatBehaviorFlee.cpp:775
namespace ns_CombatBehaviorTreeHide_Initialize {
// CombatBehaviorTreeHide, virtual function slot 0: builds the hiding behavior tree.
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

class CombatBlackboardFlag;
extern CombatBlackboardFlag HidingBlackboardFlag;

// Angle to turn by when hiding, and how close to the player to hide.
extern float DEG_180_CombatBehaviorFlee;
extern float fCombatHidePlayerTeammateDistanceMin_uValue_str;

// Two bases, so that pointers to its members carry an adjustment.
class Actor : public ActorState, public ActorValueOwner {
public:
    bool Actor_IsPlayerTeammate() const;
};

// Gives the reference to hide near.
TESObjectREFR* GetPlayer();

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

class CombatBehaviorHide;
class CombatBehaviorFaceAngle;
class CombatBehaviorTrackTarget;
class CombatBehaviorParallel;
class CombatBehaviorForceSuccess;
class CombatBehaviorFlee;
class CombatBehaviorMoveToReference;
class CombatBehaviorFleeToCover;
class CombatBehaviorSequence;
class CombatBehaviorRepeat;
class CombatBehaviorEnableBlackboardFlag;
class CombatBehaviorContextHide;
class NextChildSelector;
template <class S> class CombatBehaviorFallbackSelector;

template <class C, class F>
class CombatBehaviorMemberFunc {
public:
    CombatBehaviorMemberFunc(F f) : func(f) {}
    F func;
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
    CombatBehaviorTreeNodeObject1(const A& a) : arg(a) {}
    virtual void Unk00();
    A arg;
};
template <class T, class A, class B>
class CombatBehaviorTreeNodeObject2 : public TreeNode {
public:
    CombatBehaviorTreeNodeObject2(const A& a, const B& b) : arg1(a), arg2(b) {}
    virtual void Unk00();
    A arg1;
    B arg2;
};
template <class C>
class CombatBehaviorTreeCreateContextNode : public TreeNode {
public:
    CombatBehaviorTreeCreateContextNode() {}
    virtual void Unk00();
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

template <class T>
inline TreeNode* CreateObject() {
    return new CombatBehaviorTreeNodeObject<T>;
}

template <class T, class A>
inline TreeNode* CreateObject1(const A& a) {
    return new CombatBehaviorTreeNodeObject1<T, A>(a);
}

template <class T, class A, class B>
inline TreeNode* CreateObject2(const A& a, const B& b) {
    return new CombatBehaviorTreeNodeObject2<T, A, B>(a, b);
}

template <class C>
inline TreeNode* CreateContext() {
    return new CombatBehaviorTreeCreateContextNode<C>;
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

typedef CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const> ActorTestFunc;
typedef CombatBehaviorExpression<ActorTestFunc> ActorTest;
typedef CombatBehaviorFunc<TESObjectREFR* (*)()> ReferenceFunc;
typedef CombatBehaviorExpression<ReferenceFunc> Reference;
typedef CombatBehaviorFallbackSelector<NextChildSelector> NextFallback;

void CombatBehaviorTreeHide_Initialize(CombatBehaviorTree* tree) {
    CombatBehaviorTree_CreateTree(tree,
        TreeBuilder("Hide Context", CreateContext<CombatBehaviorContextHide>()).CombatBehaviorTree_TreeBuilder_operator_index(
            TreeBuilder("Enable Hiding Flag", CreateObject1<CombatBehaviorEnableBlackboardFlag, CombatBlackboardFlag*>(&HidingBlackboardFlag)).CombatBehaviorTree_TreeBuilder_operator_index(
                TreeBuilder("Hide Repeat", CreateObject<CombatBehaviorRepeat>()).CombatBehaviorTree_TreeBuilder_operator_index(
                    TreeBuilder("Hide Sequence", CreateObject<CombatBehaviorSequence>()).CombatBehaviorTree_TreeBuilder_operator_index(
                        TreeBuilder("Hide Selector", CreateObject<NextFallback>()).CombatBehaviorTree_TreeBuilder_operator_index(
                            TreeBuilder("Hide Behind Cover", CreateObject<CombatBehaviorFleeToCover>()).CombatBehaviorTree_TreeBuilder_operator_comma(
                                CreateConditional<CombatBehaviorMoveToReference, ActorTest>("Hide Near Player", ActorTestFunc(&Actor::Actor_IsPlayerTeammate), true, CreateObject2<CombatBehaviorMoveToReference, Reference, float>(ReferenceFunc(GetPlayer), -fCombatHidePlayerTeammateDistanceMin_uValue_str))).CombatBehaviorTree_TreeBuilder_operator_comma(
                                TreeBuilder("Find Hiding Place", CreateObject<CombatBehaviorFlee>())).CombatBehaviorTree_TreeBuilder_operator_comma(
                                TreeBuilder("Force Success", CreateObject<CombatBehaviorForceSuccess>())))
                        .CombatBehaviorTree_TreeBuilder_operator_comma(
                            TreeBuilder("Hide Parallel", CreateObject<CombatBehaviorParallel>()).CombatBehaviorTree_TreeBuilder_operator_index(
                                TreeBuilder("Track Target", CreateObject<CombatBehaviorTrackTarget>()).CombatBehaviorTree_TreeBuilder_operator_comma(
                                    TreeBuilder("Turn Around", CreateObject2<CombatBehaviorFaceAngle, float, bool>(DEG_180_CombatBehaviorFlee, true))).CombatBehaviorTree_TreeBuilder_operator_comma(
                                    TreeBuilder("Hide", CreateObject<CombatBehaviorHide>()))))))))
        .CombatBehaviorTree_TreeBuilder_GetNode());
}
}   // namespace ns_CombatBehaviorTreeHide_Initialize

// @f4 0x141143aa0  game/ai/combat/CombatPathBuilder.inl:203
namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyStandard {
class CombatNavmeshSearch; class CombatNavmeshSearchNode; class BSFastNavmeshEdgeHandle;
extern "C" void* CombatNavmeshSearch_ctor(void*);
extern "C" void* CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch(void*, void*);
class CombatPathingRequest {
public:
  bool QuerySearchFlag(CombatNavmeshSearch* search) const {
   typedef bool (*Query)(const CombatPathingRequest*,CombatNavmeshSearch*);
   return reinterpret_cast<Query>((*reinterpret_cast<void* const* const*>(this))[8])(this,search);
  }
};
struct BSTSmartPointerIntrusiveRefCount {};
template<class T,class P> class BSTSmartPointer { public: T* pObject; };
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
template<class T,class Alloc,unsigned int N> class BSTObjectArena : public Alloc {
public: struct Page; Page* pHead; Page** ppTail; Page* pCurr; Page* pAvail; char* pCurrAddPos;char* pCurrHeadPos;unsigned int Size;
};
template<class T,class E,unsigned int N> class AStarNodeHeap { public: BSTObjectArena<AStarNode<T,E>,BSTObjectArenaHeapAlloc,N> Arena; };
class SearchTreePolicy : public BSTObjectArenaHeapAlloc { public: struct Node;unsigned int uiActiveEntry,uiAllocatedSize;Node* pRoot;Node* pAvailNodes; };
struct SearchTreeTraits {};
class SearchTree : public SearchTreeTraits,public SearchTreePolicy {};
template<class T,class E> class AStarQueue { public: float fMaxFitness; AStarNode<T,E>* Buckets[20]; };
class SearchSmallArray { public: unsigned int uiCapacity; union { void* heap; AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle>* entries[3]; } storage; unsigned int size; };
template<class T,class E,int N> class __declspec(novtable) AStarSearch : public AStarSearchBase {
public:
  virtual ~AStarSearch();
  AStarNodeHeap<T,E,512> NodeHeap;
  SearchTree AStarNodeMap;
  AStarQueue<T,E> SearchQueue;
  AStarNode<T,E>* pBestNodeSoFar;AStarNode<T,E>* pLastSearchedNode;AStarNode<T,E>* pStartAStarNode;
  BSPrecisionTimer SearchTimer;
  SearchSmallArray ConnectedNodes;
  bool bIsRunningInTasklet;
};
template<class T> class SearchArray { public: BSTArrayHeapAllocator allocator;BSTArrayBase base; };
class __declspec(novtable) CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle,3> {
public:
  enum STATE { STATE_DEFAULT=0 };
  CombatPathBuilder* pBuilder;
  BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount> spRequest;
  SearchArray<CombatNavmeshSearchNode> NodeArray;
  SearchArray<BSFastNavmeshEdgeHandle> LinkArray;
  SearchArray<CombatNavmeshSearchNode> WaypointArray;
  const AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle>* pAlternateGoalNode;
  STATE eState;
  CombatNavmeshSearch(CombatPathBuilder*,const BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>&) { CombatNavmeshSearch_ctor(this); }
};
class CombatPathingGoalPolicy {
public: CombatNavmeshSearch* pSearch;CombatPathingGoalPolicy():pSearch(0) {} void Setup(CombatNavmeshSearch* search) { pSearch=search; }
};
class CombatPathingGoalPolicyFlee : public CombatPathingGoalPolicy {
public: NiPoint3 Location;float fMinDistance;
  CombatPathingGoalPolicyFlee() {
   Location.x=NiPoint3_ZERO; Location.y=NiPoint3_ZERO_y; (&Location.z)[0]=NiPoint3_ZERO_z; fMinDistance=0.0f;
  }
};
class CombatPathingSearchPolicy { public: CombatNavmeshSearch* pSearch;CombatPathingSearchPolicy():pSearch(0) {} };
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
  CombatPathingRequest* pRequest;
  bool bBackwardSearch,bLargeActor,bCanWalk,bCanSwim,bCanFloat;
  CombatPathingSearchPolicyStandard():pRequest(0),bBackwardSearch(false),bLargeActor(false),bCanWalk(true),bCanSwim(false),bCanFloat(false) {}
  void Setup(CombatNavmeshSearch* search) { CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch(this,search); }
};
template<class Goal,class Policy> class CombatNavmeshSearchT : public CombatNavmeshSearch,public Goal,public Policy {
public:
  CombatNavmeshSearchT(CombatPathBuilder*,const BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>&);
  virtual ~CombatNavmeshSearchT();
};
static_assert(sizeof(CombatNavmeshSearch)==464,"search layout");

template<>
CombatNavmeshSearchT<CombatPathingGoalPolicyFlee,CombatPathingSearchPolicyStandard>::CombatNavmeshSearchT(CombatPathBuilder* builder,const BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>& request):CombatNavmeshSearch(builder,request)
{
  if(!spRequest.pObject->QuerySearchFlag(this)) eState=static_cast<STATE>(2);
  CombatPathingGoalPolicyFlee::Setup(this);
  CombatPathingSearchPolicyStandard::Setup(this);
}
}   // namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyStandard
