// Functions of bsanimation/BShkbGraphInspection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include "havok_base.h"
#include <type_traits>
#include <stdint.h>
#include <emmintrin.h>
#include <intrin.h>
#include "shared/ArrayCount.h"
#include "shared/BlockTree.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/TreeBlock.h"
#include "shared/hkbVariableBindingSet.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "shared/hkbEvent.h"
#include "types/ScrapHeap.h"
#include "types/hkbEventPayload.h"
#include "types/hkbCustomIdSelector.h"
#include "types/hkbEventQueue.h"
#include "types/hkbAttachmentManager.h"
#include "types/hkbCharacterSetup.h"
#include "hkbGeneratorOutput.h"
#include "types/hkbNodeInfo.h"
#include "types/hkbSharedEventQueue.h"
#include "types/hkbGeneratorOutputListener.h"
#include "types/hkbStateListener.h"
#include "types/hkbVariableValueSet.h"

// @f4 0x14172a9b0  bsanimation/BShkbGraphInspection.cpp:464
// Always false (a trivial override).
bool BShkbUtils_GraphInspectionFunctor_operator_call_hkbStateMachine()
{
    return false;
}

// @f4 0x14172a9c0  bsanimation/BShkbGraphInspection.cpp:475
namespace ns_BShkbUtils_GraphInspectionFunctor_operator_call_float {
// Always true (a trivial override).
bool BShkbUtils_GraphInspectionFunctor_operator_call_float()
{
    return true;
}
}   // namespace ns_BShkbUtils_GraphInspectionFunctor_operator_call_float

// @f4 0x14172a9d0  bsanimation/BShkbGraphInspection.cpp:484
namespace ns_BShkbUtils_GraphInspectionFunctor_operator_call_hkbModifier {
// Always true (a trivial override).
bool BShkbUtils_GraphInspectionFunctor_operator_call_hkbModifier()
{
    return true;
}
}   // namespace ns_BShkbUtils_GraphInspectionFunctor_operator_call_hkbModifier

// @f4 0x14172a9e0  bsanimation/BShkbGraphInspection.cpp:492
namespace ns_BShkbUtils_GraphInspectionFunctor_operator_call_hkbGenerator {
// Does nothing (an empty override or callback).
void BShkbUtils_GraphInspectionFunctor_operator_call_hkbGenerator()
{
}
}   // namespace ns_BShkbUtils_GraphInspectionFunctor_operator_call_hkbGenerator

// @f4 0x14172a9f0  bsanimation/BShkbGraphInspection.cpp:501
namespace ns_BShkbUtils_GraphInspectionFunctor_ActivateBlenderGeneratorChild {
// Does nothing (an empty override or callback).
void BShkbUtils_GraphInspectionFunctor_ActivateBlenderGeneratorChild()
{
}
}   // namespace ns_BShkbUtils_GraphInspectionFunctor_ActivateBlenderGeneratorChild

// @f4 0x14172aa00  bsanimation/BShkbGraphInspection.cpp:511
namespace ns_BShkbUtils_SearchAllStateMachineChildrenFunctor_operator_call {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];


// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A BSTArray.  src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* Data() const { return static_cast<T*>(this->data); }

    void Reserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        BSTArrayBase_SetAllocSize(this, functor, this->capacity, count, sizeof(T));
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), this->capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (Data() + index) T(item);
        }
    }
};

// A BSTArray on the scrap heap.  src: PC_PDB_2019
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

class hkbBindable;
class hkbGeneratorSyncInfo;
class hkbCharacter;
class hkbBehaviorGraph;
class hkbSyncVariableSetup;
class hkbNode;


// src: PC_PDB_2019 hkbBindable (layout)
class hkbBindable : public hkReferencedObject {
public:
    hkbVariableBindingSet* m_variableBindingSet;
    hkbBindable** m_cachedBindablesData;
    int m_cachedBindablesSize;
    int m_cachedBindablesCapacity;
    bool m_areBindablesCached;
    bool m_hasEnableChanged;
};

// src: PC_PDB_2019 hkbNode (layout)
class hkbNode : public hkbBindable {
public:
    uint64_t m_userData;
    const char* m_name;
    uint16_t m_id;
    int8_t m_cloneState;
    uint8_t m_type;
    hkbNodeInfo* m_nodeInfo;
};


// src: PC_PDB_2019 hkbGenerator (layout)
class hkbGenerator : public hkbNode {
public:
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    char m_pad[4];  // declared so in the game's class
};


// src: PC_PDB_2019 hkbStateMachine (layout, up to the states)
class hkbStateMachine : public hkbGenerator {
public:
    // src: PC_PDB_2019 hkbStateMachine::StateInfo (layout)
    class StateInfo : public hkbBindable {
    public:
        hkbStateListener** m_listenersData;
        int m_listenersSize;
        int m_listenersCapacity;
        void* m_enterNotifyEvents;
        void* m_exitNotifyEvents;
        void* m_transitions;
        hkbGenerator* m_generator;
        const char* m_name;
        int m_stateId;
        float m_probability;
        bool m_enable;
        bool m_hasEventlessTransitions;
    };

    hkbEvent m_eventToSendWhenStateOrTransitionChanges;
    hkbCustomIdSelector* m_startStateIdSelector;
    int m_startStateId;
    int m_returnToPreviousStateEventId;
    int m_randomTransitionEventId;
    int m_transitionToNextHigherStateEventId;
    int m_transitionToNextLowerStateEventId;
    int m_syncVariableIndex;
    int m_currentStateId;
    bool m_wrapAroundStateId;
    char m_maxSimultaneousTransitions;
    int8_t m_startStateMode;
    int8_t m_selfTransitionMode;
    bool m_isActive;
    StateInfo** m_statesData;
    int m_statesSize;
    int m_statesCapacity;
};

// src: PC_PDB_2019 hkbContext (layout, up to the behavior)
class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
};

namespace BShkbUtils {

// src: PC_PDB_2019 BShkbUtils::RecursionParameters (layout)
struct RecursionParameters {
    float fBlendWeight;
    float fMotionWeight;
    uint16_t usUserData;
    uint8_t InactiveAndDepth;
    bool bUseNodeMap;
};

// src: PC_PDB_2019 BShkbUtils::StateRecursionData (layout)
struct StateRecursionData {
    StateRecursionData() {}
    StateRecursionData(const StateRecursionData& other)
        : pStateGenerator(other.pStateGenerator), pLocalBehavior(other.pLocalBehavior), iStateIDToActivate(other.iStateIDToActivate), usUserData(other.usUserData)
    {
    }

    hkbGenerator* pStateGenerator;
    hkbBehaviorGraph* pLocalBehavior;
    int iStateIDToActivate;
    uint16_t usUserData;
};

// Visits the nodes of a behavior graph.  src: PC_PDB_2019 (vtable at 0x142d447b0)
class GraphInspectionFunctor {
public:
    virtual ~GraphInspectionFunctor();
    virtual void BShkbUtils_GraphInspectionFunctor_operator_call_hkbGenerator();
    virtual void BShkbUtils_GraphInspectionFunctor_operator_call_hkbModifier();
    virtual void BShkbUtils_GraphInspectionFunctor_operator_call_float();
    virtual bool operator()(const hkbContext& arContext, hkbStateMachine& arStateMachine, RecursionParameters& arRecursionParams, BSScrapArray<StateRecursionData>& arNodesToRecurse);
    virtual void BShkbUtils_GraphInspectionFunctor_ActivateBlenderGeneratorChild();

protected:
    virtual hkbGenerator* CheckStateInfo(hkbStateMachine& arStateMachine, int aiStateIndex);
};

// src: PC_PDB_2019 BShkbUtils::SearchAllStateMachineChildrenFunctor
class SearchAllStateMachineChildrenFunctor : public GraphInspectionFunctor {
public:
    virtual bool operator()(const hkbContext& arContext, hkbStateMachine& arStateMachine, RecursionParameters& arRecursionParams, BSScrapArray<StateRecursionData>& arNodesToRecurse);

protected:
    virtual hkbGenerator* CheckStateInfo(hkbStateMachine& arStateMachine, int aiStateIndex);
};

// Queues every state of the state machine whose generator CheckStateInfo accepts.
// src: PC_PDB_2019 0x14172aa00
bool SearchAllStateMachineChildrenFunctor::operator()(const hkbContext& arContext, hkbStateMachine& arStateMachine, RecursionParameters& arRecursionParams, BSScrapArray<StateRecursionData>& arNodesToRecurse)
{
    int numStates = arStateMachine.m_statesSize;
    hkbBehaviorGraph* behavior = arContext.m_behavior;
    if (arNodesToRecurse.size + numStates > arNodesToRecurse.capacity) {
        arNodesToRecurse.Reserve(arNodesToRecurse.size + numStates);
    }
    for (int i = 0; i < numStates; ++i) {
        hkbStateMachine::StateInfo* state = arStateMachine.m_statesData[i];
        hkbGenerator* generator = CheckStateInfo(arStateMachine, i);
        if (generator) {
            StateRecursionData data;
            data.pStateGenerator = generator;
            data.pLocalBehavior = behavior;
            data.iStateIDToActivate = state->m_stateId;
            data.usUserData = arRecursionParams.usUserData;
            arNodesToRecurse.Add(data);
        }
    }
    return true;
}

}
}   // namespace ns_BShkbUtils_SearchAllStateMachineChildrenFunctor_operator_call

// @f4 0x14172ab60  bsanimation/BShkbGraphInspection.cpp:530
uint64_t BShkbUtils_SearchAllStateMachineChildrenFunctor_CheckStateInfo(uint64_t self,int64_t arStateMachine,int aStateIndex)
{
  uint64_t result = 0;
  if ((aStateIndex >= 0) && (aStateIndex < *(int *)(arStateMachine + 0xd8))) {
    result = *(uint64_t *)(*(int64_t *)(*(int64_t *)(arStateMachine + 0xd0) + (int64_t)aStateIndex * 8) + 0x58);
  }
  return result;
}

// @f4 0x14172ab90  bsanimation/BShkbGraphInspection.cpp:538
namespace ns_BShkbUtils_CopyVariablesToMembersToNode {
template <typename T> static __forceinline T *allocateStack(int n) throw() {
  return hkAllocateStack<T>(n);
}
template <typename T>
static __forceinline void deallocateStack(T *p, int n) throw() {
  hkDeallocateStack<T>(p, n);
}

template <typename T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) throw()
      : m_initialCapacity(capacity) {
    this->m_data = capacity ? allocateStack<T>(capacity) : 0;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() throw() {
    if (m_localMemory == this->m_data)
      this->clear();
    deallocateStack(m_localMemory, m_initialCapacity);
  }
  __forceinline void pushBack(const T &e) throw() { hkArray<T>::pushBack(e); }

  __forceinline hkResult reserve(int n) throw() {
    return hkArray<T>::reserve(n);
  }
  T *m_localMemory;
  int m_initialCapacity;
};

class hkbSymbolIdMap {
public:
  virtual void slot0();
  virtual void slot1();
  virtual void getClassType();
  virtual void deleteThisReferencedObject();
  virtual int internalToExternal(int) const;
  virtual int externalToInternal(int) const;
  static __forceinline int translate(const hkbSymbolIdMap *from,
                                     const hkbSymbolIdMap *to,
                                     int index) throw() {
    if (from == to)
      return index;
    int external = !from ? index : from->internalToExternal(index);
    return !to ? external : to->externalToInternal(external);
  }
};
class hkbVariableInfo;
class hkbBehaviorGraphData {
public:
  char m_header[0x20];
  hkArray<hkbVariableInfo> m_variableInfos, m_characterPropertyInfos;
};
class hkbBehaviorGraph {
public:
  char m_nodeAndState[0xc8];
  hkbBehaviorGraphData *m_data;
  char m_graphState[0x30];
  hkbSymbolIdMap *m_variableIdMap, *m_characterPropertyIdMap;
};
class hkbCharacter {
public:
  char m_configuration[0x30];
  hkbGeneratorOutput* m_generatorOutput;
  char m_runtime[0x40];
  hkbCharacterSetup *m_setup;
  hkbBehaviorGraph *m_behaviorGraph;
};
class hkbSyncVariableSetup {
public:
  __declspec(align(16)) class hkbVariableValueSet *m_variableValues;
  hkbVariableValueSet *m_characterPropertyValues;
  const int *m_variableIdMap, *m_characterPropertyIdMap;
  class hkbVariableInfo *m_variableInfos, *m_characterPropertyInfos;
  class hkbVariableBounds *m_variableBounds;
  int m_numVariableInfos, m_numCharacterPropertyInfos,
      m_numMinMaxVariableValues;
  bool m_hasEnableChanged;
  void setRootBehavior(hkbBehaviorGraph &);
  void setCurrentBehavior(hkbBehaviorGraph &);
  void setCharacterSetup(const hkbCharacterSetup &);
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior, *m_behavior;
  __forceinline hkbBehaviorGraph *root() const {
    return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
  }
};

class hkbNode {
public:
  virtual void slot0();
  virtual void slot1();
  virtual void getClassType();
  virtual void deleteThisReferencedObject();
  virtual void collectBindables();
  virtual int copyVariablesToMembers(hkbSyncVariableSetup &, hkbBehaviorGraph &,
                                     bool);
  __forceinline void sync(hkbSyncVariableSetup &s,
                          hkbBehaviorGraph &g) throw() {
    copyVariablesToMembers(s, g, false);
  }
};
namespace BShkbUtils {
void CopyVariablesToMembersToNode(hkbNode &, const hkbContext &) throw();
}
// src: PC_PDB_2019 0x14172ab90
void BShkbUtils::CopyVariablesToMembersToNode(
    hkbNode &arNode, const hkbContext &arContextC) throw() {
  if (!arContextC.root() || !arContextC.m_character->m_setup ||
      !arContextC.m_behavior)
    return;
  hkbSyncVariableSetup syncVariableSetup;
  syncVariableSetup.setRootBehavior(*arContextC.root());
  syncVariableSetup.setCharacterSetup(*arContextC.m_character->m_setup);
  syncVariableSetup.setCurrentBehavior(*arContextC.m_behavior);
  hkLocalArray<int> variableBindingA(0), characterBindingA(0);
  if (!syncVariableSetup.m_variableIdMap &&
      !syncVariableSetup.m_characterPropertyIdMap &&
      arContextC.m_behavior->m_data &&
      arContextC.m_behavior->m_data->m_variableInfos.getSize() &&
      arContextC.m_behavior->m_data->m_characterPropertyInfos.getSize()) {
    variableBindingA.reserve(
        arContextC.m_behavior->m_data->m_variableInfos.getSize());
    for (int i = 0;
         i < arContextC.m_behavior->m_data->m_variableInfos.getSize(); ++i) {
      int mapped =
          hkbSymbolIdMap::translate(arContextC.m_behavior->m_variableIdMap,
                                    arContextC.root()->m_variableIdMap, i);
      variableBindingA.pushBack(mapped);
    }
    characterBindingA.reserve(
        arContextC.m_behavior->m_data->m_characterPropertyInfos.getSize());
    for (int i = 0;
         i < arContextC.m_behavior->m_data->m_characterPropertyInfos.getSize();
         ++i) {
      int mapped = hkbSymbolIdMap::translate(
          arContextC.m_behavior->m_characterPropertyIdMap,
          arContextC.root()->m_characterPropertyIdMap, i);
      characterBindingA.pushBack(mapped);
    }
    syncVariableSetup.m_variableIdMap = variableBindingA.begin();
    syncVariableSetup.m_characterPropertyIdMap = characterBindingA.begin();
  }
  arNode.sync(syncVariableSetup, *arContextC.root());
}
}   // namespace ns_BShkbUtils_CopyVariablesToMembersToNode

// @f4 0x14172aff0  bsanimation/BShkbGraphInspection.cpp:580
struct CollisionWorld;
struct CollisionConfig;
struct CollisionFilter;
struct Query;
struct QueryResult;

struct WorldObject
{
    std::aligned_storage<0x80, 8>::type objectState;
    CollisionWorld* world;
};

struct QueryContext
{
    WorldObject* object;
    CollisionWorld* world;
    std::aligned_storage<0x40, 8>::type queryState;
    CollisionFilter* filter;
    CollisionConfig* config;
};

QueryContext* hkbContext_ctor_hkbCharacter(QueryContext* context, WorldObject* object, CollisionFilter* filter, CollisionConfig* config);
void hkbContext_dtor(QueryContext* context);
bool BShkbUtils_GraphInspectionFromNode(const Query* query, QueryResult* result, QueryContext* context, CollisionWorld* world);

bool BShkbUtils_GraphInspection(const Query* query, WorldObject* object, QueryResult* result)
{
    QueryContext context;
    hkbContext_ctor_hkbCharacter(&context, object, 0, 0);
    CollisionWorld* world = object->world;
    const bool hit = world && BShkbUtils_GraphInspectionFromNode(query, result, &context, world);
    hkbContext_dtor(&context);
    return hit;
}

// @f4 0x14172b210  bsanimation/BShkbGraphInspection.cpp:67
namespace ns_FindClipInStateMachine {
struct hkbGenerator
{
    char data[8];
};

class hkbNode
{
public:
    char data[8];
};

struct hkbBehaviorGraph;

struct hkbCharacter
{
    char data[0x80];
    hkbBehaviorGraph* behavior;
};

struct hkbBehaviorGraph
{
    char data[0x110];
    hkbVariableValueSet* wildcardFlags;
    char data2[0x178 - 0x118];
    void* m_internalToRootVariableIdMap_m_data;
};

class hkbContext
{
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
    char rest[96 - 24];
};

struct hkArray
{
    void* data;
    int size;
    int capacity;
};

struct StateInfo
{
    char data[0x58];
    hkbGenerator* clip;
};

class hkbStateMachine
{
public:
    char data[0xa8];
    int m_startStateId;
    char data2[0xc6 - 0xac];
    char m_startStateMode;
    char data3[0xd0 - 0xc7];
    hkArray m_states;
    char rest[328 - 0xe0];

public:
    int getStateIndex(int stateId) const;

private:
    int getStartStateId(const hkbContext& context);
    friend hkbGenerator* FindClipInStateMachine(hkbStateMachine&, const hkbContext&, bool, int);
};

namespace BShkbUtils
{
    void CopyVariablesToMembersToNode(hkbNode& node, const hkbContext& context);
}

// src: PC_PDB_2019 0x14172b210
hkbGenerator* FindClipInStateMachine(hkbStateMachine& arStateMachine, const hkbContext& arContext,
                            bool abInitiallyInactive, int aiStartStateID)
{
    hkbStateMachine* machine = &arStateMachine;
    const hkbContext* context = &arContext;
    int stateId = aiStartStateID;

    if (aiStartStateID == -1 && arStateMachine.m_states.size > 0)
    {
        stateId = arStateMachine.m_startStateId;
        if (!abInitiallyInactive)
            BShkbUtils::CopyVariablesToMembersToNode((hkbNode&)arStateMachine, arContext);

        if (arStateMachine.m_startStateMode == 1)
        {
            hkbBehaviorGraph* root = arContext.m_rootBehavior;
            hkbBehaviorGraph* graph = root ? root : arContext.m_character->behavior;
            if (!graph)
                goto foundState;
            if (!root)
                root = arContext.m_character->behavior;
            if (!root->wildcardFlags)
                goto foundState;
            hkbBehaviorGraph* behavior = arContext.m_behavior;
            if (!behavior)
                goto foundState;
            if (!behavior->m_internalToRootVariableIdMap_m_data)
                goto foundState;
        }
        stateId = arStateMachine.getStartStateId(arContext);
    }

foundState:
    int index = arStateMachine.getStateIndex(stateId);
    if (index < 0 || index >= arStateMachine.m_states.size)
        return nullptr;

    index = arStateMachine.getStateIndex(stateId);
    StateInfo* info = ((StateInfo**)arStateMachine.m_states.data)[index];
    hkbGenerator* clip = info->clip;
    return clip ? clip : nullptr;
}
}   // namespace ns_FindClipInStateMachine

// @f4 0x14172c830  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BShkbGraphInspection_lambda_56a6ebab_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BShkbGraphInspection_lambda_56a6ebab_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BShkbGraphInspection_lambda_56a6ebab_operator_call

// @f4 0x14172c8c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BShkbGraphInspection_lambda_ccf6d398_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BShkbGraphInspection_lambda_ccf6d398_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BShkbGraphInspection_lambda_ccf6d398_operator_call

// @f4 0x14172c910  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BShkbGraphInspection_lambda_ccf6d398_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BShkbGraphInspection_lambda_ccf6d398_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BShkbGraphInspection_lambda_ccf6d398_helper_func_cdecl

// @f4 0x14172c970  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_BShkbUtils_StateRecursionData_BSScrapArrayAllocator {
// One stored element: three 64-bit words.
struct ScrapArrayItem
{
    uint64_t value[3];
};


// The array itself: the allocator state followed by the live element count.
struct ScrapArray : BSScrapArrayAllocator
{
    uint32_t count;          // 0x18
};

void BSTArrayBase_SetAllocSize(uint32_t* count, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>* allocator,
                   uint32_t capacity, uint32_t required, uint32_t itemSize);

// Makes room for `extraCount` more elements, growing the block when the count would pass the capacity.
void AllocateSufficient_BShkbUtils_StateRecursionData_BSScrapArrayAllocator(ScrapArray* arArray, uint32_t auiNumToAdd)
{
    const uint32_t required = arArray->count + auiNumToAdd;
    const uint32_t capacity = arArray->capacity;
    if (required > capacity)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(arArray);
        BSTArrayBase_SetAllocSize(&arArray->count, &allocator, capacity, required, sizeof(ScrapArrayItem));
    }
}
}   // namespace ns_AllocateSufficient_BShkbUtils_StateRecursionData_BSScrapArrayAllocator

// @f4 0x14172c9b0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BShkbUtils_StateRecursionData_ctor {
extern const void* const BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes scrap-backed storage and reserves the requested element count.
uint8_t* InitializeScrapArrayFor18ByteEntries(uint8_t* fields, uint32_t auiReserveSize) {
    *reinterpret_cast<uint64_t*>(fields) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 0x10) = 0;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, fields};
    BSTArrayBase_InitialReserve(entries, callback, auiReserveSize, 0x18);
    return fields;
}
}   // namespace ns_BSScrapArray_BShkbUtils_StateRecursionData_ctor

// @f4 0x14172ca20  bscore/BSTArray.inl:56
namespace ns_BSTArray_BShkbUtils_StateRecursionData_BSScrapArrayAllocator_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>
class BShkbUtils_StateRecursionDataScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BShkbUtils_StateRecursionDataScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BShkbUtils_StateRecursionDataScrapBSTArray* BShkbUtils_StateRecursionDataScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, 24  /* sizeof(BShkbUtils::StateRecursionData) */);
    return this;
}
}   // namespace ns_BSTArray_BShkbUtils_StateRecursionData_BSScrapArrayAllocator_ctor

// @f4 0x14172ca90  bscore/bstbtree.h:1214
namespace ns_BSTBTree_ctor_hkbNode_uint {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor_hkbNode_uint(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTree_ctor_hkbNode_uint

// @f4 0x14172cae0  bscore/bstbtree.h:227
namespace ns_BSTBTreePolicy_ctor_hkbNode_uint {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor_hkbNode_uint(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTreePolicy_ctor_hkbNode_uint

// @f4 0x14172cb30  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_hkbNode_BSTBTreePolicy_BSTScrapSet_Entry_BSTObjectArenaScrapAlloc_128_0_uint {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor_hkbNode_BSTBTreePolicy_BSTScrapSet_Entry_BSTObjectArenaScrapAlloc_128_0_uint(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTHashMapBase_ctor_hkbNode_BSTBTreePolicy_BSTScrapSet_Entry_BSTObjectArenaScrapAlloc_128_0_uint

// @f4 0x14172cb80  bscore/bstscrapset.h:49
namespace ns_BSTScrapSet_hkbNode_ctor_uint {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_hkbNode_ctor_uint(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTScrapSet_hkbNode_ctor_uint

// @f4 0x14172cc00
namespace ns_BSScrapArray_BShkbUtils_StateRecursionData_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BShkbUtils_StateRecursionData_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BShkbUtils_StateRecursionData_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BShkbUtils_StateRecursionData_dtor

// @f4 0x14172cc30  bscore/BSTArray.inl:155
namespace ns_BSTArray_BShkbUtils_StateRecursionData_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BShkbUtils_StateRecursionData_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BShkbUtils_StateRecursionData_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BShkbUtils_StateRecursionData_BSScrapArrayAllocator_dtor

// @f4 0x14172ccf0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BShkbUtils_StateRecursionData_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BShkbUtils_StateRecursionData_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BShkbUtils_StateRecursionData_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BShkbUtils_StateRecursionData_BSScrapArrayAllocator_Clear

// @f4 0x14172cd30  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_StateRecursionData {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_StateRecursionData(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_StateRecursionData(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 24);
}
}   // namespace ns_BSTArray_InitialReserve_StateRecursionData

// @f4 0x14172cdd0  Havok/behavior/behavior/utils/hkbUtils.h:168
struct VirtualObject {
  virtual void U00();
  virtual void U08();
  virtual void U10();
  virtual void U18();
  virtual uint32_t Slot20(uint32_t value);
  virtual uint32_t Slot28(uint32_t value);
};

uint32_t hkbUtils_convertInternalIdToInternalId(VirtualObject *first, VirtualObject *second,
                       uint32_t value) {
  if (first == second) {
    return value;
  }
  if (first) {
    value = first->Slot20(value);
  }
  if (second) {
    value = second->Slot28(value);
  }
  return value;
}

// @f4 0x14172cf80  Havok/common/base/container/array/hkarray.h:346
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_int_hkContainerHeapAllocator_reserve(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 4);
        return res;
    }
    *res = 0;
    return res;
}

// @f4 0x142ae13a0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BShkbGraphInspection[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BShkbGraphInspection()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BShkbGraphInspection, 0);
}
