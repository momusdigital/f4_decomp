// Functions of Havok/behavior/behavior/generator/blender/hkbBlenderGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/StackAlloc.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/hkObj.h"
#include "hkbContext.h"
#include "shared/hkPseudoRandomGenerator.h"
#include "shared/hkbGeneratorPartitionInfo.h"

// @f4 0x1418cb3e0  Havok/behavior/behavior/generator/blender/hkbBlenderGenerator.cpp:37
namespace ns_hkbBlenderGenerator_ctor {
extern "C" void* hkbGenerator_vftable;
extern "C" void* hkbBlenderGenerator_vftable;
void hkbNode_ctor_hkbNodeType(void*, int);
void hkbGeneratorPartitionInfo_ctor(void*);

struct hkbNode {
    void* vftable;
    uint8_t pad08[0x48];

    hkbNode(int type)
    {
        hkbNode_ctor_hkbNodeType(this, type);
    }
};

struct hkbGeneratorPartitionInfo {
    uint8_t data[0x28];

    hkbGeneratorPartitionInfo(int)
    {
        hkbGeneratorPartitionInfo_ctor(this);
    }
};

class hkbGeneratorSyncInfo;
struct hkbGenerator : hkbNode {
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    uint8_t pad80[0x8];

    hkbGenerator(int type)
        : hkbNode(type)
        , m_partitionInfo((vftable = &hkbGenerator_vftable, 0))
    {
        m_syncInfo = 0;
    }
};

struct hkArray {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;

    hkArray()
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(0x80000000)
    {
    }
};

struct M9C {
    uint8_t v;
    M9C() : v(0) {}
};

struct MDC {
    uint16_t v;
    MDC() : v(0) {}
};

struct hkbBlenderGenerator_ctor : hkbGenerator {
    void* m88;
    int32_t m90;
    float m94;
    int16_t m98;
    uint16_t m9a;
    M9C m9c;
    hkArray ma0;
    hkArray mb0;
    hkArray mc0;
    void* md0;
    int32_t md8;
    MDC mdc;

    hkbBlenderGenerator_ctor();
};

hkbBlenderGenerator_ctor::hkbBlenderGenerator_ctor()
    : hkbGenerator(3)
    , m88((vftable = &hkbBlenderGenerator_vftable, (void*)0))
    , m90(0)
    , m94(1.0f)
    , m98(-1)
    , m9a(0)
    , m9c()
    , md0(0)
    , md8(0)
    , mdc()
{
}
}   // namespace ns_hkbBlenderGenerator_ctor

// @f4 0x1418cb880  Havok/behavior/behavior/generator/blender/hkbBlenderGenerator.cpp:97
namespace ns_hkbBlenderGenerator_collectBindables {
class hkbBindable;

class hkbBindableCollector {
public:
    virtual void collectBindable(hkbBindable* bindable) = 0;
};

class hkbBindable {
public:
    virtual ~hkbBindable();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void collectBindables(hkbBindableCollector& collector);

    uint8_t bindableData[0x28];
};


class hkbBlenderGeneratorChild : public hkbBindable {
};

class hkbGenerator : public hkbBindable {
public:
    uint8_t generatorData[0x88 - 0x30];
};

// src: PC_PDB_2019 0x1418cb880
class hkbBlenderGenerator : public hkbGenerator {
public:
    virtual void collectBindables(hkbBindableCollector& collector);

    float m_referencePoseWeightThreshold;
    float m_blendParameter;
    float m_minCyclicBlendParameter;
    float m_maxCyclicBlendParameter;
    int16_t m_indexOfSyncMasterChild;
    int16_t m_flags;
    bool m_subtractLastChild;
    hkArray<hkbBlenderGeneratorChild*> m_children;
};

void hkbBlenderGenerator::collectBindables(hkbBindableCollector& collector)
{
    collector.collectBindable(this);
    int32_t numChildren = m_children.getSize();
    for (int32_t i = 0; i < numChildren; i++) {
        m_children[i]->collectBindables(collector);
    }
}
}   // namespace ns_hkbBlenderGenerator_collectBindables

// @f4 0x1418cb900  Havok/behavior/behavior/generator/blender/hkbBlenderGenerator.cpp:111
namespace ns_hkbBlenderGenerator_activate {
// src: PC_PDB_2019 0x1418cb900 (hkbBlenderGenerator::activate, Havok/Behavior/Behavior/Generator/Blender/hkbBlenderGenerator.cpp)
// Resets the blend interval, sizes the per-child internal states to the child count and clears them, then asks the
// behavior graph to update its active nodes if the children's active flags changed.

class hkMemoryAllocator;



// src: Havok (hkString::memSet), called by placeholder: the shared map binds another name here
void hkString_memSet(void* dst, int c, int n);

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc


class hkbContext;


// src: Havok (hkbNode)
class hkbNode
{
public:
    virtual ~hkbNode();
};

// src: Havok (hkbGenerator)
class hkbGenerator : public hkbNode
{
public:
    char unk08[0xa0 - 0x08];
};

// src: Havok (hkbBehaviorGraph)
class hkbBehaviorGraph
{
public:
    void requestUpdateActiveNodes(const hkbContext& context, hkbNode* node, bool activeNodesChanged);
};

// src: Havok (hkbCharacter)
class hkbCharacter
{
public:
    char unk00[0x80];
    hkbBehaviorGraph* m_behaviorGraph;   // 80
};

// src: Havok (hkbContext)
class hkbContext
{
public:
    hkbBehaviorGraph* getRootBehavior() const { return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph; }

    hkbCharacter* m_character;           // 00
    hkbBehaviorGraph* m_rootBehavior;    // 08
    hkbBehaviorGraph* m_behavior;        // 10
};

class hkbBlenderGeneratorChild;

// src: PC_PDB_2019 (hkbBlenderGenerator)
class hkbBlenderGenerator : public hkbGenerator
{
public:
    // src: Havok (hkbBlenderGenerator::ChildInternalState)
    struct ChildInternalState
    {
        bool m_isActive;
        bool m_syncNextFrame;
    };

    virtual void activate(const hkbContext& context);

private:
    bool updateChildrenActiveFlags();

public:

    hkArray<hkbBlenderGeneratorChild*> m_children;                // a0
    hkArray<ChildInternalState> m_childrenInternalStates;         // b0
    hkArray<short> m_sortedChildren;                              // c0
    float m_endIntervalWeight;                                    // d0
    int m_numActiveChildren;                                      // d4
    short m_beginIntervalIndex;                                   // d8
    short m_endIntervalIndex;                                     // da
    hkBool m_initSync;                                              // dc
    hkBool m_doSubtractiveBlend;                                    // dd
};

void hkbBlenderGenerator::activate(const hkbContext& context)
{
    m_beginIntervalIndex = 0;
    m_endIntervalIndex = 0;
    m_endIntervalWeight = 0.0f;
    m_initSync = true;

    int numChildren = m_children.getSize();
    m_childrenInternalStates.reserveExactly(numChildren);
    m_childrenInternalStates.setSize(numChildren);
    hkString_memSet(m_childrenInternalStates.begin(), 0, numChildren * sizeof(ChildInternalState));

    if (updateChildrenActiveFlags())
        context.getRootBehavior()->requestUpdateActiveNodes(context, this, true);
}
}   // namespace ns_hkbBlenderGenerator_activate

// @f4 0x1418cbb50  Havok/behavior/behavior/generator/blender/hkbBlenderGenerator.cpp:141
namespace ns_hkbBlenderGenerator_deactivate {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;




class hkbBlenderGeneratorChild;

class hkbVariableBindingSet;
class hkbNodeInfo;
class hkbGeneratorSyncInfo;
class hkbGenerator {
public:
    virtual ~hkbGenerator();

    void* pUnknown08;
    hkbVariableBindingSet* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    hkbNodeInfo* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    hkbGeneratorSyncInfo* pUnknown78;
    void* pUnknown80;
};

class hkbBlenderGenerator : public hkbGenerator {
public:
    struct ChildInternalState {
        hkBool m_isActive;
        hkBool m_syncNextFrame;
    };

    virtual void deactivate(const hkbContext& context);

    float m_referencePoseWeightThreshold;
    float m_blendParameter;
    float m_minCyclicBlendParameter;
    float m_maxCyclicBlendParameter;
    short m_indexOfSyncMasterChild;
    short m_flags;
    hkBool m_subtractLastChild;
    hkArray<hkbBlenderGeneratorChild*, hkContainerHeapAllocator> m_children;
    hkArray<ChildInternalState, hkContainerHeapAllocator> m_childrenInternalStates;
    hkArray<short, hkContainerHeapAllocator> m_sortedChildren;
    float m_endIntervalWeight;
    int m_numActiveChildren;
};

// src: PC_PDB_2019 0x1418cbb50
void hkbBlenderGenerator::deactivate(const hkbContext& context) {
    m_sortedChildren.clearAndDeallocate();
    const int numChildren = m_childrenInternalStates.getSize();
    for (int i = 0; i < numChildren; i++) {
        m_childrenInternalStates[i].m_isActive = false;
    }
    m_numActiveChildren = 0;
}
}   // namespace ns_hkbBlenderGenerator_deactivate

// @f4 0x1418cbbf0  Havok/behavior/behavior/generator/blender/hkbBlenderGenerator.cpp:349
namespace ns_hkbBlenderGenerator_getMaxNumChildren {
struct hkbBlenderGenerator;

struct hkbBlenderGenerator
{
    uint8_t pad0[0xa8];
    int m_children_m_size; // +0xa8
    uint8_t padac[0x28];
    int m_numActiveChildren; // +0xd4
};


int hkbBlenderGenerator_getMaxNumChildren(hkbBlenderGenerator* apArg1, unsigned char flags)
{
    if ((flags & 1) != 0)
    {
        return apArg1->m_numActiveChildren;
    }
    return apArg1->m_children_m_size;
}
}   // namespace ns_hkbBlenderGenerator_getMaxNumChildren

// @f4 0x1418cbc10  Havok/behavior/behavior/generator/blender/hkbBlenderGenerator.cpp:361
namespace ns_hkbBlenderGenerator_getChildren {
class hkbNode;
struct hkbNodeChildInfo
{
    hkbNode* m_node;
    hkbNode* m_nodeClone;
    hkBool m_ignoreEvents;
    hkBool m_reset;
    hkBool m_syncToParent;
    hkBool m_stopped;
    hkbNodeChildInfo() : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false), m_syncToParent(false), m_stopped(false) {}
};

class hkbNode
{
public:
    struct ChildrenInfo
    {
        hkArray<hkbNodeChildInfo>& m_childInfos;
    };
};

class hkbBlenderGeneratorChild
{
public:
    char m_childPad[0x30];
    hkbNode* m_generator;
};

class hkbBlenderGenerator : public hkbNode
{
public:
    struct ChildInternalState
    {
        hkBool m_isActive;
        hkBool m_syncNextFrame;
    };
    virtual void getChildren(int flags, ChildrenInfo& childrenInfo);

    char m_pad0[0x98 - 8];
    hkInt16 m_indexOfSyncMasterChild;
    hkInt16 m_flags;
    char m_pad1[0xa0 - 0x9c];
    hkArray<hkbBlenderGeneratorChild*> m_children;
    hkArray<ChildInternalState> m_childrenInternalStates;
};

// src: PC_PDB_2019 0x1418cbc10
void hkbBlenderGenerator::getChildren(int flags, ChildrenInfo& childrenInfo)
{
    const bool syncAll = (m_flags & 1) && (flags & 1);
    const int n = m_children.getSize();
    int count = 0;
    unsigned int activeOnly = flags & 1;
    if (activeOnly && m_childrenInternalStates.getSize() != m_children.getSize())
    {
        return;
    }
    for (int i = 0; i < n; ++i)
    {
        if (activeOnly && !m_childrenInternalStates.begin()[i].m_isActive)
        {
            continue;
        }
        if (!m_children.begin()[i]->m_generator)
        {
            continue;
        }
        childrenInfo.m_childInfos.setSize(count + 1);
        childrenInfo.m_childInfos[count].m_node = m_children.begin()[i]->m_generator;
        bool sync;
        if (syncAll)
        {
            sync = true;
        }
        else
        {
            sync = (i == m_indexOfSyncMasterChild);
        }
        childrenInfo.m_childInfos[count].m_syncToParent = sync;
        count++;
    }
}
}   // namespace ns_hkbBlenderGenerator_getChildren

// @f4 0x1418cbea0  Havok/behavior/behavior/generator/blender/hkbBlenderGenerator.cpp:442
namespace ns_hkbBlenderGenerator_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbBlenderGenerator_ctor_2(uint64_t, uint64_t);

void hkbBlenderGenerator_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xe0));
  if (value1 == 0) {
    return;
  }
  hkbBlenderGenerator_ctor_2((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbBlenderGenerator_cloneNode

// @f4 0x1418cbef0  Havok/behavior/behavior/generator/blender/hkbBlenderGenerator.cpp:462
namespace ns_hkbBlenderGenerator_generate {
// addr: 0x1418cbef0
// src: reasoned; forwards a blender generator's generate call to the shared blending routine

class hkbBlenderGenerator;
class hkbGeneratorOutput;
class hkQsTransformf;
class hkaSkeleton;

struct Tracks {
    char pad00[0x14];
    int16_t dataOffset;
};

struct hkbGeneratorOutput {
    Tracks* m_tracks;
};

struct hkaSkeleton {
    char pad00[0x38];
    const hkQsTransformf* m_referencePose_m_data;
};

struct hkbCharacterSetup {
    char pad00[0x20];
    hkaSkeleton* m_animationSkeleton;
};

struct hkbCharacter {
    char pad00[0x30];
    hkbGeneratorOutput* m_generatorOutput;
    char pad38[0x40];
    hkbCharacterSetup* m_setup;
};

struct hkbContext {
    hkbCharacter* m_character;
};

class UtilsBase {
};

class hkbBlenderGeneratorUtils : public UtilsBase
{
public:
    static void generateInternal(const hkbBlenderGenerator& gen, const hkbGeneratorOutput** childOutputs, hkbGeneratorOutput& output, const hkQsTransformf& worldFromModel, const hkaSkeleton* skeleton, const hkQsTransformf* referencePose);
};

void hkbBlenderGenerator_generate(const hkbBlenderGenerator& gen, const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput, hkbGeneratorOutput& output)
{
    hkbCharacter* data = context.m_character;
    hkbGeneratorOutput* tracks = data->m_generatorOutput;
    hkaSkeleton* skeleton = data->m_setup->m_animationSkeleton;
    hkbBlenderGeneratorUtils::generateInternal(gen, activeChildrenOutput, output, *(const hkQsTransformf*)((char*)tracks->m_tracks + tracks->m_tracks->dataOffset), skeleton, skeleton->m_referencePose_m_data);
}
}   // namespace ns_hkbBlenderGenerator_generate

// @f4 0x1418ccc80  Havok/behavior/behavior/generator/blender/hkbBlenderGenerator.cpp:313
namespace ns_hkbBlenderGenerator_setLocalTime {
struct hkbBlenderGenerator;

struct hkbBlenderGenerator
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void collectBindables();
    virtual void copyVariablesToMembers();
    virtual void copyVariableToEnable();
    virtual void activate();
    virtual void update();
    virtual void handleEvent();
    virtual void deactivate();
    virtual void getMaxNumChildren();
    virtual void getChildren();
    virtual void isValid();
    virtual void precompute();
    virtual void cloneNode();
    virtual void createInternalState();
    virtual void getInternalState();
    virtual void getInternalStateUser();
    virtual void setInternalState();
    virtual void setInternalStateUser();
    virtual void getActiveEvents();
    virtual void getActiveVariablesSpecial();
    virtual void generate();
    virtual void canRecycleOutput();
    virtual void updateSync();
};


void hkbBlenderGenerator_setLocalTime(hkbBlenderGenerator* apArg1)
{
    apArg1->updateSync();
}
}   // namespace ns_hkbBlenderGenerator_setLocalTime

// @f4 0x1418ccc90  Havok/behavior/behavior/generator/blender/hkbBlenderGenerator.cpp:452
namespace ns_hkbBlenderGenerator_startEcho {
class hkbBlenderGenerator
{
public:
    virtual void startEcho(float echoDuration);

    char m_generatorBase[0xCC];
    int m_numActiveChildren;
    short m_beginIntervalIndex;
    short m_endIntervalIndex;
    bool m_initSync;
    bool m_doSubtractiveBlend;
};

// Echoes are not blended: just resync the children on the next update.
// src: PC_PDB_2019 0x1418ccc90
void hkbBlenderGenerator::startEcho(float echoDuration)
{
    m_initSync = true;
}
}   // namespace ns_hkbBlenderGenerator_startEcho

// @f4 0x1418ccca0  Havok/behavior/behavior/generator/blender/hkbBlenderGenerator.cpp:473
namespace ns_hkbBlenderGenerator_setGenerator {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?setGenerator@hkbBlenderGenerator@@QEAAXHPEAVhkbGenerator@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Behavior/hkbBehavior.h -Gd -TP
// source: Havok/Behavior/Behavior/Generator/Blender/hkbBlenderGenerator.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
class hkClass;
class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbBindable;
class hkbBindableCollector;
class hkbBlenderGenerator;
class hkbBlenderGeneratorChild;
class hkbBoneWeightArray;
class hkbGenerateNodesJob;
class hkbGenerator;
class hkbGeneratorSyncInfo;
class hkbNode;
struct hkbNodeChildInfo;
struct hkbNodeInfo;
struct hkbNodePartitionInfo;
class hkbStateListener;
class hkbStateMachine;
class hkbSymbolIdMap;
struct hkbSyncVariableSetup;
class hkbVariableBindingSet;
class hkbVariableValueSet;
enum hkbNodeType {};
class hkbBindable : public hkReferencedObject
{
public:
	hkbBindable() throw() : m_variableBindingSet(0), m_areBindablesCached(false), m_hasEnableChanged(false) {}
	hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
	hkArray<hkbBindable *,hkContainerHeapAllocator> m_cachedBindables;
	hkBool m_areBindablesCached;
	hkBool m_hasEnableChanged;
};
class hkbNode : public hkbBindable
{
public:
	enum CloneState {};
	unsigned __int64 m_userData;
	hkStringPtr m_name;
	unsigned short m_id;
	hkEnum<hkbNode::CloneState,signed char> m_cloneState;
	hkEnum<hkbNodeType,unsigned char> m_type;
	hkbNodeInfo* m_nodeInfo;
};
class hkbGenerator : public hkbNode
{
public:
	hkbGeneratorPartitionInfo m_partitionInfo;
	hkbGeneratorSyncInfo* m_syncInfo;
	char m_pad[4];
};
class hkbBlenderGenerator : public hkbGenerator
{
public:
	struct ChildInternalState;
	void setGenerator(int index, hkbGenerator * generator);
	float m_referencePoseWeightThreshold;
	float m_blendParameter;
	float m_minCyclicBlendParameter;
	float m_maxCyclicBlendParameter;
	short m_indexOfSyncMasterChild;
	short m_flags;
	hkBool m_subtractLastChild;
	hkArray<hkbBlenderGeneratorChild *,hkContainerHeapAllocator> m_children;
	hkArray<hkbBlenderGenerator::ChildInternalState,hkContainerHeapAllocator> m_childrenInternalStates;
	hkArray<short,hkContainerHeapAllocator> m_sortedChildren;
	float m_endIntervalWeight;
	int m_numActiveChildren;
	short m_beginIntervalIndex;
	short m_endIntervalIndex;
	hkBool m_initSync;
	hkBool m_doSubtractiveBlend;
};
class hkbVariableBindingSet : public hkReferencedObject
{
public:
	struct Binding;
	hkArray<hkbVariableBindingSet::Binding,hkContainerHeapAllocator> m_bindings;
	int m_indexOfBindingToEnable;
	hkBool m_hasOutputBinding;
	hkBool m_initializedOffsets;
};
class hkbBlenderGeneratorChild : public hkbBindable
{
public:
	hkbBlenderGeneratorChild() throw() : m_generator(0), m_boneWeights(0), m_weight(1.0f), m_worldFromModelWeight(1.0f) {}
	hkbGenerator* m_generator;
	hkRefPtr<hkbBoneWeightArray> m_boneWeights;
	float m_weight;
	float m_worldFromModelWeight;
	unsigned char pad_0048[0x8];
};
class hkbBoneWeightArray : public hkbBindable
{
public:
	hkArray<float,hkContainerHeapAllocator> m_boneWeights;
};
typedef hkbVariableBindingSet hkbVariableBindingSet_t;
typedef hkbBoneWeightArray hkbBoneWeightArray_t;
void hkbBlenderGenerator::setGenerator(int index, hkbGenerator* generator)
{
    if (generator)
    {
        generator->addReference();
    }
    if (m_children.getSize() <= index)
    {
        m_children.setSize(index + 1, 0);
        m_children[index] = new hkbBlenderGeneratorChild();
    }
    else
    {
        hkbGenerator* old = m_children[index]->m_generator;
        if (old)
        {
            old->removeReference();
        }
    }
    m_children[index]->m_generator = generator;
}
}   // namespace ns_hkbBlenderGenerator_setGenerator

// @f4 0x1418cd540  Havok/behavior/behavior/generator/blender/hkbBlenderGenerator.cpp:69
namespace ns_hkbBlenderGenerator_ctor_hkFinishLoadedObjectFlag {
struct Node;
struct Binding;

// src: Havok hkFinishLoadedObjectFlag note
struct FinishFlag {
    int32_t finishing;
};

void hkbNode_ctor_hkFinishLoadedObjectFlag(Node* node, FinishFlag flag) throw();
void hkbGeneratorPartitionInfo_ctor(Binding* binding) throw();

// src: RTTI hkbGenerator
extern void* hkbGenerator_vftable[];
// src: RTTI hkbBlenderGenerator
extern void* hkbBlenderGenerator_vftable[];

// src: Havok hkArray note
struct HkArray {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
    HkArray() : data(0), size(0), capacityAndFlags(0x80000000) {}
};

// src: reasoned name
struct Node {
    void** vtable;
    char unknown008[0x3b];
    uint8_t type;
    char unknown044[0xc];
    Node(FinishFlag flag) { hkbNode_ctor_hkFinishLoadedObjectFlag(this, flag); }
};

// src: RTTI hkbGenerator
struct GeneratorHead : Node {
    GeneratorHead(FinishFlag flag) : Node(flag) { vtable = hkbGenerator_vftable; }
};

// src: reasoned name
struct Binding {
    char unknown000[0x60];
    Binding() { hkbGeneratorPartitionInfo_ctor(this); }
};

// src: RTTI hkbGenerator
struct Generator : GeneratorHead {
    Binding binding;
    Generator(FinishFlag flag) : GeneratorHead(flag) {}
};

// src: RTTI hkbBlenderGenerator
struct BlenderHead : Generator {
    BlenderHead(FinishFlag flag) : Generator(flag) { vtable = hkbBlenderGenerator_vftable; }
};

// src: RTTI hkbBlenderGenerator
struct BlenderGenerator : BlenderHead {
    HkArray children;
    HkArray weights;

    BlenderGenerator(FinishFlag flag);
};

BlenderGenerator::BlenderGenerator(FinishFlag flag)
    : BlenderHead(flag)
{
    if (flag.finishing)
        type = 3;
}
}   // namespace ns_hkbBlenderGenerator_ctor_hkFinishLoadedObjectFlag

// @f4 0x1418cd620  Havok/common/base/algorithm/sort/hkSort.inl:250
namespace ns_hkAlgorithm_bubbleSort_short_LessThan {
// src: PC_PDB_2019 0x1418cd620
// hkAlgorithm::bubbleSort<short, LessThan>  (Havok/Behavior/Behavior/Generator/Blender/hkbBlenderGenerator.cpp)

class hkbGenerator;
class hkbBoneWeightArray;
struct hkbBlenderGeneratorChild {
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 m_variableBindingSet_m_pntr;
    unsigned __int64 m_cachedBindables_m_data;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    hkbGenerator* m_generator;
    hkbBoneWeightArray* m_boneWeights;
    float m_weight;
    float m_worldFromModelWeight;
};

struct LessThan {
    hkbBlenderGeneratorChild** m_children;
    bool operator()(short a, short b) const {
        return m_children[a]->m_weight < m_children[b]->m_weight;
    }
};

namespace hkAlgorithm {
template <typename T, typename L>
void bubbleSort(T* pArr, int iSize, L cmpLess)
{
    bool swapped = true;
    for (int i = 1; i < iSize && swapped; i++) {
        swapped = false;
        for (int j = 0; j < iSize - i; j++) {
            T a = pArr[j];
            T b = pArr[j + 1];
            if (cmpLess(b, a)) {
                pArr[j + 1] = a;
                swapped = true;
                pArr[j] = b;
            }
        }
    }
}
template void bubbleSort<short, LessThan>(short*, int, LessThan);
}
}   // namespace ns_hkAlgorithm_bubbleSort_short_LessThan

// @f4 0x1418cd8a0  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkbGenerator {
// src: PC_PDB_2019 0x14159bb20 (twin 0x1418cd8a0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hkbGenerator(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_hkbGenerator

// @f4 0x1418cd8f0  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkbGeneratorSyncInfo {
// src: PC_PDB_2019 0x14159bb20 (twin 0x1418cd8f0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hkbGeneratorSyncInfo(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_hkbGeneratorSyncInfo

// @f4 0x1418cd940  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkbGenerator {
// src: PC_PDB_2019 0x14159bc10 (twin 0x1418cd940)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct hkLifoAllocator {
    uint64_t f0[2];
    int m_slabSize;
    int f14;
    char* m_cur;
    char* m_end;
    void* m_firstNonLifoEnd;
};

extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* ptr, int size);

void hkDeallocateStack_hkbGenerator(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    hkLifoAllocator* s = reinterpret_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->m_slabSize && (static_cast<char*>(ptr) + aligned) == s->m_cur && s->m_firstNonLifoEnd != ptr) {
        s->m_cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkbGenerator

// @f4 0x1418cd9b0  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkbGeneratorSyncInfo {
// src: PC_PDB_2019 0x14159bc10 (twin 0x1418cd9b0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct hkLifoAllocator {
    uint64_t f0[2];
    int m_slabSize;
    int f14;
    char* m_cur;
    char* m_end;
    void* m_firstNonLifoEnd;
};

extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* ptr, int size);

void hkDeallocateStack_hkbGeneratorSyncInfo(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    hkLifoAllocator* s = reinterpret_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->m_slabSize && (static_cast<char*>(ptr) + aligned) == s->m_cur && s->m_firstNonLifoEnd != ptr) {
        s->m_cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkbGeneratorSyncInfo

// @f4 0x1418cdd90  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbBlenderGeneratorChild_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1418cdd90)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkbBlenderGeneratorChild_hkContainerHeapAllocator_dtor

// @f4 0x1418cddf0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbGenerator_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1418cddf0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkbGenerator_hkContainerHeapAllocator_dtor

// @f4 0x1418cde50  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbGeneratorSyncInfo_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1418cde50)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkbGeneratorSyncInfo_hkContainerHeapAllocator_dtor

// @f4 0x1418cdeb0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkbBlenderGenerator {
// src: PC_PDB_2019 0x1418cdeb0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};


extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

namespace hkbBlenderGenerator
{
	class ChildInternalState;
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1418cdeb0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1418cdeb0
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<hkbBlenderGenerator::ChildInternalState, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_dtor_hkbBlenderGenerator

// @f4 0x1418ce0d0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbBoneWeightArray_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkbBoneWeightArray_dtor

// @f4 0x1418ce130
namespace ns_hkbBoneWeightArray_dtor {
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

class hkbVariableBindingSet;
struct hkbBoneWeightArray {
    void* unk00;
    void* unk08;
    hkbVariableBindingSet* m_variableBindingSet;
    void* m_cachedBindables_m_data;
    void* unk20;
    void* unk28;
    void* m_boneWeights_m_data;
    uint32_t m_boneWeights_m_size;
    int32_t m_boneWeights_m_capacityAndFlags;
};

void hkbBindable_dtor(hkbBoneWeightArray* buffer);

void hkbBoneWeightArray_dtor(hkbBoneWeightArray* buffer)
{
    int32_t count = buffer->m_boneWeights_m_capacityAndFlags;
    buffer->m_boneWeights_m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->Deallocate(buffer->m_boneWeights_m_data, bytes);
    }
    buffer->m_boneWeights_m_data = 0;
    buffer->m_boneWeights_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    hkbBindable_dtor(buffer);
}
}   // namespace ns_hkbBoneWeightArray_dtor

// @f4 0x1418ce190  Havok/behavior/behavior/generator/blender/hkbBlenderGenerator.h:51
namespace ns_hkbBlenderGenerator_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbBlenderGenerator_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbBlenderGenerator_operator_new

// @f4 0x1418ce1c0  Havok/behavior/behavior/generator/blender/hkbBlenderGeneratorChild.h:26
namespace ns_hkbBlenderGeneratorChild_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbBlenderGeneratorChild_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbBlenderGeneratorChild_operator_new

// @f4 0x1418ce1f0  Havok/behavior/behavior/character/hkbBoneWeightArray.h:23
namespace ns_hkbBoneWeightArray_operator_new_hkbBlenderGenerator {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbBoneWeightArray_operator_new_hkbBlenderGenerator(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbBoneWeightArray_operator_new_hkbBlenderGenerator

// @f4 0x1418ce220  Havok/behavior/behavior/generator/blender/hkbBlenderGenerator.h:51
namespace ns_hkbBlenderGenerator_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbBlenderGenerator_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbBlenderGenerator_operator_delete

// @f4 0x1418ce270  Havok/behavior/behavior/generator/blender/hkbBlenderGeneratorChild.h:26
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbBlenderGeneratorChild_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1418ce2c0  Havok/behavior/behavior/character/hkbBoneWeightArray.h:23
namespace ns_hkbBoneWeightArray_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbBoneWeightArray_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbBoneWeightArray_operator_delete

// @f4 0x1418ce380
namespace ns_hkbBlenderGenerator_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbBlenderGenerator_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbBlenderGenerator_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xe0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbBlenderGenerator_scalar_deleting_dtor

// @f4 0x1418ce3e0
namespace ns_hkbBlenderGeneratorChild_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbBlenderGeneratorChild_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbBlenderGeneratorChild_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x50 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbBlenderGeneratorChild_scalar_deleting_dtor

// @f4 0x1418ce440
namespace ns_hkbBoneWeightArray_scalar_deleting_dtor {
struct hkbBoneWeightArray;
struct hkMemoryAllocator;
struct Object3;
struct Object4;

struct hkbBoneWeightArray
{
    uint8_t pad0[0xa];
    unsigned short ma; // +0xa
    uint8_t padc[0x24];
    void* m_boneWeights_m_data; // +0x30
    int m_boneWeights_m_size; // +0x38
    int m_boneWeights_m_capacityAndFlags; // +0x3c
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree(hkbBoneWeightArray*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkbBindable_dtor(hkbBoneWeightArray*);
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

hkbBoneWeightArray* hkbBoneWeightArray_scalar_deleting_dtor(hkbBoneWeightArray* apArg1, int apArg2)
{
    int value = apArg1->m_boneWeights_m_capacityAndFlags;
    apArg1->m_boneWeights_m_size = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_boneWeights_m_data, (value & 0x3fffffff) * 4);
    }
    apArg1->m_boneWeights_m_data = 0;
    apArg1->m_boneWeights_m_capacityAndFlags = 0x80000000;
    hkbBindable_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        int value4 = 0x40;
        if (apArg1->ma != 0xffff)
        {
            value4 = apArg1->ma;
        }
        Object3* result3 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result3->m58->blockFree(apArg1, value4);
    }
    return apArg1;
}
}   // namespace ns_hkbBoneWeightArray_scalar_deleting_dtor

// @f4 0x1418ce4e0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbBlenderGeneratorChild_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkbBlenderGeneratorChild_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkbBlenderGeneratorChild_clearAndDeallocate

// @f4 0x1418ce540  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbGenerator_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkbGenerator_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkbGenerator_clearAndDeallocate

// @f4 0x1418ce5a0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbGeneratorSyncInfo_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkbGeneratorSyncInfo_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkbGeneratorSyncInfo_clearAndDeallocate

// @f4 0x1418ce600  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbBlenderGenerator_ChildInternalState_clearAndDeallocate {
// src: PC_PDB_2019 0x1418ce600
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

struct StandIn
{
	unsigned short m_value;
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1418ce600
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<StandIn>;
}   // namespace ns_hkArrayBase_hkbBlenderGenerator_ChildInternalState_clearAndDeallocate

// @f4 0x1418ce660  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkbBlenderGeneratorChild_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkbBlenderGeneratorChild;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1418ce660
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkbBlenderGeneratorChild*>::_pushBack(hkMemoryAllocator& alloc, hkbBlenderGeneratorChild* const& t);
}   // namespace ns_hkArrayBase_hkbBlenderGeneratorChild_pushBack

// @f4 0x1418ce6b0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkbGenerator_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkbGenerator;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1418ce6b0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkbGenerator*>::_pushBack(hkMemoryAllocator& alloc, hkbGenerator* const& t);
}   // namespace ns_hkArrayBase_hkbGenerator_pushBack

// @f4 0x1418ce700  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkbGeneratorSyncInfo_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkbGeneratorSyncInfo;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1418ce700
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkbGeneratorSyncInfo*>::_pushBack(hkMemoryAllocator& alloc, hkbGeneratorSyncInfo* const& t);
}   // namespace ns_hkArrayBase_hkbGeneratorSyncInfo_pushBack

// @f4 0x1418ce750  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkbBlenderGeneratorChild_reserve {
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hkbBlenderGeneratorChild_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkbBlenderGeneratorChild_reserve

// @f4 0x1418ce7a0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkbBlenderGenerator_ChildInternalState_reserve {
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hkbBlenderGenerator_ChildInternalState_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 2);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkbBlenderGenerator_ChildInternalState_reserve

// @f4 0x1418ce7f0  Havok/common/base/container/array/hkarray.inl:65
namespace ns_hkArrayBase_hkbBlenderGeneratorChild_reserveExactly {
// src: placeholder name hkArrayBase_hkbBlenderGeneratorChild_reserveExactly (the real member is an hkArray method; shape and callee from local disassembly)
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkArrayStub {
    void *data; int size; int capacityAndFlags;
    hkResult hkArrayBase_hkbBlenderGeneratorChild_reserveExactly(hkMemoryAllocator &allocator, int numElem);
};
hkResult hkArrayStub::hkArrayBase_hkbBlenderGeneratorChild_reserveExactly(hkMemoryAllocator &alloc, int n)
{
    if ((capacityAndFlags & 0x3fffffff) < n)
        return hkArrayUtil::_reserve(alloc, this, n, 8);
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkbBlenderGeneratorChild_reserveExactly

// @f4 0x1418ce840  Havok/common/base/container/array/hkarray.inl:65
namespace ns_hkArrayBase_hkbBlenderGenerator_ChildInternalState_reserveExactly {
// src: placeholder name hkArrayBase_hkbBlenderGenerator_ChildInternalState_reserveExactly (the real member is an hkArray method; shape and callee from local disassembly)
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkArrayStub {
    void *data; int size; int capacityAndFlags;
    hkResult hkArrayBase_hkbBlenderGenerator_ChildInternalState_reserveExactly(hkMemoryAllocator &allocator, int numElem);
};
hkResult hkArrayStub::hkArrayBase_hkbBlenderGenerator_ChildInternalState_reserveExactly(hkMemoryAllocator &alloc, int n)
{
    if ((capacityAndFlags & 0x3fffffff) < n)
        return hkArrayUtil::_reserve(alloc, this, n, 2);
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkbBlenderGenerator_ChildInternalState_reserveExactly

// @f4 0x1418ce890  Havok/common/base/container/array/hkarray.inl:319
namespace ns_hkArrayBase_hkbBlenderGeneratorChild_setSize {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = bufAlloc(numBytes);
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}


struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

class hkbBlenderGeneratorChild;

// src: PC_PDB_2019 0x1418ce890
template <>
void hkArrayBase<hkbBlenderGeneratorChild*>::_setSize(hkMemoryAllocator& alloc, int n, hkbBlenderGeneratorChild* const& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(hkbBlenderGeneratorChild*)));
    }
    hkArrayUtil::destruct<hkbBlenderGeneratorChild*>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<hkbBlenderGeneratorChild*>(m_data + m_size, n - m_size, fill);
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkbBlenderGeneratorChild_setSize

// @f4 0x1418ce920  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkbBlenderGenerator_ChildInternalState_setSize {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[2];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1418ce920
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkbBlenderGenerator_ChildInternalState_setSize

// @f4 0x1418cea00  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkbBlenderGeneratorChild {
// src: PC_PDB_2019 0x140060630 (twin 0x1418cea00)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkbBlenderGeneratorChild

// @f4 0x1418cea60  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkbGenerator_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1418cea60)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkbGenerator_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1418ceac0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkbGeneratorSyncInfo_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x1418ceac0
// hkArray<hkbGeneratorSyncInfo*, hkContainerHeapAllocator>::clearAndDeallocate
// Drops the array's element storage and leaves the array empty and non-owning.

class hkbGeneratorSyncInfo;

// The allocator interface the engine's containers release storage through.
class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);
};

// The heap allocator the container templates use.
struct hkContainerHeapAllocator
{
	class Allocator : public hkMemoryAllocator
	{
	public:
		virtual void* blockAlloc(int numBytes);
		virtual void blockFree(void* p, int numBytes);
		virtual void* bufAlloc(int& reqNumBytesInOut);
		virtual void bufFree(void* p, int numBytes);
	};
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

template <typename T, typename Allocator>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

template <typename T, typename Allocator>
void hkArray<T, Allocator>::clearAndDeallocate()
{
	int capacityAndFlags = m_capacityAndFlags;
	m_size = 0;
	if (capacityAndFlags >= 0)
	{
		hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
		allocator.bufFree(m_data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = (int)0x80000000;
}

template void hkArray<hkbGeneratorSyncInfo*, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_hkbGeneratorSyncInfo_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1418ceb20  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkbBlenderGenerator {
// src: PC_PDB_2019 0x1418ceb20
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};


extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

namespace hkbBlenderGenerator
{
	class ChildInternalState;
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1418ceb20
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1418ceb20
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hkbBlenderGenerator::ChildInternalState, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_hkbBlenderGenerator

// @f4 0x1418cebf0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkbBlenderGeneratorChild_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkbBlenderGeneratorChild_hkContainerHeapAllocator_pushBack

// @f4 0x1418cec50  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkbGenerator_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkbGenerator_hkContainerHeapAllocator_pushBack

// @f4 0x1418cecb0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkbGeneratorSyncInfo_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkbGeneratorSyncInfo_hkContainerHeapAllocator_pushBack

// @f4 0x1418ced10  Havok/common/base/container/array/hkarray.h:347
namespace ns_hkArray_hkbBlenderGeneratorChild_hkContainerHeapAllocator_reserveExactly {
// The static member hkContainerHeapAllocator::s_alloc, declared as a placeholder global because the checker binds only placeholders.

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Types/hkBaseTypes.h,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1418ced10 (struct hkResult hkArray<class hkbBlenderGeneratorChild *,struct hkContainerHeapAllocator>::reserveExactly(int)); 0x1414d7140 (hkArrayUtil::_reserve)

class hkbBlenderGeneratorChild;

class hkMemoryAllocator;


struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    hkResult _reserveExactly(hkMemoryAllocator& alloc, int n);

    uint8_t unknown000[0xc];
    int m_capacityAndFlags;
};

template <typename T>
hkResult hkArrayBase<T>::_reserveExactly(hkMemoryAllocator& alloc, int n)
{
    if (getCapacity() < n)
    {
        return hkArrayUtil::_reserve(alloc, this, n, sizeof(T));
    }

    return HK_SUCCESS;
}

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    hkResult reserveExactly(int size);
};

template <typename T, typename Allocator>
hkResult hkArray<T, Allocator>::reserveExactly(int size)
{
    return hkArrayBase<T>::_reserveExactly(AllocatorType().get(this), size);
}

template hkResult hkArray<hkbBlenderGeneratorChild*, hkContainerHeapAllocator>::reserveExactly(int size);
}   // namespace ns_hkArray_hkbBlenderGeneratorChild_hkContainerHeapAllocator_reserveExactly

// @f4 0x1418ced60  Havok/common/base/container/array/hkarray.h:347
namespace ns_hkArray_reserveExactly_hkbBlenderGenerator {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



struct hkResult
{
    hkResult(hkResultEnum result) : m_enum(result) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};


template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    hkResult reserveExactly(int size);
};

class hkbBlenderGenerator { public: struct ChildInternalState; };

// src: PC_PDB_2019 0x1418ced60
template <>
hkResult hkArray<hkbBlenderGenerator::ChildInternalState, hkContainerHeapAllocator>::reserveExactly(int size)
{
    const int capacityMask = 0x3fffffff;
    const int elementSize = 2;
    if ((m_capacityAndFlags & capacityMask) < size)
        return hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, size, elementSize);
    return HK_SUCCESS;
}
}   // namespace ns_hkArray_reserveExactly_hkbBlenderGenerator

// @f4 0x1418cedb0  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hkbBoneWeightArray_setAndDontIncrementRefCount {

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x1418cedb0
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkbBoneWeightArray_setAndDontIncrementRefCount

// @f4 0x1418cee20  Havok/common/base/container/array/hkarray.h:349
namespace ns_hkArray_hkbBlenderGeneratorChild_hkContainerHeapAllocator_setSize {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, filling new ones with a copy of fill.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbBlenderGeneratorChild;

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1418cee20
    void setSize(int size, const T& fill)
    {
        this->_setSize(Allocator::get(this), size, fill);
    }
};

template void hkArray<hkbBlenderGeneratorChild*, hkContainerHeapAllocator>::setSize(int n, hkbBlenderGeneratorChild* const& fill);
}   // namespace ns_hkArray_hkbBlenderGeneratorChild_hkContainerHeapAllocator_setSize

// @f4 0x1418ceec0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_setSize_hkbBlenderGenerator {
class hkMemoryAllocator;


struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int numElem, int sizeElem);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get(const void*) {
        return hkContainerHeapAllocator_s_alloc;
    }
};

class hkbBlenderGenerator {
public:
    struct ChildInternalState {
        unsigned short data;
    };
};


template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int size);
};

// src: PC_PDB_2019 0x1418ceec0
template <typename T, typename Allocator>
void hkArray<T, Allocator>::setSize(int size) {
    int cap = this->m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int req = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(Allocator::get(this), this, req, static_cast<int>(sizeof(T)));
    }
    this->m_size = size;
}

template void hkArray<hkbBlenderGenerator::ChildInternalState, hkContainerHeapAllocator>::setSize(int size);
}   // namespace ns_hkArray_setSize_hkbBlenderGenerator
