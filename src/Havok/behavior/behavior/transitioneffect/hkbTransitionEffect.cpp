// Functions of Havok/behavior/behavior/transitioneffect/hkbTransitionEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <cstdint>
#include "havok_base.h"
#include <xmmintrin.h>
#include <atomic>
#include "shared/hkbEvent.h"
#include "hkbGeneratorOutput.h"
#include "shared/hkbVariableBindingSet.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "fields/hkbTransitionEffect.h"

// @f4 0x1419bdc10  Havok/behavior/behavior/transitioneffect/hkbTransitionEffect.cpp:75
namespace ns_hkbTransitionEffect_copyVariablesToMembers {
class hkbBehaviorGraph;
class hkbBindable;
struct hkbSyncVariableSetup {
  char m_data[0x50];
};

class hkbVariableBindingSet : public hkReferencedObject {
public:
  struct Binding {
    char m_data[0x28];
  };
  __forceinline hkBool32 hasOutputBinding() { return m_hasOutputBinding; }
  __forceinline void initMemberOffsets(hkbBindable *bindable) {
    if (!m_initializedOffsets) {
      const int count = m_bindings.getSize();
      for (int i = 0; i < count; i++) {
        initMemberOffsetsInternal(m_bindings[i], bindable);
      }
      m_initializedOffsets = true;
    }
  }
  void copyVariablesToMembers(hkbSyncVariableSetup &syncVariableSetup,
                              bool reverse, hkbBindable *bindable,
                              hkbBehaviorGraph *rootBehavior);

private:
  void initMemberOffsetsInternal(Binding &binding, hkbBindable *bindable);
public:
  hkArray<Binding> m_bindings;
  hkInt32 m_indexOfBindingToEnable;
  hkBool m_hasOutputBinding;
  hkBool m_initializedOffsets;
};

class hkbBindable : public hkReferencedObject {
public:
  virtual void collectBindables(void *collector);
  virtual hkBool32 copyVariablesToMembers(hkbSyncVariableSetup &setup,
                                          hkbBehaviorGraph &graph,
                                          bool reverse);
  virtual void copyVariableToEnable(hkbSyncVariableSetup &setup,
                                    hkbBehaviorGraph &graph);
  static __forceinline hkBool32
  copyVariablesToMembersInternal(hkbBindable *bindable,
                                 hkbSyncVariableSetup &syncVariableSetup,
                                 hkbVariableBindingSet &variableBindingSet,
                                 hkbBehaviorGraph &rootBehavior, bool reverse) {
    variableBindingSet.initMemberOffsets(bindable);
    hkBool32 hasOutputBindings = variableBindingSet.hasOutputBinding();
    if (!reverse || hasOutputBindings) {
      variableBindingSet.copyVariablesToMembers(syncVariableSetup, reverse,
                                                bindable, &rootBehavior);
    }
    return hasOutputBindings;
  }

  hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
  hkArray<hkbBindable *> m_cachedBindables;
  hkBool m_areBindablesCached;
  hkBool m_hasEnableChanged;
};

struct hkbSyncVariableSetup;
extern void BindingInfo_prepare(void *self, const hkbSyncVariableSetup &currentVariableSetup);
struct BindingInfo : public hkReferencedObject {
  hkbSyncVariableSetup m_variableSetup;
  hkbVariableBindingSet m_bindingSet;
};

class hkbTransitionEffect : public hkbBindable {
public:
  virtual hkBool32 copyVariablesToMembers(hkbSyncVariableSetup &syncVariableSetup,
                                          hkbBehaviorGraph &rootBehavior,
                                          bool reverse);
  char m_pad[0x90 - sizeof(hkbBindable)];
  hkRefPtr<BindingInfo> m_patchedBindingInfo;
};

// src: PC_PDB_2019 0x1419bdc10
hkBool32 hkbTransitionEffect::copyVariablesToMembers(
    hkbSyncVariableSetup &syncVariableSetup, hkbBehaviorGraph &rootBehavior,
    bool reverse) {
  BindingInfo *info = m_patchedBindingInfo;
  if (info) {
    BindingInfo_prepare(info, syncVariableSetup);
    return copyVariablesToMembersInternal(this, info->m_variableSetup,
                                          info->m_bindingSet, rootBehavior,
                                          reverse);
  }
  if (m_variableBindingSet) {
    return copyVariablesToMembersInternal(this, syncVariableSetup,
                                          *m_variableBindingSet, rootBehavior,
                                          reverse);
  }
  return 0;
}
}   // namespace ns_hkbTransitionEffect_copyVariablesToMembers

// @f4 0x1419bdd70  Havok/behavior/behavior/transitioneffect/hkbTransitionEffect.cpp:103
namespace ns_hkbTransitionEffect_copyVariableToEnable {
class hkbBehaviorGraph;
class hkbBindable;
struct hkbSyncVariableSetup { char m_pad[0x50]; };

class hkbVariableBindingSet : public hkReferencedObject
{
public:
    struct Binding { char m_pad[0x28]; };

    void copyVariableToEnable(hkbSyncVariableSetup& syncVariableSetup, hkbBindable* bindable, hkbBehaviorGraph* rootBehavior);

    int getIndexOfBindingToEnable() const { return m_indexOfBindingToEnable; }

    __forceinline void initMemberOffsets(hkbBindable* bindable)
    {
        if (!m_memberOffsetsInitialized)
        {
            const int n = m_bindings.getSize();
            for (int i = 0; i < n; ++i)
            {
                initMemberOffsetsInternal(m_bindings[i], bindable);
            }
            m_memberOffsetsInitialized = true;
        }
    }

    hkArray<Binding> m_bindings;
    int m_indexOfBindingToEnable;
    hkBool m_hasOutputBinding;
    hkBool m_memberOffsetsInitialized;

private:
    void initMemberOffsetsInternal(Binding& binding, hkbBindable* bindable);
};

struct BindingInfo;
extern void BindingInfo_prepare(BindingInfo* self, const hkbSyncVariableSetup& currentVariableSetup);

struct BindingInfo
{
    void prepare(const hkbSyncVariableSetup& currentVariableSetup) { BindingInfo_prepare(this, currentVariableSetup); }
    char m_pad0[0x10];
    hkbSyncVariableSetup m_setup;
    hkbVariableBindingSet m_bindings;
};

class hkbBindable : public hkReferencedObject
{
public:
    virtual void copyVariableToEnable(hkbSyncVariableSetup& syncVariableSetup, hkbBehaviorGraph& rootBehavior);
    hkbVariableBindingSet* m_variableBindingSet;
};

class hkbTransitionEffect : public hkbBindable
{
public:
    virtual void copyVariableToEnable(hkbSyncVariableSetup& syncVariableSetup, hkbBehaviorGraph& rootBehavior);
    char m_pad[0x90 - 0x18];
    BindingInfo* m_bindingInfo;
};

static __forceinline void copyVariableToEnableInternal(hkbBindable* bindable, hkbSyncVariableSetup& syncVariableSetup, hkbVariableBindingSet& variableBindingSet, hkbBehaviorGraph& rootBehavior)
{
    if (variableBindingSet.getIndexOfBindingToEnable() != -1)
    {
        variableBindingSet.initMemberOffsets(bindable);
        variableBindingSet.copyVariableToEnable(syncVariableSetup, bindable, &rootBehavior);
    }
}

// src: PC_PDB_2019 0x1419bdd70
void hkbTransitionEffect::copyVariableToEnable(hkbSyncVariableSetup& syncVariableSetup, hkbBehaviorGraph& rootBehavior)
{
    BindingInfo* info = m_bindingInfo;
    if (info)
    {
        info->prepare(syncVariableSetup);
        copyVariableToEnableInternal(this, info->m_setup, info->m_bindings, rootBehavior);
    }
    else if (m_variableBindingSet)
    {
        copyVariableToEnableInternal(this, syncVariableSetup, *m_variableBindingSet, rootBehavior);
    }
}
}   // namespace ns_hkbTransitionEffect_copyVariableToEnable

// @f4 0x1419bde80  Havok/behavior/behavior/transitioneffect/hkbTransitionEffect.cpp:204
namespace ns_hkbTransitionEffect_computeSelfTransitionMode {
// src: PC_PDB_2019 0x1419bde80

class hkbGeneratorSyncInfo {
public:
    uint8_t m_unk00[0x8d];
    uint8_t m_isCyclic;
};

class hkbNode {
public:
    uint8_t m_unk00[0x43];
    uint8_t m_type;
    uint8_t m_unk44[0x34];
    hkbGeneratorSyncInfo* m_syncInfo;
    uint8_t m_unk80[0x10];
    hkbNode* m_child;
};

class hkbGenerator : public hkbNode {};

class hkbBehaviorGraph {
public:
    hkbNode* getNodeClone(hkbNode* node) const;
};

class hkbCharacter {
public:
    uint8_t m_unk00[0x80];
    hkbBehaviorGraph* m_rootBehavior;
};

class hkbContext {
public:
    bool isActive(hkbNode* node) const;

    hkbCharacter* m_character;
    hkbBehaviorGraph* m_behavior;
};

class hkbTransitionEffect {
public:
    enum SelfTransitionMode {
        SELF_TRANSITION_MODE_CONTINUE_IF_CYCLIC_BLEND_IF_ACYCLIC = 0,
        SELF_TRANSITION_MODE_CONTINUE = 1
    };

protected:
    SelfTransitionMode computeSelfTransitionMode(const hkbContext& context, hkbGenerator* generator);

public:
    uint8_t m_unk00[0x88];
    int8_t m_selfTransitionMode;
};

hkbTransitionEffect::SelfTransitionMode hkbTransitionEffect::computeSelfTransitionMode(const hkbContext& context, hkbGenerator* toGenerator) {
    while (true) {
        int type = toGenerator->m_type;
        if (type == 6) {
            toGenerator = (hkbGenerator*)toGenerator->m_child;
        } else if (type == 2) {
            toGenerator = (hkbGenerator*)toGenerator->m_child;
        } else {
            break;
        }
    }
    if (context.isActive(toGenerator)) {
        hkbBehaviorGraph* rootBeh = context.m_behavior ? context.m_behavior : context.m_character->m_rootBehavior;
        if (rootBeh->getNodeClone(toGenerator)->m_syncInfo) {
            if (m_selfTransitionMode == 0) {
                hkbBehaviorGraph* beh = context.m_behavior ? context.m_behavior : context.m_character->m_rootBehavior;
                hkbGeneratorSyncInfo* sync = (toGenerator->m_type >= 0x30 && toGenerator->m_type <= 0x3f)
                    ? toGenerator->m_syncInfo
                    : beh->getNodeClone(toGenerator)->m_syncInfo;
                return sync->m_isCyclic ? (SelfTransitionMode)0x81 : (SelfTransitionMode)3;
            }
            if (m_selfTransitionMode == 1) {
                return (SelfTransitionMode)0x81;
            }
            return (SelfTransitionMode)m_selfTransitionMode;
        }
    }
    return (SelfTransitionMode)1;
}
}   // namespace ns_hkbTransitionEffect_computeSelfTransitionMode

// @f4 0x1419bdfa0  Havok/behavior/behavior/transitioneffect/hkbTransitionEffect.cpp:129
namespace ns_hkbTransitionEffect_applySelfTransitionMode {
class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbCharacter;
class hkbContext;
class hkbNodeInternalStateInfo;
struct hkbNodeChildInfo;
struct hkbNodeInfo;
struct hkbSyncVariableSetup;

class hkbBindable : public hkReferencedObject {
public:
    virtual void collectBindables(hkbBindableCollector&);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup&, hkbBehaviorGraph&, bool);
    virtual void copyVariableToEnable(hkbSyncVariableSetup&, hkbBehaviorGraph&);

private:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable {
public:
    struct ChildrenInfo;
    virtual void activate(const hkbContext&);
    virtual void update(const hkbContext&, float);
    virtual void handleEvent(const hkbContext&, hkbEvent);
    virtual void deactivate(const hkbContext&);
    virtual int getMaxNumChildren(int);
    virtual void getChildren(int, ChildrenInfo&);
    virtual bool isValid(const hkbCharacter*, hkStringPtr&) const;
    virtual void precompute(const hkbContext&);
    virtual hkbNode* cloneNode(hkbBehaviorGraph&) const;
    virtual hkReferencedObject* createInternalState();
    virtual void getInternalState(hkReferencedObject&) const;
    virtual void getInternalStateUser(const hkbBehaviorGraph&, hkReferencedObject&) const;
    virtual void setInternalState(const hkReferencedObject&);
    virtual void setInternalStateUser(const hkbContext&, const hkReferencedObject&,
                                      hkPointerMap<short, const hkbNodeInternalStateInfo*>&);
    virtual void getActiveEvents(hkPointerMap<int, bool>&) const;
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool>&) const;

    bool isTransitionEffect() const
    {
        const hkUint8 firstTransitionType = 0x30;
        const hkUint8 lastTransitionType = 0x3f;
        return m_type >= firstTransitionType && m_type <= lastTransitionType;
    }

private:
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};


class hkbGeneratorSyncInfo;
class hkbGenerator : public hkbNode {
public:
    virtual void generate(const hkbContext&, const hkbGeneratorOutput**, hkbGeneratorOutput&, float) const = 0;
    virtual bool canRecycleOutput() const;
    virtual void updateSync(const hkbContext&);
    virtual void setLocalTime(const hkbContext&, float);
    virtual void startEcho(float);
    virtual void preUpdate(const hkbContext&, float);
    virtual void computePartitionInfo(const hkArray<hkbNodeChildInfo>&, const hkbContext&);

private:
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};

class hkbBehaviorGraph : public hkbGenerator {
public:
    bool startEchoOnSubgraph(float duration, hkbGenerator* root);
    bool startEchoOnSubStateMachines(float duration, hkbGenerator* root, hkbGenerator* exclude);
};

class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbCharacterControllerDriver;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbDockingDriver;
class hkbCharacterSetup;
class hkbCharacter : public hkReferencedObject {
public:
    hkbBehaviorGraph* getBehaviorGraph() const { return m_behaviorGraph; }

private:
    hkArray<hkbCharacter*> m_nearbyCharacters;
    hkUlong m_userData;
    hkInt16 m_currentLod;
    hkInt16 m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;
    hkRefPtr<hkbDockingDriver> m_dockingDriver;
    hkRefPtr<hkReferencedObject> m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
};

class hkbEventQueue;
class hkbSharedEventQueue;
class hkbGeneratorOutputListener;
extern const hkUint8 hkbContextConstants_cEventCausedStateMachineEchoFlagC;

class hkbContext {
public:
    hkbBehaviorGraph* getRootBehavior() const
    {
        return m_rootBehavior ? m_rootBehavior : m_character->getBehaviorGraph();
    }

    void setEchoStarted() const { reinterpret_cast<hkUint8&>(m_eventTriggeredTransition) |= hkbContextConstants_cEventCausedStateMachineEchoFlagC; }

private:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
    const hkPointerMap<const hkbNode*, int>* m_nodeToIndexMap;
    hkbEventQueue* m_eventQueue;
    hkbSharedEventQueue* m_sharedEventQueue;
    hkbGeneratorOutputListener* m_generatorOutputListener;
    hkbSyncVariableSetup* m_syncVariableSetup;
    mutable hkBool m_eventTriggeredTransition;
};

class hkbTransitionEffect : public hkbGenerator {
public:
    virtual bool isDone() = 0;
    virtual float getBlendInDuration() const = 0;
    virtual float getBlendOutDuration() const = 0;

protected:
    enum SelfTransitionMode {
        SELF_TRANSITION_MODE_CONTINUE_IF_CYCLIC_BLEND_IF_ACYCLIC,
        SELF_TRANSITION_MODE_CONTINUE,
        SELF_TRANSITION_MODE_RESET,
        SELF_TRANSITION_MODE_BLEND,
        SELF_TRANSITION_MODE_MASK = 0x7f,
        SELF_TRANSITION_MODE_ECHO_SUB_STATE_MACHINES = 0x80
    };

    void applySelfTransitionMode(const hkbContext& context, hkbGenerator* generator, SelfTransitionMode mode);

private:
    enum EventMode { EVENT_MODE_DEFAULT };
    hkEnum<SelfTransitionMode, hkInt8> m_selfTransitionMode;
    hkEnum<EventMode, hkInt8> m_eventMode;
    hkEnum<EventMode, hkInt8> m_defaultEventMode;
    hkRefPtr<hkReferencedObject> m_patchedBindingInfo;
    hkbGenerator* m_fromGenerator;
    hkbGenerator* m_toGenerator;
};

// src: PC_PDB_2019 0x1419bdfa0
void hkbTransitionEffect::applySelfTransitionMode(const hkbContext& context, hkbGenerator* toGenerator,
                                                  SelfTransitionMode selfTransitionMode)
{
    bool startedEcho;
    switch (selfTransitionMode & SELF_TRANSITION_MODE_MASK) {
        case SELF_TRANSITION_MODE_RESET:
            startedEcho = context.getRootBehavior()->startEchoOnSubgraph(0.0f, toGenerator);
            break;
        case SELF_TRANSITION_MODE_BLEND:
            startedEcho = context.getRootBehavior()->startEchoOnSubgraph(getBlendOutDuration(), toGenerator);
            break;
        default:
            if ((selfTransitionMode & SELF_TRANSITION_MODE_ECHO_SUB_STATE_MACHINES) > 0) {
                hkbGenerator* exclude = m_fromGenerator;
                if (exclude && exclude->isTransitionEffect())
                    exclude = static_cast<hkbTransitionEffect*>(exclude)->m_toGenerator;
                startedEcho =
                    context.getRootBehavior()->startEchoOnSubStateMachines(getBlendOutDuration(), toGenerator, exclude);
                break;
            }
            return;
    }
    if (startedEcho)
        context.setEchoStarted();
}
}   // namespace ns_hkbTransitionEffect_applySelfTransitionMode

// @f4 0x1419be0a0  Havok/behavior/behavior/transitioneffect/hkbTransitionEffect.cpp:190
int hkbTransitionEffect_getEventMode(int64_t self)
{
  if (*(char *)&((fields::hkbTransitionEffect *)self)->m_eventMode_m_storage == '\0') {
    return (int)*(char *)&((fields::hkbTransitionEffect *)self)->m_defaultEventMode_m_storage;
  }
  return (int)*(char *)&((fields::hkbTransitionEffect *)self)->m_eventMode_m_storage;
}

// @f4 0x1419be4c0  Havok/behavior/behavior/transitioneffect/hkbTransitionEffect.cpp:274
// Sets the object's description (+0x10, 0x50 bytes, 16-aligned) from a copy, then puts back the parts the object
// owns: four pointers and two counts kept elsewhere in the object. Real names unknown.

struct Description
{
    __m128 header;            // 00
    union
    {
        __m128 block1;        // 10
        struct
        {
            void* first;      // 10
            void* second;     // 18
        };
    };
    union
    {
        __m128 block2;        // 20
        struct
        {
            void* third;      // 20
            void* fourth;     // 28
        };
    };
    union
    {
        __m128 block3;        // 30
        struct
        {
            void* unk30;      // 30
            uint32_t firstCount;    // 38
            uint32_t secondCount;   // 3c
        };
    };
    __m128 block4;            // 40
};

struct Owner
{
    void SetDescription(const Description& description);

    char unk00[0x10];
    Description description;   // 10
    char unk60[0x88 - 0x60];
    void* first;            // 88
    char unk90[0x98 - 0x90];
    void* second;           // 98
    char unka0[0xa8 - 0xa0];
    void* third;            // a8
    uint32_t firstCount;    // b0
    void* fourth;           // b8
    uint32_t secondCount;   // c0
};

void Owner::SetDescription(const Description& newDescription)
{
    description = newDescription;
    description.first = first;
    description.second = second;
    description.third = third;
    description.firstCount = firstCount;
    description.fourth = fourth;
    description.secondCount = secondCount;
}

// @f4 0x1419be530  Havok/common/base/container/array/hkarray.h:308
namespace ns_hkArray_hkbVariableBindingSet_Binding_hkContainerHeapAllocator_ctor_hkbTransitionEffect {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t unk08;
    uint32_t unk0c;
};

extern "C" TargetStruct* hkArray_hkbVariableBindingSet_Binding_hkContainerHeapAllocator_ctor_hkbTransitionEffect(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = static_cast<int32_t>(0x80000000);

    return self;
}
}   // namespace ns_hkArray_hkbVariableBindingSet_Binding_hkContainerHeapAllocator_ctor_hkbTransitionEffect

// @f4 0x1419be550  Havok/common/base/container/array/hkarray.inl:114
namespace ns_hkArrayBase_hkbVariableBindingSet_Binding_ctor_hkbTransitionEffect {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t unk08;
    uint32_t unk0c;
};

extern "C" TargetStruct* hkArrayBase_hkbVariableBindingSet_Binding_ctor_hkbTransitionEffect(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = static_cast<int32_t>(0x80000000);

    return self;
}
}   // namespace ns_hkArrayBase_hkbVariableBindingSet_Binding_ctor_hkbTransitionEffect

// @f4 0x1419be570
namespace ns_BindingInfo_ctor {
extern void* BindingInfo_vftable[];extern void* hkbVariableBindingSet_vftable[];struct Array{void* data;unsigned count,capacity;void Init(){data=0;count=0;capacity=0x80000000u;}};struct BasePart{void* vtable;unsigned flags,field0c;void Init(){flags=0xffff0001;vtable=hkbVariableBindingSet_vftable;}};struct BindingInfo{void* vtable;unsigned flags08,field0c;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;BasePart part;Array first;int field80;unsigned short field84,field86;Array second,third,fourth,fifth;BindingInfo* BindingInfo_ctor();};BindingInfo* BindingInfo::BindingInfo_ctor(){flags08=0xffff0001;vtable=BindingInfo_vftable;part.Init();first.Init();field80=-1;field84=0;second.Init();third.Init();fourth.Init();fifth.Init();return this;}
}   // namespace ns_BindingInfo_ctor

// @f4 0x1419be610  Havok/behavior/behavior/variables/hkbVariableBindingSet.inl:13
namespace ns_hkbVariableBindingSet_ctor {
extern "C" uint8_t hkbVariableBindingSet_vftable[];

struct hkbVariableBindingSet {
    void* vftable;
    uint32_t m_memSizeAndRefCount;
    uint32_t unk0c;
    void* m_bindings_m_data;
    uint32_t m_bindings_m_size;
    uint32_t m_bindings_m_capacityAndFlags;
    uint32_t m_indexOfBindingToEnable;
    uint16_t unk24;
};

extern "C" hkbVariableBindingSet* hkbVariableBindingSet_ctor(hkbVariableBindingSet* self)
{
    self->m_memSizeAndRefCount = 0xffff0001U;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    void* vt = hkbVariableBindingSet_vftable;
    self->vftable = vt;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->m_bindings_m_capacityAndFlags = 0x80000000U;
    self->m_indexOfBindingToEnable = 0xffffffffU;
    self->m_bindings_m_data = nullptr;
    self->m_bindings_m_size = 0;
    self->unk24 = 0;
    return self;
}
}   // namespace ns_hkbVariableBindingSet_ctor

// @f4 0x1419be640
namespace ns_BindingInfo_dtor {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
extern void* hkBaseObject_vftable[];
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
struct BaseStorage {unsigned char storage[0x28];void hkbVariableBindingSet_dtor();};
struct BindingInfo {void** vtable;unsigned char prefix[0x58];BaseStorage base;ArrayStorage d,c,b,a;void BindingInfo_dtor();};
void BindingInfo::BindingInfo_dtor(){a.release(6);b.release(6);c.release(4);d.release(4);base.hkbVariableBindingSet_dtor();vtable=hkBaseObject_vftable;}
}   // namespace ns_BindingInfo_dtor

// @f4 0x1419be790  Havok/behavior/behavior/transitioneffect/hkbTransitionEffect.cpp:28
namespace ns_BindingInfo_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* BindingInfo_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BindingInfo_operator_new

// @f4 0x1419be7c0  Havok/behavior/behavior/transitioneffect/hkbTransitionEffect.cpp:28
namespace ns_BindingInfo_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void BindingInfo_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BindingInfo_operator_delete

// @f4 0x1419be840
namespace ns_BindingInfo_scalar_deleting_dtor {
void BindingInfo_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BindingInfo; REASONED destroys the object and conditionally releases its storage.
void* DeleteBindingInfo(void* object, uint32_t flags) {
    BindingInfo_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 208 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_BindingInfo_scalar_deleting_dtor
