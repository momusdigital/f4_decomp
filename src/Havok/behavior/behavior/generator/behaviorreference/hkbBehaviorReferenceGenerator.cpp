// Functions of Havok/behavior/behavior/generator/behaviorreference/hkbBehaviorReferenceGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/hkPseudoRandomGenerator.h"
#include "shared/hkbEvent.h"
#include "shared/hkbEventBase.h"
#include "hkbGeneratorOutput.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "shared/hkbVariableBindingSet.h"
#include "shared/hkbVariableBounds.h"
#include "shared/hkbVariableValue.h"
#include "fields/hkbBehaviorReferenceGenerator.h"
#include "types/hkClass.h"
#include "types/hkJob.h"
#include "types/hkbBehaviorGraphData.h"
#include "hkbContext.h"
#include "enums/hkbNodeType.h"

// @f4 0x1418a99e0  Havok/behavior/behavior/generator/behaviorreference/hkbBehaviorReferenceGenerator.cpp:20
namespace ns_hkbBehaviorReferenceGenerator_ctor {
struct hkbBehaviorReferenceGenerator;

struct hkbBehaviorReferenceGenerator
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x27];
    void* m78; // +0x78
    uint8_t pad80[0x8];
    unsigned char m88; // +0x88
};

extern unsigned char hkbGenerator_vftable[];
extern unsigned char hkbBehaviorReferenceGenerator_vftable[];
void hkStringPtr_ctor(void*);
void hkbGeneratorPartitionInfo_ctor(void*);
void hkbNode_ctor_hkbNodeType(void*, int);

void* hkbBehaviorReferenceGenerator_ctor(hkbBehaviorReferenceGenerator* apArg1)
{
    hkbNode_ctor_hkbNodeType(apArg1, HKB_NODE_TYPE_BEHAVIOR_REFERENCE_GENERATOR);
    apArg1->m0 = hkbGenerator_vftable;
    hkbGeneratorPartitionInfo_ctor(&apArg1->m50);
    apArg1->m0 = hkbBehaviorReferenceGenerator_vftable;
    apArg1->m78 = 0;
    hkStringPtr_ctor(&apArg1->m88);
    return apArg1;
}
}   // namespace ns_hkbBehaviorReferenceGenerator_ctor

// @f4 0x1418a9a40  Havok/behavior/behavior/generator/behaviorreference/hkbBehaviorReferenceGenerator.cpp:27
namespace ns_hkbBehaviorReferenceGenerator_ctor_2 {


class hkbNode_ctor_
{
public:
    hkbNode_ctor_(const hkbNode_ctor_& other) throw();
    virtual void Update();

    uint8_t pad08[0x30 - 0x08];
    void* m_variableBindingSet;     // 0x30
    uint8_t pad38[0x50 - 0x38];
};

class hkbGeneratorPartitionInfo_ctor_
{
public:
    hkbGeneratorPartitionInfo_ctor_() throw();
    unsigned char info[0x28];
    void* m_partition78;    // 0x78
    unsigned char tail[0x8];
};

// src: RTTI.
class hkbGenerator : public hkbNode_ctor_
{
public:
    hkbGenerator(const hkbGenerator& other) throw() : hkbNode_ctor_(other) { m_partitionInfo.m_partition78 = 0; }
    virtual void Update();
public:
    hkbGeneratorPartitionInfo_ctor_ m_partitionInfo;    // 0x50
};

// src: RTTI.
class hkbBehaviorReferenceGenerator : public hkbGenerator
{
public:
    hkbBehaviorReferenceGenerator(const hkbBehaviorReferenceGenerator& that) throw();
    virtual void Update();

    hkStringPtr m_behaviorName;                 // 0x88
    hkReferencedObject* m_behavior;   // 0x90
};

// src: PC_PDB_2019 0x1418a9a40
hkbBehaviorReferenceGenerator::hkbBehaviorReferenceGenerator(const hkbBehaviorReferenceGenerator& that) throw()
    : hkbGenerator(that), m_behaviorName(that.m_behaviorName)
{
    m_behavior = that.m_behavior;
    if (m_behavior && !m_variableBindingSet)
        m_behavior->addReference();
}
}   // namespace ns_hkbBehaviorReferenceGenerator_ctor_2

// @f4 0x1418a9af0  Havok/behavior/behavior/generator/behaviorreference/hkbBehaviorReferenceGenerator.cpp:38
namespace ns_hkbBehaviorReferenceGenerator_dtor {
struct hkbBehaviorReferenceGenerator;

struct hkbBehaviorReferenceGenerator
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    uint8_t pad38[0x50];
    unsigned char m88; // +0x88
    uint8_t pad89[0x7];
    void* m90; // +0x90
};

extern unsigned char hkbBehaviorReferenceGenerator_vftable[];
void hkStringPtr_dtor(void*);
void hkbGenerator_dtor(void*);

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkbBehaviorReferenceGenerator_dtor(hkbBehaviorReferenceGenerator* apArg1)
{
    apArg1->m0 = hkbBehaviorReferenceGenerator_vftable;
    if (apArg1->m90 != 0 && apArg1->m30 == 0)
    {
        HkRemoveReference(apArg1->m90);
    }
    hkStringPtr_dtor(&apArg1->m88);
    hkbGenerator_dtor(apArg1);
}
}   // namespace ns_hkbBehaviorReferenceGenerator_dtor

// @f4 0x1418a9b70  Havok/behavior/behavior/generator/behaviorreference/hkbBehaviorReferenceGenerator.cpp:58
namespace ns_hkbBehaviorReferenceGenerator_getChildren {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?getChildren@hkbBehaviorReferenceGenerator@@UEAAXHAEAUChildrenInfo@hkbNode@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Behavior/hkbBehavior.h -Gd -TP
// source: Havok/Behavior/Behavior/Generator/BehaviorReference/hkbBehaviorReferenceGenerator.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
class hkbBehaviorGraph;
class hkbBehaviorGraphStringData;
class hkbBehaviorJob;
class hkbBehaviorReferenceGenerator;
class hkbBindable;
class hkbCustomIdSelector;
class hkbEventInfo;
class hkbEventPayload;
class hkbGenerateNodesJob;
struct hkbGenerateNodesJobNodeSetup;
class hkbGenerator;
class hkbGeneratorSyncInfo;
class hkbNode;
struct hkbNodeChildInfo;
struct hkbNodeInfo;
struct hkbNodePartitionInfo;
class hkbStateListener;
class hkbStateMachine;
class hkbSymbolIdMap;
class hkbVariableInfo;
class hkbVariableValueSet;
enum hkJobSpuType {};
enum hkJobType {};
enum hkbNodeType {};
class hkbBindable : public hkReferencedObject
{
public:
	hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
	hkArray<hkbBindable *,hkContainerHeapAllocator> m_cachedBindables;
	hkBool m_areBindablesCached;
	hkBool m_hasEnableChanged;
};
class hkbNode : public hkbBindable
{
public:
	struct ChildrenInfo;
	enum CloneState {};
	struct ChildrenInfo
	{
		hkArray<hkbNodeChildInfo,hkContainerHeapAllocator>& m_childInfos;
	};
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
class hkbBehaviorReferenceGenerator : public hkbGenerator
{
public:
	hkStringPtr m_behaviorName;
	virtual void getChildren(int flags, hkbNode::ChildrenInfo & childrenInfo);
	hkbBehaviorGraph* m_behavior;
};
class hkbBehaviorGraph : public hkbGenerator
{
public:
	class GenerateWorkingData;
	class GlobalTransitionData;
	struct StateMachineInfo;
	enum VariableMode {};
	hkEnum<hkbBehaviorGraph::VariableMode,signed char> m_variableMode;
	hkArray<unsigned short,hkContainerHeapAllocator> m_uniqueIdPool;
	hkPointerMap<unsigned short,hkbStateMachine *,hkContainerHeapAllocator>* m_idToStateMachineTemplateMap;
	hkArray<int,hkContainerHeapAllocator> m_mirroredExternalIdMap;
	hkRefPtr<hkbGenerator> m_rootGenerator;
	hkRefPtr<hkbBehaviorGraphData> m_data;
	hkPseudoRandomGenerator* m_pseudoRandomGenerator;
	hkRefPtr<hkbBehaviorGraph> m_template;
	hkbGenerator* m_rootGeneratorClone;
	hkArray<hkbNodeInfo *,hkContainerHeapAllocator>* m_activeNodes;
	hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> m_globalTransitionData;
	hkRefPtr<hkbSymbolIdMap> m_eventIdMap;
	hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;
	hkRefPtr<hkbSymbolIdMap> m_variableIdMap;
	hkbVariableValueSet* m_variableValueSet;
	hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;
	hkPointerMap<hkbNode *,hkbNode *,hkContainerHeapAllocator>* m_nodeTemplateToCloneMap;
	hkPointerMap<hkbStateListener *,hkbStateListener *,hkContainerHeapAllocator>* m_stateListenerTemplateToCloneMap;
	hkArray<hkbNode *,hkContainerHeapAllocator> m_recentlyCreatedClones;
	hkbNodePartitionInfo* m_nodePartitionInfo;
	int m_numIntermediateOutputs;
	hkArray<short,hkContainerHeapAllocator> m_intermediateOutputSizes;
	hkArray<hkbGenerateNodesJob *,hkContainerHeapAllocator> m_jobs;
	hkArray<void *,hkContainerHeapAllocator> m_allPartitionMemory;
	hkArray<int,hkContainerHeapAllocator> m_internalToRootVariableIdMap;
	hkArray<int,hkContainerHeapAllocator> m_internalToCharacterCharacterPropertyIdMap;
	hkArray<int,hkContainerHeapAllocator> m_internalToRootAttributeIdMap;
	unsigned short m_nextUniqueId;
	hkBool m_isActive;
	hkBool m_isLinked;
	hkBool m_updateActiveNodes;
	hkBool m_updateActiveNodesForEnable;
	hkBool m_checkNodeValidity;
	hkBool m_stateOrTransitionChanged;
};
struct hkbNodeChildInfo
{
	hkbNodeChildInfo() throw() : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false), m_syncToParent(false), m_stopped(false) {}
	hkbNode* m_node;
	hkbNode* m_nodeClone;
	hkBool m_ignoreEvents;
	hkBool m_reset;
	hkBool m_syncToParent;
	hkBool m_stopped;
};
void hkbBehaviorReferenceGenerator::getChildren(int flags, hkbNode::ChildrenInfo& childrenInfo)
{
    if (m_behavior && 0 == (8 & flags))
    {
        childrenInfo.m_childInfos.setSize(1);
        childrenInfo.m_childInfos[0].m_node = m_behavior;
        if (1 & flags)
        {
            childrenInfo.m_childInfos[0].m_syncToParent = true;
        }
    }
}
}   // namespace ns_hkbBehaviorReferenceGenerator_getChildren

// @f4 0x1418a9c70  Havok/behavior/behavior/generator/behaviorreference/hkbBehaviorReferenceGenerator.cpp:76
extern void hkStringPtr_operator_assign_char(uint64_t, uint64_t);

uint8_t hkbBehaviorReferenceGenerator_isValid(int64_t self,uint64_t character,uint64_t errorString)
{
  if (*(int64_t *)&((fields::hkbBehaviorReferenceGenerator *)self)->m_behavior == 0) {
    hkStringPtr_operator_assign_char((uint64_t)(errorString), (uint64_t)("You must provide a behavior."));
    return 0;
  }
  return 1;
}

// @f4 0x1418a9cb0  Havok/behavior/behavior/generator/behaviorreference/hkbBehaviorReferenceGenerator.cpp:87
namespace ns_hkbBehaviorReferenceGenerator_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbBehaviorReferenceGenerator_ctor_2(uint64_t, uint64_t);

void hkbBehaviorReferenceGenerator_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x98));
  if (value1 == 0) {
    return;
  }
  hkbBehaviorReferenceGenerator_ctor_2((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbBehaviorReferenceGenerator_cloneNode

// @f4 0x1418a9d00  Havok/behavior/behavior/generator/behaviorreference/hkbBehaviorReferenceGenerator.cpp:95
namespace ns_hkbBehaviorReferenceGenerator_generate {

class hkbGeneratorOutputUtils {
public:
    static void copyGeneratorOutput(const hkbGeneratorOutput& input, hkbGeneratorOutput& output);
};

class hkbBehaviorReferenceGenerator {
public:
    virtual void generate(
        const hkbContext& context,
        const hkbGeneratorOutput** activeChildrenOutput,
        hkbGeneratorOutput& output,
        float timeOffset) const;
};

// src: PC_PDB_2019 0x1418a9d00
void hkbBehaviorReferenceGenerator::generate(
    const hkbContext&,
    const hkbGeneratorOutput** activeChildrenOutput,
    hkbGeneratorOutput& output,
    float) const {
    if (&output != activeChildrenOutput[0]) {
        hkbGeneratorOutputUtils::copyGeneratorOutput(*activeChildrenOutput[0], output);
    }
}
}   // namespace ns_hkbBehaviorReferenceGenerator_generate

// @f4 0x1418a9d20  Havok/behavior/behavior/generator/behaviorreference/hkbBehaviorReferenceGenerator.cpp:106
struct Obj
{
    bool hkbBehaviorReferenceGenerator_canRecycleOutput();
};

bool Obj::hkbBehaviorReferenceGenerator_canRecycleOutput()
{
    return true;
}

// @f4 0x1418a9d30  Havok/behavior/behavior/generator/behaviorreference/hkbBehaviorReferenceGenerator.cpp:111
namespace ns_hkbBehaviorReferenceGenerator_updateSync {
struct hkbContext;
struct hkbCharacter;
struct hkbBehaviorReferenceGenerator;
struct Object4;
struct Object5;
struct hkMemoryAllocator;
struct hkbGeneratorSyncInfo;

class hkbBehaviorGraph;
struct hkbContext
{
    hkbCharacter* m_character; // +0x0
    hkbBehaviorGraph* m_rootBehavior; // +0x8
};

struct hkbCharacter
{
    uint8_t pad0[0x80];
    hkbBehaviorGraph* m_behaviorGraph; // +0x80
};

struct hkbBehaviorReferenceGenerator
{
    uint8_t pad0[0x78];
    hkbGeneratorSyncInfo* m78; // +0x78
    uint8_t pad80[0x10];
    void* m90; // +0x90
};

struct Object4
{
    uint8_t pad0[0x78];
    void* m78; // +0x78
};

struct Object5
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void* blockAlloc(int);
};

struct hkbGeneratorSyncInfo
{
    uint8_t pad0[0x8e];
    unsigned char m_isMirrored; // +0x8e
};

extern int hkMemoryRouter_s_memoryRouter;
void hkString_memCpy(void*, void*, int);
Object4* hkbBehaviorGraph_getNodeClone(void*, void*);
void* hkbGeneratorSyncInfo_ctor(void*);
extern "C" __declspec(dllimport) Object5* __stdcall TlsGetValue(int);

void hkbBehaviorReferenceGenerator_updateSync(hkbBehaviorReferenceGenerator* apArg1, const hkbContext& context)
{
    void* value = context.m_rootBehavior;
    if (context.m_rootBehavior == 0)
    {
        value = context.m_character->m_behaviorGraph;
    }
    Object4* result = (Object4*)(hkbBehaviorGraph_getNodeClone(value, apArg1->m90));
    void* value8 = result->m78;
    if (apArg1->m78 == 0)
    {
        void* value3 = result->m78;
        Object5* result2 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* result3 = result2->m58->blockAlloc(0xa8);
        void* value7 = result3;
        if (result3 != 0)
        {
            void* result4 = hkbGeneratorSyncInfo_ctor(result3);
            value7 = result4;
        }
        apArg1->m78 = (hkbGeneratorSyncInfo*)value7;
        value8 = value3;
    }
    hkbGeneratorSyncInfo* value9 = apArg1->m78;
    hkString_memCpy(apArg1->m78, value8, 0xa8);
    value9->m_isMirrored = 0;
}
}   // namespace ns_hkbBehaviorReferenceGenerator_updateSync

// @f4 0x1418a9dc0  Havok/behavior/behavior/generator/behaviorreference/hkbBehaviorReferenceGenerator.cpp:119
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


class hkbBehaviorGraph
{
public:
    uint8_t unknown000[8];
    uint32_t referenceCount;
};

class hkbBehaviorReferenceGenerator
{
public:
    void setBehavior(hkbBehaviorGraph* behavior);

    uint8_t unknown000[0x30];
    uint64_t m_userData;
    uint8_t unknown038[0x58];
    hkbBehaviorGraph* behaviorReference;
};

void hkbBehaviorReferenceGenerator::setBehavior(hkbBehaviorGraph* behavior)
{
    behaviorReference = behavior;
    if (behavior != 0 && m_userData == 0 && ((behavior->referenceCount >> 16) & 0xFFFF) != 0)
    {
        uint32_t current;
        uint32_t updated;
        do
        {
            current = behavior->referenceCount;
            updated = (current + 1) ^ current;
            updated = (updated & 0xffff) ^ current;
        } while (_InterlockedCompareExchange((long*)&behavior->referenceCount, (long)updated, (long)current) != (long)current);
    }
}

// @f4 0x1418a9e60  Havok/behavior/behavior/generator/behaviorreference/hkbBehaviorReferenceGenerator.h:32
namespace ns_hkbBehaviorReferenceGenerator_operator_new {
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

void hkbBehaviorReferenceGenerator_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbBehaviorReferenceGenerator_operator_new

// @f4 0x1418a9e90  Havok/behavior/behavior/generator/behaviorreference/hkbBehaviorReferenceGenerator.h:32
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbBehaviorReferenceGenerator_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1418a9ee0
namespace ns_hkbBehaviorReferenceGenerator_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbBehaviorReferenceGenerator_dtor(void* self);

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
    hkbBehaviorReferenceGenerator_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x98 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbBehaviorReferenceGenerator_scalar_deleting_dtor
