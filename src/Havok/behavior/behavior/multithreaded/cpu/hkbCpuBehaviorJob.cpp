// Functions of Havok/behavior/behavior/multithreaded/cpu/hkbCpuBehaviorJob in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>

// @f4 0x141fae400  Havok/behavior/behavior/multithreaded/cpu/hkbCpuBehaviorJob.cpp:46
namespace ns_hkbCpuBehaviorJob_processGenerateBehaviorGraphJob {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" void hkbBehaviorGraph_generate_bool(void* a, void* b, void* c, uint8_t d, float e, uint8_t f);
extern "C" int hkJobQueue_finishJobAndGetNextJob(void* a, void* b, void* c, uint32_t d);

extern "C" uint32_t hkMonitorStream_m_instance;
extern "C" const char str_lt[];

struct TlsSlot {
    uint8_t unk00[8];
    uint8_t* cursor;
    uint8_t unk10[8];
    uint8_t* limit;
};

struct JobQueueEntry {
    uint8_t unk00[0x10];
    void* unk10;
    void* unk18;
    void* unk20;
    uint8_t unk28[0x20];
    float unk48;
    uint8_t unk4c[6];
    uint8_t unk52;
};

extern "C" int hkbCpuBehaviorJob_processGenerateBehaviorGraphJob(void* jobQueue, JobQueueEntry* nextJobOut)
{
    uint8_t* rbx = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(nextJobOut) + 0x10);

    TlsSlot* tls = static_cast<TlsSlot*>(TlsGetValue(hkMonitorStream_m_instance));
    uint8_t* cursor2 = tls->cursor;
    if (cursor2 < tls->limit) {
        *reinterpret_cast<const char**>(cursor2) = "LtprocessGenerateBehaviorGraphJob";
        *reinterpret_cast<const char**>(cursor2 + 0x10) = "Stgenerate";
        uint64_t tsc = __rdtsc();
        *reinterpret_cast<uint32_t*>(cursor2 + 8) = static_cast<uint32_t>(tsc);
        tls->cursor = cursor2 + 0x18;
    }

    float f = *reinterpret_cast<float*>(rbx + 0x48);
    uint8_t b = *(rbx + 0x52);
    void* p20 = *reinterpret_cast<void**>(rbx + 0x20);
    void* p18 = *reinterpret_cast<void**>(rbx + 0x18);
    void* p10 = *reinterpret_cast<void**>(rbx + 0x10);
    hkbBehaviorGraph_generate_bool(p10, p18, p20, b, f, 0);

    TlsSlot* tls2 = static_cast<TlsSlot*>(TlsGetValue(hkMonitorStream_m_instance));
    uint8_t* rcx = tls2->cursor;
    if (rcx < tls2->limit) {
        *reinterpret_cast<const char**>(rcx) = "StfinishJobAndGetNextJob";
        uint64_t tsc = __rdtsc();
        *reinterpret_cast<uint32_t*>(rcx + 8) = static_cast<uint32_t>(tsc);
        tls2->cursor = rcx + 0x10;
    }

    int result = hkJobQueue_finishJobAndGetNextJob(jobQueue, nextJobOut, nextJobOut, 0);

    TlsSlot* tls3 = static_cast<TlsSlot*>(TlsGetValue(hkMonitorStream_m_instance));
    uint8_t* rcx2 = tls3->cursor;
    if (rcx2 < tls3->limit) {
        *reinterpret_cast<const char**>(rcx2) = str_lt;
        uint64_t tsc = __rdtsc();
        *reinterpret_cast<uint32_t*>(rcx2 + 8) = static_cast<uint32_t>(tsc);
        tls3->cursor = rcx2 + 0x10;
    }

    return result;
}
}   // namespace ns_hkbCpuBehaviorJob_processGenerateBehaviorGraphJob

// @f4 0x141fae520  Havok/behavior/behavior/multithreaded/cpu/hkbCpuBehaviorJob.cpp:367
// Same code as 0x142302720 (matched). Original name unknown.
int hkbCpuBehaviorJob_processGenerateNodesJob(void* self) { return 1; }

// @f4 0x141fae530  Havok/behavior/behavior/multithreaded/cpu/hkbCpuBehaviorJob.cpp:1082
namespace ns_hkbCpuBehaviorJob_processUpdateCharacterJob {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// TLS slot of the thread's timer command stream.
extern unsigned long hkMonitorStream_m_instance;

struct TimerStream {
    char* start;
    char* current;
    char* unk10;
    char* end;
};

struct TimerCommand {
    const char* name;
    uint32_t time;
};

struct TimerListCommand {
    const char* name;
    uint32_t time;
    const char* firstSplit;
};

inline TimerStream* GetTimerStream() { return static_cast<TimerStream*>(TlsGetValue(hkMonitorStream_m_instance)); }

// Opens a named timer list with its first split.
inline void BeginTimerList(const char* name, const char* firstSplit) {
    TimerStream* stream = GetTimerStream();
    TimerListCommand* command = reinterpret_cast<TimerListCommand*>(stream->current);
    if (stream->current < stream->end) {
        command->name = name;
        command->firstSplit = firstSplit;
        command->time = static_cast<uint32_t>(__rdtsc());
        stream->current = reinterpret_cast<char*>(command + 1);
    }
}

// Writes a timer command (a split or the list end).
inline void WriteTimer(const char* name) {
    TimerStream* stream = GetTimerStream();
    TimerCommand* command = reinterpret_cast<TimerCommand*>(stream->current);
    if (stream->current < stream->end) {
        command->name = name;
        command->time = static_cast<uint32_t>(__rdtsc());
        stream->current = reinterpret_cast<char*>(command + 1);
    }
}

class hkbWorld;
struct hkbCharacter {
    uint8_t header[0xa0];
    hkbWorld* m_world;
};

struct JobQueueEntry {
    uint8_t header[0x20];
    hkbCharacter* world;
    void* character;
    float timestep;
};

struct CharacterJobQueue;

void hkbWorld_updateCharacter(float timestep, void* character, hkbCharacter* world, void* simulation);
int hkJobQueue_finishJobAndGetNextJob(CharacterJobQueue* queue, const JobQueueEntry& job, JobQueueEntry& nextJob, int flags);

// Runs one character update job, then fetches the next job.
int hkbCpuBehaviorJob_processUpdateCharacterJob(CharacterJobQueue* jobQueue, JobQueueEntry& nextJobOut) {
    BeginTimerList("LtprocessUpdateCharacterJob", "StupdateCharacter");
    hkbWorld_updateCharacter(nextJobOut.timestep, nextJobOut.character, nextJobOut.world, nextJobOut.world->m_world);
    WriteTimer("StfinishJobAndGetNextJob");
    int result = hkJobQueue_finishJobAndGetNextJob(jobQueue, nextJobOut, nextJobOut, 0);
    WriteTimer("lt");
    return result;
}
}   // namespace ns_hkbCpuBehaviorJob_processUpdateCharacterJob

// @f4 0x141fae630  Havok/behavior/behavior/multithreaded/cpu/hkbCpuBehaviorJob.cpp:933
#pragma push_macro("TIMER_INTERN")
#pragma push_macro("TIMER_LIST")
namespace ns_hkbCpuBehaviorJob_initNodeSetup {
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[], str_lt[];
class hkMonitorStream {
public:
  struct TimerCommand {
    const char *m_commandAndMonitor;
    unsigned m_time0, m_time1;
    __forceinline void setTime() throw() { m_time0 = static_cast<unsigned>(__rdtsc()); }
  };
  struct TimerBeginListCommand : public TimerCommand {
    const char *m_nameOfFirstSplit;
  };
  static __forceinline hkMonitorStream &getInstance() throw() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
  }
  __forceinline char *getEnd() throw() { return m_end.val(); }
  __forceinline char *getCapacityMinus16() throw() { return m_capacityMinus16.val(); }
  __forceinline hkBool memoryAvailable() throw() { return getEnd() < getCapacityMinus16(); }
  __forceinline void setEnd(char *ptr) throw() { m_end = ptr; }

private:
  hkPadSpu<char *> m_start, m_end, m_capacity, m_capacityMinus16;
};
#define TIMER_INTERN(NAME) { hkMonitorStream &mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerCommand *__restrict h = reinterpret_cast<hkMonitorStream::TimerCommand *>(mStream.getEnd()); h->m_commandAndMonitor = NAME; h->setTime(); mStream.setEnd((char *)(h + 1)); } }
#define TIMER_LIST(NAME1, NAME2) { hkMonitorStream &mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerBeginListCommand *__restrict h = reinterpret_cast<hkMonitorStream::TimerBeginListCommand *>(mStream.getEnd()); h->m_commandAndMonitor = NAME1; h->m_nameOfFirstSplit = NAME2; h->setTime(); mStream.setEnd((char *)(h + 1)); } }

template <class T> struct hkLocalArray : hkArray<T> {
  __forceinline hkLocalArray(int capacity) throw() : m_initialCapacity(capacity) {
    if (capacity) {
      this->m_data = hkAllocateStack<T>(capacity);
    } else {
      this->m_data = 0;
    }
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() throw() {
    if (m_localMemory == this->m_data) {
      this->clear();
    }
    hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};

class hkbNode;
class hkbModifier {
public:
  char m_pad[0x43];
  unsigned char m_nodeType;
};
struct hkbModifierInfo {
  hkbModifier *m_modifier;
  int m_modifierType;
};
class hkbGenerator {
public:
  char m_pad[0x88];
  hkbNode *m_modifier;
};
struct hkbBehaviorGraphData {
  char m_pad[0x10];
  float *m_attributes;
};
class hkbBehaviorGraph {
public:
  class GenerateWorkingData {
  public:
    char m_nodeToOutputMap[16];
    hkbBehaviorGraph &m_behaviorGraph;
  };
  char m_pad[0xc8];
  hkbBehaviorGraphData *m_data;
  char m_pad2[0x168 - 0xd0];
  hkArray<void *> m_modifierInfoBuffers;
};
extern hkbNode *hkbBehaviorGraph_getNodeClone(const hkbBehaviorGraph *self, hkbNode *nodeTemplate) throw();
extern int hkbBehaviorGraph_getNumAttributes(const hkbBehaviorGraph *self) throw();
extern void *hkMemoryRouter_easyAlloc(hkMemoryAllocator &b, int nbytes) throw();
extern void hkArrayUtil_reserveMore(hkMemoryAllocator &mem, void *array, int sizeElem) throw();
static inline void pushBackPtr(hkArray<void *> &array, void *element) throw() {
  if (array.getSize() == (array.getCapacityAndFlags() & 0x3fffffff))
    hkArrayUtil_reserveMore(hkContainerHeapAllocator::s_alloc, &array, 8);
  array.begin()[array.getSize()] = element;
  array.setSizeUnchecked(array.getSize() + 1);
}

struct hkbGenerateNodesJobNodeSetup {
  hkbNode *m_node;
  void *m_data;
  void *m_tracks;
  int m_trackSizeBytes;
  int m_dataSizeBytes;
  int m_firstChildIndex;
  int m_numChildren;
  int m_nodeType;
};
class hkbGenerateNodesJob {
public:
  char m_pad[0x60];
  float *m_attributes;
  char m_pad2[0x76 - 0x68];
  unsigned short m_numAttributes;
};

static __forceinline void initAttributes(hkbGenerateNodesJob &job, hkbBehaviorGraph &graph) {
  int numAttributes = hkbBehaviorGraph_getNumAttributes(&graph);
  if (numAttributes && job.m_attributes == 0) {
    job.m_numAttributes = static_cast<unsigned short>(numAttributes);
    job.m_attributes = graph.m_data->m_attributes;
  }
}

class hkbCpuUtils {
public:
  static void flattenModifiers(hkbModifier *rootModifierClone, hkbBehaviorGraph &rootBehavior,
                               hkArray<hkbModifier *> &modifiersLeafFirst) throw();
};
class hkbCpuBehaviorJob {
public:
  static void initNodeSetup(hkbGenerateNodesJobNodeSetup &nodeSetupInOut, hkbGenerateNodesJob &job,
                            hkbBehaviorGraph::GenerateWorkingData &data);
};

// src: PC_PDB_2019 0x141fae630
void hkbCpuBehaviorJob::initNodeSetup(hkbGenerateNodesJobNodeSetup &nodeSetup, hkbGenerateNodesJob &job,
                                      hkbBehaviorGraph::GenerateWorkingData &data) {
  TIMER_INTERN("TtinitNodeSetup")
  hkbGenerator *node = static_cast<hkbGenerator *>(static_cast<void *>(nodeSetup.m_node));
  nodeSetup.m_data = 0;
  nodeSetup.m_dataSizeBytes = 0;
  switch (nodeSetup.m_nodeType) {
  case 4: {
    TIMER_INTERN("TthkbClipGenerator")
    initAttributes(job, data.m_behaviorGraph);
    TIMER_INTERN(str_Et)
    break;
  }
  case 6: {
    TIMER_LIST("LthkbModifierGenerator", "StflattenModifiers")
    hkLocalArray<hkbModifier *> modifiers(16);
    hkbBehaviorGraph &graph = data.m_behaviorGraph;
    hkbCpuUtils::flattenModifiers(static_cast<hkbModifier *>(static_cast<void *>(hkbBehaviorGraph_getNodeClone(&graph, node->m_modifier))),
                                  graph, modifiers);
    TIMER_INTERN("StinitModifierInfos")
    const int numModifiers = modifiers.getSize();
    if (numModifiers > 0) {
      nodeSetup.m_dataSizeBytes = numModifiers * sizeof(hkbModifierInfo);
      hkbModifierInfo *infos = static_cast<hkbModifierInfo *>(hkMemoryRouter_easyAlloc(hkMemoryRouter::getInstance().temp(), nodeSetup.m_dataSizeBytes));
      nodeSetup.m_data = infos;
      pushBackPtr(data.m_behaviorGraph.m_modifierInfoBuffers, infos);
      for (int i = 0; i < numModifiers; i++) {
        hkbModifier *modifier = modifiers[i];
        infos[i].m_modifier = modifier;
        infos[i].m_modifierType = modifier->m_nodeType;
      }
    }
    TIMER_INTERN(str_lt)
    break;
  }
  case 7: {
    TIMER_INTERN("TthkbReferencePoseGenerator")
    initAttributes(job, data.m_behaviorGraph);
    TIMER_INTERN(str_Et)
    break;
  }
  }
  TIMER_INTERN(str_Et)
}
}   // namespace ns_hkbCpuBehaviorJob_initNodeSetup
#pragma pop_macro("TIMER_INTERN")
#pragma pop_macro("TIMER_LIST")

// @f4 0x141faffb0  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkbModifier {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

typedef uint64_t Elem;

Elem* hkAllocateStack_hkbModifier(int n) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((n * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace ns_hkAllocateStack_hkbModifier

// @f4 0x141fb0000  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkbModifier {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void slowBlockFree(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// src: RTTI (class key)
class hkbModifier;

// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hkbModifier*>(hkbModifier** elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hkbModifier*)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace ns_hkDeallocateStack_hkbModifier

// @f4 0x141fb0070  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hkbModifier_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// src: RTTI (class key)
class hkbModifier;

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkbModifier*>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hkbModifier*>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_hkbModifier_ctor

// @f4 0x141fb0230  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkbGenerateNodesJob_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hkbGenerateNodesJob_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hkbGenerateNodesJob_pushBack(Allocator& alloc, const Element& t) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(alloc,this,sizeof(Element));
 ConstructWithCopy(data+count,1,t);
 ++count;
}
}   // namespace ns_hkArrayBase_hkbGenerateNodesJob_pushBack

// @f4 0x141fb0280  Havok/behavior/behavior/multithreaded/cpu/hkbCpuBehaviorJob.cpp:354
namespace ns_addAttributesToJob {
// Shared state hanging off the source object at 0xc8; its count sits at 0x18 and the
// pointer kept beside it at 0x10.
struct hkbBehaviorGraphData {
    uint64_t unk00;
    uint64_t unk08;
    void* m_attributeDefaults_m_data;
    int32_t m_attributeDefaults_m_size;
};

// The source object: a shared-data pointer at 0xc8.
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
    uint64_t m_uniqueIdPool_m_data;
    uint64_t unk98;
    uint64_t m_idToStateMachineTemplateMap;
    uint64_t m_mirroredExternalIdMap_m_data;
    uint64_t unkB0;
    uint64_t m_pseudoRandomGenerator;
    uint64_t m_rootGenerator;
    hkbBehaviorGraphData* m_data;
};

// The target object: a pending pointer at 0x60 and a pending count at 0x76.
struct hkbGenerateNodesJob {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_behaviorGenerateData;
    uint64_t unk18;
    uint64_t m_characterInfo;
    uint64_t m_nodeSetups;
    uint64_t m_tracksTemplate;
    uint64_t m_variableAndAttributeSetups;
    uint64_t m_intermediateOutputTracksBufferCpu;
    uint64_t m_intermediateOutputSizesSpu;
    uint64_t m_intermediateOutputTracksBufferOffsetCpu;
    uint64_t m_childrenIndices;
    void* m_attributes;
    uint64_t unk68;
    uint32_t unk70;
    uint16_t m_numVariableAndAttributeSetups;
    uint16_t m_numAttributes;
};

int hkbBehaviorGraph_getNumAttributes(hkbBehaviorGraph* source);

// Takes the count the source object reports and, while the target holds no pending
// pointer yet, records the count and the pointer stored beside it.
void addAttributesToJob(hkbGenerateNodesJob& job, hkbBehaviorGraph* behavior)
{
    int32_t count = hkbBehaviorGraph_getNumAttributes(behavior);
    if (count != 0 && job.m_attributes == 0) {
        job.m_numAttributes = static_cast<uint16_t>(count);
        job.m_attributes = behavior->m_data->m_attributeDefaults_m_data;
    }
}
}   // namespace ns_addAttributesToJob

// @f4 0x141fb02e0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkbGenerateNodesJob_hkContainerHeapAllocator_pushBack {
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
}   // namespace ns_hkArray_hkbGenerateNodesJob_hkContainerHeapAllocator_pushBack
