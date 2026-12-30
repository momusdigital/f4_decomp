// Functions of game/ai/combat/CombatBehaviorLowCombat in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <float.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "shared/CombatBehaviorAction.h"
#include "shared/CombatBehaviorAttacker.h"
#include "shared/NodeData.h"
#include "shared/OpLessThan.h"
#include "shared/OpNot.h"
#include "shared/HandleManager.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "shared/CombatState.h"
#include "types/CombatGroup.h"
#include "types/CombatController.h"
#include "types/CombatBehaviorPursueTarget.h"
#include "types/CombatBehaviorRepeat.h"
#include "types/ConditionalChildSelector.h"
#include "types/OpAnd.h"

// @f4 0x14115bcc0  game/ai/combat/CombatBehaviorLowCombat.cpp:53
namespace ns_CombatBehaviorAttackLow_Update {
class Actor;

template <unsigned int BitCount, unsigned int ExtraBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    unsigned int uiHandle;
};


extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;


template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* obj)
    {
        if (m_pObject != obj)
        {
            if (obj != 0)
                obj->IncRefCount();
            T* prev = m_pObject;
            m_pObject = obj;
            if (prev != 0)
                prev->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

struct HandleTableEntry
{
    uint32_t flags;
    uint32_t padding;
    void* object;
};

extern HandleTableEntry g_handleTable[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(
        const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
        NiPointer<T>& aSmartPointer)
    {
        uint32_t raw = aHandle.uiHandle;
        if (raw != 0)
        {
            uint32_t index = raw & 0x1FFFFFu;
            uint32_t age = raw & 0x3E00000u;
            HandleTableEntry& entry = g_handleTable[index];
            T* candidate = entry.object ? reinterpret_cast<T*>(reinterpret_cast<char*>(entry.object) - 0x20) : 0;
            aSmartPointer = candidate;
            if ((entry.flags & 0x4000000u) == 0 || (entry.flags & 0x3E00000u) != age ||
                entry.object == 0)
            {
                aSmartPointer = 0;
                return false;
            }
            return aSmartPointer.m_pObject != 0;
        }
        aSmartPointer = 0;
        return false;
    }
};

class HitData
{
public:
    HitData();
    ~HitData();
    void InitializeHitData(Actor* apAttacker, Actor* apTarget, float afDamage);

    uint64_t fields[28];
};

class Actor
{
public:
    float GetDamagePerSecond(Actor* apTarget);
    bool IsFleeing();
    void HitMe(const HitData& arHitData);

    void IncRefCount() { refObj.IncRefCount(); }
    void DecRefCount() { refObj.DecRefCount(); }

    uint64_t formData[4];
    BSHandleRefObject refObj;
};

struct CombatHandlePtrProxy
{
    Actor* pCached;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hHandle;

    CombatHandlePtrProxy(Actor* apCached, const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& ahHandle)
        : pCached(apCached), hHandle(apCached ? BSUntypedPointerHandle_21_5_hNull : ahHandle)
    {}
};

struct CombatHandlePtr
{
    NiPointer<Actor> spActor;
    Actor* pActor;

    CombatHandlePtr(const CombatHandlePtrProxy& aProxy)
        : spActor()
    {
        if (aProxy.hHandle.uiHandle != 0)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(aProxy.hHandle, spActor);
            pActor = spActor.m_pObject;
        }
        else
        {
            pActor = aProxy.pCached;
        }
    }

    Actor* const& GetPtr() const { return pActor; }
    operator Actor*() const { return pActor; }
    Actor* operator->() const { return pActor; }
};

class CombatController
{
public:
    uint64_t data00[13];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    uint64_t data70[33];
    Actor* pCachedAttacker;
    Actor* pCachedTarget;

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetAttackerHandle() const { return hAttacker; }
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetTargetHandle() const { return hTarget; }

    CombatHandlePtrProxy GetAttacker() const
    {
        return CombatHandlePtrProxy(pCachedAttacker, GetAttackerHandle());
    }

    CombatHandlePtrProxy GetTarget() const
    {
        return CombatHandlePtrProxy(pCachedTarget, GetTargetHandle());
    }
};

class CombatBehaviorController
{
public:
    uint64_t data00[13];
    CombatController* pCombatController;
};

class CombatBehaviorThread
{
public:
    uint64_t data00[43];
    CombatBehaviorController* pController;

    CombatController* GetCombatController() const { return pController->pCombatController; }
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

namespace BSRandom {
float Float0To1();
}

extern float fCombatLowFleeingTargetHitPercent_uValue_str;
extern float fCombatLowTargetHitPercent_uValue_str;

class CombatBehaviorAttackLow : public CombatBehaviorAction
{
public:
    void Update();
};

// src: PC_PDB_2019 0x14115bcc0
void CombatBehaviorAttackLow::Update()
{
    CombatHandlePtr spattacker(CombatBehaviorController_pCurrentThread->GetCombatController()->GetAttacker());
    CombatHandlePtr sptarget(CombatBehaviorController_pCurrentThread->GetCombatController()->GetTarget());

    float fDamage = spattacker->GetDamagePerSecond(sptarget);
    float fChance = sptarget->IsFleeing() ? fCombatLowFleeingTargetHitPercent_uValue_str : fCombatLowTargetHitPercent_uValue_str;
    if (BSRandom::Float0To1() > fChance)
        return;

    HitData data;
    data.InitializeHitData(spattacker, sptarget, fDamage);
    sptarget->HitMe(data);
}
}   // namespace ns_CombatBehaviorAttackLow_Update

// @f4 0x14115beb0  game/ai/combat/CombatBehaviorLowCombat.cpp:70
namespace ns_CombatBehaviorPursueTarget_Enter {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {
public:
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  NiPointer &operator=(T *value) throw() {
    if (ptr != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      T *old = ptr;
      ptr = value;
      if (old)
        old->Release();
    }
    return *this;
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h)
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
struct CombatController {
  char behaviorState[0x68];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
static inline CombatController *GetController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}
struct CombatPathRequest {
  char state[0x83];
  unsigned char bA : 1;
  unsigned char bB : 1;
};
class CombatPath {
public:
  virtual ~CombatPath() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!count)
      DeleteThis();
  }
  virtual void GetObjectType() throw();
  virtual void SaveGame() throw();
  virtual void LoadGame() throw();
  virtual void Update() throw();
  virtual void Queue() throw();
  virtual void Start() throw();
  virtual void v8() throw();
  virtual void v9() throw();
  virtual void GetPathDistance() throw();
  virtual void CheckFinalPathSegment() throw();
  virtual void CalculatePathLocation() throw();
  virtual void v13() throw();
  virtual void v14() throw();
  virtual void SetAccelerationDecelerationMult() throw();
  virtual void GetPathRequest() throw();
  virtual CombatPathRequest *GetRequest() throw();
};
template <class T> class CombatFlagsT {
public:
  template <class F>
  CombatFlagsT(const F &arFlags) : Flags(arFlags.iFlags) {}
  T Flags;
};
struct CombatPathFlag {
  CombatPathFlag(__int64 aiFlags) : iFlags(aiFlags) {}
  __int64 iFlags;
};
class CombatPathUtilities {
public:
  static CombatPath *CreatePath(Actor *apActor, Actor *apTarget, float afRadius,
                                CombatFlagsT<__int64> aParameters) throw();
};
class CombatBehaviorPursueTarget {
public:
  NiPointer<CombatPath> spPath;
  void Enter();
};
// src: PC_PDB_2019 0x14115beb0
void CombatBehaviorPursueTarget::Enter() {
  CombatController *controller = GetController();
  ActorRef spattacker(ActorSource(controller->spCachedAttacker,
                                  ActorHandle(controller->hAttacker)));
  controller = GetController();
  ActorRef sptarget(ActorSource(controller->spCachedTarget,
                                ActorHandle(controller->hTarget)));
  spPath.Set(CombatPathUtilities::CreatePath(spattacker.actor, sptarget.actor,
                                             -1.0f, CombatPathFlag(5)));
  spPath.ptr->Start();
}
}   // namespace ns_CombatBehaviorPursueTarget_Enter

// @f4 0x14115c290  game/ai/combat/CombatBehaviorLowCombat.cpp:34
namespace ns_CombatBehaviorTreeLowCombat_Initialize {
// Builds the low combat behavior tree (search, pursue, attack, return to area, flee).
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

class CombatState {
public:
    bool QTargetLost() const;
    bool CheckShouldFlee() const;
};
float CombatUtilities_CalculateDistanceSquared_TESObjectREFR(const TESObjectREFR* a, const TESObjectREFR* b);
extern float fCombatLowMaxAttackDistance_uValue_str;

class CombatBehaviorTreeNode_ctor_;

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

class CombatBehaviorAttackLow;
template <class S> class CombatBehaviorDynamicSelector;
template <class C, class F>
class CombatBehaviorMemberFunc {
public:
    CombatBehaviorMemberFunc(F f) : func(f) {}
    F func;
};
template <class C, class F, class A>
class CombatBehaviorMemberFunc1 {
public:
    CombatBehaviorMemberFunc1(F f) : func(f) {}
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
template <class A, class B, class Op>
class CombatBehaviorBinaryExpression {
public:
    CombatBehaviorBinaryExpression(const A& a, const B& b) : left(a), right(b) {}
    A left;
    B right;
};
template <class A, class Op>
class CombatBehaviorUnaryExpression {
public:
    CombatBehaviorUnaryExpression(const A& a) : arg(a) {}
    A arg;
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
// The part of a value node that does not depend on the value type.
class CombatBehaviorTreeValueNode : public TreeNode {
public:
    CombatBehaviorTreeValueNode(TreeNode* c) : child(c) {}
    TreeNode* child;
};
template <class V, class E>
class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeValueNode {
public:
    CombatBehaviorTreeValueNodeT(TreeNode* c, const E& e) : CombatBehaviorTreeValueNode(c), expr(e) {}
    virtual void Unk00();
    E expr;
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

template <class T, class A>
inline TreeNode* CreateObject1(const A& arg) {
    return new CombatBehaviorTreeNodeObject1<T, A>(arg);
}

template <class V, class E>
inline TreeBuilder CreateValueNode(const char* name, const E& e, TreeNode* child) {
    TreeNode* node = new CombatBehaviorTreeValueNodeT<V, E>(child, e);
    child->name.BSFixedString_operator_assign_2(BSFixedString(name));
    char buffer[260];
    FormatTextBuffer(buffer, sizeof(buffer), "ValueNode - %s", name);
    return TreeBuilder(buffer, node);
}

template <class V, class E, class A, class B>
inline TreeBuilder CreateValueNode2(const char* name, const A& a, const B& b, TreeNode* child) {
    E e(a, b);
    TreeNode* node = new CombatBehaviorTreeValueNodeT<V, CombatBehaviorExpression<E> >(child, e);
    child->name.BSFixedString_operator_assign_2(BSFixedString(name));
    char buffer[260];
    FormatTextBuffer(buffer, sizeof(buffer), "ValueNode - %s", name);
    return TreeBuilder(buffer, node);
}

template <class V, class E, class A>
inline TreeBuilder CreateValueNode1(const char* name, const A& a, TreeNode* child) {
    E e(a);
    TreeNode* node = new CombatBehaviorTreeValueNodeT<V, CombatBehaviorExpression<E> >(child, e);
    child->name.BSFixedString_operator_assign_2(BSFixedString(name));
    char buffer[260];
    FormatTextBuffer(buffer, sizeof(buffer), "ValueNode - %s", name);
    return TreeBuilder(buffer, node);
}

typedef CombatBehaviorMemberFunc<CombatGroup, bool (CombatGroup::*)() const> GroupTest;
typedef CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const> StateTest;
typedef CombatBehaviorUnaryExpression<StateTest, OpNot> StateNot;
typedef CombatBehaviorMemberFunc1<CombatController, bool (CombatController::*)(Actor*) const, CombatBehaviorTree::CombatBehaviorAttacker> ControllerTest;
typedef CombatBehaviorUnaryExpression<ControllerTest, OpNot> ControllerNot;
typedef CombatBehaviorFunc2<float (*)(const TESObjectREFR*, const TESObjectREFR*), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget> DistanceFunc;
typedef CombatBehaviorBinaryExpression<DistanceFunc, float, OpLessThan> DistanceLess;
typedef CombatBehaviorExpression<DistanceLess> DistanceLessExpr;
typedef CombatBehaviorBinaryExpression<StateNot, DistanceLessExpr, OpAnd> AttackTest;

void CombatBehaviorTreeLowCombat_Initialize(CombatBehaviorTree* tree) {
    float range = fCombatLowMaxAttackDistance_uValue_str;
    range *= range;
    CombatBehaviorTree_CreateTree(tree,
        TreeBuilder("Low Combat Repeat", CreateObject<CombatBehaviorRepeat>()).CombatBehaviorTree_TreeBuilder_operator_index(
            TreeBuilder("!Low Combat Selector", CreateObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>(1.0f)).CombatBehaviorTree_TreeBuilder_operator_index(
                CreateValueNode<uint32_t, CombatBehaviorExpression<StateTest> >("Flee Link", StateTest(&CombatState::CheckShouldFlee), CombatBehaviorTree_CreateLink("Flee")).CombatBehaviorTree_TreeBuilder_operator_comma(
                CreateValueNode1<uint32_t, ControllerNot>("Return to Combat Area Link", ControllerTest(&CombatController::CheckCombatArea), CombatBehaviorTree_CreateLink("ReturnToCombatArea"))).CombatBehaviorTree_TreeBuilder_operator_comma(
                CreateValueNode2<uint32_t, AttackTest>("Attack", StateNot(StateTest(&CombatState::QTargetLost)), DistanceLessExpr(DistanceLess(DistanceFunc(CombatUtilities_CalculateDistanceSquared_TESObjectREFR), range)), CreateObject<CombatBehaviorAttackLow>())).CombatBehaviorTree_TreeBuilder_operator_comma(
                CreateValueNode<uint32_t, CombatBehaviorExpression<StateNot> >("Pursue", StateNot(StateTest(&CombatState::QTargetLost)), CreateObject<CombatBehaviorPursueTarget>())).CombatBehaviorTree_TreeBuilder_operator_comma(
                CreateValueNode<uint32_t, CombatBehaviorExpression<GroupTest> >("Search Link", GroupTest(&CombatGroup::IsSearching), CombatBehaviorTree_CreateLink("Search")))))
        .CombatBehaviorTree_TreeBuilder_GetNode());
}
}   // namespace ns_CombatBehaviorTreeLowCombat_Initialize

// @f4 0x14115d060  game/ai/combat/CombatBehaviorTree.inl:86
namespace ns_CombatBehaviorTree_AddValueNodeT_TESObjectREFR {
// BSFixedString: a pooled engine string, one pointer wide. The constructor from text and the destructor are bound
// by name; the move assignment is called by its address.
class BSFixedString
{
public:
	BSFixedString(const char* a_string);
	BSFixedString() {}
	~BSFixedString();
	BSFixedString& BSFixedString_operator_assign_2(BSFixedString&& a_other);

	const char* m_data;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

int FormatTextBuffer(char* a_buffer, size_t a_size, const char* a_format, ...);

// src: RTTI (??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$
// CombatBehaviorUnaryExpression@V?$CombatBehaviorMemberFunc@VCombatState@@P81@EBA_NXZ@@UOpNot@@@@V?$
// CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$CombatBehaviorFunc2@P6AMPEBVTESObjectREFR@@0@Z
// VCombatBehaviorAttacker@CombatBehaviorTree@@VCombatBehaviorTarget@3@@@MUOpLessThan@@@@@@UOpAnd@@@@@@@@6B@ at
// CombatBehaviorTreeValueNodeT_vftable_TESObjectREFR, the vtable installed here).
extern const void* const CombatBehaviorTreeValueNodeT_vftable_TESObjectREFR;



struct CombatBehaviorTarget
{
};

// !state.Function(): a const bool member function of the combat state, negated.
struct NotStateExpression
{
	bool (CombatState::*m_function)() const;  // 00
};

// Function(attacker, target): a float function of two references, given the attacker and the target.
struct AttackerTargetFunction
{
	float (*m_function)(const TESObjectREFR*, const TESObjectREFR*);  // 00
	CombatBehaviorAttacker m_attacker;                                 // 08
	CombatBehaviorTarget m_target;                                     // 09
};

// Function(attacker, target) < value.
struct LessThanExpression
{
	AttackerTargetFunction m_left;  // 00
	float m_value;                  // 10
};

// The value expression: (!state.Function()) && (Function(attacker, target) < value).
struct ValueExpression
{
	NotStateExpression m_left;   // 00
	LessThanExpression m_right;  // 08
};

struct CombatBehaviorTreeNode;
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* a_node);

// A behaviour-tree node: vtable, name, the rest of the base part (built by CombatBehaviorTreeNode_ctor).
struct CombatBehaviorTreeNode
{
	const void* const* m_vtable;  // 00
	BSFixedString m_name;         // 08
	CombatBehaviorTreeNode* pParent;                  // 10
	void* pChildArray;                  // 18
	void* unk20;                  // 20

	CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
};

// The value node built here: the base node, the child it decides for and its expression.
struct ValueNode : CombatBehaviorTreeNode
{
	CombatBehaviorTreeNode* m_child;  // 28
	ValueExpression m_expression;     // 30

	ValueNode(CombatBehaviorTreeNode* a_child, const ValueExpression& a_expression) :
		m_child(a_child)
	{
		m_vtable = &CombatBehaviorTreeValueNodeT_vftable_TESObjectREFR;
		m_expression = a_expression;
	}
};

// The value returned: what CombatBehaviorTree_AddNode makes of a node name and a node.
struct TreeNodeResult
{
	void* m_first;   // 00
	void* m_second;  // 08

	TreeNodeResult(const TreeNodeResult& a_other);
};

TreeNodeResult CombatBehaviorTree_AddNode(const char* a_name, CombatBehaviorTreeNode* a_node);

// Creates a value node over a child: the child takes the given name, the value node is named "ValueNode - <name>",
// and the result for the value node is returned.
TreeNodeResult CombatBehaviorTree_AddValueNodeT_TESObjectREFR(const char* apName, const ValueExpression* arValue, CombatBehaviorTreeNode* apNode)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ValueNode* node = new (MemoryManager_Instance_cbuffer.Allocate(sizeof(ValueNode), 0, false)) ValueNode(apNode, *arValue);

	apNode->m_name.BSFixedString_operator_assign_2(BSFixedString(apName));
	char pname[260];
	FormatTextBuffer(pname, 260, "ValueNode - %s", apName);
	return CombatBehaviorTree_AddNode(pname, node);
}
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_TESObjectREFR

// @f4 0x14115d350  game/ai/combat/CombatBehaviorTree.inl:86
namespace ns_CombatBehaviorTree_AddValueNodeT_CombatController {
struct BSFixedString
{
    const char* data;
    BSFixedString(const char* text);
    ~BSFixedString();
};

struct NodeBase
{
    void* vtable;
    uint8_t field_08[0x20];
    void* owner;
    NodeData data;
};

struct Owner
{
    uint8_t field_00[8];
    uint8_t registry[8];
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern char CombatBehaviorTreeValueNodeT_vftable_CombatController;

void MemoryManager_UpdateInitState(MemoryManager* heap, int* state);
void CombatBehaviorTreeNode_ctor(NodeBase* node);
void BSFixedString_operator_assign_2(void* registry, const BSFixedString& name);
void* CombatBehaviorTree_AddNode(void* result, const char* label, NodeBase* node);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Builds a node, registers its name with the owner and wraps it in a labelled result.
void* CombatBehaviorTree_AddValueNodeT_CombatController(void* result, const char* apName, const NodeData* arValue, Owner* apNode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    NodeBase* memory = static_cast<NodeBase*>(MemoryManager_Instance_cbuffer.Allocate(0x40, 0, false));
    NodeBase* node;
    if (memory)
    {
        CombatBehaviorTreeNode_ctor(memory);
        memory->owner = apNode;
        memory->vtable = &CombatBehaviorTreeValueNodeT_vftable_CombatController;
        memory->data = *arValue;
        node = memory;
    }
    else
    {
        node = 0;
    }
    BSFixedString_operator_assign_2(apNode->registry, BSFixedString(apName));
    char pname[0x104];
    FormatTextBuffer(pname, sizeof(pname), "ValueNode - %s", apName);
    CombatBehaviorTree_AddNode(result, pname, node);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_CombatController
