// Functions of Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <new>
#include <cstdint>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HeapAlloc.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/TlsAlloc.h"
#include "shared/ValueBuffer.h"
#include "shared/hkArr.h"
#include "shared/hkObj.h"
#include "havok_base.h"
#include "fields/hkbBehaviorGraph.h"
#include "shared/ChildInfo.h"
#include "hkbGeneratorOutput.h"
#include "types/hkBool.h"
#include "types/hkbNodeChildInfo.h"
#include "types/hkbStateListener.h"

// @f4 0x14173a860  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:220
namespace ns_hkbBehaviorGraph_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
extern unsigned hkMemoryRouter_s_memoryRouter;
extern void* hkbBehaviorGraph_vftable[];extern void* hkBaseObject_vftable[];
struct Heap;struct HeapVtable{void* v0;void* v1;void* getClassType;void* v3;void (*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void Free(void* p,int n){vtable->Free(this,p,n);}};extern Heap hkContainerHeapAllocator_s_alloc;
struct Array{void* data;int count,capacity;void Clear(int stride){count=0;if(capacity>=0)hkContainerHeapAllocator_s_alloc.Free(data,(capacity&0x3fffffff)*stride);data=0;capacity=0x80000000u;}};
struct hkbNode {virtual void Delete(unsigned);virtual void v1();virtual void getClassType();virtual void Release();union{long refs;struct{unsigned short count,flags;};};void Drop(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old-1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);if((unsigned short)next==0)Release();}}};
inline void Reset(hkbNode*& p){if(p)p->Drop();p=0;}
struct hkMemoryAllocator {virtual void v0();virtual void blockAlloc();virtual void Free(void*,unsigned);};struct TLS {void* fields[11];hkMemoryAllocator* pool;};
inline void PoolFree(void* p,unsigned bytes){((TLS*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->pool->Free(p,bytes);}
extern Heap hkContainerTempAllocator_s_alloc;
struct TypedRef:hkbNode {char fields10[0x32];unsigned char kind;};
struct hkbNodeInfo{void* unknown;TypedRef* target;};struct Entries{hkbNodeInfo** data;int count,capacity;};
struct MapPair{long long key;hkbNode* value;};
struct Map{MapPair* data;int count,last;int Next(int i){for(;i<=last;++i){if(data[i].key!=-1)break;}return i;}void hkMapBase_clearAndDeallocate_uint64(Heap*);void hkMapBase_dtor_uint64();void Destroy(){hkMapBase_clearAndDeallocate_uint64(&hkContainerHeapAllocator_s_alloc);hkMapBase_dtor_uint64();PoolFree(this,16);}};
struct hkbBehaviorGraph;
struct LocalPair{hkbNode* object;void* value;};
struct LocalArray{LocalPair* data;int count,capacity;LocalArray():data(0),count(0),capacity(0x80000000u){}void Clear(){count=0;if(capacity>=0)hkContainerTempAllocator_s_alloc.Free(data,(capacity&0x3fffffff)*16);}};
struct hkbGenerator{void hkbUtils_collectNodesLeafFirst(hkbBehaviorGraph*,unsigned,LocalArray*);};
void hkDeepCopier_freeDeepCopy(void*,hkbGenerator*);
class hkPseudoRandomGenerator;
struct hkbBehaviorGraph{
void** vtable;
char pad8[136];
Array a90;
Map* pa0;
Array aa8;
hkPseudoRandomGenerator* m_pseudoRandomGenerator;
hkbNode* pc0;
hkbNode* pc8;
hkbNode* pd0;
hkbGenerator* pd8;
Entries* pe0;
hkbNode* pe8;
hkbNode* pf0;
hkbNode* pf8;
hkbNode* p100;
hkbNode* p108;
hkbNode* p110;
Map* p118;
Map* p120;
Array a128;
char pad138[16];
Array a148;
Array a158;
Array a168;
Array a178;
Array a188;
Array a198;
void hkbBehaviorGraph_setEventIdMap(void*);
void hkbBehaviorGraph_setAttributeIdMap(void*);
void hkbBehaviorGraph_setVariableIdMap(void*);
void hkbBehaviorGraph_setCharacterPropertyIdMap(void*);
void hkbBehaviorGraph_setData(void*);
void hkbBehaviorGraph_setGlobalTransitionData(void*);
void hkbBehaviorGraph_deleteOnDeactivate();void hkbBehaviorGraph_clearAllJobs();void hkbGenerator_dtor();void hkbBehaviorGraph_dtor();};
void hkbBehaviorGraph::hkbBehaviorGraph_dtor(){
 vtable=hkbBehaviorGraph_vftable;
 if(pe0&&!p118){__int64 n=pe0->count;for(__int64 i=0;i<n;++i){TypedRef* p=pe0->data[i]->target;if(p->kind==2)p->Drop();}}
 if(pc0){Reset(pc0);if(pd8){LocalArray nodeInfo;pd8->hkbUtils_collectNodesLeafFirst(this,8,&nodeInfo);for(__int64 i=0,n=nodeInfo.count;i<n;++i)nodeInfo.data[i].object->Delete(0);nodeInfo.Clear();void* result;hkDeepCopier_freeDeepCopy(&result,pd8);}}
 if(m_pseudoRandomGenerator)PoolFree(m_pseudoRandomGenerator,8);
 hkbBehaviorGraph_setEventIdMap(0);hkbBehaviorGraph_setAttributeIdMap(0);hkbBehaviorGraph_setVariableIdMap(0);hkbBehaviorGraph_setCharacterPropertyIdMap(0);hkbBehaviorGraph_setData(0);hkbBehaviorGraph_setGlobalTransitionData(0);hkbBehaviorGraph_deleteOnDeactivate();
 if(p110)p110->Drop();
 if(!p118&&pa0)pa0->Destroy();pa0=0;
 if(p118)p118->Destroy();
 if(p120){for(__int64 i=p120->Next(0);(int)i<=p120->last;i=p120->Next((int)i+1))p120->data[(int)i].value->Drop();if(p120)p120->Destroy();}
 hkbBehaviorGraph_clearAllJobs();
 a198.Clear(4);a188.Clear(4);a178.Clear(4);a168.Clear(8);a158.Clear(8);a148.Clear(2);a128.Clear(8);
 Reset(p108);Reset(p100);Reset(pf8);Reset(pf0);Reset(pe8);Reset(pd0);Reset(pc8);Reset(pc0);
 aa8.Clear(4);a90.Clear(2);hkbGenerator_dtor();
}
}   // namespace ns_hkbBehaviorGraph_dtor

// @f4 0x14173e6f0  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:3376
extern void hkbBehaviorGraph_requestUpdateActiveNodesInternal(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkbSyncVariableSetup_setRootBehavior(uint64_t, uint64_t);
extern void hkbSyncVariableSetup_setCurrentBehavior(uint64_t, uint64_t);
extern void hkbSyncVariableSetup_setCharacterSetup(uint64_t, uint64_t);

void hkbBehaviorGraph_requestUpdateActiveNodes(int64_t self,int64_t *context,uint64_t nodeClone,char ifThisIsTrue)
{
  int64_t value1;
  int64_t value2;
  uint8_t buffer58 [80];

  if (ifThisIsTrue != '\0') {
    value1 = context[7];
    if (value1 == 0) {
      hkbSyncVariableSetup_setCharacterSetup((uint64_t)(buffer58), (uint64_t)(*(uint64_t *)(*context + 0x78)));
      value2 = context[1];
      if (value2 == 0) {
        value2 = *(int64_t *)(*context + 0x80);
      }
      hkbSyncVariableSetup_setRootBehavior((uint64_t)(buffer58), (uint64_t)(value2));
      hkbSyncVariableSetup_setCurrentBehavior((uint64_t)(buffer58), (uint64_t)(context[2]));
      context[7] = (int64_t)buffer58;
    }
    hkbBehaviorGraph_requestUpdateActiveNodesInternal((uint64_t)(self), (uint64_t)(context), (uint64_t)(nodeClone), (uint64_t)(0));
    *(uint8_t *)&((fields::hkbBehaviorGraph *)self)->m_updateActiveNodes_m_bool = 1;
    context[7] = value1;
  }
  return;
}

// @f4 0x14173e7a0  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:3293
namespace ns_hkbBehaviorGraph_computeCheckSumOfActiveNodeIds {
// src: reasoned 0x14173e7a0
struct NodeInfo_x { char pad[0x40]; unsigned short id; };
struct hkbNodeInfo { char pad[8]; NodeInfo_x* info; };
struct ActiveNodes_x { hkbNodeInfo** data; int size; };
class hkbBehaviorGraph {
public:
    int computeCheckSumOfActiveNodeIds() const;
    char pad[0xe0];
    ActiveNodes_x* m_activeNodes;
};
int hkbBehaviorGraph::computeCheckSumOfActiveNodeIds() const
{
    int sum = 0;
    ActiveNodes_x* a = m_activeNodes;
    if (a) {
        for (int i = 0; i < a->size; ++i)
            sum += a->data[i]->info->id;
    }
    return sum;
}
}   // namespace ns_hkbBehaviorGraph_computeCheckSumOfActiveNodeIds

// @f4 0x14173ffc0  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:510
namespace ns_hkbBehaviorGraph_clearAllJobs {
// src: PC_PDB_2019 0x14173ffc0
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" unsigned long hkMemoryRouter_s_memoryRouter;

extern "C" void hkMemoryRouter_easyFree(void* pool, void* p);

struct ThreadMem {
    unsigned char m_f00[0x50];
    void* m_pool;
};

class hkbGenerateNodesJobNodeSetup;
struct hkbGenerateNodesJob {
    unsigned char m_f00[0x20];
    void* m_characterInfo;
    hkbGenerateNodesJobNodeSetup* m_nodeSetups;
    unsigned char m_f30[8];
    void* m_variableAndAttributeSetups;
    unsigned char m_f40[8];
    void* m_intermediateOutputSizesSpu;
    unsigned char m_f50[8];
    void* m_childrenIndices;
};

class hkbNodePartitionInfo;
class hkbBehaviorGraph {
public:
    unsigned char m_f00[0x138];
    hkbNodePartitionInfo* m_nodePartitionInfo;
    int m_numIntermediateOutputs;
    unsigned char m_f144[0xc];
    int m_intermediateOutputSizes_m_size;
    unsigned char m_f154[4];
    hkbGenerateNodesJob** m_jobs_data;
    int m_jobs_size;
    int m_jobs_cap;
    void** m_other_data;
    int m_other_size;
    int m_other_cap;

    void clearAllJobs();
};

void hkbBehaviorGraph::clearAllJobs() {
    ThreadMem* tm = (ThreadMem*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    for (int i = 0; i < m_other_size; ++i) {
        hkMemoryRouter_easyFree(tm->m_pool, m_other_data[i]);
    }
    m_other_size = 0;
    hkMemoryRouter_easyFree(tm->m_pool, m_nodePartitionInfo);
    m_nodePartitionInfo = 0;
    m_intermediateOutputSizes_m_size = 0;
    m_numIntermediateOutputs = 0;
    for (int i = 0; i < m_jobs_size; ++i) {
        hkMemoryRouter_easyFree(tm->m_pool, m_jobs_data[i]->m_characterInfo);
        hkMemoryRouter_easyFree(tm->m_pool, m_jobs_data[i]->m_variableAndAttributeSetups);
        hkMemoryRouter_easyFree(tm->m_pool, m_jobs_data[i]->m_intermediateOutputSizesSpu);
        hkMemoryRouter_easyFree(tm->m_pool, m_jobs_data[i]->m_nodeSetups);
        hkMemoryRouter_easyFree(tm->m_pool, m_jobs_data[i]->m_childrenIndices);
        hkMemoryRouter_easyFree(tm->m_pool, m_jobs_data[i]);
        m_jobs_data[i] = 0;
    }
    m_jobs_size = 0;
}
}   // namespace ns_hkbBehaviorGraph_clearAllJobs

// @f4 0x1417404a0  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:1395
namespace ns_hkbBehaviorGraph_processGlobalTransitions {
typedef unsigned __int64 hkUlong;

template <class T, class Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator;

template <class KEY>
struct hkMapOperations;

// src: Havok (hkMapBase<KEY, VAL, OPS>)
template <class KEY, class VAL, class OPS>
class hkMapBase
{
public:
    VAL getWithDefault(KEY key, VAL def) const;

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: Havok (hkMap<KEY, VAL, OPS, Allocator>)
template <class KEY, class VAL, class OPS, class Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
};

// src: Havok (hkPointerMap<K, V, Allocator>: pointer-sized keys and values over hkMap<hkUlong, hkUlong>)
template <class K, class V, class Allocator>
class hkPointerMap
{
public:
    V getWithDefault(K key, V def) const { return (V)m_map.getWithDefault(hkUlong(key), hkUlong(def)); }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    unsigned int m_memSizeAndRefCount;  // 08
};

template <class T>
class hkRefPtr
{
public:
    operator T*() const { return m_pntr; }
    T* operator->() const { return m_pntr; }

    T* m_pntr;
};

class hkbContext;

// src: PC_PDB_2019 (class hkbEventBase / hkbEvent, 24 bytes)
class hkbEventPayload;
class hkbEventBase
{
public:
    int getId() const { return m_id; }

    int m_id;            // 00
    hkbEventPayload* m_payload;     // 08
};

class hkbNode;
class hkbEvent : public hkbEventBase
{
public:
    hkbNode* m_sender;      // 10
};

// src: PC_PDB_2019 (class hkbBehaviorGraph)
class hkbBehaviorGraph
{
public:
    // src: Havok (hkbBehaviorGraph::StateMachineInfo, 48 bytes; only the transition map is used here)
    struct StateMachineInfo
    {
        char unk00[0x18];
        hkPointerMap<int, short, hkContainerHeapAllocator>* m_eventToGlobalTransitionMap;  // 18
        char unk20[0x30 - 0x20];
    };

    // src: Havok (hkbBehaviorGraph::GlobalTransitionData)
    class GlobalTransitionData : public hkReferencedObject
    {
    public:
        hkArray<StateMachineInfo, hkContainerHeapAllocator> m_stateMachineInfos;                // 10
        char unk20[0x40 - 0x20];
        hkPointerMap<int, hkArray<int, hkContainerHeapAllocator>*, hkContainerHeapAllocator> m_eventToStateMachineInfoIndices;  // 40
    };

private:
    bool processGlobalTransition(const hkbContext& context, StateMachineInfo* smi, int toStateIndex);
    void processGlobalTransitions(const hkbContext& context, hkbEvent e);

public:
    char unk00[0xe8];
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;  // e8
};

// src: PC_PDB_2019 0x1417404a0
void hkbBehaviorGraph::processGlobalTransitions(const hkbContext& context, hkbEvent e)
{
    if (m_globalTransitionData) {
        hkArray<int, hkContainerHeapAllocator>* smiIndices =
            m_globalTransitionData->m_eventToStateMachineInfoIndices.getWithDefault(e.getId(), 0);
        if (smiIndices) {
            for (int i = 0; i < smiIndices->getSize(); i++) {
                StateMachineInfo& smi = m_globalTransitionData->m_stateMachineInfos[(*smiIndices)[i]];
                int toStateIndex = smi.m_eventToGlobalTransitionMap->getWithDefault(e.getId(), -1);
                processGlobalTransition(context, &smi, toStateIndex);
            }
        }
    }
}
}   // namespace ns_hkbBehaviorGraph_processGlobalTransitions

// @f4 0x141740570  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:1413
namespace ns_hkbBehaviorGraph_processEventlessGlobalTransitions {
// src: PC_PDB_2019 0x141740570

class hkbContext;

template <typename T>
struct hkArrayStandIn
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getSize() const { return m_size; }
    T& operator[](int index) { return m_data[index]; }
};

class hkbBehaviorGraph
{
public:
    struct StateMachineInfo
    {
        void* m_stateMachine;
        void* m_unused08;
        hkArrayStandIn<short>* m_eventlessTransitions;
        char m_pad18[0x18];
    };

    struct GlobalTransitionData
    {
        void* m_vtable;
        int m_memSizeAndRefCount;
        hkArrayStandIn<StateMachineInfo> m_stateMachineInfos;
        hkArrayStandIn<int> m_eventlessStateMachineIndices;
    };

    char m_generatorBase[0xe8];
    GlobalTransitionData* m_globalTransitionData;

    void processEventlessGlobalTransitions(const hkbContext& context);

private:
    bool processGlobalTransition(const hkbContext& context, StateMachineInfo* info, int transitionIndex);
};

void hkbBehaviorGraph::processEventlessGlobalTransitions(const hkbContext& context)
{
    GlobalTransitionData* globalData = m_globalTransitionData;
    if (globalData)
    {
        for (int i = 0; i < globalData->m_eventlessStateMachineIndices.getSize(); i++)
        {
            StateMachineInfo* info = &m_globalTransitionData->m_stateMachineInfos[globalData->m_eventlessStateMachineIndices[i]];
            hkArrayStandIn<short>* transitions = info->m_eventlessTransitions;
            for (int j = 0; j < transitions->getSize(); j++)
            {
                if (processGlobalTransition(context, info, (*transitions)[j]))
                {
                    break;
                }
            }
        }
    }
}
}   // namespace ns_hkbBehaviorGraph_processEventlessGlobalTransitions

// @f4 0x141745210  Havok/common/base/container/localarray/hklocalbuffer.h:76
namespace ns_hkLocalBuffer_hkbGeneratorOutput_dtor {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x141745210
extern unsigned int hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
	static void free(void* p, int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
		int iSize16 = (iSize + 0xF) & ~0xF;
		if (iSize <= pAlloc->m_iBlockSize
			&& (char*)p + iSize16 == pAlloc->m_pCur
			&& pAlloc->m_pBlockStart != p)
		{
			pAlloc->m_pCur = (char*)p;
			return;
		}
		pAlloc->slowBlockFree(p, iSize16);
	}

	char m_pad0[0x10];
	int m_iBlockSize;
	char m_pad1[4];
	char* m_pCur;
	char m_pad2[8];
	void* m_pBlockStart;

protected:
	void slowBlockFree(void* p, int numBytes);
};

struct Elem
{
	char m_pad[8];
};

template <typename T>
class hkLocalBuffer
{
public:
	T* m_pData;
	int m_iSize;

	~hkLocalBuffer()
	{
		hkLifoAllocator::free(m_pData, m_iSize * (int)sizeof(T));
	}
};

template class hkLocalBuffer<Elem>;
}   // namespace ns_hkLocalBuffer_hkbGeneratorOutput_dtor

// @f4 0x1417453a0  Havok/common/base/container/pointermap/hkpointermap.h:123
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_dtor_short(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}

// @f4 0x1417453d0  Havok/common/base/container/pointermap/hkpointermap.h:123
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_int_short_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}

// @f4 0x141745400  Havok/common/base/container/pointermap/hkpointermap.h:123
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_dtor_hkbBehaviorGraph(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}

// @f4 0x141745430  Havok/common/base/container/pointermap/hkpointermap.h:123
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_hkbGenerator_int_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}

// @f4 0x141745460  Havok/common/base/container/pointermap/hkpointermap.h:123
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_hkbNode_hkbNode_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}

// @f4 0x141745490  Havok/common/base/container/pointermap/hkpointermap.h:123
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_hkbNode_hkbGeneratorOutput_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}

// @f4 0x1417454c0  Havok/common/base/container/pointermap/hkpointermap.h:123
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_dtor_hkbStateListener(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}

// @f4 0x1417454f0  Havok/common/base/container/pointermap/hkpointermap.h:123
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_void_void_hkContainerHeapAllocator_dtor_hkbBehaviorGraph(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}

// @f4 0x141745520  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbBehaviorGraphData_dtor {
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
}   // namespace ns_hkRefPtr_hkbBehaviorGraphData_dtor

// @f4 0x141745580  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbGenerator_dtor {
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
}   // namespace ns_hkRefPtr_hkbGenerator_dtor

// @f4 0x1417455e0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbNodeInternalStateInfo_dtor {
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
}   // namespace ns_hkRefPtr_hkbNodeInternalStateInfo_dtor

// @f4 0x141745640  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbReferencedGeneratorSyncInfo_dtor {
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
}   // namespace ns_hkRefPtr_hkbReferencedGeneratorSyncInfo_dtor

// @f4 0x1417456a0
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkbBehaviorGraph_GenerateWorkingData_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}

// @f4 0x1417456f0
namespace ns_hkRefVariant_dtor {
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
}   // namespace ns_hkRefVariant_dtor

// @f4 0x141745750
namespace ns_hkbNodeInternalStateInfo_dtor {
struct hkbNodeInternalStateInfo;

class hkbReferencedGeneratorSyncInfo;
class hkReferencedObject;
struct hkbNodeInternalStateInfo
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    hkbReferencedGeneratorSyncInfo* m_syncInfo; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    hkReferencedObject* m_internalState; // +0x20
};

extern unsigned char hkBaseObject_vftable[];
void hkStringPtr_dtor(void*);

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

void* hkbNodeInternalStateInfo_dtor(hkbNodeInternalStateInfo* apArg1)
{
    if (apArg1->m_internalState != 0)
    {
        HkRemoveReference(apArg1->m_internalState);
    }
    apArg1->m_internalState = 0;
    hkStringPtr_dtor(&apArg1->m18);
    if (apArg1->m_syncInfo != 0)
    {
        HkRemoveReference(apArg1->m_syncInfo);
    }
    apArg1->m_syncInfo = 0;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbNodeInternalStateInfo_dtor

// @f4 0x141745950  Havok/common/base/container/array/hkarray.h:74
namespace ns_hkArrayBase_hkbNodeInfo_operator_new {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

void* hkArrayBase_hkbNodeInfo_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkArrayBase_hkbNodeInfo_operator_new

// @f4 0x141745980  Havok/common/base/container/pointermap/hkpointermap.h:85
namespace ns_hkPointerMap_hkbNode_hkbNode_hkContainerHeapAllocator_operator_new {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};



template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};


class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

void* hkPointerMap_hkbNode_hkbNode_hkContainerHeapAllocator_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkPointerMap_hkbNode_hkbNode_hkContainerHeapAllocator_operator_new

// @f4 0x1417459b0  Havok/common/base/container/pointermap/hkpointermap.h:85
namespace ns_hkPointerMap_operator_new_hkbStateListener {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

void* hkPointerMap_operator_new_hkbStateListener()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkPointerMap_operator_new_hkbStateListener

// @f4 0x1417459e0  Havok/common/base/algorithm/pseudorandom/hkPseudoRandomGenerator.h:18
namespace ns_hkPseudoRandomGenerator_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkPseudoRandomGenerator_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(8));
  return;
}
}   // namespace ns_hkPseudoRandomGenerator_operator_new

// @f4 0x141745a10  Havok/animation/animation/playback/control/default/hkaDefaultAnimationControl.h:24
namespace ns_hkaDefaultAnimationControl_operator_new {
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

void hkaDefaultAnimationControl_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkaDefaultAnimationControl_operator_new

// @f4 0x141745a40  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.h:45
namespace ns_hkbBehaviorGraph_operator_new {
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

void hkbBehaviorGraph_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbBehaviorGraph_operator_new

// @f4 0x141745a90  Havok/behavior/behavior/node/hkbNodeInfo.h:53
namespace ns_hkbNodeInfo_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbNodeInfo_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x40));
  return;
}
}   // namespace ns_hkbNodeInfo_operator_new

// @f4 0x141745ac0  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraphInternalState.h:24
namespace ns_hkbNodeInternalStateInfo_operator_new {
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

void hkbNodeInternalStateInfo_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbNodeInternalStateInfo_operator_new

// @f4 0x141745af0  Havok/behavior/behavior/generator/hkbGeneratorSyncInfo.h:175
namespace ns_hkbReferencedGeneratorSyncInfo_operator_new {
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

void hkbReferencedGeneratorSyncInfo_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbReferencedGeneratorSyncInfo_operator_new

// @f4 0x141745b20  Havok/behavior/behavior/variables/hkbVariableValueSet.h:23
namespace ns_hkbVariableValueSet_operator_new_hkbBehaviorGraph {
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

void hkbVariableValueSet_operator_new_hkbBehaviorGraph(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbVariableValueSet_operator_new_hkbBehaviorGraph

// @f4 0x141745b50  Havok/common/base/container/array/hkarray.h:74
namespace ns_hkArrayBase_int_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkArrayBase_int_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkArrayBase_int_operator_delete

// @f4 0x141745b90  Havok/common/base/container/array/hkarray.h:74
namespace ns_hkArrayBase_hkbNodeInfo_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};


template<typename T> class hkThreadLocalData;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;



class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkArrayBase_hkbNodeInfo_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkArrayBase_hkbNodeInfo_operator_delete

// @f4 0x141745bd0  Havok/common/base/container/pointermap/hkpointermap.h:85
namespace ns_hkPointerMap_operator_delete_hkbStateMachine {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkPointerMap_operator_delete_hkbStateMachine(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkPointerMap_operator_delete_hkbStateMachine

// @f4 0x141745c10  Havok/common/base/container/pointermap/hkpointermap.h:85
namespace ns_hkPointerMap_int_short_hkContainerHeapAllocator_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkPointerMap_int_short_hkContainerHeapAllocator_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkPointerMap_int_short_hkContainerHeapAllocator_operator_delete

// @f4 0x141745c50  Havok/common/base/container/pointermap/hkpointermap.h:85
namespace ns_hkPointerMap_hkbNode_hkbNode_hkContainerHeapAllocator_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkPointerMap_hkbNode_hkbNode_hkContainerHeapAllocator_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkPointerMap_hkbNode_hkbNode_hkContainerHeapAllocator_operator_delete

// @f4 0x141745c90  Havok/common/base/container/pointermap/hkpointermap.h:85
namespace ns_hkPointerMap_operator_delete_hkbStateListener {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkPointerMap_operator_delete_hkbStateListener(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkPointerMap_operator_delete_hkbStateListener

// @f4 0x141745cd0  Havok/common/base/algorithm/pseudorandom/hkPseudoRandomGenerator.h:18
namespace ns_hkPseudoRandomGenerator_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkPseudoRandomGenerator_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(8));
  }
  return;
}
}   // namespace ns_hkPseudoRandomGenerator_operator_delete

// @f4 0x141745d10  Havok/common/base/types/hkRefVariant.h:18
namespace ns_hkRefVariant_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkRefVariant_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(8));
  }
  return;
}
}   // namespace ns_hkRefVariant_operator_delete

// @f4 0x141745d50  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.h:45
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbBehaviorGraph_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141745da0  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraphInternalState.h:24
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbNodeInternalStateInfo_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141745df0  Havok/behavior/behavior/variables/hkbVariableValueSet.h:23
namespace ns_hkbVariableValueSet_operator_delete {
// src: PC_PDB_2019 0x141745df0

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkReferencedObject {
public:
    char m_pad[0xa];
    unsigned short m_memSizeAndFlags;
};

class hkMemoryAllocator {
public:
    virtual void Method0();
    virtual void blockAlloc();
    virtual void Free(void* p, unsigned int size);
};

class MemoryRouter {
public:
    char m_pad[0x58];
    hkMemoryAllocator* m_allocator;
};

extern int hkMemoryRouter_s_memoryRouter;

class hkbVariableValueSet {
public:
    static void operator delete(void* p, unsigned __int64 nbytes);
};

void hkbVariableValueSet::operator delete(void* p, unsigned __int64 nbytes) {
    unsigned long long size = nbytes;
    unsigned short stored = static_cast<hkReferencedObject*>(p)->m_memSizeAndFlags;
    if (stored != 0xffff)
        size = stored;
    MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    router->m_allocator->Free(p, static_cast<unsigned int>(size));
}
}   // namespace ns_hkbVariableValueSet_operator_delete

// @f4 0x141745e60  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_operator_assign {
class hkReferencedObject {
public:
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

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141745e60
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_operator_assign

// @f4 0x141745ef0  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkbBehaviorGraphData_operator_assign {
class hkReferencedObject {
public:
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

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141745ef0
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkbBehaviorGraphData_operator_assign

// @f4 0x141745f80  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkbGenerator_operator_assign_hkbBehaviorGraph {
class hkReferencedObject {
public:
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

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141745f80
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkbGenerator_operator_assign_hkbBehaviorGraph

// @f4 0x141746010  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkbSymbolIdMap_operator_assign {
class hkReferencedObject {
public:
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

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141746010
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkbSymbolIdMap_operator_assign

// @f4 0x1417461a0
namespace ns_hkArray_int_hkContainerHeapAllocator_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace ns_hkArray_int_hkContainerHeapAllocator_scalar_deleting_dtor

// @f4 0x141746220
namespace ns_hkArray_hkbNodeInfo_hkContainerHeapAllocator_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(8)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace ns_hkArray_hkbNodeInfo_hkContainerHeapAllocator_scalar_deleting_dtor

// @f4 0x1417462a0
namespace ns_hkPointerMap_scalar_deleting_dtor_hkbStateMachine {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMapBase_dtor_uint64(uint64_t);
extern void hkMapBase_clearAndDeallocate_uint64(uint64_t, uint64_t);

int64_t hkPointerMap_scalar_deleting_dtor_hkbStateMachine(int64_t argument1,uint32_t argument2)
{
  int64_t value1;

  hkMapBase_clearAndDeallocate_uint64((uint64_t)(argument1), (uint64_t)(hkContainerHeapAllocator_s_alloc));
  hkMapBase_dtor_uint64((uint64_t)(argument1));
  if (((argument2 & 1) != 0) && (argument1 != 0)) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace ns_hkPointerMap_scalar_deleting_dtor_hkbStateMachine

// @f4 0x141746300
namespace ns_hkPointerMap_int_short_hkContainerHeapAllocator_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMapBase_dtor_uint64(uint64_t);
extern void hkMapBase_clearAndDeallocate_uint64(uint64_t, uint64_t);

int64_t hkPointerMap_int_short_hkContainerHeapAllocator_scalar_deleting_dtor(int64_t argument1,uint32_t argument2)
{
  int64_t value1;

  hkMapBase_clearAndDeallocate_uint64((uint64_t)(argument1), (uint64_t)(hkContainerHeapAllocator_s_alloc));
  hkMapBase_dtor_uint64((uint64_t)(argument1));
  if (((argument2 & 1) != 0) && (argument1 != 0)) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace ns_hkPointerMap_int_short_hkContainerHeapAllocator_scalar_deleting_dtor

// @f4 0x141746360
namespace ns_hkPointerMap_scalar_deleting_dtor_hkbNode {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMapBase_dtor_uint64(uint64_t);
extern void hkMapBase_clearAndDeallocate_uint64(uint64_t, uint64_t);

int64_t hkPointerMap_scalar_deleting_dtor_hkbNode(int64_t argument1,uint32_t argument2)
{
  int64_t value1;

  hkMapBase_clearAndDeallocate_uint64((uint64_t)(argument1), (uint64_t)(hkContainerHeapAllocator_s_alloc));
  hkMapBase_dtor_uint64((uint64_t)(argument1));
  if (((argument2 & 1) != 0) && (argument1 != 0)) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace ns_hkPointerMap_scalar_deleting_dtor_hkbNode

// @f4 0x1417463c0
namespace ns_hkPointerMap_scalar_deleting_dtor_hkbStateListener {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMapBase_dtor_uint64(uint64_t);
extern void hkMapBase_clearAndDeallocate_uint64(uint64_t, uint64_t);

int64_t hkPointerMap_scalar_deleting_dtor_hkbStateListener(int64_t argument1,uint32_t argument2)
{
  int64_t value1;

  hkMapBase_clearAndDeallocate_uint64((uint64_t)(argument1), (uint64_t)(hkContainerHeapAllocator_s_alloc));
  hkMapBase_dtor_uint64((uint64_t)(argument1));
  if (((argument2 & 1) != 0) && (argument1 != 0)) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace ns_hkPointerMap_scalar_deleting_dtor_hkbStateListener

// @f4 0x141746420
namespace ns_hkRefVariant_scalar_deleting_dtor {
struct hkRefVariant;
struct Object2;
struct hkMemoryAllocator;

class hkReferencedObject;
struct hkRefVariant
{
    hkReferencedObject* m_pntr; // +0x0
};

struct Object2
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree(hkRefVariant*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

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

hkRefVariant* hkRefVariant_scalar_deleting_dtor(hkRefVariant* apArg1, int apArg2)
{
    if (apArg1->m_pntr != 0)
    {
        HkRemoveReference(apArg1->m_pntr);
    }
    apArg1->m_pntr = 0;
    if ((apArg2 & 1) != 0)
    {
        TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->blockFree(apArg1, 8);
    }
    return apArg1;
}
}   // namespace ns_hkRefVariant_scalar_deleting_dtor

// @f4 0x1417464b0
namespace ns_hkbBehaviorGraph_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbBehaviorGraph_dtor(void* self);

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
    hkbBehaviorGraph_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x1b0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbBehaviorGraph_scalar_deleting_dtor

// @f4 0x141746510
namespace ns_hkbNodeInternalStateInfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbNodeInternalStateInfo_dtor(void* self);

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
    hkbNodeInternalStateInfo_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbNodeInternalStateInfo_scalar_deleting_dtor

// @f4 0x141746570
namespace ns_hkbVariableValueSet_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbVariableValueSet_dtor(void* self);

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
    hkbVariableValueSet_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbVariableValueSet_scalar_deleting_dtor

// @f4 0x141746700  Havok/common/base/container/array/hkarray.inl:406
namespace ns_hkArrayBase_hkbNodeChildInfo_append {
// src: PDB 1.10.155

struct hkResult {
    int m_enum;
    hkResult(int e) : m_enum(e) {}
};


struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};


template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    __forceinline void _reserve(hkMemoryAllocator& alloc, int n) {
        int cap = getCapacity();
        if (cap < n) {
            int cap2 = 2 * cap;
            int req = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, req, sizeof(T));
        }
    }
    void append(hkMemoryAllocator& alloc, const T* t, int numtoinsert);
};

template <>
void hkArrayBase<hkbNodeChildInfo>::append(hkMemoryAllocator& alloc, const hkbNodeChildInfo* a, int numtoinsert) {
    int newSize = m_size + numtoinsert;
    if (newSize > getCapacity()) {
        _reserve(alloc, newSize);
    }
    hkbNodeChildInfo* dst = m_data + m_size;
    for (int i = 0; i < numtoinsert; ++i) {
        ::new (dst + i) hkbNodeChildInfo(a[i]);
    }
    m_size = newSize;
}
}   // namespace ns_hkArrayBase_hkbNodeChildInfo_append

// @f4 0x1417467b0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbNodeInfo_clearAndDeallocate {
// addr: 0x1417467b0
// src: reasoned from disassembly

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkbNodeInfo_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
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
}   // namespace ns_hkArrayBase_hkbNodeInfo_clearAndDeallocate

// @f4 0x141746810  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbBehaviorGraph_GlobalTransitionData_clearAndDeallocate {
// addr: 0x141746810
// src: reasoned from Havok array clear-and-deallocate semantics

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkbBehaviorGraph_GlobalTransitionData_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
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
}   // namespace ns_hkArrayBase_hkbBehaviorGraph_GlobalTransitionData_clearAndDeallocate

// @f4 0x141746870  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbGenerateNodesJob_clearAndDeallocate {
// addr: 0x141746870
// src: reasoned from disassembly

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkbGenerateNodesJob_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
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
}   // namespace ns_hkArrayBase_hkbGenerateNodesJob_clearAndDeallocate

// @f4 0x1417468d0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbGeneratorOutput_clearAndDeallocate {
// addr: 0x1417468d0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkbGeneratorOutput_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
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
}   // namespace ns_hkArrayBase_hkbGeneratorOutput_clearAndDeallocate

// @f4 0x141746930  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbNode_clearAndDeallocate {
// addr: 0x141746930
// src: reasoned buffer release helper

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkbNode_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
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
}   // namespace ns_hkArrayBase_hkbNode_clearAndDeallocate

// @f4 0x141746990  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbStateListener_clearAndDeallocate {
// addr: 0x141746990
// src: reasoned from the array release pattern

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkbStateListener_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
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
}   // namespace ns_hkArrayBase_hkbStateListener_clearAndDeallocate

// @f4 0x1417469f0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbUtils_NodeBehaviorPair_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1417469f0)


struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkbUtils_NodeBehaviorPair_clearAndDeallocate

// @f4 0x141746a50  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkRefVariant_clearAndDeallocate {
struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefVariant {
    const hkReferencedObject* m_pntr;
    ~hkRefVariant() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkMemoryAllocator {
    virtual void f00() = 0;
    virtual void blockAlloc() = 0;
    virtual void blockFree() = 0;
    virtual void bufAlloc() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkArrayBase {
    hkRefVariant* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141746a50
void hkArrayBase::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    hkRefVariant* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefVariant();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefVariant));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArrayBase_hkRefVariant_clearAndDeallocate

// @f4 0x141746b20  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbVariableValue_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141746b20)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkbVariableValue_clearAndDeallocate

// @f4 0x141746b80  Havok/common/base/container/array/hkarray.inl:436
namespace ns_hkArrayBase_short_insertAt_hkbBehaviorGraph {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkMemoryAllocator;

template <typename T>
class hkArrayBase {
public:
    void _insertAt(hkMemoryAllocator& allocator, int index, const short* source, int count);
};

void hkArrayBase_short_insertAt_hkbBehaviorGraph(hkArrayBase<short>* object, hkMemoryAllocator& alloc, int i, const short& t)
{
    object->_insertAt(alloc, i, &t, 1);
}
}   // namespace ns_hkArrayBase_short_insertAt_hkbBehaviorGraph

// @f4 0x141746ba0  Havok/common/base/container/array/hkarray.inl:400
namespace ns_hkArrayBase_short_insertAt_hkbBehaviorGraph_2 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkMemoryAllocator;

template <typename T>
class hkArrayBase
{
public:
    void _spliceInto(hkMemoryAllocator& allocator, int index, int count, const T* values, int numValues);
};

void hkArrayBase_short_insertAt_hkbBehaviorGraph_2(hkArrayBase<short>* object, hkMemoryAllocator& alloc, int index, const short* p, int numtoinsert)
{
    object->_spliceInto(alloc, index, 0, p, numtoinsert);
}
}   // namespace ns_hkArrayBase_short_insertAt_hkbBehaviorGraph_2

// @f4 0x141746bc0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_short_pushBack {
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


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141746bc0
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

template void hkArrayBase<short>::_pushBack(hkMemoryAllocator& alloc, short const& t);
}   // namespace ns_hkArrayBase_short_pushBack

// @f4 0x141746c10  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkbNodeInfo_pushBack {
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

struct hkbNodeInfo;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141746c10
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

template void hkArrayBase<hkbNodeInfo*>::_pushBack(hkMemoryAllocator& alloc, hkbNodeInfo* const& t);
}   // namespace ns_hkArrayBase_hkbNodeInfo_pushBack

// @f4 0x141746c60  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkbBehaviorGraph_GlobalTransitionData_pushBack {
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

namespace hkbBehaviorGraph { class GlobalTransitionData; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141746c60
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

template void hkArrayBase<hkbBehaviorGraph::GlobalTransitionData*>::_pushBack(hkMemoryAllocator& alloc, hkbBehaviorGraph::GlobalTransitionData* const& t);
}   // namespace ns_hkArrayBase_hkbBehaviorGraph_GlobalTransitionData_pushBack

// @f4 0x141746cb0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkbGeneratorOutput_pushBack {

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


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141746cb0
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

template void hkArrayBase<hkbGeneratorOutput*>::_pushBack(hkMemoryAllocator& alloc, hkbGeneratorOutput* const& t);
}   // namespace ns_hkArrayBase_hkbGeneratorOutput_pushBack

// @f4 0x141746d00  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkbNode_pushBack {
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

class hkbNode;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141746d00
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

template void hkArrayBase<hkbNode*>::_pushBack(hkMemoryAllocator& alloc, hkbNode* const& t);
}   // namespace ns_hkArrayBase_hkbNode_pushBack

// @f4 0x141746d50  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkbStateListener_pushBack {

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


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141746d50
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

template void hkArrayBase<hkbStateListener*>::_pushBack(hkMemoryAllocator& alloc, hkbStateListener* const& t);
}   // namespace ns_hkArrayBase_hkbStateListener_pushBack

// @f4 0x141746da0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkRefPtr_hkbNodeInternalStateInfo_pushBack {
// src: PC_PDB_2019 0x141746da0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkReferencedObject
{
public:
	void* m_vtable;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void addReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old + 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
				break;
		}
	}
};

class hkbNodeInternalStateInfo : public hkReferencedObject
{
};

template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _pushBack(hkMemoryAllocator& alloc, const T& t);
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = t;
	++m_size;
}

template class hkArrayBase<hkRefPtr<hkbNodeInternalStateInfo>>;
}   // namespace ns_hkArrayBase_hkRefPtr_hkbNodeInternalStateInfo_pushBack

// @f4 0x141746e30  Havok/common/base/container/array/hkarray.inl:382
namespace ns_hkArrayBase_short_spliceInto {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

namespace hkMemUtil
{
    void memMove(void* dst, const void* src, int nbytes);
}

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

    template<typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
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

    // Replaces numdel elements at index with numtoinsert elements copied from p (POD).
    // src: PC_PDB_2019 0x141746e30
    void _spliceInto(hkMemoryAllocator& alloc, int index, int numdel, const T* p, int numtoinsert)
    {
        int newsize = m_size - numdel + numtoinsert;
        int numToMove = m_size - index - numdel;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkMemUtil::memMove(m_data + index + numtoinsert, m_data + index + numdel, numToMove * static_cast<int>(sizeof(T)));
        hkArrayUtil::copy<T>(m_data + index, p, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


template void hkArrayBase<short>::_spliceInto(hkMemoryAllocator& alloc, int index, int numdel, short const* p, int numtoinsert);
}   // namespace ns_hkArrayBase_short_spliceInto

// @f4 0x141748030  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkbNode_hkContainerHeapAllocator_pushBack {
class hkbNode;

class hkMemoryAllocator
{
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

// hkContainerHeapAllocator::s_alloc
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkTypeIsPod
{
};

struct hkTypeIsClass
{
};

template <typename T>
struct hkIsPodType
{
    typedef hkTypeIsPod type;
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, T const& tcopy, hkTypeIsPod)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

template <typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(T const& e);
};

// src: PC_PDB_2019 0x141748030
template <>
void hkArray<hkbNode*, hkContainerHeapAllocator>::pushBack(hkbNode* const& e)
{
    if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkbNode*));
    hkArrayUtil::constructWithCopy(m_data + m_size, 1, e, hkIsPodType<hkbNode*>::type());
    m_size++;
}
}   // namespace ns_hkArray_hkbNode_hkContainerHeapAllocator_pushBack

// @f4 0x141748090  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkbStateListener_hkContainerHeapAllocator_pushBack {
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
}   // namespace ns_hkArray_hkbStateListener_hkContainerHeapAllocator_pushBack

// @f4 0x1417480f0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hkbNodeInternalStateInfo {
// src: PC_PDB_2019 0x1417480f0
class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void getClassType();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void addReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old + 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
				break;
		}
	}
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

class hkContainerTempAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkbNodeInternalStateInfo : public hkReferencedObject
{
};

template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr != 0)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void pushBack(const T& t);
};

// src: PC_PDB_2019 0x1417480f0
template <typename T, typename A>
void hkArray<T, A>::pushBack(const T& e)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = e;
	++m_size;
}

template class hkArray<hkRefPtr<hkbNodeInternalStateInfo>, hkContainerHeapAllocator>;
}   // namespace ns_hkArray_pushBack_hkbNodeInternalStateInfo

// @f4 0x141748180  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.inl:359
namespace ns_hkbBehaviorGraph_relinquishUniqueIdForTransitionEffect {
struct UShortArray {
    uint16_t* data;
    uint32_t count;
    uint32_t capacityBits;
};

struct hkbBehaviorGraph {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_variableBindingSet;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_userData;
    uint64_t m_name;
    uint64_t unk40;
    uint64_t m_nodeInfo;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t m_syncInfo;
    uint64_t unk80;
    uint64_t unk88;
    UShortArray m_uniqueIdPool;
    void relinquishUniqueIdForTransitionEffect(uint16_t value);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, UShortArray* array, uint32_t allocatorTag);

void hkbBehaviorGraph::relinquishUniqueIdForTransitionEffect(uint16_t id)
{
    UShortArray* array = &m_uniqueIdPool;

    if (array->count == (array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 2);

    array->data[(int64_t)(int32_t)array->count] = id;
    array->count++;
}
}   // namespace ns_hkbBehaviorGraph_relinquishUniqueIdForTransitionEffect

// @f4 0x1417481d0  Havok/common/base/container/pointermap/hkpointermap.h:209
void hkMapBase_remove_uint64_hkMapOperations(void*, void*);

void* hkPointerMap_hkbNode_hkbNode_hkContainerHeapAllocator_remove(void* apArg1, void* apArg2)
{
    hkMapBase_remove_uint64_hkMapOperations(apArg1, apArg2);
    return apArg2;
}

// @f4 0x1417481f0  Havok/common/base/container/pointermap/hkpointermap.h:209
void hkMapBase_remove_uint64_hkMapOperations(void*, void*);

void* hkPointerMap_remove_hkbStateListener(void* apArg1, void* apArg2)
{
    hkMapBase_remove_uint64_hkMapOperations(apArg1, apArg2);
    return apArg2;
}

// @f4 0x141748360  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hkbReferencedGeneratorSyncInfo_setAndDontIncrementRefCount {
class hkReferencedObject {
public:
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

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141748360
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkbReferencedGeneratorSyncInfo_setAndDontIncrementRefCount

// @f4 0x1417483d0  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hkbVariableValueSet_setAndDontIncrementRefCount {

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x1417483d0
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkbVariableValueSet_setAndDontIncrementRefCount

// @f4 0x141748450  Havok/behavior/behavior/sequence/hkbSequence.inl:35
namespace ns_hkbSequence_setEventIdMap {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkbSymbolIdMap : public hkReferencedObject
{
};

class hkbSequence : public hkReferencedObject
{
public:
    void setEventIdMap(hkbSymbolIdMap* eventIdMap);

    uint64_t m_variableBindingSet_m_pntr;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t m_userData;
    uint64_t m_name_m_stringAndFlag;
    uint64_t unk040;
    uint64_t m_nodeInfo;
    uint64_t unk050;
    uint64_t m_eventSequencedData_m_data;
    uint64_t unk060;
    uint64_t m_realVariableSequencedData_m_data;
    uint64_t unk070;
    uint64_t m_boolVariableSequencedData_m_data;
    uint64_t unk080;
    uint64_t m_intVariableSequencedData_m_data;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t m_stringData_m_pntr;
    uint64_t m_variableIdMap_m_pntr;
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;
};

// src: PC_PDB_2019 0x141748450
void hkbSequence::setEventIdMap(hkbSymbolIdMap* eventIdMap)
{
    m_eventIdMap = eventIdMap;
}
}   // namespace ns_hkbSequence_setEventIdMap

// @f4 0x141748570  Havok/behavior/behavior/sequence/hkbSequence.inl:30
namespace ns_hkbSequence_setVariableIdMap {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkbSymbolIdMap : public hkReferencedObject
{
};

class hkbSequence : public hkReferencedObject
{
public:
    void setVariableIdMap(hkbSymbolIdMap* variableIdMap);

    uint64_t m_variableBindingSet_m_pntr;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t m_userData;
    uint64_t m_name_m_stringAndFlag;
    uint64_t unk040;
    uint64_t m_nodeInfo;
    uint64_t unk050;
    uint64_t m_eventSequencedData_m_data;
    uint64_t unk060;
    uint64_t m_realVariableSequencedData_m_data;
    uint64_t unk070;
    uint64_t m_boolVariableSequencedData_m_data;
    uint64_t unk080;
    uint64_t m_intVariableSequencedData_m_data;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t m_stringData_m_pntr;
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;
};

// src: PC_PDB_2019 0x141748570
void hkbSequence::setVariableIdMap(hkbSymbolIdMap* variableIdMap)
{
    m_variableIdMap = variableIdMap;
}
}   // namespace ns_hkbSequence_setVariableIdMap

// @f4 0x14173b170  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:334
namespace ns_hkbBehaviorGraph_activate {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long index);   // TlsGetValue import slot

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

// src: Havok SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkbNode;
class hkbBehaviorGraph;
class hkbNodeInfo;
class hkbNodeInternalStateInfo;

template <class K, class V, class A> class hkPointerMap;

class hkbCharacter
{
public:
    char pad00[0x80];
    hkbBehaviorGraph* m_behaviorGraph;      // 0x80
};

class hkbContext
{
public:
    hkbCharacter* m_character;              // 0x00
    hkbBehaviorGraph* m_rootBehavior;       // 0x08
    hkbBehaviorGraph* m_behavior;           // 0x10
};

class IBehaviorGraphSymbolSwapSingleton
{
public:
    virtual void v0();
    virtual void OnCloneImpl();
    virtual void OnBehaviorActivated(const hkbContext& context, hkbBehaviorGraph* graph);   // 0x10
};
extern IBehaviorGraphSymbolSwapSingleton* IBehaviorGraphSymbolSwapSingleton_pInstance;

template <class T>
struct hkArrayOfPointers
{
    hkArrayOfPointers() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000u) {}

    // HK_DECLARE_CLASS_ALLOCATOR: allocates from the thread's Havok heap.
    static void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes); }

    T** m_data;
    int m_size;
    uint32_t m_capacityAndFlags;
};

class hkbGenerator_stand_in
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    char pad08[0x30 - 0x8];
    void* m_nodeTemplate;                   // 0x30
    char pad38[0xc0 - 0x38];
};

template <class T>
class hkRefPtr
{
public:
    operator T*() const { return m_pntr; }
    T* val() const { return m_pntr; }
    T* m_pntr;
};

struct hkBool
{
    hkBool& operator=(bool b) { m_bool = b ? 1 : 0; return *this; }
    char m_bool;
};

class hkbBehaviorGraphData;
class hkbBehaviorGraph : public hkbGenerator_stand_in
{
public:
    virtual void activate(const hkbContext& context);

    void initVariablesBeforeActivate();
private:
    void updateSyncOnActiveNodes(const hkbContext& context);
    void initCachedIdMaps(hkbCharacter& character, hkbBehaviorGraph& root);
    void addRootNodeReference(const hkbContext& context, hkbNode* node);
    void updateActiveNodes(const hkbContext& context, hkPointerMap<short, const hkbNodeInternalStateInfo*, hkContainerHeapAllocator>* map);
public:

    hkRefPtr<hkbNode> m_rootGenerator;      // 0xc0
    hkbBehaviorGraphData* m_data;                           // 0xc8
    char padd0[0xe0 - 0xd0];
    hkArrayOfPointers<hkbNodeInfo>* m_activeNodes;  // 0xe0
    char pade8[0x1aa - 0xe8];
    hkBool m_isActive;                      // 0x1aa
};

// src: PC_PDB_2019 0x14173b170
void hkbBehaviorGraph::activate(const hkbContext& context)
{
    hkbBehaviorGraph* root = context.m_rootBehavior;
    if (!root)
        root = context.m_character->m_behaviorGraph;
    initCachedIdMaps(*context.m_character, *root);
    if (context.m_behavior == 0)
    {
        if (m_data)
            initVariablesBeforeActivate();
        hkArrayOfPointers<hkbNodeInfo>* activeNodes = new hkArrayOfPointers<hkbNodeInfo>();
        m_activeNodes = activeNodes;
        m_isActive = true;
        addRootNodeReference(context, m_rootGenerator);
        updateActiveNodes(context, 0);
        updateSyncOnActiveNodes(context);
    }
    else if (m_nodeTemplate)
    {
        if (IBehaviorGraphSymbolSwapSingleton_pInstance)
            IBehaviorGraphSymbolSwapSingleton_pInstance->OnBehaviorActivated(context, this);
    }
}
}   // namespace ns_hkbBehaviorGraph_activate

// @f4 0x14173b980  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:398
namespace ns_hkbBehaviorGraph_handleEvent {
class hkbBehaviorGraph;
struct hkbContext {
    uint64_t m_character;
    uint64_t m_rootBehavior;
    uint64_t m_behavior;
};

struct ValueData {
    uint32_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void hkbBehaviorGraph_handleEventInternal(void* context, hkbContext* check, ValueData* data);

void hkbBehaviorGraph_handleEvent(hkbBehaviorGraph* context, hkbContext* check, ValueData* e)
{
    if (check->m_behavior != 0)
        return;

    ValueData data;
    data.unk00 = e->unk00;
    data.unk08 = e->unk08;
    data.unk10 = e->unk10;
    hkbBehaviorGraph_handleEventInternal(context, check, &data);
}
}   // namespace ns_hkbBehaviorGraph_handleEvent

// @f4 0x14173b9c0  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:441
namespace ns_hkbBehaviorGraph_deactivate {
template <class T>
class hkRefPtr {
public:
    __forceinline hkRefPtr& operator=(T* p) {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = p;
        return *this;
    }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};
class hkbContext {
public:
    uint64_t m_character;
    uint64_t m_rootBehavior;
    mutable void* m_behavior;   // 10
};
class hkbNode : public hkReferencedObject {
public:
    virtual void deactivate(const hkbContext& context);
};
class hkbGenerator : public hkbNode {
};
class hkbVariableValueSet : public hkReferencedObject {};
class IBehaviorGraphSymbolSwapSingleton {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void deactivated(const hkbContext& context, class hkbBehaviorGraph* graph);
};
extern IBehaviorGraphSymbolSwapSingleton* IBehaviorGraphSymbolSwapSingleton_pInstance;

class hkbBehaviorGraph : public hkbGenerator {
public:
    enum VariableMode { VARIABLE_MODE_DISCARD_WHEN_INACTIVE = 0, VARIABLE_MODE_MAINTAIN_VALUES_WHEN_INACTIVE = 1 };
    virtual void deactivate(const hkbContext& context);
    hkbNode* getNodeClone(hkbNode* nodeTemplate) const;
private:
    void removeRootNodeReference(const hkbContext& context, hkbNode* rootNode);
    void deleteOnDeactivate();
public:
    uint64_t m_variableBindingSet_m_pntr;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    void* m_activeListener;                       // 30
    uint64_t m_name_m_stringAndFlag;
    uint64_t unk40;
    uint64_t m_nodeInfo;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t m_syncInfo;
    uint64_t unk80;
    signed char m_variableMode;                   // 88
    uint8_t unk89;
    uint16_t unk8a;
    uint32_t unk8c;
    uint64_t m_uniqueIdPool_m_data;
    uint64_t unk98;
    uint64_t m_idToStateMachineTemplateMap;
    uint64_t m_mirroredExternalIdMap_m_data;
    uint64_t unkb0;
    uint64_t m_pseudoRandomGenerator;
    hkRefPtr<hkbGenerator> m_rootGenerator;       // c0
    uint64_t m_data_m_pntr;
    uint64_t m_template_m_pntr;
    uint64_t m_rootGeneratorClone;
    uint64_t m_activeNodes;
    uint64_t m_globalTransitionData_m_pntr;
    uint64_t m_eventIdMap_m_pntr;
    uint64_t m_attributeIdMap_m_pntr;
    uint64_t m_variableIdMap_m_pntr;
    uint64_t m_characterPropertyIdMap_m_pntr;
    hkRefPtr<hkbVariableValueSet> m_variableValueSet;   // 110
    uint64_t m_nodeTemplateToCloneMap;
    uint64_t m_stateListenerTemplateToCloneMap;
    uint64_t m_recentlyCreatedClones_m_data;
    uint64_t unk130;
    uint64_t m_nodePartitionInfo;
    uint64_t unk140;
    uint64_t m_intermediateOutputSizes_m_data;
    uint64_t unk150;
    uint64_t m_jobs_m_data;
    uint64_t unk160;
    uint64_t m_allPartitionMemory_m_data;
    uint64_t unk170;
    uint64_t m_internalToRootVariableIdMap_m_data;
    int m_numActive180;                           // 180
    int m_internalToRootVariableIdMap_m_capacityAndFlags;
    uint64_t m_internalToCharacterCharacterPropertyIdMap_m_data;
    int m_numActive190;                           // 190
    int m_internalToCharacterCharacterPropertyIdMap_m_capacityAndFlags;
    uint64_t m_internalToRootAttributeIdMap_m_data;
    int m_numActive1a0;                           // 1a0
    int m_internalToRootAttributeIdMap_m_capacityAndFlags;
    uint16_t m_nextUniqueId;
    bool m_isActive;                              // 1aa
};

// src: PC_PDB_2019 0x14173b9c0
void hkbBehaviorGraph::deactivate(const hkbContext& context) {
    if (!context.m_behavior) {
        removeRootNodeReference(context, getNodeClone(m_rootGenerator));
        m_isActive = false;
        deleteOnDeactivate();
        if (m_variableMode == VARIABLE_MODE_DISCARD_WHEN_INACTIVE && m_variableValueSet)
            m_variableValueSet = 0;
        context.m_behavior = 0;
    } else if (m_activeListener && IBehaviorGraphSymbolSwapSingleton_pInstance) {
        IBehaviorGraphSymbolSwapSingleton_pInstance->deactivated(context, this);
    }
    m_numActive180 = 0;
    m_numActive1a0 = 0;
    m_numActive190 = 0;
}
}   // namespace ns_hkbBehaviorGraph_deactivate

// @f4 0x14173bab0  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:569
namespace ns_hkbBehaviorGraph_getChildren {
extern "C" {
extern void* hkContainerHeapAllocator_s_alloc;
void __fastcall hkArrayUtil_reserve(void* result, void* alloc, void* arr, int reqCap, int elemSize);
}

__forceinline void construct(ChildInfo* p, int n) {
    for (int i = 0; i < n; ++i) {
        new (&p[i]) ChildInfo();
    }
}

struct ChildInfoArray {
    ChildInfo* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline void setSize(int n) {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n) {
            int cap2 = cap + cap;
            int newCap = (cap2 > n) ? cap2 : n;
            int res;
            hkArrayUtil_reserve(&res, &hkContainerHeapAllocator_s_alloc, this, newCap, (int)sizeof(ChildInfo));
        }
        construct(m_data + m_size, n - m_size);
        m_size = n;
    }
};

struct ChildrenInfo {
    ChildInfoArray* m_childInfos;
};

class hkbGenerator;
struct hkbBehaviorGraph {
    uint8_t pad00[0xc0];
    hkbGenerator* m_rootGenerator;

    void getChildren(int flags, ChildrenInfo& childrenInfo);
};

// Populates the child info list with the behavior graph's root generator.
// src: PC_PDB_2019 0x14173bab0
void hkbBehaviorGraph::getChildren(int flags, ChildrenInfo& childrenInfo) {
    childrenInfo.m_childInfos->setSize(1);
    childrenInfo.m_childInfos->m_data[0].m_node = m_rootGenerator;
    if (flags & 1) {
        childrenInfo.m_childInfos->m_data[0].m_syncToParent = 1;
    }
}
}   // namespace ns_hkbBehaviorGraph_getChildren

// @f4 0x14173bb90  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:583
namespace ns_hkbBehaviorGraph_cloneNode {
struct Object;
struct hkMemoryAllocator;
struct hkbBehaviorGraph;
struct IBehaviorGraphSymbolSwapSingleton;

struct Object
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void* blockAlloc(int);
};

struct hkbBehaviorGraph
{
    uint8_t pad0[0x30];
    void* m_userData; // +0x30
};

struct IBehaviorGraphSymbolSwapSingleton
{
    virtual void vf0();
    virtual void OnCloneImpl(void*, void*, void*);
};

extern IBehaviorGraphSymbolSwapSingleton* IBehaviorGraphSymbolSwapSingleton_pInstance;
extern int hkMemoryRouter_s_memoryRouter;
void* hkbBehaviorGraph_ctor(void*, void*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int, void*);

void* hkbBehaviorGraph_cloneNode(hkbBehaviorGraph* apArg1, void* rootBehavior)
{
    Object* result = (Object*)(TlsGetValue(hkMemoryRouter_s_memoryRouter, rootBehavior));
    void* result2 = result->m58->blockAlloc(0x1b0);
    void* value5;
    if (result2 != 0)
    {
        void* result3 = hkbBehaviorGraph_ctor(result2, apArg1);
        value5 = result3;
    }
    else
    {
        value5 = 0;
    }
    if ((apArg1->m_userData != 0 && value5 != 0) && IBehaviorGraphSymbolSwapSingleton_pInstance != 0)
    {
        IBehaviorGraphSymbolSwapSingleton_pInstance->OnCloneImpl(rootBehavior, apArg1, value5);
    }
    return value5;
}
}   // namespace ns_hkbBehaviorGraph_cloneNode

// @f4 0x14173bc20  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:384
void hkbGeneratorOutputUtils_copyGeneratorOutput(void* a, void* b);

void hkbBehaviorGraph_generate(void* unused1, void* unused2, void** slot, void* value)
{
    void* current = *slot;
    if (value != current)
        hkbGeneratorOutputUtils_copyGeneratorOutput(current, value);
}

// @f4 0x14173bc40  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:322
namespace ns_hkbBehaviorGraph_canRecycleOutput {
// src: PC_PDB_2019 (hkbBehaviorGraph), 432 bytes
class hkbBehaviorGraph {
public:
    virtual bool canRecycleOutput() const;
};

// The graph recycles every output it produces.
// src: PC_PDB_2019 0x14173bc40
bool hkbBehaviorGraph::canRecycleOutput() const
{
    return true;
}
}   // namespace ns_hkbBehaviorGraph_canRecycleOutput

// @f4 0x14173bc50  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:392
namespace ns_hkbBehaviorGraph_updateSync {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct hkbContext;
struct hkbCharacter;
struct hkbBehaviorGraph;
struct Object4;
struct Object5;
struct hkMemoryAllocator;
struct hkbGeneratorSyncInfo;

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

class hkbGenerator;
struct hkbBehaviorGraph
{
    void updateSync(const hkbContext& context);
    uint8_t pad0[0x78];
    hkbGeneratorSyncInfo* m_syncInfo; // +0x78
    uint8_t pad80[0x40];
    hkbGenerator* m_rootGenerator_m_pntr; // +0xc0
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
void* hkString_memCpy(void*, void*, int);
Object4* hkbBehaviorGraph_getNodeClone(void*, void*);
void* hkbGeneratorSyncInfo_ctor(void*);
extern "C" __declspec(dllimport) Object5* __stdcall TlsGetValue(int);

// src: PC_PDB_2019 0x14173bc50
void hkbBehaviorGraph::updateSync(const hkbContext& context)
{
    void* value = context.m_rootBehavior;
    if (context.m_rootBehavior == 0)
    {
        value = context.m_character->m_behaviorGraph;
    }
    Object4* result = (Object4*)(hkbBehaviorGraph_getNodeClone(value, this->m_rootGenerator_m_pntr));
    void* value8 = result->m78;
    if (this->m_syncInfo == 0)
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
        this->m_syncInfo = (hkbGeneratorSyncInfo*)value7;
        value8 = value3;
    }
    hkbGeneratorSyncInfo* value9 = this->m_syncInfo;
    hkString_memCpy(this->m_syncInfo, value8, 0xa8);
    value9->m_isMirrored = 0;
}
}   // namespace ns_hkbBehaviorGraph_updateSync

// @f4 0x14173bfa0  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:597
namespace ns_hkbBehaviorGraph_setToCloneStateDefault {
class hkbNode;
class hkbBehaviorGraph;
class hkContainerTempAllocator;

struct NodeBehaviorPair
{
    hkbNode* node;
    void* behavior;
};

template <class T, class A>
struct hkArrayLocal
{
    T* data;
    int size;
    int capacityAndFlags;
};

void hkbUtils_collectNodesLeafFirst(hkbNode* root, const hkbBehaviorGraph* graph, int includeRoot,
                   hkArrayLocal<NodeBehaviorPair, hkContainerTempAllocator>& nodes);

extern unsigned char hkContainerTempAllocator_s_alloc[];

class hkbBehaviorGraph
{
public:
    uint8_t pad08[0xc0];
    hkbNode* m_rootGenerator;
    uint8_t padc8[0x3d8];

    // src: PC_PDB_2019 0x14173bfa0
    void setToCloneStateDefault();
};

// src: PC_PDB_2019 0x14173bfa0
void hkbBehaviorGraph::setToCloneStateDefault()
{
    hkArrayLocal<NodeBehaviorPair, hkContainerTempAllocator> nodeInfo;
    nodeInfo.data = 0;
    nodeInfo.size = 0;
    nodeInfo.capacityAndFlags = 0x80000000;

    hkbUtils_collectNodesLeafFirst(m_rootGenerator, this, 0, nodeInfo);

    int64_t count = nodeInfo.size;
    if (count > 0)
    {
        int index = 0;
        do
        {
            index += 0x10;
            hkbNode* node = *reinterpret_cast<hkbNode**>(reinterpret_cast<uint8_t*>(nodeInfo.data) + index - 0x10);
            reinterpret_cast<uint8_t*>(node)[0x42] = 0;
            --count;
        } while (count != 0);
    }

    int capacityAndFlags = nodeInfo.capacityAndFlags;
    nodeInfo.size = 0;
    if (capacityAndFlags >= 0)
    {
        reinterpret_cast<hkMemoryAllocator*>(hkContainerTempAllocator_s_alloc)->bufFree(nodeInfo.data, (capacityAndFlags & 0x3fffffff) * 16);
    }
}
}   // namespace ns_hkbBehaviorGraph_setToCloneStateDefault
