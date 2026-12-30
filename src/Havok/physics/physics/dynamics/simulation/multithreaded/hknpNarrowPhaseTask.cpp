// Functions of Havok/physics/physics/dynamics/simulation/multithreaded/hknpNarrowPhaseTask in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include "shared/Less.h"
#include "hknpCollisionTypes.h"
#include "types/hkThreadLocalBlockStreamAllocator.h"

// @f4 0x1418f9c70  Havok/physics/physics/dynamics/simulation/multithreaded/hknpNarrowPhaseTask.cpp:339
namespace ns_hknpNarrowPhaseTask_ThreadOutput_init {
// src: PC_PDB_2019 0x1418f9c70 (Havok/Physics/.../hknpNarrowPhaseTask.cpp)
// hknpNarrowPhaseTask::ThreadOutput::init: marks the output initialized and opens its block streams on the
// thread's heap allocator; the cross-grid streams only for cross-grid input.


namespace hkBlockStreamBase
{
    // src: Havok (hkBlockStreamBase::Stream, reduced to the call this function makes)
    class Stream
    {
    public:
        void initBlockStream(hkThreadLocalBlockStreamAllocator* tlAllocator, bool zeroNewBlocks);

    private:
        char m_storage[0x100];
    };
}

template <typename T>
class hkBlockStream : public hkBlockStreamBase::Stream
{
};

class hknpCollisionCacheStream : public hkBlockStream<hknpCollisionCache>
{
};


struct hknpNarrowPhaseTask
{
    enum InputType
    {
        INPUT_TYPE_REGULAR = 0,
        INPUT_TYPE_CROSS_GRID = 1
    };

    struct ThreadOutput
    {
        void init(const hknpSimulationThreadContext& threadContext, InputType inputType);

        hknpCollisionCacheStream m_cacheStream;                  // 000
        hknpCollisionCacheStream m_childCacheStream;             // 100
        hknpCollisionCacheStream m_inactiveCacheStream;          // 200
        hknpCollisionCacheStream m_inactiveChildCacheStream;     // 300
        hknpCollisionCacheStream m_crossGridCacheStream;         // 400
        hknpCollisionCacheStream m_crossGridChildCacheStream;    // 500
        hkBlockStream<unsigned char> m_crossGridJacobianStream;  // 600
        bool m_isInitialized;                                    // 700
    };
};

void hknpNarrowPhaseTask::ThreadOutput::init(const hknpSimulationThreadContext& threadContext, InputType inputType)
{
    m_isInitialized = true;
    m_cacheStream.initBlockStream(threadContext.m_heapAllocator, true);
    m_childCacheStream.initBlockStream(threadContext.m_heapAllocator, true);
    m_inactiveCacheStream.initBlockStream(threadContext.m_heapAllocator, false);
    m_inactiveChildCacheStream.initBlockStream(threadContext.m_heapAllocator, false);
    if (inputType == INPUT_TYPE_CROSS_GRID)
    {
        m_crossGridCacheStream.initBlockStream(threadContext.m_heapAllocator, false);
        m_crossGridChildCacheStream.initBlockStream(threadContext.m_heapAllocator, false);
        m_crossGridJacobianStream.initBlockStream(threadContext.m_jacobianAllocator, inputType != 0);
    }
}
}   // namespace ns_hknpNarrowPhaseTask_ThreadOutput_init

// @f4 0x1418f9d40  Havok/physics/physics/dynamics/simulation/multithreaded/hknpNarrowPhaseTask.cpp:355
extern void hkBlockStreamBase_Stream_clear(uint64_t, uint64_t);

void hknpNarrowPhaseTask_ThreadOutput_clear(int64_t self,int64_t threadContext,int inputType)
{
  hkBlockStreamBase_Stream_clear((uint64_t)(self), (uint64_t)(*(uint64_t *)(threadContext + 0x278)));
  hkBlockStreamBase_Stream_clear((uint64_t)(self + 0x200), (uint64_t)(*(uint64_t *)(threadContext + 0x278)));
  hkBlockStreamBase_Stream_clear((uint64_t)(self + 0x100), (uint64_t)(*(uint64_t *)(threadContext + 0x278)));
  hkBlockStreamBase_Stream_clear((uint64_t)(self + 0x300), (uint64_t)(*(uint64_t *)(threadContext + 0x278)));
  if (inputType == 1) {
    hkBlockStreamBase_Stream_clear((uint64_t)(self + 0x400), (uint64_t)(*(uint64_t *)(threadContext + 0x278)));
    hkBlockStreamBase_Stream_clear((uint64_t)(self + 0x500), (uint64_t)(*(uint64_t *)(threadContext + 0x278)));
    hkBlockStreamBase_Stream_clear((uint64_t)(self + 0x600), (uint64_t)(*(uint64_t *)(threadContext + 0x280)));
  }
  return;
}

// @f4 0x1418fb1d0  Havok/physics/physics/dynamics/simulation/multithreaded/hknpNarrowPhaseTask.cpp:201
namespace ns_hknpNarrowPhaseTask_getName {
struct hknpNarrowPhaseTask
{
    uint8_t unk00[0xc0];
    int m_inputType;
};

void hkStringBuf_operator_assign_char(void* target, const char* name);

void hknpNarrowPhaseTask_getName(hknpNarrowPhaseTask* self, void* nameOut)
{
    const char* name = self->m_inputType == 1 ? "Collide Existing Pairs" : "Collide New Pairs";
    hkStringBuf_operator_assign_char(nameOut, name);
}
}   // namespace ns_hknpNarrowPhaseTask_getName

// @f4 0x1418fb200  Havok/common/base/container/array/hkArrayUtil.inl:15
void hkArrayUtil_construct_hknpNarrowPhaseTask_ExistingPairsSubTask(int64_t t,int n)
{
  int64_t value1;

  value1 = (int64_t)n;
  if (0 < n) {
    do {
      if (t != 0) {
        *(uint32_t *)(t + 0xc) = 0;
      }
      t = t + 0x20;
      value1 = value1 + -1;
    } while (value1 != 0);
  }
  return;
}

// @f4 0x1418fb230  Havok/common/base/container/array/hkArrayUtil.inl:15
namespace ns_hkArrayUtil_construct_hknpNarrowPhaseTask_ThreadOutput {
// src: PC_PDB_2019 0x1418fb230
struct ArrayHeader {
    void** data;
    int size;
    unsigned capacity;
    ArrayHeader(void** buffer) : data(buffer), size(0), capacity(0x80000018) {}
};
struct InlineBlocks : ArrayHeader {
    char arrayState[16];
    void* localBlocks[24];
    InlineBlocks() : ArrayHeader(localBlocks) {}
};
struct __declspec(align(16)) BlockStream { char streamState[32]; InlineBlocks blocks;
};
struct hknpNarrowPhaseTask {
    struct ThreadOutput {
        BlockStream cacheStream, childCacheStream, inactiveCacheStream, inactiveChildCacheStream;
        BlockStream crossGridCacheStream, crossGridChildCacheStream, crossGridJacobianStream;
        bool initialized;
        ThreadOutput() : initialized(false) {}
    };
};
namespace hkTrait { template<int> struct TraitBool {}; }
class hkArrayUtil {
public:
    template<class T> static void construct(T*,int,hkTrait::TraitBool<0>);
};
template<> void hkArrayUtil::construct<hknpNarrowPhaseTask::ThreadOutput>(hknpNarrowPhaseTask::ThreadOutput* output,int count,hkTrait::TraitBool<0>) {
    for (int i=0;i<count;++i) new (output+i) hknpNarrowPhaseTask::ThreadOutput;
}
}   // namespace ns_hkArrayUtil_construct_hknpNarrowPhaseTask_ThreadOutput

// @f4 0x1418fb330  Havok/common/base/algorithm/sort/hkSort.h:190
namespace ns_hkAlgorithm_quickSort_hknpNarrowPhaseTask_ExistingPairsSubTask {
// addr: 0x1418fb330
// src: reasoned name

struct ExistingPairsSubTask
{
};

extern "C" void hkAlgorithm_quickSortRecursive_hknpNarrowPhaseTask(ExistingPairsSubTask* arr, int low, int high, Less comp);

void hkAlgorithm_quickSort_hknpNarrowPhaseTask_ExistingPairsSubTask(ExistingPairsSubTask* pArr, int iSize)
{
    Less comp = {};
    if (iSize > 1)
        hkAlgorithm_quickSortRecursive_hknpNarrowPhaseTask(pArr, 0, iSize - 1, comp);
}
}   // namespace ns_hkAlgorithm_quickSort_hknpNarrowPhaseTask_ExistingPairsSubTask

// @f4 0x1418fb350  Havok/common/base/algorithm/sort/hkSort.inl:143
namespace ns_hkAlgorithm_quickSort_hknpNarrowPhaseTask {
// src: PC_PDB_2019 0x1418fb350
// hkAlgorithm::quickSort<hknpNarrowPhaseTask::ExistingPairsSubTask, hkAlgorithm::less<hknpNarrowPhaseTask::ExistingPairsSubTask>>
// Sorts the array with the given comparison.

namespace hkAlgorithm
{

template <class T>
class less
{
};

template <class T, class LESS>
void quickSortRecursive(T* pArr, int iLeft, int iRight, LESS cmpLess);

template <class T, class LESS>
void quickSort(T* pArr, int iSize, LESS cmpLess)
{
	if (iSize > 1)
	{
		quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
	}
}

}   // namespace hkAlgorithm

class hknpNarrowPhaseTask
{
public:
	struct ExistingPairsSubTask
	{
	};
};

template void hkAlgorithm::quickSort<hknpNarrowPhaseTask::ExistingPairsSubTask, hkAlgorithm::less<hknpNarrowPhaseTask::ExistingPairsSubTask>>(hknpNarrowPhaseTask::ExistingPairsSubTask* pArr, int iSize, hkAlgorithm::less<hknpNarrowPhaseTask::ExistingPairsSubTask> cmpLess);
}   // namespace ns_hkAlgorithm_quickSort_hknpNarrowPhaseTask

// @f4 0x1418fb370  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_hknpNarrowPhaseTask {
// src: PC_PDB_2019 0x1418fb370


struct hknpLinkUniqueId {};
class hkBlockStreamBase { public: class __declspec(align(16)) Range { public: __m128i m_vec; }; };
class hknpNarrowPhaseTask { public: struct __declspec(align(16)) ExistingPairsSubTask {
    hkBlockStreamBase::Range m_crossGridJacobianRange;
    int m_relativeCost;
    hkHandle<uint8_t, 255, hknpLinkUniqueId> m_linkIndex;
    uint8_t m_cellIndex;
    __forceinline bool operator<(const ExistingPairsSubTask& o) const { return m_relativeCost > o.m_relativeCost; }
}; };

namespace hkAlgorithm {
template <typename T> class less { public: __forceinline int operator()(const T& a, const T& b) const { return (a < b); } };
template <typename T, typename L> void quickSortRecursive(T* pArr, int d, int h, L cmpLess);
}
typedef hkAlgorithm::less<hknpNarrowPhaseTask::ExistingPairsSubTask> CmpFn_t;
template <>
void hkAlgorithm::quickSortRecursive<hknpNarrowPhaseTask::ExistingPairsSubTask, hkAlgorithm::less<hknpNarrowPhaseTask::ExistingPairsSubTask>>(hknpNarrowPhaseTask::ExistingPairsSubTask* pArr, int d, int h, CmpFn_t cmpLess) {
    int i, j;
    __declspec(align(16)) hknpNarrowPhaseTask::ExistingPairsSubTask str;
begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];
    do {
        while (cmpLess(pArr[j], str)) { j++; }
        while (cmpLess(str, pArr[i])) { i--; }
        if (i >= j) {
            if (i != j) {
                hknpNarrowPhaseTask::ExistingPairsSubTask* pi = pArr + i;
                hknpNarrowPhaseTask::ExistingPairsSubTask* pj = pArr + j;
                __declspec(align(16)) hknpNarrowPhaseTask::ExistingPairsSubTask zal;
                zal = *pi; *pi = *pj; *pj = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);
    if (d < i) { quickSortRecursive(pArr, d, i, cmpLess); }
    if (j < h) { d = j; goto begin; }
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hknpNarrowPhaseTask

// @f4 0x1418fb4f0  Havok/physics/physics/dynamics/simulation/multithreaded/hknpNarrowPhaseTask.h:118
namespace ns_hknpNarrowPhaseTask_ThreadOutput_ctor {
struct Stream
{
    uint8_t pad0[0x20];
    void* allocator;
    uint32_t count;
    uint32_t capacity;
    uint8_t pad30[0x10];
    uint8_t inplace[0xc0];

    void init()
    {
        count = 0;
        capacity = 0x80000018;
        allocator = inplace;
    }
};

struct ThreadOutput
{
    Stream m_cacheStream;
    Stream m_childCacheStream;
    Stream m_inactiveCacheStream;
    Stream m_inactiveChildCacheStream;
    Stream m_crossGridCacheStream;
    Stream m_crossGridChildCacheStream;
    Stream m_crossGridJacobianStream;
    uint8_t m_isInitialized;

    ThreadOutput* hknpNarrowPhaseTask_ThreadOutput_ctor();
};

ThreadOutput* ThreadOutput::hknpNarrowPhaseTask_ThreadOutput_ctor()
{
    m_cacheStream.init();
    m_childCacheStream.init();
    m_inactiveCacheStream.init();
    m_inactiveChildCacheStream.init();
    m_crossGridCacheStream.init();
    m_crossGridChildCacheStream.init();
    m_crossGridJacobianStream.init();
    m_isInitialized = 0;
    return this;
}
}   // namespace ns_hknpNarrowPhaseTask_ThreadOutput_ctor

// @f4 0x1418fb5d0  Havok/physics/physics/dynamics/simulation/multithreaded/hknpNarrowPhaseTask.cpp:212
namespace ns_hknpNarrowPhaseWriters_ctor {
struct hknpNarrowPhaseWriters;

struct hknpNarrowPhaseWriters
{
    void* m_cacheWriter_m_blockStream; // +0x0
    uint8_t pad8[0x20];
    void* m_childCacheWriter_m_blockStream; // +0x28
    uint8_t pad30[0x20];
    void* m_inactiveCacheWriter_m_blockStream; // +0x50
    uint8_t pad58[0x20];
    void* m_inactiveChildCacheWriter_m_blockStream; // +0x78
    uint8_t pad80[0x20];
    void* m_movingJacobianWriter_m_blockStream; // +0xa0
    uint8_t pada8[0x20];
    void* m_movingJacobianWriter_m_solveStateInfo; // +0xc8
    void* m_fixedJacobianWriter_m_blockStream; // +0xd0
    uint8_t padd8[0x20];
    void* m_fixedJacobianWriter_m_solveStateInfo; // +0xf8
    void* m_activePairWriter_m_blockStream; // +0x100
    uint8_t pad108[0x20];
    void* m_crossGridCacheWriter_m_blockStream; // +0x128
    uint8_t pad130[0x20];
    void* m_crossGridChildCacheWriter_m_blockStream; // +0x150
    uint8_t pad158[0x20];
    void* m_crossGridJacobianWriter_m_blockStream; // +0x178
    uint8_t pad180[0x20];
    void* m_crossGridJacobianWriter_m_solveStateInfo; // +0x1a0
};

void hknpNarrowPhaseWriters_init(hknpNarrowPhaseWriters*, void*, void*, void*, int);

void* hknpNarrowPhaseWriters_ctor(hknpNarrowPhaseWriters* apArg1, void* threadContext, void* threadData, void* threadOutput, int inputType)
{
    apArg1->m_cacheWriter_m_blockStream = 0;
    apArg1->m_childCacheWriter_m_blockStream = 0;
    apArg1->m_inactiveCacheWriter_m_blockStream = 0;
    apArg1->m_inactiveChildCacheWriter_m_blockStream = 0;
    apArg1->m_movingJacobianWriter_m_blockStream = 0;
    apArg1->m_movingJacobianWriter_m_solveStateInfo = 0;
    apArg1->m_fixedJacobianWriter_m_blockStream = 0;
    apArg1->m_fixedJacobianWriter_m_solveStateInfo = 0;
    apArg1->m_activePairWriter_m_blockStream = 0;
    apArg1->m_crossGridCacheWriter_m_blockStream = 0;
    apArg1->m_crossGridChildCacheWriter_m_blockStream = 0;
    apArg1->m_crossGridJacobianWriter_m_blockStream = 0;
    apArg1->m_crossGridJacobianWriter_m_solveStateInfo = 0;
    hknpNarrowPhaseWriters_init(apArg1, threadContext, threadData, threadOutput, inputType);
    return apArg1;
}
}   // namespace ns_hknpNarrowPhaseWriters_ctor

// @f4 0x1418fb640  Havok/physics/physics/dynamics/simulation/multithreaded/hknpNarrowPhaseTask.cpp:220
namespace ns_hknpNarrowPhaseWriters_dtor {
class hkBlockStreamBase {
public:
    class Stream;
    class Block;

    class Writer {
    public:
        void finalize();

        Stream* m_blockStream;       // +0x00
        Block* m_currentBlock;       // +0x08
        int m_currentByteLocation;   // +0x10
        int m_currentBlockNumElems;  // +0x14
        void* m_finalizedOrAccess;   // +0x18
        void* unk20;                 // +0x20
    };
};

class hknpCollisionCacheWriter : public hkBlockStreamBase::Writer {};

class hknpCdPairWriter : public hkBlockStreamBase::Writer {};

class hknpCsContactJacWriter : public hkBlockStreamBase::Writer {
public:
    void* unk28; // +0x28
};

struct hknpNarrowPhaseWriters {
    ~hknpNarrowPhaseWriters();

    hknpCollisionCacheWriter m_cacheWriter;                // +0x000
    hknpCollisionCacheWriter m_childCacheWriter;           // +0x028
    hknpCollisionCacheWriter m_inactiveCacheWriter;        // +0x050
    hknpCollisionCacheWriter m_inactiveChildCacheWriter;   // +0x078
    hknpCsContactJacWriter m_movingJacobianWriter;         // +0x0A0
    hknpCsContactJacWriter m_fixedJacobianWriter;          // +0x0D0
    hknpCdPairWriter m_activePairWriter;                   // +0x100
    hknpCollisionCacheWriter m_crossGridCacheWriter;       // +0x128
    hknpCollisionCacheWriter m_crossGridChildCacheWriter;  // +0x150
    hknpCsContactJacWriter m_crossGridJacobianWriter;      // +0x178
};

// Finalizes every writer; the cross-grid writers only when they were set up.
hknpNarrowPhaseWriters::~hknpNarrowPhaseWriters() // src: PC_PDB_2019 0x1418fb640
{
    if (m_crossGridCacheWriter.m_blockStream) {
        m_crossGridCacheWriter.finalize();
        m_crossGridChildCacheWriter.finalize();
        m_crossGridJacobianWriter.finalize();
    }
    m_cacheWriter.finalize();
    m_childCacheWriter.finalize();
    m_inactiveCacheWriter.finalize();
    m_inactiveChildCacheWriter.finalize();
    m_movingJacobianWriter.finalize();
    m_fixedJacobianWriter.finalize();
    m_activePairWriter.finalize();
}
}   // namespace ns_hknpNarrowPhaseWriters_dtor

// @f4 0x1418fb790  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hknpNarrowPhaseTask_ExistingPairsSubTask_reserve {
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

LocalHashSlot* hkArrayBase_hknpNarrowPhaseTask_ExistingPairsSubTask_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hknpNarrowPhaseTask_ExistingPairsSubTask_reserve

// @f4 0x1418fb7e0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hknpNarrowPhaseTask_ThreadOutput_reserve {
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

LocalHashSlot* hkArrayBase_hknpNarrowPhaseTask_ThreadOutput_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 0x710);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hknpNarrowPhaseTask_ThreadOutput_reserve

// @f4 0x1418fb830  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hknpNarrowPhaseTask_ThreadOutput_setSize {
extern "C" void hknpNarrowPhaseTask_ThreadOutput_dtor(void*);
extern "C" void hknpNarrowPhaseTask_ThreadOutput_ctor(void*);
hkResult hkArrayUtil_reserve(hkMemoryAllocator& a, void* arr, int reqElem, int sizeElem);

struct ThreadOutput
{
    uint8_t data[0x710];
    ThreadOutput() { hknpNarrowPhaseTask_ThreadOutput_ctor(this); }
    ~ThreadOutput() { hknpNarrowPhaseTask_ThreadOutput_dtor(this); }
};

struct ArrayBase
{
    ThreadOutput* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkArrayBase_hknpNarrowPhaseTask_ThreadOutput_setSize(hkMemoryAllocator& alloc, int n);
};

static inline void destruct(ThreadOutput* t, int n)
{
    for (int i = n - 1; i >= 0; --i)
    {
        t[i].~ThreadOutput();
    }
}

static inline void construct(ThreadOutput* t, int n)
{
    for (int i = 0; i < n; ++i)
    {
        new (&t[i]) ThreadOutput();
    }
}

void ArrayBase::hkArrayBase_hknpNarrowPhaseTask_ThreadOutput_setSize(hkMemoryAllocator& alloc, int n)
{
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n)
    {
        int cap2 = cap * 2;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil_reserve(alloc, this, newCap, sizeof(ThreadOutput));
    }
    destruct(m_data + n, m_size - n);
    construct(m_data + m_size, n - m_size);
    m_size = n;
}
}   // namespace ns_hkArrayBase_hknpNarrowPhaseTask_ThreadOutput_setSize

// @f4 0x1418fb970  Havok/physics/physics/dynamics/simulation/multithreaded/hknpNarrowPhaseTask.cpp:150
namespace ns_hknpNarrowPhaseTask_createSubTasksForExistingPairs {
namespace hkBlockStreamBase {
struct Block;
struct Range {
  Block *m_startBlock;
  unsigned short m_startByteLocation, m_startBlockNumElements;
  int m_numElements;
  Range() : m_numElements(0) {}
  void clear() {
    m_startBlock = 0;
    m_numElements = 0;
  }
};
}
template <class T> struct hknpGridEntries {
  hkPadSpu<T *> m_entries;
};
class hknpSpaceSplitter : public hkBaseObject {
public:
  struct Link;
  hkArray<Link> m_linksSortedForMultithreadedSolving;
  int m_type, m_numGridCells, m_numLinks;
  static int link(int a, int b) { return a + ((short(b) * short(b + 1)) >> 1); }
};
class hknpWorld : public hkReferencedObject {
public:
  char m_worldSettings[0x160];
  hknpSpaceSplitter *m_spaceSplitter;
};
class hknpSimulationThreadContext {
public:
  hkPadSpu<hknpWorld *> m_world;
};
class hknpSimulationContext {
public:
  hknpSimulationThreadContext *getThreadContext();
};
template <class T> struct hknpGrid {
  hkArray<T> m_entries;
};
class hknpCollisionCacheManager {
public:
  struct CacheStream {
    unsigned char storage[256];
  };
  CacheStream m_cacheStream, m_childCacheStream, m_mergeCacheStream, m_mergeChildCacheStream;
  CacheStream m_newCacheStream, m_newChildCacheStream, m_inactiveCacheStream,
      m_inactiveChildCacheStream;
  CacheStream m_newUserCacheStream, m_newUserChildCacheStream, m_crossGridCacheStream,
      m_crossGridChildCacheStream;
  struct BodyPair;
  hkArray<BodyPair> m_forcedNewBodyPairs;
  hknpGrid<hkBlockStreamBase::Range> m_cacheGrid, m_mergeCacheGrid, m_inactiveCacheGrid;
};
namespace hkAlgorithm {
template <class T> class less {};
}
class hknpSolverData;
class hknpCollisionCacheStream;
class hknpNarrowPhaseTask {
public:
  typedef hkHandle<unsigned char, 255, struct hknpLinkUniqueId> LinkId;
  struct __declspec(align(16)) ExistingPairsSubTask {
    hkBlockStreamBase::Range m_crossGridJacobianRange;
    int m_relativeCost;
    LinkId m_linkIndex;
    unsigned char m_cellIndex;
  };

protected:
  char m_taskAndSharedData[200];
  hkArray<ExistingPairsSubTask> m_existingPairsSubTasks;
  struct NewPairSubTask;
  struct ThreadOutput;
  hkArray<NewPairSubTask> m_newPairSubTasks;
  hkPadSpu<unsigned> m_currentSubTaskIndex;
  hkPadSpu<unsigned *> m_currentSubTaskIndexPpu;
  hkArray<ThreadOutput> m_threadOutputs;
  hknpSolverData* m_solverData;
  hknpCollisionCacheStream* m_cacheStreamIn;
  hknpCollisionCacheStream* m_childCacheStreamIn;
  unsigned char m_firstThread;
  hkBool m_runOnPpu, m_waitForCacheDeactivation;
  hknpGridEntries<hkBlockStreamBase::Range> m_cacheGridIn, m_cacheGridIn2;
  hknpCollisionCacheStream* m_cacheStreamIn2;
  hknpCollisionCacheStream* m_childCacheStreamIn2;
  hknpGridEntries<hkBlockStreamBase::Range> m_cacheGridOut, m_inactiveCacheGridOut;
  void createSubTasksForExistingPairs(hknpSimulationContext &, hknpCollisionCacheManager &);
};
extern void hkAlgorithm_quickSortRecursive_hknpNarrowPhaseTask(hknpNarrowPhaseTask::ExistingPairsSubTask *, int, int,
                          hkAlgorithm::less<hknpNarrowPhaseTask::ExistingPairsSubTask>);
namespace hkAlgorithm {
template <class T, class Compare> inline void quickSort(T *array, int count, Compare compare) {
  if (count > 1)
    hkAlgorithm_quickSortRecursive_hknpNarrowPhaseTask(array, 0, count - 1, compare);
}
}
// src: PC_PDB_2019 0x1418fb970
void hknpNarrowPhaseTask::createSubTasksForExistingPairs(hknpSimulationContext &simulationContext,
                                                         hknpCollisionCacheManager &cacheManager) {
  hknpWorld *world = simulationContext.getThreadContext()->m_world;
  const hknpSpaceSplitter *splitter = world->m_spaceSplitter;
  hknpGrid<hkBlockStreamBase::Range> *merge = &cacheManager.m_mergeCacheGrid;
  hknpGrid<hkBlockStreamBase::Range> *cache = &cacheManager.m_cacheGrid;
  hkArray<hkBlockStreamBase::Range> &inactive = cacheManager.m_inactiveCacheGrid.m_entries;
  int links = splitter->m_numLinks;
  inactive.setSize(links);
  for (int i = 0; i < inactive.getSize(); ++i)
    inactive[i].clear();
  m_inactiveCacheGridOut.m_entries = inactive.begin();
  if (cache) {
    m_cacheGridIn.m_entries = cache->m_entries.begin();
    m_cacheGridOut.m_entries = cache->m_entries.begin();
  }
  if (merge)
    m_cacheGridIn2.m_entries = merge->m_entries.begin();
  m_existingPairsSubTasks.reserve(links);
  for (int a = 0; a < splitter->m_numGridCells; ++a) {
    for (int b = a; b < splitter->m_numGridCells; ++b) {
      int link = splitter->link(a, b);
      const hkBlockStreamBase::Range &first = m_cacheGridIn.m_entries[link];
      const hkBlockStreamBase::Range &second = m_cacheGridIn2.m_entries[link];
      int count = first.m_numElements + second.m_numElements;
      if (count > 0) {
        ExistingPairsSubTask &task = *m_existingPairsSubTasks.expandByUnchecked(1);
        task.m_linkIndex = LinkId(link);
        task.m_cellIndex = static_cast<unsigned char>(a == b ? a : 255);
        task.m_relativeCost = 10 * count;
      }
    }
  }
  hkAlgorithm::quickSort(m_existingPairsSubTasks.begin(), m_existingPairsSubTasks.getSize(),
                         hkAlgorithm::less<ExistingPairsSubTask>());
}
}   // namespace ns_hknpNarrowPhaseTask_createSubTasksForExistingPairs

// @f4 0x1418fbbc0  Havok/physics/physics/dynamics/simulation/hknpSimulationThreadContext.inl:58
namespace ns_hknpSimulationThreadContext_endCommandsManual {
struct hkBlockStreamBase {
	struct Block;
	struct Stream {
		uint64_t vtable;
		int numTotalElements;
	};
	class Writer {
	public:
		Stream* stream;
		Block* currentBlock;
		uint16_t currentByteLocation;
		uint16_t pad1;
		int currentBlockNumElements;
	};
	struct __declspec(align(16)) Range {
		void setEndPoint(const Writer* __restrict writer);
		Block* block;
		uint16_t startByteOffset;
		uint16_t startBlockNumElements;
		int numElements;
	};
	struct LinkedRange : Range {
		LinkedRange* next;
	};
};

struct hkBlockStreamCommandWriter {
	uint64_t vtable;
	uint64_t reserved;
	hkBlockStreamBase::Writer writer;
};

struct hknpSimulationThreadContext {
	void endCommandsManual(hkBlockStreamBase::LinkedRange* rangeOut) const;
	uint64_t m_world[116];
	hkBlockStreamCommandWriter* m_commandWriter;
	uint64_t m_commandGrid;
	mutable hkBlockStreamBase::LinkedRange m_currentGridEntryRange;
};

// src: PC_PDB_2019 0x1418fbbc0
void hknpSimulationThreadContext::endCommandsManual(hkBlockStreamBase::LinkedRange* rangeOut) const
{
		hkBlockStreamBase::LinkedRange& range = m_currentGridEntryRange;
	range.setEndPoint(&m_commandWriter->writer);
	*rangeOut = range;
	const hkBlockStreamBase::Writer& w = m_commandWriter->writer;
	uint16_t byteLocation = w.currentByteLocation;
	uint16_t blockNumElements = w.currentBlockNumElements;
	int numElements = -(w.stream->numTotalElements + w.currentBlockNumElements);
	range.block = w.currentBlock;
	range.startByteOffset = byteLocation;
	range.startBlockNumElements = blockNumElements;
	range.numElements = numElements;
}
}   // namespace ns_hknpSimulationThreadContext_endCommandsManual

// @f4 0x1418fbc80  Havok/physics/physics/dynamics/simulation/multithreaded/hknpNarrowPhaseTask.cpp:260
namespace ns_hknpNarrowPhaseWriters_init {
struct hknpNarrowPhaseWriters;
struct ThreadData;
struct ThreadOutput;


struct hknpNarrowPhaseWriters
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
    uint8_t pad29[0x27];
    unsigned char m50; // +0x50
    uint8_t pad51[0x27];
    unsigned char m78; // +0x78
    uint8_t pad79[0x27];
    unsigned char ma0; // +0xa0
    uint8_t pada1[0x2f];
    unsigned char md0; // +0xd0
    uint8_t padd1[0x2f];
    unsigned char m100; // +0x100
    uint8_t pad101[0x27];
    unsigned char m128; // +0x128
    uint8_t pad129[0x27];
    unsigned char m150; // +0x150
    uint8_t pad151[0x27];
    unsigned char m178; // +0x178
    void init(const hknpSimulationThreadContext& apArg2, ThreadData* apArg3, ThreadOutput* apArg4, int apArg5);
};

struct ThreadData
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
    uint8_t pad101[0xff];
    unsigned char m200; // +0x200
};

struct ThreadOutput
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
    uint8_t pad101[0xff];
    unsigned char m200; // +0x200
    uint8_t pad201[0xff];
    unsigned char m300; // +0x300
    uint8_t pad301[0xff];
    unsigned char m400; // +0x400
    uint8_t pad401[0xff];
    unsigned char m500; // +0x500
    uint8_t pad501[0xff];
    unsigned char m600; // +0x600
};

void* hkBlockStreamBase_Writer_setToEndOfStream(void*, void*, void*);

void hknpNarrowPhaseWriters::init(const hknpSimulationThreadContext& threadContext, ThreadData* threadData, ThreadOutput* threadOutput, int inputType)
{
    hkBlockStreamBase_Writer_setToEndOfStream(&m100, threadContext.m_tempAllocator, threadData);
    hkBlockStreamBase_Writer_setToEndOfStream(&ma0, threadContext.m_jacobianAllocator, &threadData->m100);
    hkBlockStreamBase_Writer_setToEndOfStream(&md0, threadContext.m_jacobianAllocator, &threadData->m200);
    hkBlockStreamBase_Writer_setToEndOfStream(this, threadContext.m_heapAllocator, threadOutput);
    hkBlockStreamBase_Writer_setToEndOfStream(&m28, threadContext.m_heapAllocator, &threadOutput->m100);
    hkBlockStreamBase_Writer_setToEndOfStream(&m50, threadContext.m_heapAllocator, &threadOutput->m200);
    hkBlockStreamBase_Writer_setToEndOfStream(&m78, threadContext.m_heapAllocator, &threadOutput->m300);
    if (inputType == 1)
    {
        hkBlockStreamBase_Writer_setToEndOfStream(&m178, threadContext.m_jacobianAllocator, &threadOutput->m600);
        hkBlockStreamBase_Writer_setToEndOfStream(&m128, threadContext.m_heapAllocator, &threadOutput->m400);
        hkBlockStreamBase_Writer_setToEndOfStream(&m150, threadContext.m_heapAllocator, &threadOutput->m500);
    }
}
}   // namespace ns_hknpNarrowPhaseWriters_init

// @f4 0x1418fbdb0  Havok/physics/physics/dynamics/simulation/multithreaded/hknpNarrowPhaseTask.cpp:511
namespace ns_hknpNarrowPhaseTask_processExistingPairsSubTask {
class hknpSolverData;
class hknpCollideTimers;
class hknpCollisionCacheStream;
struct hknpCsContactJacInjector;

namespace hkBlockStreamBase {
    struct Block;

    class Stream {
    public:
        void* m_allocator;
        int m_numTotalElements;
        uint8_t pad[0xf0];
    };

    class Writer {
    public:
        Stream* m_blockStream;
        Block* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;
        hkThreadLocalBlockStreamAllocator* m_tlAllocator;
        uint8_t m_finalized;
        uint8_t pad[3];
        int m_accessSize;

        __forceinline void* reserve(int numBytes) {
            if (m_currentByteLocation + numBytes <= BLOCK_DATA_SIZE) {
                return reinterpret_cast<uint8_t*>(m_currentBlock) + BLOCK_HEADER_SIZE + m_currentByteLocation;
            }
            return allocateAndAccessNewBlock();
        }

        __forceinline void advance(int numBytes) {
            m_currentByteLocation += numBytes;
            m_currentBlockNumElems++;
        }

        enum { BLOCK_HEADER_SIZE = 0x20, BLOCK_DATA_SIZE = 0xfe0 };

    protected:
        void* allocateAndAccessNewBlock();
    };

    class __declspec(align(16)) Range {
    public:
        Range() : m_numElements(0) {}

        void setStartPoint(const Writer* writer) {
            uint16_t byteLoc = static_cast<uint16_t>(writer->m_currentByteLocation);
            Block* block = writer->m_currentBlock;
            uint16_t blockNumElems = static_cast<uint16_t>(writer->m_currentBlockNumElems);
            int total = writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems;
            m_startBlock = block;
            m_startByteLocation = byteLoc;
            m_startBlockNumElements = blockNumElems;
            m_numElements = -total;
        }

        __forceinline void setStartPointForCollide(const Writer* __restrict writer) {
            Block* block = writer->m_currentBlock;
            uint16_t byteLoc = static_cast<uint16_t>(writer->m_currentByteLocation);
            uint16_t blockNumElems = static_cast<uint16_t>(writer->m_currentBlockNumElems);
            int numElements = -(writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems);
            m_startBlock = block;
            m_startByteLocation = byteLoc;
            m_startBlockNumElements = blockNumElems;
            m_numElements = numElements;
        }

        __forceinline void setStartPointAfterCollide(const Writer* __restrict writer) {
            Block* block = writer->m_currentBlock;
            uint16_t byteLoc = static_cast<uint16_t>(writer->m_currentByteLocation);
            uint16_t blockNumElems = static_cast<uint16_t>(writer->m_currentBlockNumElems);
            int numElements = -(writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems);
            m_startBlock = block;
            m_startByteLocation = byteLoc;
            m_startBlockNumElements = blockNumElems;
            m_numElements = numElements;
        }

        void setEndPoint(const Writer* __restrict writer);

        Block* m_startBlock;
        uint16_t m_startByteLocation;
        uint16_t m_startBlockNumElements;
        int m_numElements;
    };

    class __declspec(align(16)) LinkedRange : public Range {
    public:
        LinkedRange() : m_next(0) {}
        LinkedRange* m_next;
        void* m_pad;
    };

    class Reader {
    public:
        uint8_t pad0[8];
        Block* m_currentBlock;
        uint8_t pad1[8];
    };

    class Consumer : public Reader {
    public:
        void setToRange(
            hkThreadLocalBlockStreamAllocator* allocator,
            Stream* blockStream,
            Stream* blockStreamPpu,
            const Range* range);

        Stream* m_blockStream;
        int m_numElementsToFreeInThisBlock;
        int pad;
        hkThreadLocalBlockStreamAllocator* m_allocator;
    };
}

class hknpCollisionCacheConsumer : public hkBlockStreamBase::Consumer {
public:
};

class hknpCollisionCacheWriter : public hkBlockStreamBase::Writer {
public:
};

class hknpCdPairWriter : public hkBlockStreamBase::Writer {
public:
};

class hknpCsContactJacWriter : public hkBlockStreamBase::Writer {
public:
    struct SolveStateInfo {
        int totalBytes;
        int maxNumPoints;
        void clear() {
            totalBytes = 0;
            maxNumPoints = 0;
        }
    };
    SolveStateInfo m_solveStateInfo;
};

class hknpCsJacRange : public hkBlockStreamBase::LinkedRange {
public:
    hknpCsJacRange() : m_solverId(0) {}
    uint8_t m_solverId;
    uint8_t pad[15];
};

class hknpCsJacAndTempsRange : public hknpCsJacRange {
public:
    hkBlockStreamBase::Range m_tempsRange;
};

class hknpCsContactJacRange : public hknpCsJacAndTempsRange {
public:
    hknpCsContactJacRange() {
        m_solveStateInfo.clear();
    }

    void setStartPoint(hknpCsContactJacWriter* writer) {
        hkBlockStreamBase::Range::setStartPoint(writer);
        writer->m_solveStateInfo.clear();
    }

    void setEndPoint(const hknpCsContactJacWriter* writer) {
        hkBlockStreamBase::Range::setEndPoint(writer);
        m_solveStateInfo = writer->m_solveStateInfo;
    }

    hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};

struct hknpNarrowPhaseWriters {
    hknpCollisionCacheWriter m_cacheWriter;
    hknpCollisionCacheWriter m_childCacheWriter;
    hknpCollisionCacheWriter m_inactiveCacheWriter;
    hknpCollisionCacheWriter m_inactiveChildCacheWriter;
    hknpCsContactJacWriter m_movingJacobianWriter;
    hknpCsContactJacWriter m_fixedJacobianWriter;
    hknpCdPairWriter m_activePairWriter;
    hknpCollisionCacheWriter m_crossGridCacheWriter;
    hknpCollisionCacheWriter m_crossGridChildCacheWriter;
    hknpCsContactJacWriter m_crossGridJacobianWriter;
};

class hknpConstraintSolver {
public:
    virtual void pad0() = 0;
    virtual void pad1() = 0;
    virtual void pad2() = 0;
    virtual void pad3() = 0;
    virtual void pad4() = 0;
    virtual void pad5() = 0;
    virtual void pad6() = 0;
    virtual void pad7() = 0;
    virtual void pad8() = 0;
    virtual void pad9() = 0;
    virtual void finalizeJacobians(hknpCsContactJacInjector* const* injectors, int numInjectors) = 0;
};

class hknpModifierManager {
public:
    uint8_t pad[0x568];
    hknpConstraintSolver* m_constraintSolvers[8];
};

class hkBlockStreamCommandWriter {
public:
    uint8_t pad[0x10];
    hkBlockStreamBase::Writer m_writer;
};

template <typename T>
__forceinline void addRange(hkBlockStreamBase::Writer& writer, T& head, const T& range) {
    if (head.m_numElements == 0) {
        head = range;
    } else {
        T* entry = static_cast<T*>(writer.reserve(sizeof(T)));
        *entry = range;
        if (head.m_numElements == 0) {
            head = *entry;
        } else {
            entry->m_next = head.m_next;
            head.m_next = entry;
        }
        writer.advance(sizeof(T));
    }
}

class hknpCommandGrid {
public:
    hkBlockStreamBase::LinkedRange* m_entries;
};

class hknpSimulationThreadContext {
public:
    uint8_t pad0[0x30];
    hknpModifierManager* m_modifierManager;
    uint8_t pad1[0x240];
    hkThreadLocalBlockStreamAllocator* m_heapAllocator;
    uint8_t pad2[0x8];
    hknpCsContactJacInjector* m_jacInjectors[3];
    uint8_t pad3[0x100];
    hkBlockStreamCommandWriter* m_commandWriter;
    hknpCommandGrid* m_commandGrid;
    mutable hkBlockStreamBase::LinkedRange m_currentGridEntryRange;
};

class hknpInternalCollideSharedData {
public:
    uint8_t pad0[0x48];
    hknpCollisionCacheStream* m_cacheStreamInPpu;
    hknpCollisionCacheStream* m_cacheStreamIn2Ppu;
    hknpCollisionCacheStream* m_childCacheStreamInPpu;
    hknpCollisionCacheStream* m_childCacheStreamIn2Ppu;
};

class hknpCollidePipeline {
public:
    static void mergeAndCollide2Streams(
        const hknpSimulationThreadContext& threadContext,
        const hknpInternalCollideSharedData& sharedData,
        int flags,
        hknpCollisionCacheConsumer& cacheConsumer,
        hknpCollisionCacheStream& childCacheStreamIn,
        hknpCollisionCacheStream* childCacheStreamInPpu,
        hknpCollisionCacheConsumer* cacheConsumer2,
        hknpCollisionCacheStream* cacheStream2,
        hknpCollisionCacheStream* childCacheStream2,
        hknpCollisionCacheWriter& cacheWriter,
        hknpCollisionCacheWriter& childCacheWriter,
        hknpCollisionCacheWriter* inactiveCacheWriter,
        hknpCollisionCacheWriter* inactiveChildCacheWriter,
        hknpCollisionCacheWriter* crossGridCacheWriter,
        hknpCollisionCacheWriter* crossGridChildCacheWriter,
        hknpCdPairWriter& activePairWriter,
        hknpCsContactJacInjector* __restrict movingInjector,
        hknpCsContactJacInjector* __restrict fixedInjector,
        hknpCsContactJacInjector* __restrict crossGridInjector,
        hknpCollideTimers* __restrict collideTimers);
};

class hknpSolverData {
public:
    uint8_t pad0[0x10];
    hknpCsContactJacRange* m_jacMovingGrid;
    uint8_t pad1[0x8];
    hknpCsContactJacRange* m_jacFixedGrid;
};

class hknpNarrowPhaseTask {
public:
    struct ExistingPairsSubTask {
        hkBlockStreamBase::Range m_range;
        int m_cost;
        uint8_t m_linkIndex;
        uint8_t m_cellIndex;
    };

    uint8_t pad0[0xc8];
    ExistingPairsSubTask* m_existingPairsSubTasks;
    uint8_t pad1[0x40];
    hknpCollisionCacheStream* m_cacheStreamIn;
    hknpCollisionCacheStream* m_childCacheStreamIn;
    uint8_t pad2[0x8];
    hkBlockStreamBase::Range* m_cacheGridIn;
    hkBlockStreamBase::Range* m_cacheGridIn2;
    hknpCollisionCacheStream* m_cacheStreamIn2;
    hknpCollisionCacheStream* m_childCacheStreamIn2;
    hkBlockStreamBase::Range* m_cacheGridOut;
    hkBlockStreamBase::Range* m_inactiveCacheGridOut;

protected:
    void processExistingPairsSubTask(
        hknpSimulationThreadContext const& threadContext,
        hknpInternalCollideSharedData const& sharedData,
        hknpSolverData* solverData,
        unsigned int taskIdx,
        hknpNarrowPhaseWriters& writers,
        hknpCollideTimers* collideTimers);
};

// src: PC_PDB_2019 0x1418fbdb0
void hknpNarrowPhaseTask::processExistingPairsSubTask(
    hknpSimulationThreadContext const& threadContext,
    hknpInternalCollideSharedData const& sharedData,
    hknpSolverData* solverData,
    unsigned int taskIdx,
    hknpNarrowPhaseWriters& writers,
    hknpCollideTimers* collideTimers)
{
    ExistingPairsSubTask* __restrict subTask = &m_existingPairsSubTasks[static_cast<int>(taskIdx)];

    hknpCsContactJacRange movingJacobianRangeOut;
    const int cellIndex = subTask->m_cellIndex;
    const int linkIndex = subTask->m_linkIndex;

    movingJacobianRangeOut.setStartPoint(&writers.m_movingJacobianWriter);

    hknpCsContactJacRange fixedJacobianRangeOut;
    fixedJacobianRangeOut.setStartPoint(&writers.m_fixedJacobianWriter);

    subTask->m_range.setStartPointForCollide(&writers.m_crossGridJacobianWriter);

    hknpCollisionCacheConsumer cacheConsumer;
    cacheConsumer.setToRange(
        threadContext.m_heapAllocator,
        reinterpret_cast<hkBlockStreamBase::Stream*>(m_cacheStreamIn),
        reinterpret_cast<hkBlockStreamBase::Stream*>(sharedData.m_cacheStreamInPpu),
        &m_cacheGridIn[linkIndex]);

    hknpCollisionCacheConsumer cacheConsumer2;
    if (m_cacheGridIn2) {
        cacheConsumer2.setToRange(
            threadContext.m_heapAllocator,
            reinterpret_cast<hkBlockStreamBase::Stream*>(m_cacheStreamIn2),
            reinterpret_cast<hkBlockStreamBase::Stream*>(sharedData.m_cacheStreamIn2Ppu),
            &m_cacheGridIn2[linkIndex]);
    } else {
        cacheConsumer2.m_currentBlock = 0;
    }

    hkBlockStreamBase::Range cacheRangeOut;
    hkBlockStreamBase::Range inactiveCacheRangeOut;
    cacheRangeOut.setStartPoint(&writers.m_cacheWriter);
    inactiveCacheRangeOut.setStartPoint(&writers.m_inactiveCacheWriter);

    threadContext.m_currentGridEntryRange.setStartPointForCollide(&threadContext.m_commandWriter->m_writer);

    hknpCollidePipeline::mergeAndCollide2Streams(
        threadContext,
        sharedData,
        linkIndex,
        cacheConsumer,
        *m_childCacheStreamIn,
        sharedData.m_childCacheStreamInPpu,
        &cacheConsumer2,
        m_childCacheStreamIn2,
        sharedData.m_childCacheStreamIn2Ppu,
        writers.m_cacheWriter,
        writers.m_childCacheWriter,
        &writers.m_inactiveCacheWriter,
        &writers.m_inactiveChildCacheWriter,
        &writers.m_crossGridCacheWriter,
        &writers.m_crossGridChildCacheWriter,
        writers.m_activePairWriter,
        threadContext.m_jacInjectors[0],
        threadContext.m_jacInjectors[1],
        threadContext.m_jacInjectors[2],
        collideTimers);

    threadContext.m_currentGridEntryRange.setEndPoint(&threadContext.m_commandWriter->m_writer);
    {
        hkBlockStreamBase::LinkedRange& commandRange = threadContext.m_currentGridEntryRange;
        hkBlockStreamBase::Writer& commandWriter = threadContext.m_commandWriter->m_writer;
        if (commandRange.m_numElements != 0) {
            addRange(commandWriter, threadContext.m_commandGrid->m_entries[linkIndex], commandRange);
        }
    }
    threadContext.m_currentGridEntryRange.setStartPointAfterCollide(&threadContext.m_commandWriter->m_writer);

    cacheRangeOut.setEndPoint(&writers.m_cacheWriter);
    inactiveCacheRangeOut.setEndPoint(&writers.m_inactiveCacheWriter);
    m_cacheGridOut[linkIndex] = cacheRangeOut;
    m_inactiveCacheGridOut[linkIndex] = inactiveCacheRangeOut;

    threadContext.m_modifierManager->m_constraintSolvers[0]->finalizeJacobians(threadContext.m_jacInjectors, 3);

    movingJacobianRangeOut.setEndPoint(&writers.m_movingJacobianWriter);
    fixedJacobianRangeOut.setEndPoint(&writers.m_fixedJacobianWriter);
    subTask->m_range.setEndPoint(&writers.m_crossGridJacobianWriter);

    if (movingJacobianRangeOut.m_numElements != 0) {
        addRange(writers.m_movingJacobianWriter, solverData->m_jacMovingGrid[linkIndex], movingJacobianRangeOut);
    }
    if (cellIndex != 0xff && fixedJacobianRangeOut.m_numElements != 0) {
        addRange(writers.m_fixedJacobianWriter, solverData->m_jacFixedGrid[cellIndex], fixedJacobianRangeOut);
    }
}
}   // namespace ns_hknpNarrowPhaseTask_processExistingPairsSubTask

// @f4 0x1418fc420  Havok/physics/physics/dynamics/simulation/multithreaded/hknpNarrowPhaseTask.cpp:674
namespace ns_hknpNarrowPhaseTask_processNewPairSubTask {
class hknpSolverData;
class hknpCollideTimers;
class hknpCollisionCacheStream;
struct hknpCsContactJacInjector;

namespace hkBlockStreamBase {
    struct Block;

    class Stream {
    public:
        void* m_allocator;
        int m_numTotalElements;
        uint8_t pad[0xf0];
    };

    class Writer {
    public:
        Stream* m_blockStream;
        Block* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;
        hkThreadLocalBlockStreamAllocator* m_tlAllocator;
        uint8_t m_finalized;
        uint8_t pad[3];
        int m_accessSize;
    };

    class __declspec(align(16)) Range {
    public:
        Range() : m_numElements(0) {}

        void setStartPoint(const Writer* writer) {
            uint16_t byteLoc = static_cast<uint16_t>(writer->m_currentByteLocation);
            Block* block = writer->m_currentBlock;
            uint16_t blockNumElems = static_cast<uint16_t>(writer->m_currentBlockNumElems);
            int total = writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems;
            m_startBlock = block;
            m_startByteLocation = byteLoc;
            m_startBlockNumElements = blockNumElems;
            m_numElements = -total;
        }

        __forceinline void setStartPointForCollide(const Writer* __restrict writer) {
            Block* block = writer->m_currentBlock;
            uint16_t byteLoc = static_cast<uint16_t>(writer->m_currentByteLocation);
            uint16_t blockNumElems = static_cast<uint16_t>(writer->m_currentBlockNumElems);
            int numElements = -(writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems);
            m_startBlock = block;
            m_startByteLocation = byteLoc;
            m_startBlockNumElements = blockNumElems;
            m_numElements = numElements;
        }

        __forceinline void setStartPointAfterCollide(const Writer* __restrict writer) {
            Block* block = writer->m_currentBlock;
            uint16_t byteLoc = static_cast<uint16_t>(writer->m_currentByteLocation);
            uint16_t blockNumElems = static_cast<uint16_t>(writer->m_currentBlockNumElems);
            int numElements = -(writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems);
            m_startBlock = block;
            m_startByteLocation = byteLoc;
            m_startBlockNumElements = blockNumElems;
            m_numElements = numElements;
        }

        void setEndPoint(const Writer* __restrict writer);

        Block* m_startBlock;
        uint16_t m_startByteLocation;
        uint16_t m_startBlockNumElements;
        int m_numElements;
    };

    class __declspec(align(16)) LinkedRange : public Range {
    public:
        LinkedRange() : m_next(0) {}
        LinkedRange* m_next;
        void* m_pad;
    };

    class Reader {
    public:
        uint8_t pad0[8];
        Block* m_currentBlock;
        uint8_t pad1[8];
    };

    class Consumer : public Reader {
    public:
        void setToRange(
            hkThreadLocalBlockStreamAllocator* allocator,
            Stream* blockStream,
            Stream* blockStreamPpu,
            const Range* range);

        Stream* m_blockStream;
        int m_numElementsToFreeInThisBlock;
        int pad;
        hkThreadLocalBlockStreamAllocator* m_allocator;
    };
}

class hknpCollisionCacheConsumer : public hkBlockStreamBase::Consumer {
public:
};

class hknpCollisionCacheWriter : public hkBlockStreamBase::Writer {
public:
};

class hknpCdPairWriter : public hkBlockStreamBase::Writer {
public:
};

class hknpCsContactJacWriter : public hkBlockStreamBase::Writer {
public:
    struct SolveStateInfo {
        int totalBytes;
        int maxNumPoints;
        void clear() {
            totalBytes = 0;
            maxNumPoints = 0;
        }
    };
    SolveStateInfo m_solveStateInfo;
};

class hknpCsJacRange : public hkBlockStreamBase::LinkedRange {
public:
    hknpCsJacRange() : m_solverId(0) {}
    uint8_t m_solverId;
    uint8_t pad[15];
};

class hknpCsJacAndTempsRange : public hknpCsJacRange {
public:
    hkBlockStreamBase::Range m_tempsRange;
};

class hknpCsContactJacRange : public hknpCsJacAndTempsRange {
public:
    hknpCsContactJacRange() {
        m_solveStateInfo.clear();
    }

    void setStartPoint(hknpCsContactJacWriter* writer) {
        hkBlockStreamBase::Range::setStartPoint(writer);
        writer->m_solveStateInfo.clear();
    }

    void setEndPoint(const hknpCsContactJacWriter* writer) {
        hkBlockStreamBase::Range::setEndPoint(writer);
        m_solveStateInfo = writer->m_solveStateInfo;
    }

    hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};

struct hknpNarrowPhaseWriters {
    hknpCollisionCacheWriter m_cacheWriter;
    hknpCollisionCacheWriter m_childCacheWriter;
    hknpCollisionCacheWriter m_inactiveCacheWriter;
    hknpCollisionCacheWriter m_inactiveChildCacheWriter;
    hknpCsContactJacWriter m_movingJacobianWriter;
    hknpCsContactJacWriter m_fixedJacobianWriter;
    hknpCdPairWriter m_activePairWriter;
    hknpCollisionCacheWriter m_crossGridCacheWriter;
    hknpCollisionCacheWriter m_crossGridChildCacheWriter;
    hknpCsContactJacWriter m_crossGridJacobianWriter;
};

class hknpConstraintSolver {
public:
    virtual void pad0() = 0;
    virtual void pad1() = 0;
    virtual void pad2() = 0;
    virtual void pad3() = 0;
    virtual void pad4() = 0;
    virtual void pad5() = 0;
    virtual void pad6() = 0;
    virtual void pad7() = 0;
    virtual void pad8() = 0;
    virtual void pad9() = 0;
    virtual void finalizeJacobians(hknpCsContactJacInjector* const* injectors, int numInjectors) = 0;
};

class hknpModifierManager {
public:
    uint8_t pad[0x568];
    hknpConstraintSolver* m_constraintSolvers[8];
};

class hkBlockStreamCommandWriter {
public:
    uint8_t pad[0x10];
    hkBlockStreamBase::Writer m_writer;
};

class hknpSimulationThreadContext {
public:
    uint8_t pad0[0x30];
    hknpModifierManager* m_modifierManager;
    uint8_t pad1[0x240];
    hkThreadLocalBlockStreamAllocator* m_heapAllocator;
    uint8_t pad2[0x8];
    hknpCsContactJacInjector* m_jacInjectors[3];
    uint8_t pad3[0x100];
    hkBlockStreamCommandWriter* m_commandWriter;
    uint8_t pad4[0x8];
    mutable hkBlockStreamBase::LinkedRange m_currentGridEntryRange;
};

class hknpInternalCollideSharedData {
public:
    uint8_t pad0[0x48];
    hknpCollisionCacheStream* m_cacheStreamInPpu;
    uint8_t pad1[0x8];
    hknpCollisionCacheStream* m_childCacheStreamInPpu;
};

class hknpCollidePipeline {
public:
    static void mergeAndCollide2Streams(
        const hknpSimulationThreadContext& threadContext,
        const hknpInternalCollideSharedData& sharedData,
        int flags,
        hknpCollisionCacheConsumer& cacheConsumer,
        hknpCollisionCacheStream& childCacheStreamIn,
        hknpCollisionCacheStream* childCacheStreamInPpu,
        hknpCollisionCacheConsumer* cacheConsumer2,
        hknpCollisionCacheStream* cacheStream2,
        hknpCollisionCacheStream* childCacheStream2,
        hknpCollisionCacheWriter& cacheWriter,
        hknpCollisionCacheWriter& childCacheWriter,
        hknpCollisionCacheWriter* inactiveCacheWriter,
        hknpCollisionCacheWriter* inactiveChildCacheWriter,
        hknpCollisionCacheWriter* crossGridCacheWriter,
        hknpCollisionCacheWriter* crossGridChildCacheWriter,
        hknpCdPairWriter& activePairWriter,
        hknpCsContactJacInjector* __restrict movingInjector,
        hknpCsContactJacInjector* __restrict fixedInjector,
        hknpCsContactJacInjector* __restrict crossGridInjector,
        hknpCollideTimers* __restrict collideTimers);
};

class hknpNarrowPhaseTask {
public:
    struct NewPairSubTask {
        hkBlockStreamBase::Range m_cacheRange;
        hknpCsContactJacRange m_jacobianRange;
        hkBlockStreamBase::LinkedRange m_commandRange;
    };

    uint8_t pad0[0xd8];
    NewPairSubTask* m_newPairSubTasks;
    uint8_t pad1[0x30];
    hknpCollisionCacheStream* m_cacheStreamIn;
    hknpCollisionCacheStream* m_childCacheStreamIn;

protected:
    void processNewPairSubTask(
        hknpSimulationThreadContext const& threadContext,
        hknpInternalCollideSharedData const& sharedData,
        hknpSolverData* __restrict solverData,
        unsigned int taskIdx,
        hknpNarrowPhaseWriters& writers,
        hknpCollideTimers* collideTimers);
};

// src: PC_PDB_2019 0x1418fc420
void hknpNarrowPhaseTask::processNewPairSubTask(
    hknpSimulationThreadContext const& threadContext,
    hknpInternalCollideSharedData const& sharedData,
    hknpSolverData* __restrict solverData,
    unsigned int taskIdx,
    hknpNarrowPhaseWriters& writers,
    hknpCollideTimers* collideTimers)
{
    (void)solverData;

    NewPairSubTask* __restrict subTask = &m_newPairSubTasks[static_cast<int>(taskIdx)];

    hkBlockStreamBase::Range inactiveCacheRangeOut;
    inactiveCacheRangeOut.setStartPoint(&writers.m_inactiveCacheWriter);

    hknpCsContactJacRange movingJacobianRangeOut;
    movingJacobianRangeOut.setStartPoint(&writers.m_movingJacobianWriter);

    hknpCsContactJacRange fixedJacobianRangeOut;
    fixedJacobianRangeOut.setStartPoint(&writers.m_fixedJacobianWriter);

    hknpCollisionCacheConsumer cacheConsumer;
    cacheConsumer.setToRange(
        threadContext.m_heapAllocator,
        reinterpret_cast<hkBlockStreamBase::Stream*>(m_cacheStreamIn),
        reinterpret_cast<hkBlockStreamBase::Stream*>(sharedData.m_cacheStreamInPpu),
        &subTask->m_cacheRange);

    hknpCollisionCacheConsumer cacheConsumer2;
    cacheConsumer2.m_currentBlock = 0;

    threadContext.m_currentGridEntryRange.setStartPointForCollide(&threadContext.m_commandWriter->m_writer);

    hknpCollidePipeline::mergeAndCollide2Streams(
        threadContext,
        sharedData,
        0,
        cacheConsumer,
        *m_childCacheStreamIn,
        sharedData.m_childCacheStreamInPpu,
        &cacheConsumer2,
        0,
        0,
        writers.m_cacheWriter,
        writers.m_childCacheWriter,
        &writers.m_inactiveCacheWriter,
        &writers.m_inactiveChildCacheWriter,
        0,
        0,
        writers.m_activePairWriter,
        threadContext.m_jacInjectors[0],
        threadContext.m_jacInjectors[1],
        0,
        collideTimers);

    threadContext.m_currentGridEntryRange.setEndPoint(&threadContext.m_commandWriter->m_writer);
    subTask->m_commandRange = threadContext.m_currentGridEntryRange;
    threadContext.m_currentGridEntryRange.setStartPointAfterCollide(&threadContext.m_commandWriter->m_writer);

    threadContext.m_modifierManager->m_constraintSolvers[0]->finalizeJacobians(threadContext.m_jacInjectors, 2);

    movingJacobianRangeOut.setEndPoint(&writers.m_movingJacobianWriter);
    fixedJacobianRangeOut.setEndPoint(&writers.m_fixedJacobianWriter);

    if (movingJacobianRangeOut.m_numElements != 0) {
        subTask->m_jacobianRange = movingJacobianRangeOut;
    } else if (fixedJacobianRangeOut.m_numElements != 0) {
        subTask->m_jacobianRange = fixedJacobianRangeOut;
    } else {
        subTask->m_jacobianRange.m_startBlock = 0;
        subTask->m_jacobianRange.m_numElements = 0;
        subTask->m_jacobianRange.m_next = 0;
    }

    inactiveCacheRangeOut.setEndPoint(&writers.m_inactiveCacheWriter);
}
}   // namespace ns_hknpNarrowPhaseTask_processNewPairSubTask

// @f4 0x1418fc7b0  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_reserve_ExistingPairsSubTask {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[32];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1418fc7b0
template <>
hkResult hkArray<Elem, LocalAlloc>::reserve(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        return hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_reserve_ExistingPairsSubTask
