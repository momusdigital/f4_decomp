// Functions of Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "hkAabb16.h"
#include "hkcdRay.h"
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "shared/hknpBroadPhase.h"

// @f4 0x14178a1d0  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase.cpp:255
namespace ns_hknpHybridBroadPhase_ctor {
struct hkAabb16;
template<class Key,class Index,class Volume> class hknpHybridAabbTree {
    char treeStorage[88];
public:
    hknpHybridAabbTree(int maxObjectsPerLeaf);
    static void* operator new(hk_size_t n) { return hkMemoryRouter::getInstance().heap().blockAlloc(int(n)); }
    static void operator delete(void* tree,hk_size_t n) { hkMemoryRouter::getInstance().heap().blockFree(tree,int(n)); }
};
class hknpBroadPhaseConfig : public hkReferencedObject {
public:
    struct Layer { unsigned m_collideWithLayerMask; hkBool m_isVolatile; };
    virtual int getNumLayers() const = 0;
    virtual const Layer& getLayer(unsigned char) const = 0;
};
class hkBitField {
    hkArray<unsigned> m_words;
    int m_numBits;
public:
    __forceinline hkBitField(int numBits) : m_words((numBits + 31) >> 5), m_numBits(numBits) {
        int words = (numBits + 31) >> 5;
        m_words.setSize(words);
        hkString::memSet4(m_words.begin(), 0, m_words.getSize());
    }
};
class hknpHybridBroadPhaseTaskContext;
class hknpHybridBroadPhase {
    typedef hknpHybridAabbTree<unsigned,unsigned,hkAabb16> Tree;
    hkRefPtr<const hknpBroadPhaseConfig> m_broadPhaseConfig;
    Tree* m_trees[8];
    hkBool m_isTreeVolatile[8], m_isTreeDirty[8];
    int m_numLayers;
    hkArray<int> m_collideTreePairs;
    hkBitField m_dirtyBodies;
    unsigned m_minDirtyBodiesBit, m_maxDirtyBodiesBit;
    hknpHybridBroadPhaseTaskContext* m_taskContext;
public:
    virtual ~hknpHybridBroadPhase();
    hknpHybridBroadPhase(int maxNumBodies,const hknpBroadPhaseConfig* broadPhaseConfig);
};

// src: PC_PDB_2019 0x14178a1d0
hknpHybridBroadPhase::hknpHybridBroadPhase(int maxNumBodies, const hknpBroadPhaseConfig* broadPhaseConfig)
    : m_dirtyBodies(maxNumBodies), m_minDirtyBodiesBit(~0u), m_maxDirtyBodiesBit(0), m_taskContext(0) {
    m_broadPhaseConfig = broadPhaseConfig;
    m_numLayers = broadPhaseConfig->getNumLayers();
    for (unsigned char i=0; i<m_numLayers; ++i) {
        const hknpBroadPhaseConfig::Layer& layer = broadPhaseConfig->getLayer(i);
        m_trees[i] = new Tree(29);
        m_isTreeVolatile[i] = layer.m_isVolatile;
        m_isTreeDirty[i] = false;
    }
    for (unsigned char i=(unsigned char)m_numLayers; i<8; ++i) m_trees[i]=0;
    for (unsigned char i=0; i<m_numLayers; ++i) {
        const hknpBroadPhaseConfig::Layer& layerA = broadPhaseConfig->getLayer(i);
        for (unsigned char j=i; j<m_numLayers; ++j) {
            const hknpBroadPhaseConfig::Layer& layerB = broadPhaseConfig->getLayer(j);
            if ((layerA.m_collideWithLayerMask & (1u<<j)) || (layerB.m_collideWithLayerMask & (1u<<i))) {
                m_collideTreePairs.pushBack(i);
                m_collideTreePairs.pushBack(j);
            }
        }
    }
}
}   // namespace ns_hknpHybridBroadPhase_ctor

// @f4 0x14178a510  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase.cpp:295
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hknpHybridBroadPhase_dtor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// Havok's stack-like allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator : public hkMemoryAllocator {
protected:
    // src: PC_PDB_2019 (bound name)
    void* allocateFromNewSlab(int nbytes);
    // src: PC_PDB_2019 (bound name)
    void slowBlockFree(void* p, int nbytes);
public:

    // Takes the next block of the current slab when it fits.  src: modding community (Havok headers)
    HK_FORCE_INLINE void* fastBlockAlloc(int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
    // Gives back the top block of the current slab by moving the top back.  src: modding community (Havok headers)
    HK_FORCE_INLINE void fastBlockFree(void* p, int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }

    void* m_impl;               // +08
    int m_slabSize;             // +10
    void* m_cur;                // +18
    void* m_end;                // +20
    void* m_firstNonLifoEnd;    // +28
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkMemoryAllocator& heap() { return *m_heap; }
    hkLifoAllocator m_stack;    // +00
    // The temp and solver allocators before the heap.  src: reasoned
    unsigned char pad30[0x28];
    hkMemoryAllocator* m_heap;  // +58
};
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return (hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

// The root of Havok's classes with virtual functions.  src: modding community (Buffout 4 PDB)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject : public hkBaseObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject() {}
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const;

    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
        }
    }

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };

// A typed integer id with a reserved invalid value.  src: modding community (Havok headers)
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    HK_FORCE_INLINE bool isValid() const { return m_value != INVALID_VALUE; }
    TYPE m_value;
};
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

struct hknpConstraintIdDiscriminant;
struct hknpBodyIdDiscriminant;
// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;
// src: modding community (Havok headers)
struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant> {
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    HK_FORCE_INLINE ~hkArray() { clearAndDeallocate(); }
    HK_FORCE_INLINE int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    // Destroys the elements, last first.  src: modding community (Havok headers)
    HK_FORCE_INLINE void clear()
    {
        destruct(m_data, m_size);
        m_size = 0;
    }
    // Destroys n elements, last first.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    HK_FORCE_INLINE void clearAndDeallocate()
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, getCapacity() * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    HK_FORCE_INLINE int getSize() const { return m_size; }
    HK_FORCE_INLINE T* begin() { return m_data; }
    HK_FORCE_INLINE const T& operator[](int i) const { return m_data[i]; }
    HK_FORCE_INLINE T& operator[](int i) { return m_data[i]; }
    // Adds an element without growing.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBackUnchecked(const T& t)
    {
        constructWithCopy(m_data + m_size, 1, t, typename hkIsPodType<T>::type());
        m_size++;
    }
    // Copies t into n places.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsPod)
    {
        for (int i = 0; i < n; ++i)
            p[i] = t;
    }
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T(t);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    __m128 m_quad;
};

// A counted reference to any Havok object.  src: modding community (Buffout 4 PDB)
class hkRefVariant : public hkRefPtr<hkReferencedObject> {
};

// An enum kept in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}
    STORAGE m_storage;
};

// Havok's one-byte bool.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE hkBool& operator=(bool e) { m_bool = static_cast<char>(e); return *this; }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// A bit array.  src: modding community (Havok headers)
class hkBitField {
public:
    hkArray<unsigned int> m_words;    // +00
    int m_numBits;                    // +10
};
// A box with 16-bit integer corners.  src: modding community (Buffout 4 PDB); layout src: reasoned
struct hkAabb16 {
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};
// A bounding volume tree of one broad phase layer.  src: PC_PDB_2019 (class name)
template <class KEY, class VALUE, class AABB>
class hknpHybridAabbTree {
public:
    // Objects of this class come from the thread's heap.  src: modding community (Havok headers)
    HK_FORCE_INLINE void operator delete(void* p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hknpHybridAabbTree)); }
    // src: PC_PDB_2019 (bound name)
    ~hknpHybridAabbTree();
    unsigned char pad00[0x58];
};
// The scratch state of the broad phase tasks.  src: PC_PDB_2019 (class name)
class hknpHybridBroadPhaseTaskContext {
public:
    // Objects of this class come from the thread's heap.  src: modding community (Havok headers)
    HK_FORCE_INLINE void operator delete(void* p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hknpHybridBroadPhaseTaskContext)); }
    // src: PC_PDB_2019 (bound name)
    ~hknpHybridBroadPhaseTaskContext();
    unsigned char pad00[0x100];
};
class hknpBroadPhaseConfig : public hkReferencedObject {
};
// The base of broad phases.  src: modding community (Buffout 4 PDB)
class hknpBroadPhase {
public:
    virtual ~hknpBroadPhase() {}
};
// A broad phase made of one tree per layer.  src: PC_PDB_2019 0x14178a510 (class, field names and types)
class hknpHybridBroadPhase : public hknpBroadPhase {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpHybridBroadPhase();

    hkRefPtr<const hknpBroadPhaseConfig> m_broadPhaseConfig;                     // +08
    hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* m_trees[8];        // +10
    hkBool m_isTreeVolatile[8];                                                  // +50
    hkBool m_isTreeDirty[8];                                                     // +58
    int m_numLayers;                                                             // +60
    hkArray<int> m_collideTreePairs;                                             // +68
    hkBitField m_dirtyBodies;                                                    // +78
    unsigned int m_minDirtyBodiesBit;                                            // +90
    unsigned int m_maxDirtyBodiesBit;                                            // +94
    hknpHybridBroadPhaseTaskContext* m_taskContext;                              // +98
};

// Frees the tree of each layer and the task state.  src: PC_PDB_2019 0x14178a510
hknpHybridBroadPhase::~hknpHybridBroadPhase()
{
    for (int ti = 0; ti < m_numLayers; ti++) {
        delete m_trees[ti];
    }
    delete m_taskContext;
}
}   // namespace ns_hknpHybridBroadPhase_dtor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14178a6a0  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase.cpp:497
namespace ns_hknpHybridBroadPhase_checkConsistency {
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
class hkMonitorStream {
    struct TimerCommand {
        const char *m_command;
        unsigned m_time0, m_time1;
    };
    char *m_start, *m_end, *m_capacity, *m_capacityMinus16;
  public:
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
    void timer(const char *label) {
        if (m_end < m_capacityMinus16) {
            TimerCommand *command = reinterpret_cast<TimerCommand *>(m_end);
            command->m_command = label;
            command->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char *>(command + 1);
        }
    }
};
struct hkAabb16 {
    unsigned short m_min[3], m_key, m_max[3], m_key1;
    unsigned getKey() const { return m_key | (unsigned(m_key1) << 16); }
};
template <class Key, class Index, class Volume> class hknpHybridAabbTree {
  public:
    struct __declspec(align(16)) Node {
        Volume m_volume;
        Index m_leafData, m_parent;
        int m_totalNumberOfLeafs;
    };
    struct LeafData {
        int m_numAabbs;
        unsigned m_age;
        __declspec(align(16)) Volume m_aabbs[31];
    };
    hkArray<Node> m_nodes;
    hkArray<Index> m_freeList;
    Index m_rootNodeIdx;
    int m_numLeaves, m_numObjects;
    hkArray<LeafData> m_leafDatas;
    const Node *getRootNode() const {
        return m_rootNodeIdx == 0x7fffffff ? 0 : &m_nodes[m_rootNodeIdx];
    }
    static void collectLeaves(const Node *,const hknpHybridAabbTree *,hkArray<const Node *> &);
};
typedef hknpHybridAabbTree<unsigned,unsigned,hkAabb16> HybridTree;
struct hknpBodyId {
    unsigned m_value;
    explicit hknpBodyId(unsigned value) : m_value(value) {}
};
class hknpBroadPhaseConfig;
class hknpHybridBroadPhase {
    virtual ~hknpHybridBroadPhase();
    const hknpBroadPhaseConfig* m_broadPhaseConfig;
    HybridTree *m_trees[8];
    hkBool m_isTreeVolatile[8], m_isTreeDirty[8];
    int m_numLayers;
  public:
    void checkConsistency();
};
// src: PC_PDB_2019 0x14178a6a0
void hknpHybridBroadPhase::checkConsistency() {
    hkMonitorStream::getInstance().timer("TtCheckBroadPhaseConsistency");
    hkArray<hknpBodyId> bodies[8];
    for (unsigned char layer = 0; layer < m_numLayers; ++layer) {
        hkArray<const HybridTree::Node *> leaves;
        HybridTree::collectLeaves(m_trees[layer]->getRootNode(),m_trees[layer],leaves);
        for (int i = 0; i < leaves.getSize(); ++i) {
            const HybridTree::LeafData &leafData = m_trees[layer]->m_leafDatas[leaves[i]->m_leafData];
            for (int j = 0; j < leafData.m_numAabbs; ++j) {
                hknpBodyId bid(leafData.m_aabbs[j].getKey());
                bodies[layer].pushBack(bid);
            }
        }
    }
    for (unsigned char layerA = 0; layerA < m_numLayers; ++layerA)
        for (unsigned char layerB = layerA + 1; layerB < m_numLayers; ++layerB) {
            // The pairwise consistency checks compile out in this build.
        }
    hkMonitorStream::getInstance().timer(str_Et);
}
}   // namespace ns_hknpHybridBroadPhase_checkConsistency

// @f4 0x14178a9f0  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase.cpp:308
namespace ns_hknpHybridBroadPhase_addBodies {
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) {
    m_initialCapacity = capacity;
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->m_size = 0;
    }
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};

struct __declspec(align(16)) hkAabb16 {
  unsigned short m_min[3], m_key, m_max[3], m_key1;

  unsigned getKey() const { return (unsigned(m_key1) << 16) | m_key; }
};
struct hknpBodyId {
  unsigned m_value;
  explicit hknpBodyId(unsigned v) : m_value(v) {}
};
class hknpShape;
class hknpBody {
public:
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const hknpShape* m_shape;
  hkAabb16 m_aabb;
  const hkAabb16 &getAabb() const { return m_aabb; }
  hknpBodyId m_id, m_nextAttachedBodyId;
  unsigned m_motionId, m_broadPhaseId;
  char materialAndMotion[32];
};
struct Tree;
class hknpBroadPhaseConfig {
public:
    virtual ~hknpBroadPhaseConfig();
    virtual void slot1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getNumLayers();
    virtual void getLayer();
    virtual void getLayers(const hknpBodyId*, int, hknpBody*, unsigned char*);
};
extern void hknpHybridBroadPhaseUtils_addBody(Tree*, hknpBodyId, hknpBody*);
extern void hknpHybridBroadPhaseUtils_addBodyBatch(Tree*, unsigned char, const hknpBodyId*, int, hknpBody*);
class hknpHybridBroadPhase {
    hknpBroadPhaseConfig* m_broadPhaseConfig;
    Tree* m_trees[8];
    hkBool m_isTreeVolatile[8], m_isTreeDirty[8];
    int m_numLayers;
public:
    virtual void addBodies(const hknpBodyId* ids, int numBodies, hknpBody* bodies);
};
// src: PC_PDB_2019 0x14178a9f0
void hknpHybridBroadPhase::addBodies(const hknpBodyId* ids, int numIds, hknpBody* bodies) {
    hkLocalArray<unsigned char> layerIds(numIds);
    layerIds.setSize(numIds);
    m_broadPhaseConfig->getLayers(ids, numIds, bodies, layerIds.begin());
    if (numIds == 1) {
        unsigned char treeIdx = layerIds[0];
        hknpBody& body = bodies[ids[0].m_value];
        body.m_broadPhaseId = (body.m_broadPhaseId & 0x1fffffff) | (unsigned(treeIdx) << 29);
        hknpHybridBroadPhaseUtils_addBody(m_trees[treeIdx], ids[0], bodies);
        m_isTreeDirty[treeIdx] = true;
    } else {
        hkLocalArray<hknpBodyId> bodyIds(numIds);
        for (unsigned char layer = 0; layer < m_numLayers; ++layer) {
            for (int i = 0; i < numIds; ++i)
                if (layerIds[i] == layer) bodyIds.pushBackUnchecked(ids[i]);
            if (bodyIds.getSize()) {
                hknpHybridBroadPhaseUtils_addBodyBatch(m_trees[layer], layer, bodyIds.begin(), bodyIds.getSize(), bodies);
                m_isTreeDirty[layer] = true;
                bodyIds.clear();
            }
        }
    }
}
}   // namespace ns_hknpHybridBroadPhase_addBodies

// @f4 0x14178ad70  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase.cpp:344
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpHybridBroadPhase_removeBodies {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: reasoned (Havok hkLocalArray: an hkArray whose buffer comes from the thread's stack allocator)
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    inline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity, "hkLocalArray") : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    }

    inline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
        {
            this->m_size = 0;
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

// src: PC_PDB_2019 (field names and offsets from the pdb layout; types simplified)
class hknpShape;
class hknpBody
{
public:
    hkVector4f m_transform[4];        // 00 (hkTransformf: rotation columns and translation)
    hkUint32 m_flags;                 // 40
    hkUint32 m_collisionFilterInfo;   // 44
    const hknpShape* m_shape;              // 48
    hkAabb16 m_aabb;                  // 50
    hknpBodyId m_id;                  // 60
    hknpBodyId m_nextAttachedBodyId;  // 64
    hkUint32 m_motionId;              // 68
    hkUint32 m_broadPhaseId;          // 6c
    hkUint16 m_materialId;            // 70
    hkUint8 m_qualityId;              // 72
    hkUint8 m_timAngle;               // 73
    hkUint16 m_maxTimDistance;        // 74
    hkUint16 m_maxContactDistance;    // 76
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId; // 78
    hkUint16 m_radiusOfComCenteredBoundingSphere; // 7c
    hkUint8 m_spuFlags;               // 7e
    hkUint8 m_shapeSizeDiv16;         // 7f
    hkUint32 m_motionToBodyRotation[2]; // 80
    unsigned __int64 m_userData;                 // 88
};

// src: reasoned (Havok hkBitField: word array plus bit count)
class hkBitField
{
public:
    int getSize() const { return m_numBits; }
    void clear(int index) { m_words[index >> 5] &= ~(1 << (index & 31)); }

    hkArray<hkUint32> m_words;   // 00
    int m_numBits;               // 10
};

template <typename KEY, typename INDEX, typename VOLUME> class hknpHybridAabbTree;
class hknpBroadPhaseConfig;

// src: reasoned (callee names from the symbol map)
class hknpHybridBroadPhaseUtils
{
public:
    static void removeBody(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree, hknpBodyId id, hknpBody* bodies);
    static void removeBodyBatch(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree, const hknpBodyId* ids, int numIds, hknpBody* bodies);
};

// src: reasoned (virtual order before removeBodies not used here)
class hknpBroadPhase
{
public:
    virtual void optimize(hknpBody* bodies) = 0;
    virtual void addBodies(const hknpBodyId* ids, int numIds, hknpBody* bodies) = 0;
    virtual void removeBodies(const hknpBodyId* ids, int numIds, hknpBody* bodies) = 0;
};

class hknpHybridBroadPhaseTaskContext;
class hknpHybridBroadPhase : public hknpBroadPhase
{
public:
    virtual void removeBodies(const hknpBodyId* ids, int numIds, hknpBody* bodies);

    hkRefPtr<const hknpBroadPhaseConfig> m_broadPhaseConfig;                    // 08
    hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* m_trees[8];      // 10
    hkBool m_isTreeVolatile[8];                                                 // 50
    hkBool m_isTreeDirty[8];                                                    // 58
    int m_numLayers;                                                            // 60
    hkArray<int> m_collideTreePairs;                                            // 68
    hkBitField m_dirtyBodies;                                                   // 78
    hkUint32 m_minDirtyBodiesBit;                                               // 90
    hkUint32 m_maxDirtyBodiesBit;                                               // 94
    hknpHybridBroadPhaseTaskContext* m_taskContext;                                                        // 98
};

// src: PC_PDB_2019 0x14178ad70
void hknpHybridBroadPhase::removeBodies(const hknpBodyId* ids, int numIds, hknpBody* bodies)
{
    if (numIds == 1)
    {
        const hknpBody& body = bodies[ids[0].value()];
        if (body.m_broadPhaseId != 0xffffffff)
        {
            int treeIdx = body.m_broadPhaseId >> 29;
            hknpHybridBroadPhaseUtils::removeBody(m_trees[treeIdx], ids[0], bodies);
            m_isTreeDirty[treeIdx] = true;
            if (ids[0].value() < (hkUint32)m_dirtyBodies.getSize())
            {
                m_dirtyBodies.clear(ids[0].value());
            }
        }
    }
    else
    {
        hkLocalArray<hknpBodyId> bodyIds(numIds);
        for (hkUint8 layer = 0; layer < m_numLayers; layer++)
        {
            for (int i = 0; i < numIds; i++)
            {
                const hknpBody& body = bodies[ids[i].value()];
                if ((body.m_broadPhaseId & 0x1fffffff) != 0x1fffffff && (body.m_broadPhaseId >> 29) == layer)
                {
                    bodyIds.pushBackUnchecked(ids[i]);
                    if (ids[i].value() < (hkUint32)m_dirtyBodies.getSize())
                    {
                        m_dirtyBodies.clear(ids[i].value());
                    }
                }
            }
            if (!bodyIds.isEmpty())
            {
                hknpHybridBroadPhaseUtils::removeBodyBatch(m_trees[layer], bodyIds.begin(), bodyIds.getSize(), bodies);
                m_isTreeDirty[layer] = true;
                bodyIds.clear();
            }
        }
    }
}
}   // namespace ns_hknpHybridBroadPhase_removeBodies
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14178b200  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase.cpp:574
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpHybridBroadPhase_optimize {
// hknpHybridBroadPhase::optimize
// src: PC_PDB_2019 0x14178b200
// Written after the Havok 2014.1.0 SDK headers (the container, allocator and Aabb16 headers named at the
// stand-ins below); the broad-phase classes are private stand-ins from the PDB layouts.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkIntSpaceUtil;
class hkRotationf;
class hkTransformf;
class hkAabb;
class hknpBody;
class hknpHybridBroadPhaseTaskContext;
class hknpBroadPhaseConfig;
struct hknpBodyIdPair;
class hknpCollisionQueryCollector;
class hknpWorld;
class hknpSimulationContext;
struct hknpSimulationThreadContext;
struct hknpClosestPointsQuery;
struct hknpPointQuery;
struct hknpRayCastQuery;
struct hknpShapeCastQuery;
// src: PDB 1.10.155 (class and nested discriminant)
struct hkTaskGraph
{
    struct TaskIdDiscriminant
    {
    };
};
// src: PDB 1.10.155 (template and nested Writer)
template <typename T0>
class hkBlockStream
{
public:
    class Writer;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/Aabb16/hkAabb16.h (its data members) and
// hkAabb16.inl (getKey); a private stand-in until include/ carries the member bodies
struct hkAabb16
{
    __declspec(align(16)) hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;

    __forceinline void getKey(hkUint32& key) const
    {
        key = static_cast<hkUint32>(m_key1 << 16) | m_key;
    }
};

// src: PDB 1.10.155 (class, base, members and size)
struct hknpBodyIdBaseDiscriminant
{
};

// src: PDB 1.10.155 (class, base and size)
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    hknpBodyId()
    {
    }
    hknpBodyId(int i) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(i)
    {
    }
};

// src: PDB 1.10.155 (class and size)
class hkBitField
{
    unsigned char unknown000[0x18];
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/LocalArray/hkLocalArray.h; a private stand-in until include/ has it
template <typename T0>
class hkLocalArray : public hkArray<T0, hkContainerHeapAllocator>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T0>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T0, hkContainerHeapAllocator>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline hkBool wasReallocated() const
    {
        return m_localMemory != this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (wasReallocated() != true)
        {
            hkArray<T0, hkContainerHeapAllocator>::clear();
        }
        hkDeallocateStack<T0>(m_localMemory, m_initialCapacity);
    }

    T0* m_localMemory;
    int m_initialCapacity;
};

// src: PDB 1.10.155 (template arguments, nested types, members, methods, parameter names and size)
template <typename TreeKey, typename TreeLeafIndex, typename TreeAabb>
class hknpHybridAabbTree
{
public:
    struct Node
    {
        hkAabb16 m_volume;
        struct NodeLeafType
        {
            unsigned int m_leafArrayIdx;
            unsigned int m_leafFlg;
        };
        NodeLeafType m_leafData;
        int m_totalNumberOfLeafs;
    };

    class NodeManager
    {
    public:
        hkArray<Node, hkContainerHeapAllocator> m_nodes;
        hkArray<unsigned int, hkContainerHeapAllocator> m_freeList;

        Node* getNode(unsigned int idx)
        {
            return &m_nodes[idx];
        }
        const Node* getNode(unsigned int idx) const
        {
            return &m_nodes[idx];
        }
    };

    struct LeafData
    {
        int m_numAabbs;
        unsigned int m_age;
        unsigned char unknown008[8];
        hkAabb16 m_aabbs[31];
    };

    static void collectLeaves(unsigned int rootIdx, const hknpHybridAabbTree* tree, hkArray<unsigned int, hkContainerHeapAllocator>& leafIdxOut);

    Node* getNode(unsigned int nodeIdx) const
    {
        return const_cast<Node*>(m_nodeManager.getNode(nodeIdx));
    }

    NodeManager m_nodeManager;
    unsigned int m_rootNodeIdx;
    int m_numLeaves;
    int m_numObjects;
    unsigned char unknown02c[4];
    hkArray<LeafData, hkContainerHeapAllocator> m_leafDatas;
    hkArray<unsigned int, hkContainerHeapAllocator> m_freeLeafDataIdx;
    int m_numObjPerLeaf;
    unsigned char unknown054[4];
};

// src: PDB 1.10.155 (class and static method parameter names)
class hknpHybridBroadPhaseUtils
{
public:
    static void build(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree, hknpBody* bodies, hknpBodyId* ids, int numObjects);
};

// src: PDB 1.10.155 (class, base, virtual slots, parameter names and size)
class hknpBroadPhase
{
public:
    enum UpdateMode;
    struct AabbQuery;

    virtual ~hknpBroadPhase();
    virtual void addBodies(const hknpBodyId* ids, int numIds, hknpBody* bodies) = 0;
    virtual void removeBodies(const hknpBodyId* ids, int numIds, hknpBody* bodies) = 0;
    virtual void markBodiesDirty(hknpBodyId* ids, int numIds) = 0;
    virtual void update(hknpBody* bodies, UpdateMode mode) = 0;
    virtual void optimize(hknpBody* bodies);
    virtual hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> buildTaskGraph(hknpWorld* world, hknpSimulationContext* simulationContext, hkBlockStream<hknpBodyIdPair>* newPairsStream, hkTaskGraph* taskGraphOut) = 0;
    virtual void getExtents(hkAabb16& extents) const = 0;
    virtual void findAllPairs(const hknpSimulationThreadContext& context, hkBlockStream<hknpBodyIdPair>::Writer* newPairsWriter) = 0;
    virtual void findNewPairs(const hknpSimulationThreadContext& context, hknpBody* bodies, const hkAabb16* previousAabbs, hkBlockStream<hknpBodyIdPair>::Writer* newPairsWriter) = 0;
    virtual void queryAabb(const AabbQuery& query, hkArray<hknpBodyId, hkContainerHeapAllocator>& hits) const = 0;
    virtual void queryAabbNmp(const AabbQuery& query, const hkAabb16& expandedAabb, hkAabb* nmpOut, hkArray<hknpBodyId, hkContainerHeapAllocator>& hits) const = 0;
    virtual void castRay(const hknpRayCastQuery& query, const hknpBody* bodies, const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector) const = 0;
    virtual void castShape(const hknpShapeCastQuery& query, const hkRotationf& queryShapeOrientation, const hknpBody* bodies, const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector) const = 0;
    virtual void queryPoint(const hknpPointQuery& query, const hknpBody* bodies, const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector) const = 0;
    virtual void getClosestPoints(const hknpClosestPointsQuery& query, const hkTransformf& queryShapeTransform, const hknpBody* bodies, const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector) const = 0;
};

// src: PDB 1.10.155 (class, base, virtual slots, static members, members, parameter names and size)
class hknpHybridBroadPhase : public hknpBroadPhase
{
public:
    virtual ~hknpHybridBroadPhase();
    virtual void addBodies(const hknpBodyId* ids, int numIds, hknpBody* bodies);
    virtual void removeBodies(const hknpBodyId* ids, int numIds, hknpBody* bodies);
    virtual void markBodiesDirty(hknpBodyId* ids, int numIds);
    virtual void update(hknpBody* bodies, UpdateMode mode);
    virtual void optimize(hknpBody* bodies);
    virtual hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> buildTaskGraph(hknpWorld* world, hknpSimulationContext* simulationContext, hkBlockStream<hknpBodyIdPair>* newPairsStream, hkTaskGraph* taskGraphOut);
    virtual void getExtents(hkAabb16& extents) const;
    virtual void findAllPairs(const hknpSimulationThreadContext& context, hkBlockStream<hknpBodyIdPair>::Writer* newPairsWriter);
    virtual void findNewPairs(const hknpSimulationThreadContext& context, hknpBody* bodies, const hkAabb16* previousAabbs, hkBlockStream<hknpBodyIdPair>::Writer* newPairsWriter);
    virtual void queryAabb(const AabbQuery& query, hkArray<hknpBodyId, hkContainerHeapAllocator>& hits) const;
    virtual void queryAabbNmp(const AabbQuery& query, const hkAabb16& expandedAabb, hkAabb* nmpOut, hkArray<hknpBodyId, hkContainerHeapAllocator>& hits) const;
    virtual void castRay(const hknpRayCastQuery& query, const hknpBody* bodies, const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector) const;
    virtual void castShape(const hknpShapeCastQuery& query, const hkRotationf& queryShapeOrientation, const hknpBody* bodies, const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector) const;
    virtual void queryPoint(const hknpPointQuery& query, const hknpBody* bodies, const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector) const;
    virtual void getClosestPoints(const hknpClosestPointsQuery& query, const hkTransformf& queryShapeTransform, const hknpBody* bodies, const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector) const;

    static const unsigned int s_treeLeafIdxMask;
    static const unsigned int s_treeIdxMask;
    static const int s_treeIdxShift;
    static const int s_maxNumTrees;

    hkRefPtr<const hknpBroadPhaseConfig> m_broadPhaseConfig;
    hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* m_trees[8];
    hkBool m_isTreeVolatile[8];
    hkBool m_isTreeDirty[8];
    int m_numLayers;
    unsigned char unknown064[4];
    hkArray<int, hkContainerHeapAllocator> m_collideTreePairs;
    hkBitField m_dirtyBodies;
    unsigned int m_minDirtyBodiesBit;
    unsigned int m_maxDirtyBodiesBit;
    hknpHybridBroadPhaseTaskContext* m_taskContext;
};

namespace
{
// src: PDB 1.10.155 (class, base and size)
class hknpHybridBroadPhaseInternals : public hknpHybridBroadPhase
{
public:
    // @f4-second-body 0x14179c6f0
    void fullRebuild(hknpBody* bodies, unsigned char layerIndex)
    {
        hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree = m_trees[layerIndex];
        hkLocalArray<unsigned int> leafIndices(tree->m_numLeaves);
        hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::collectLeaves(tree->m_rootNodeIdx, tree, leafIndices);
        hkLocalArray<hknpBodyId> bodyIndices(tree->m_numObjPerLeaf * leafIndices.getSize());
        for (int i = 0; i < leafIndices.getSize(); ++i)
        {
            unsigned int iLeaf = tree->getNode(leafIndices[i])->m_leafData.m_leafArrayIdx;
            for (int ib = 0; ib < tree->m_leafDatas[iLeaf].m_numAabbs; ++ib)
            {
                unsigned int bIdx;
                tree->m_leafDatas[iLeaf].m_aabbs[ib].getKey(bIdx);
                bodyIndices.pushBackUnchecked(hknpBodyId(bIdx));
            }
        }
        hknpHybridBroadPhaseUtils::build(tree, bodies, bodyIndices.begin(), bodyIndices.getSize());
    }
};
}

// src: PC_PDB_2019 0x14178b200
void hknpHybridBroadPhase::optimize(hknpBody* bodies)
{
    for (unsigned char layer = 0; layer < m_numLayers; ++layer)
    {
        if (!m_isTreeVolatile[layer])
        {
            static_cast<hknpHybridBroadPhaseInternals*>(this)->fullRebuild(bodies, layer);
        }
    }
}
}   // namespace ns_hknpHybridBroadPhase_optimize
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14178b900  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase.cpp:617
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpHybridBroadPhase_queryAabb {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x14178b900 via hklayout; Havok/physics/internal/collide/broadphase/hybrid/hknphybridbroadphase.h:25; adapted from sibling 0x14178bcc0)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBitFieldBase;
template<class T0> class hkBlockStream;
template<class T0> class hknpGrid;
template<class T0, class T1, class T2> class hknpHybridAabbTree;
struct hkAabb16;
class hkBitField;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
    struct Block;
}
namespace hkBlockStreamBase {
    class LinkedRange;
}
namespace hkBlockStreamBase {
    class Range;
}
namespace hkBlockStreamBase {
    class Stream;
}
class hkBlockStreamCommandWriter;
class hkCommand;
class hkTask;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
class hknpBody;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
class hknpBodyQuality;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBroadPhase;
class hknpBroadPhaseConfig;
class hknpCollisionFilter;
struct hknpCollisionQueryType { enum Enum { X }; };
struct hknpCollisionFlags;
class hknpCommandGrid;
struct hknpContactSolverType;
struct hknpCsContactJacInjector;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
class hknpHBPFinishUpdateTask;
class hknpHBPTreeVsTreeTask;
class hknpHBPUpdateDirtyBodiesTask;
class hknpHBPUpdateTreeTask;
class hknpHybridBroadPhase;
class hknpHybridBroadPhaseTaskContext;
struct hknpIdxRange;
class hknpInplaceTriangleShape;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpModifierManager;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionProperties;
struct hknpQueryFilterData;
class hknpShape;
class hknpShapeTagCodec;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverStepInfo;
struct hknpSpaceSplitterData;
class hknpTriangleShape;
class hknpWorld;

template<> struct hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >
{
    hkArray<unsigned int,hkContainerHeapAllocator> m_words;   // 0x0
    int m_numBits;   // 0x10
};
template<> class hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
    hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_storage;   // 0x0
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
// src: PC_PDB_2019 havok/source/common/base/types/geometry/aabb16/hkaabb16.h:19
struct hkAabb16
{
    unsigned short m_min[3];   // 0x0
    unsigned short m_key;   // 0x6
    unsigned short m_max[3];   // 0x8
    unsigned short m_key1;   // 0xe
    unsigned int disjoint(const hkAabb16& o) const
    {
        int z0 = m_max[2] - o.m_min[2];
        int z1 = o.m_max[2] - m_min[2];
        unsigned int maxAxy = *(const unsigned int*)&m_max[0] - *(const unsigned int*)&o.m_min[0];
        unsigned int maxBxy = *(const unsigned int*)&o.m_max[0] - *(const unsigned int*)&m_min[0];
        return (z0 | z1 | maxAxy | maxBxy) & 0x80008000;
    }
    void getKey(unsigned int& k) const { k = ((unsigned int)m_key1 << 16) | m_key; }
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
};
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;   // 0x0
    hkPadSpu<unsigned int> m_collisionFilterInfo;   // 0x4
    hkPadSpu<unsigned __int64> m_userData;   // 0x8
};
class hknpBroadPhase
{
public:
    struct AabbQuery;
    struct AabbQuery
    {
        hkAabb16 m_aabb16;   // 0x0
        const hknpCollisionFilter* m_collisionFilter;   // 0x10
        hknpQueryFilterData m_filterData;   // 0x18
        const hknpBody* m_bodies;   // 0x28
    };
    virtual ~hknpBroadPhase();   // the vptr at 0 (declared only)
};
class hknpHybridBroadPhase : public hknpBroadPhase
{
public:
    virtual void queryAabb(hknpBroadPhase::AabbQuery const & query, hkArray<hknpBodyId,hkContainerHeapAllocator> & hits) const;   // the target
    hkRefPtr<hknpBroadPhaseConfig const > m_broadPhaseConfig;   // 0x8
    hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>* m_trees[8];   // 0x10
    hkBool m_isTreeVolatile[8];   // 0x50
    hkBool m_isTreeDirty[8];   // 0x58
    int m_numLayers;   // 0x60
    hkArray<int,hkContainerHeapAllocator> m_collideTreePairs;   // 0x68
    hkBitField m_dirtyBodies;   // 0x78
    unsigned int m_minDirtyBodiesBit;   // 0x90
    unsigned int m_maxDirtyBodiesBit;   // 0x94
    hknpHybridBroadPhaseTaskContext* m_taskContext;   // 0x98
};
class hknpBroadPhaseConfig : public hkReferencedObject
{
public:
};
class hknpHybridBroadPhaseTaskContext
{
public:
    hknpSimulationContext* m_simulationContext;   // 0x0
    hknpHybridBroadPhase* m_broadPhase;   // 0x8
    hknpBody* m_bodies;   // 0x10
    const hkAabb16* m_previousAabbs;   // 0x18
    hknpBodyManager* m_bodyManager;   // 0x20
    hknpHBPUpdateDirtyBodiesTask* m_updateDirtyBodiesTask;   // 0x28
    hknpHBPUpdateTreeTask* m_updateTreeTaskPool[8];   // 0x30
    hknpHBPTreeVsTreeTask* m_treeVsTreeTaskPool[16];   // 0x70
    hknpHBPFinishUpdateTask* m_finishUpdateTask;   // 0xf0
    hkBlockStream<hknpBodyIdPair>* m_newPairsStream;   // 0xf8
};
namespace hkBlockStreamBase {
    class Stream
    {
    public:
        hkBlockStreamAllocator* m_allocator;   // 0x0
        int m_numTotalElements;   // 0x8
        hkBlockStreamBase::Stream* m_blockStreamPpu;   // 0x10
        hkBool m_partiallyFreed;   // 0x18
        hkBool m_zeroNewBlocks;   // 0x19
        hkBool m_isLocked;   // 0x1a
        hkBool m_spuWronglySentConsumedBlockStreamBack;   // 0x1b
        hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;   // 0x20
    };
}
template<> class hkBlockStream<hkCommand> : public hkBlockStreamBase::Stream
{
public:
};
class hkCommand
{
public:
    enum PrimaryType {};
    unsigned short m_sizePaddedTo16;   // 0x0
    unsigned char m_filterBits;   // 0x2
    hkEnum<hkCommand::PrimaryType,unsigned char> m_primaryType;   // 0x3
    unsigned short m_secondaryType;   // 0x4
};
namespace hkBlockStreamBase {
    class Range
    {
    public:
        hkBlockStreamBase::Block* m_startBlock;   // 0x0
        unsigned short m_startByteLocation;   // 0x8
        unsigned short m_startBlockNumElements;   // 0xa
        int m_numElements;   // 0xc
    };
}
namespace hkBlockStreamBase {
    class LinkedRange : public hkBlockStreamBase::Range
    {
    public:
        hkBlockStreamBase::LinkedRange* m_next;   // 0x10
        unsigned char pad_0018[0x8];
    };
}
template<> class hknpGrid<hkBlockStreamBase::LinkedRange>
{
public:
    hkArray<hkBlockStreamBase::LinkedRange,hkContainerHeapAllocator> m_entries;   // 0x0
};
class hknpCommandGrid : public hknpGrid<hkBlockStreamBase::LinkedRange>
{
public:
};
struct hknpContactSolverType
{
    enum Enum {};
};
class hknpInplaceTriangleShape
{
public:
    unsigned char m_buffer[240];   // 0x0
};
class hknpSimulationThreadContext
{
public:
    hkPadSpu<hknpWorld *> m_world;   // 0x0
    hkPadSpu<hknpBodyQuality const *> m_qualities;   // 0x8
    hkPadSpu<unsigned int> m_numQualities;   // 0x10
    hkPadSpu<hknpMaterial const *> m_materials;   // 0x18
    hkPadSpu<unsigned int> m_numMaterials;   // 0x20
    hkPadSpu<hknpMotionProperties const *> m_motionProperties;   // 0x28
    hkPadSpu<hknpModifierManager *> m_modifierManager;   // 0x30
    hkPadSpu<hknpShapeTagCodec const *> m_shapeTagCodec;   // 0x38
    hknpContactSolverType::Enum m_contactSolverType;   // 0x40
    unsigned char pad_0044[0xc];
    hknpInplaceTriangleShape m_triangleShapePrototype0;   // 0x50
    hknpInplaceTriangleShape m_triangleShapePrototype1;   // 0x140
    hkPadSpu<hknpTriangleShape *> m_triangleShapePrototypes[2];   // 0x230
    hkPadSpu<hknpDeactivationThreadData *> m_deactivationData;   // 0x240
    hkPadSpu<hknpSolverStepInfo *> m_solverStepInfo;   // 0x248
    hkPadSpu<hknpDeactivationStepInfo *> m_deactivationStepInfo;   // 0x250
    hkPadSpu<hknpGrid<hknpIdxRange> *> m_cellIdxToGlobalSolverId;   // 0x258
    hkPadSpu<hknpSpaceSplitterData *> m_spaceSplitterData;   // 0x260
    hkPadSpu<bool> m_useHeapMemoryForJacobians;   // 0x268
    hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_tempAllocator;   // 0x270
    hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_heapAllocator;   // 0x278
    hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_jacobianAllocator;   // 0x280
    hknpCsContactJacInjector* m_jacInjectors[3];   // 0x288
    hkBlockStream<hkCommand> m_commandBlockStream;   // 0x2a0
    hkPadSpu<hkBlockStreamCommandWriter *> m_commandWriter;   // 0x3a0
    hkPadSpu<hknpCommandGrid *> m_commandGrid;   // 0x3a8
    hkBlockStreamBase::LinkedRange m_currentGridEntryRange;   // 0x3b0
    int m_currentGridEntryDebug;   // 0x3d0
    unsigned char pad_03d4[0xc];
};
class hknpSimulationContext
{
public:
    hkTaskGraph* m_taskGraph;   // 0x0
    int m_numCpuThreads;   // 0x8
    int m_numSpuThreads;   // 0xc
    hknpSimulationThreadContext m_threadContexts[12];   // 0x10
    hknpCommandGrid m_commandGrid;   // 0x2e90
    hkBlockStream<hkCommand> m_deferredCommandStream;   // 0x2ea0
    hkThreadLocalBlockStreamAllocator* m_deferredCommandStreamAllocator;   // 0x2fa0
    unsigned char pad_2fa8[0x8];
};
// src: PC_PDB_2019 havok/source/physics/physics/dynamics/body/hknpbodyid.h:18
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
    explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
};
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
};
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
};
class hknpBody
{
public:
    enum SpuFlagsEnum {};
    hkTransformf m_transform;   // 0x0
    hknpCollisionFlags m_flags;   // 0x40
    unsigned int m_collisionFilterInfo;   // 0x44
    const hknpShape* m_shape;   // 0x48
    hkAabb16 m_aabb;   // 0x50
    hknpBodyId m_id;   // 0x60
    hknpBodyId m_nextAttachedBodyId;   // 0x64
    hknpMotionId m_motionId;   // 0x68
    unsigned int m_broadPhaseId;   // 0x6c
    hknpMaterialId m_materialId;   // 0x70
    hknpBodyQualityId m_qualityId;   // 0x72
    unsigned char m_timAngle;   // 0x73
    unsigned short m_maxTimDistance;   // 0x74
    unsigned short m_maxContactDistance;   // 0x76
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;   // 0x78
    hkHalf m_radiusOfComCenteredBoundingSphere;   // 0x7c
    hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;   // 0x7e
    unsigned char m_shapeSizeDiv16;   // 0x7f
    hkPackedUnitVector<4> m_motionToBodyRotation;   // 0x80
    unsigned __int64 m_userData;   // 0x88
};
class hknpBodyManager
{
public:
    struct PropertyBuffer;
    struct ScheduledBodyChange;
    hknpWorld* m_world;   // 0x0
    hknpMotionManager* m_motionManager;   // 0x8
    hkArray<hknpBody,hkContainerHeapAllocator> m_bodies;   // 0x10
    hkBool m_bodyBufferIsUserOwned;   // 0x20
    hknpBodyId m_firstFreeBodyId;   // 0x24
    hkArray<hkAabb16,hkContainerHeapAllocator> m_previousAabbs;   // 0x28
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_bodyNames;   // 0x38
    hkMap<unsigned short,hknpBodyManager::PropertyBuffer *,hkMapOperations<unsigned short>,hkContainerHeapAllocator> m_propertyMap;   // 0x48
    unsigned int m_numAllocatedBodies;   // 0x58
    unsigned int m_numMarkedBodies;   // 0x5c
    unsigned int m_peakBodyIndex;   // 0x60
    hkArray<hknpBodyId,hkContainerHeapAllocator> m_activeBodyIds;   // 0x68
    hkArray<unsigned char,hkContainerHeapAllocator> m_bodyIdToCellIndexMap;   // 0x78
    hkArray<hknpBodyManager::ScheduledBodyChange,hkContainerHeapAllocator> m_scheduledBodyChanges;   // 0x88
    hkArray<unsigned int,hkContainerHeapAllocator> m_scheduledBodyChangeIndices;   // 0x98
    hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsActive;   // 0xa8
    hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsInactive;   // 0xb8
};
class hkTask : public hkReferencedObject
{
public:
};
class hknpHBPUpdateDirtyBodiesTask : public hkTask
{
public:
    const hknpHybridBroadPhaseTaskContext* m_context;   // 0x10
    unsigned char pad_0018[0x8];
};
class hknpHBPUpdateTreeTask : public hkTask
{
public:
    const hknpHybridBroadPhaseTaskContext* m_context;   // 0x10
    const int m_treeIndex;   // 0x18
};
template<> class hkBlockStream<hknpBodyIdPair> : public hkBlockStreamBase::Stream
{
public:
};
struct hknpBodyIdPair
{
    hknpBodyId m_bodyA;   // 0x0
    hknpBodyId m_bodyB;   // 0x4
};
class hknpHBPTreeVsTreeTask : public hkTask
{
public:
    const hknpHybridBroadPhaseTaskContext* m_context;   // 0x10
    const int m_treePairIndex;   // 0x18
    hkBlockStream<hknpBodyIdPair> m_bodyPairsStream;   // 0x20
};
class hknpHBPFinishUpdateTask : public hkTask
{
public:
    hknpHybridBroadPhaseTaskContext* m_context;   // 0x10
    unsigned char pad_0018[0x8];
};
class hknpCollisionFilter : public hkReferencedObject
{
public:
    enum Type {};
    hkEnum<hknpCollisionFilter::Type,unsigned char> m_type;   // 0x10
    virtual int filterBodyPairs(hknpWorld const & world, hknpBodyIdPair* pairs, int numPairs) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, unsigned char layer) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpQueryFilterData const & filterData, hknpBody const & body) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId idA, hknpBodyId idB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool swapped, const void* a, const void* b) const = 0;
};
struct hknpMaterialIdBaseDiscriminant
{
};

template<> class hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>
{
public:
    struct LeafData;
    struct Node;
    class NodeManager;
    class NodeManager
    {
    public:
        hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node,hkContainerHeapAllocator> m_nodes;   // 0x0
        hkArray<unsigned int,hkContainerHeapAllocator> m_freeList;   // 0x10
    };
    hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::NodeManager m_nodeManager;   // 0x0
    unsigned int m_rootNodeIdx;   // 0x20
    int m_numLeaves;   // 0x24
    int m_numObjects;   // 0x28
    hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::LeafData,hkContainerHeapAllocator> m_leafDatas;   // 0x30
    hkArray<unsigned int,hkContainerHeapAllocator> m_freeLeafDataIdx;   // 0x40
    int m_numObjPerLeaf;   // 0x50
    const Node* getNode(unsigned int idx) const { return &m_nodeManager.m_nodes[(int)idx]; }
};
struct hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node
{
    hkAabb16 m_volume;
    unsigned int m_children[2];   // 0x10
    int m_totalNumberOfLeafs;   // 0x18
    unsigned int pad;
};
struct hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::LeafData
{
    int m_numAabbs;
    unsigned int m_age;
    unsigned char pad[8];
    hkAabb16 m_aabbs[31];
};

// src: PC_PDB_2019 Havok/physics/internal/collide/broadphase/hybrid/hknphybridaabbtree.inl:274
static __forceinline void queryTreeAabb(const hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>* tree, unsigned int rootIdx, const hkAabb16& aabb, hkArray<unsigned int,hkContainerHeapAllocator>& leaves)
{
    typedef hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16> Tree;
    hkInplaceArray<unsigned int,128,hkContainerHeapAllocator> stack;
    unsigned int iIdx = rootIdx;
    for (;;)
    {
        const Tree::Node* node = tree->getNode(iIdx);
        if (!node->m_volume.disjoint(aabb))
        {
            iIdx = node->m_children[1];
            if (iIdx != 0x7fffffff)
            {
                unsigned int c0 = node->m_children[0];
                stack.pushBack(c0);
                continue;
            }
            leaves.pushBack(node->m_children[0]);
        }
        if (stack.isEmpty()) break;
        iIdx = stack.back();
        stack.popBack();
    }
}

void hknpHybridBroadPhase::queryAabb(hknpBroadPhase::AabbQuery const & query, hkArray<hknpBodyId,hkContainerHeapAllocator> & hits) const
{
    typedef hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16> Tree;
    for (unsigned char i = 0; i < m_numLayers; i++)
    {
        if (query.m_collisionFilter)
        {
            if (!query.m_collisionFilter->isCollisionEnabled((hknpCollisionQueryType::Enum)5, i)) continue;
        }
        const Tree* tree = m_trees[i];
        {
            hkInplaceArray<unsigned int,128,hkContainerHeapAllocator> leaves;
            if (tree->m_rootNodeIdx != 0x7fffffff)
            {
                queryTreeAabb(tree, m_trees[i]->m_rootNodeIdx, query.m_aabb16, leaves);
            }
            for (int k = 0; k < leaves.getSize(); k++)
            {
                const Tree::LeafData& leafData = tree->m_leafDatas[(int)leaves[k]];
                const __int64 n = leafData.m_numAabbs;
                for (__int64 j = 0; j < n; j++)
                {
                    const hkAabb16& aabb = leafData.m_aabbs[j];
                    if (!aabb.disjoint(query.m_aabb16))
                    {
                        unsigned int bodyId;
                        aabb.getKey(bodyId);
                        bool enabled = true;
                        if (query.m_collisionFilter)
                        {
                            enabled = query.m_collisionFilter->isCollisionEnabled((hknpCollisionQueryType::Enum)5, query.m_filterData, query.m_bodies[bodyId]);
                        }
                        if (enabled)
                        {
                            hits.pushBack(hknpBodyId(bodyId));
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_hknpHybridBroadPhase_queryAabb
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14178c1d0  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase.cpp:656
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpHybridBroadPhase_castRay {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Query types of hknpHybridBroadPhase.cpp that the shared headers do not declare yet.

// src: PC_PDB_2019 (hkIntSpaceUtil, 0x60 bytes: the four vectors, then m_aabb at 0x40); the two transforms are Havok's
// inline members
class hkIntSpaceUtil
{
public:
    hkVector4f m_bitOffsetLow;    // +0x00
    hkVector4f m_bitOffsetHigh;   // +0x10
    hkVector4f m_bitScale;        // +0x20
    hkVector4f m_bitScaleInv;     // +0x30

    void transformPositionIntoIntSpace(const hkVector4f& vecWorldSpace, hkVector4f& vecIntSpaceOut) const
    {
        hkVector4f v;
        v.setAdd(m_bitOffsetLow, vecWorldSpace);
        v.mul(m_bitScale);
        vecIntSpaceOut = v;
    }

    void transformDirectionIntoIntSpace(const hkVector4f& vecWorldSpace, hkVector4f& vecIntSpaceOut) const
    {
        vecIntSpaceOut.setMul(m_bitScale, vecWorldSpace);
    }
};

// src: PC_PDB_2019 0x140027280 (hkcdRay_setDirection, Havok's inline ray direction setup; this body compiles to its kept copy)
inline void hkcdRay_setDirection(const hkVector4f& direction, const hkSimdFloat32& fraction, hkcdRay* __restrict ray)
{
    hkVector4f dir;
    dir.setXYZ_W(direction, fraction);
    dir.zeroIfTrue(dir.equalZero());
    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
    invDirection.setInt24W(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    ray->m_direction = dir;
    ray->m_invDirection = invDirection;
}

class hknpBody;
struct hknpShapeTagCodec;

class hknpWorld;
struct hknpBodyIdPair;
struct hknpBodyId;
struct hknpQueryFilterData;

// src: reasoned (Havok's hknpCollisionQueryType::Enum: the broad phase passes 1 for a ray cast)
struct hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0,
        RAY_CAST = 1
    };
};

// src: PC_PDB_2019 (hknpCollisionFilter, 0x18 bytes: hkReferencedObject, m_type at 0x10); the virtual functions in
// the order of the vtable of hknpPairCollisionFilter (0x142dd4248): filterBodyPairs, then the four isCollisionEnabled
// overloads, which VS2012 lays out in reverse declaration order (the layer overload is slot 8, +0x40)
class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput;

    virtual int filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, unsigned char layerIndex) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpQueryFilterData& queryFilterData,
                                    const hknpBody& body) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId bodyIdA, hknpBodyId bodyIdB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;

    hkUint8 m_type;   // 0x10 (hkEnum<hknpCollisionFilter::Type, unsigned char>)
};

// src: PC_PDB_2019 (hknpCollisionQueryCollector, 0x20 bytes)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    int m_hints;                         // 0x08
    hkSimdFloat32 m_earlyOutThreshold;   // 0x10
};

// src: PC_PDB_2019 (hknpQueryFilterData, 0x10 bytes)
struct hknpQueryFilterData
{
    hkUint16 m_materialId;                       // 0x0 (hknpMaterialId)
    hkPadSpu<unsigned int> m_collisionFilterInfo;      // 0x4
    hkPadSpu<unsigned __int64> m_userData;             // 0x8
};

// src: PC_PDB_2019 (hknpCollisionQuery: the filter, its data and the level of detail, before hknpRayCastQuery::m_ray)
struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;   // 0x00
    hknpQueryFilterData m_filterData;                // 0x08
    hkUint8 m_levelOfDetail;                         // 0x18
};

// src: PC_PDB_2019 (hknpRayCastQuery, 0x60 bytes)
struct hknpRayCastQuery : public hknpCollisionQuery
{
    hkcdRay m_ray;                // 0x20
    hkUint32 m_flags;             // 0x50 (hkFlags<hkcdRayQueryFlags::Enum, unsigned int>)
};

// src: PC_PDB_2019 (hknpWorld, 0x6d0 bytes: hkReferencedObject, then m_shapeTagCodec at 0x638; the fields between are
// not used here)
class hknpWorld : public hkReferencedObject
{
public:
    hkUint8 pad_010[0x638 - 0x10];
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;   // 0x638
};

// src: PC_PDB_2019 (hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>, 0x58 bytes: m_nodeManager, then m_rootNodeIdx
// at 0x20)
template <class KeyType, class IndexType, class AabbType>
class hknpHybridAabbTree
{
public:
    hkUint8 m_nodeManager[0x20];   // 0x00 (NodeManager: its layout is not used here)
    hkUint32 m_rootNodeIdx;        // 0x20
};

// src: PC_PDB_2019 (hknpTriangleShape derives from hknpConvexPolytopeShape; the Havok shape chain down to
// hkReferencedObject: only the reference count is used here)
class hknpShape : public hkReferencedObject
{
};

class hknpConvexShape : public hknpShape
{
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
};

class hknpCollisionQueryDispatcherBase;

// src: PC_PDB_2019 (hknpInplaceTriangleShape: an aligned buffer holding a hknpTriangleShape; its constructor is bound in the
// map at 0x14151ea40)
class hknpInplaceTriangleShape
{
public:
    explicit hknpInplaceTriangleShape(float radius);
    hknpTriangleShape* getTriangleShape() { return reinterpret_cast<hknpTriangleShape*>(m_buffer); }

    hkVector4f m_buffer[15];   // 0x00 (0xf0 bytes, 16-byte aligned)
};

// src: PC_PDB_2019 (hknpCollisionQueryContext: the dispatcher, the shape tag codec and the two triangles; the destructor
// releases the triangles unless they are external, as the kept RayCastVisitor destructor 0x141799b40 does)
struct hknpCollisionQueryContext
{
    hknpCollisionQueryContext(hknpTriangleShape* queryTriangle, hknpTriangleShape* targetTriangle)
        : m_dispatcher(NULL), m_queryTriangle(queryTriangle), m_targetTriangle(targetTriangle),
          m_externallyAllocatedTriangles(1)
    {
    }

    const hknpCollisionQueryDispatcherBase* m_dispatcher;   // 0x00
    const hknpShapeTagCodec* m_shapeTagCodec;               // 0x08
    hknpTriangleShape* m_queryTriangle;                     // 0x10
    hknpTriangleShape* m_targetTriangle;                    // 0x18
    hkUint32 m_externallyAllocatedTriangles;                // 0x20
};

namespace
{
struct RayCastVisitor;
}

struct hknpHybridBroadPhaseUtils   // src: PC_PDB_2019
{
    static void castRay(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree, unsigned int rootIdx,
                        const hknpRayCastQuery& query, const hkcdRay& rayInTreeSpace,
                        const hknpWorld& world, RayCastVisitor& visitor,
                        hknpCollisionQueryCollector* collector);
};

namespace
{
struct RayCastVisitor   // src: symbol map (anonymous-namespace visitor of hknpHybridBroadPhase.cpp); fields: reasoned from the stores
{
    RayCastVisitor(const hknpRayCastQuery& query, const hkcdRay& rayInTreeSpace, const hknpBody* bodies,
                   hknpCollisionQueryCollector* collector)
        : m_triangleShape(0.0f),
          m_queryContext(NULL, m_triangleShape.getTriangleShape()),
          m_query(query),
          m_rayInTreeSpace(&rayInTreeSpace),
          m_bodies(bodies),
          m_collector(collector)
    {
        m_hitsOnlyOne = collector->m_hints & 1;
        m_rayOrigin = query.m_ray.m_origin;
        m_rayDirection = query.m_ray.m_direction;
    }

    ~RayCastVisitor()
    {
        if (!m_queryContext.m_externallyAllocatedTriangles)
        {
            m_queryContext.m_queryTriangle->removeReference();
            m_queryContext.m_targetTriangle->removeReference();
        }
    }

    hkVector4f m_rayOrigin;              // +0x00
    hkVector4f m_rayDirection;           // +0x10
    hkSimdFloat32 m_hitFraction;         // +0x20 (written by the tree walk)
    hkUint32 m_hitsOnlyOne;              // +0x30
    hknpInplaceTriangleShape m_triangleShape;   // +0x40
    hknpCollisionQueryContext m_queryContext;   // +0x130
    hknpRayCastQuery m_query;            // +0x160
    const hkcdRay* m_rayInTreeSpace;     // +0x1c0
    const hknpBody* m_bodies;            // +0x1c8
    hknpCollisionQueryCollector* m_collector;  // +0x1d0
};

}

class hknpBroadPhaseConfig;

// src: PC_PDB_2019 (hknpHybridBroadPhase, 0xa0 bytes: the fields up to m_numLayers)
class hknpHybridBroadPhase : public hknpBroadPhase
{
public:
    virtual ~hknpHybridBroadPhase();   // 0x14178a510
    virtual void castRay(const hknpRayCastQuery& query, const hknpBody* bodies, const hknpWorld& world,
                         const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector) const;

    hkRefPtr<const hknpBroadPhaseConfig> m_broadPhaseConfig;                    // 0x08
    hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* m_trees[8];       // 0x10
    hkBool m_isTreeVolatile[8];                                                 // 0x50
    hkBool m_isTreeDirty[8];                                                    // 0x58
    int m_numLayers;                                                            // 0x60
};

// src: PC_PDB_2019 0x14178c1d0
void hknpHybridBroadPhase::castRay(const hknpRayCastQuery& query, const hknpBody* bodies,
                                   const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil,
                                   hknpCollisionQueryCollector* collector) const
{
    hkVector4f startIntSpace;
    intSpaceUtil.transformPositionIntoIntSpace(query.m_ray.m_origin, startIntSpace);
    // Q14: the ray direction is copied into a local before the transform; the game multiplies the bit scale (held in a
    // register for both transforms) by the direction in memory, which a direct const reference does not give (10 rows)
    const hkVector4f rayDirection = query.m_ray.m_direction;
    hkVector4f dirIntSpace;
    intSpaceUtil.transformDirectionIntoIntSpace(rayDirection, dirIntSpace);

    // the body of hkcdRay::setOriginDirection (kept copy 0x14042fcf0: the direction, then the origin)
    hkcdRay rayIntSpace;
    hkcdRay_setDirection(dirIntSpace, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), &rayIntSpace);
    rayIntSpace.m_origin = startIntSpace;

    RayCastVisitor visitor(query, rayIntSpace, bodies, collector);
    visitor.m_queryContext.m_shapeTagCodec = world.m_shapeTagCodec.val();

    for (hkUint8 layer = 0; layer < m_numLayers; ++layer)
    {
        if (query.m_filter == NULL ||
            query.m_filter->isCollisionEnabled(hknpCollisionQueryType::RAY_CAST, layer))
        {
            const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree = m_trees[layer];
            hknpHybridBroadPhaseUtils::castRay(tree, tree->m_rootNodeIdx,
                                               query, rayIntSpace, world, visitor, collector);
        }
    }
}
}   // namespace ns_hknpHybridBroadPhase_castRay
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14178c460  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase.cpp:703
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpHybridBroadPhase_castShape {
// src: PC_PDB_2019 0x14178c460 (hknpHybridBroadPhase.cpp)
// Hybrid tree and visitor declarations follow 0x141793b40 and the sibling getClosestPoints.
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1.0 SDK Common/Base/Monitor/hkMonitorStream.h
class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;   // 0x00
        hkUint32 m_time0;   // 0x08
        hkUint32 m_time1;   // 0x0c
    };

    inline bool memoryAvailable() const { return m_end < m_capacityMinus16; }

    inline void timerCommand(const char* name)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            h->m_commandAndMonitor = name;
            h->m_time0 = (hkUint32)__rdtsc();
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }

    char* m_start;   // 0x00
    char* m_end;   // 0x08
    char* m_capacity;   // 0x10
    char* m_capacityMinus16;   // 0x18
    hkBool m_isBufferAllocatedOnTheHeap;   // 0x20
};

extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: PC_PDB_2019 0x14178c460 and SDK hkIntSpaceUtil.h
class hkIntSpaceUtil
{
public:
    inline void transformDirectionIntoIntSpace(hkVector4fParameter dir, hkVector4f& dirOut) const
    {
        dirOut = dir;
        dirOut.mul(m_bitScale);
    }

    hkVector4f m_bitOffsetLow;   // 0x00
    hkVector4f m_bitOffsetHigh;   // 0x10
    hkVector4f m_bitScale;   // 0x20
    hkVector4f m_bitScaleInv;   // 0x30
    hkAabb m_aabb;   // 0x40
};

// src: PDB 1.10.155 (the discriminant of the body id handle)
struct hknpBodyIdBaseDiscriminant {};
// src: PDB 1.10.155 (the discriminant of the material id handle)
struct hknpMaterialIdBaseDiscriminant {};

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 2147483647,
        PRESET_WORLD = 0
    };

    hknpBodyId() {}
    hknpBodyId(Preset aePreset) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(aePreset) {}
};

struct hknpMaterialId : public hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 65535,
        PRESET_DEFAULT = 0
    };

    hknpMaterialId() {}
    hknpMaterialId(Preset aePreset) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(aePreset) {}
};

// src: PDB 1.10.155 (the query type enumeration with its enumerators)
struct hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0,
        RAY_CAST = 1,
        SHAPE_CAST = 2,
        POINT_QUERY = 3,
        GET_CLOSEST_POINTS = 4,
        QUERY_AABB = 5
    };
};

class hknpBody;
class hknpShape;
class hknpShapeKeyMask;

// src: PDB 1.10.155 (class layouts)
struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    void reset() { m_key = 0xffffffff; m_size = 0; }

    unsigned int m_key;
    int m_size;
};

// src: PDB 1.10.155 (shape query info and setFromInfo)
struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    hknpShapeQueryInfo()
    {
        m_body = 0;
        m_rootShape = 0;
        m_parentShape = 0;
        m_shapeToWorld = 0;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = 0;
        m_shapeScaleMode = 0;
        m_shapeScale.setAll(1.0f);
        m_shapeScaleOffset.setZero();
        m_shapeConvexRadius = 0.0f;
    }

    hknpShapeQueryInfo(const hknpShapeQueryInfo& other) { setFromInfo(other); }

    void setFromInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }
};

// src: PDB 1.10.155 (the query filter data: its members and the constructor)
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;

    hknpQueryFilterData() : m_materialId(hknpMaterialId::INVALID), m_collisionFilterInfo(0), m_userData(0) {}
};

class hkRefCountedProperties;
class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
};

// src: PC_PDB_2019 0x14178c460. Unused handle fields are shown as their storage types.
class hknpBody
{
public:
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hkUint32 m_motionId;
    hkUint32 m_broadPhaseId;
    hknpMaterialId m_materialId;
    hkUint8 m_qualityId;
    hkUint8 m_timAngle;
    hkUint16 m_maxTimDistance;
    hkUint16 m_maxContactDistance;
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    hkUint8 m_spuFlags;
    hkUint8 m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUint64 m_userData;
};

// src: PDB 1.10.155 (the collision filter: isCollisionEnabled overloads)
class hknpCollisionFilter : public hkReferencedObject
{
public:
    virtual ~hknpCollisionFilter();
    virtual void filterBodyPairs();
    virtual void unknown028();
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, unsigned char layerIndex) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpQueryFilterData& queryFilterData, const hknpBody& body) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId queryBodyId, hknpBodyId targetBodyId) const;
};

// src: PDB 1.10.155 (the shape tag codec: overrideInitialFilterData)
class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual ~hknpShapeTagCodec();
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* targetShape, hknpQueryFilterData* targetShapeFilterData) const;
};

struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter*> m_filter;   // 0x00
    hknpQueryFilterData m_filterData;   // 0x08
    hkUint8 m_levelOfDetail;   // 0x18
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;   // 0x20
    hkcdRay m_ray;   // 0x30
    hkPadSpu<hkReal> m_accuracy;   // 0x60
    hkPadSpu<hkReal> m_startTolerance;   // 0x64
    hkPadSpu<hkReal> m_hitTolerance;   // 0x68
    hkPadSpu<const hknpBody*> m_body;   // 0x70
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    int m_hints;
    hkSimdReal m_earlyOutThreshold;   // 0x10
};

class hknpTriangleShape;
class hknpInplaceTriangleShape
{
public:
    hknpInplaceTriangleShape(hkReal radius = 0.0f);

    hknpTriangleShape* getTriangleShape() { return reinterpret_cast<hknpTriangleShape*>(m_buffer); }
    __declspec(align(16)) hkUint8 m_buffer[240];
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    hknpCollisionQueryContext(hknpTriangleShape* queryTriangle, hknpTriangleShape* targetTriangle)
        : m_dispatcher(0), m_shapeTagCodec(0), m_queryTriangle(queryTriangle), m_targetTriangle(targetTriangle),
          m_externallyAllocatedTriangles(1)
    {
    }

    const hknpCollisionQueryDispatcherBase* m_dispatcher;   // 0x00
    const hknpShapeTagCodec* m_shapeTagCodec;   // 0x08
    hknpTriangleShape* m_queryTriangle;   // 0x10
    hknpTriangleShape* m_targetTriangle;   // 0x18
    unsigned int m_externallyAllocatedTriangles;   // 0x20
};

class hknpCollisionQueryDispatcherBase
{
public:
    void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryShapeIsTarget, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector) const;
};

class hknpWorld : public hkReferencedObject
{
public:
    uint8_t unknown010[0x1f0];
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    uint8_t unknown208[0x430];
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    uint8_t unknown640[0x90];
};

template <typename KEY, typename IDX, typename AABB>
class hknpHybridAabbTree
{
public:
    enum { INVALID_IDX = 0x7fffffff };

    struct Node
    {
        inline bool isLeaf() const { return m_childIdx[1] == INVALID_IDX; }

        __declspec(align(16)) AABB m_volume;   // 0x00
        int m_childIdx[2];   // 0x10
        int m_totalNumberOfLeafs;   // 0x18
    };

    struct LeafData
    {
        int m_numAabbs;   // 0x00
        hkUint32 m_age;   // 0x04
        __declspec(align(16)) AABB m_aabbs[31];   // 0x10
    };

    struct NodeManager
    {
        inline const Node& getNode(IDX idx) const { return m_nodes[idx]; }

        hkArray<Node, hkContainerHeapAllocator> m_nodes;   // 0x00
        hkArray<IDX, hkContainerHeapAllocator> m_freeList;   // 0x10
    };

    NodeManager m_nodeManager;   // 0x00
    IDX m_rootNodeIdx;   // 0x20
    int m_numLeaves;   // 0x24
    int m_numObjects;   // 0x28
    hkArray<LeafData, hkContainerHeapAllocator> m_leafDatas;   // 0x30
    hkArray<IDX, hkContainerHeapAllocator> m_freeLeafDataIdx;   // 0x40
    int m_numObjPerLeaf;   // 0x50
};

typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> hknpHybridBroadPhaseTree;

class hknpBroadPhaseConfig;
class hknpHybridBroadPhaseTaskContext;

class hknpBroadPhase
{
public:
    virtual ~hknpBroadPhase();
    hkRefPtr<const hknpBroadPhaseConfig> m_broadPhaseConfig;   // 0x08
};

class hknpHybridBroadPhase : public hknpBroadPhase
{
public:
    virtual void castShape(const hknpShapeCastQuery& query, const hkRotationf& queryShapeOrientation, const hknpBody* bodies,
        const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector) const;

    hknpHybridBroadPhaseTree* m_trees[8];   // 0x10
    hkBool m_isTreeVolatile[8];   // 0x50
    hkBool m_isTreeDirty[8];   // 0x58
    int m_numLayers;   // 0x60
    hkArray<int, hkContainerHeapAllocator> m_collideTreePairs;   // 0x68
    hkUint8 unknown078[0x18];   // m_dirtyBodies (hkBitField)
    hkUint32 m_minDirtyBodiesBit;   // 0x90
    hkUint32 m_maxDirtyBodiesBit;   // 0x94
    hknpHybridBroadPhaseTaskContext* m_taskContext;   // 0x98
};

class hknpHybridBroadPhaseUtils
{
public:
    static void castShape(const hknpHybridBroadPhaseTree* tree, unsigned int rootIdx, const hkcdRay& rayInTreeSpace,
        const hkVector4f& halfExtentInTreeSpace, const hknpShapeCastQuery& query, const hkTransformf& queryToWorld,
        const hknpBody* bodies, const hknpWorld& world, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector);
};

// src: Havok SDK hkcdRay.inl. Normalize signed zero before computing reciprocals.
static inline void hkcdRay_setDirection(hkcdRay& ray, hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
{
    hkVector4f zero; zero.setZero();
    hkVector4f directionV;
    directionV.setXYZ_W(direction, fraction);
    directionV.zeroIfTrue(directionV.equal(zero));
    ray.m_direction = directionV;

    // Q14: Expand HK_DIV_SET_MAX to reuse the zero vector for both comparisons.
    const hkVector4fComparison mask = directionV.equal(zero);
    hkVector4f inv;
    inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(directionV);
    hkVector4f limit;
    limit.setAll(3.40282e+38f);  // Same finite limit as the SDK reciprocal helper.
    limit.setFlipSign(limit, directionV);
    hkVector4f invDirection;
    invDirection.setSelect(mask, limit, inv);
    invDirection.setInt24W(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    ray.m_invDirection = invDirection;
}

static inline void restoreExpandedAabb(const hkAabb16& aabb16, hkVector4fParameter halfExtent, hkAabb& aabbOut)
{
    hkIntVector iZero; iZero.setZero();
    hkIntVector intAabb; intAabb.load<4>((const unsigned int*)&aabb16);
    hkIntVector iMi; iMi.setCombineHead16To32(iZero, intAabb);
    hkIntVector iMa; iMa.setCombineTail16To32(iZero, intAabb);
    iMi.convertS32ToF32(aabbOut.m_min);
    iMa.convertS32ToF32(aabbOut.m_max);
    aabbOut.m_max.add(halfExtent);
    aabbOut.m_min.sub(halfExtent);
}

// Q14: Take the node limit by value so both children see the same threshold.
static __forceinline hkBool32 intersectRayAabb(const hkcdRay& rayInTreeSpace, const hkAabb& bounds,
    hkSimdFloat32 limit, hkSimdFloat32& nearest)
{
    hkAabb relative;
    relative.m_min.setSub(bounds.m_min, rayInTreeSpace.m_origin);
    relative.m_max.setSub(bounds.m_max, rayInTreeSpace.m_origin);
    hkVector4f ta;
    ta.setMul(relative.m_min, rayInTreeSpace.m_invDirection);
    hkVector4f tb;
    tb.setMul(relative.m_max, rayInTreeSpace.m_invDirection);
    hkVector4f low;
    low.setMin(ta, tb);
    hkVector4f high;
    high.setMax(ta, tb);
    nearest = low.horizontalMax<3>();
    hkSimdFloat32 farthest = high.horizontalMin<3>();
    nearest.setMax(nearest, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    farthest.setMin(farthest, limit);
    return nearest.isLessEqual(farthest);
}

// Leaf visits use the live threshold because each hit can update the collector.
static inline hkBool32 intersectLeafAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdFloat32Parameter maxFraction,
    hkSimdFloat32& nearFraction)
{
    hkVector4f tMin; tMin.setSub(aabb.m_min, ray.m_origin);
    hkVector4f tMax; tMax.setSub(aabb.m_max, ray.m_origin);
    const hkVector4f invDirection = ray.m_invDirection;
    tMin.setMul(invDirection, tMin);
    tMax.setMul(invDirection, tMax);
    hkVector4f tNear; tNear.setMin(tMin, tMax);
    hkVector4f tFar; tFar.setMax(tMin, tMax);
    nearFraction.setMax(tNear.horizontalMax<3>(), hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 farFraction; farFraction.setMin(tFar.horizontalMin<3>(), maxFraction);
    return nearFraction.isLessEqual(farFraction);
}

static __forceinline void queryCastShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfoIn, const hknpShape* targetShape, const hknpQueryFilterData& targetFilterData,
    const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector)
{
    hkMonitorStream* stream = hkMonitorStream__m_instance.getData();
    stream->timerCommand("TtCastShape");

    hkTransformf queryTransform;
    queryTransform = *queryShapeInfoIn.m_shapeToWorld;
    queryTransform.getTranslation()._setTransformedPos(*targetShapeInfo.m_shapeToWorld, query.m_ray.m_origin);
    hknpShapeQueryInfo queryShapeInfo(queryShapeInfoIn);
    queryShapeInfo.m_shapeToWorld = &queryTransform;

    collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold, query.m_ray.m_direction.getComponent<3>());

    hkTransformf queryToTarget;
    queryToTarget._setMulInverseMul(*targetShapeInfo.m_shapeToWorld, *queryShapeInfoIn.m_shapeToWorld);

    queryContext->m_dispatcher->castShape(queryContext, query, queryShapeInfo, targetShape,
        targetFilterData, targetShapeInfo, queryToTarget, false, collector, startCollector);

    stream->timerCommand("Et");
}

namespace
{
    struct ShapeCastVisitor
    {
        __forceinline ShapeCastVisitor(const hknpShapeCastQuery& query, const hkcdRay& rayInTreeSpace, const hkVector4f& halfExtent,
            const hkTransformf& queryToWorld, const hknpBody* bodies, const hknpWorld& world, hknpCollisionQueryCollector* collector,
            hknpCollisionQueryCollector* startCollector)
            : m_halfExtent(halfExtent), m_queryContext(m_queryTriangle.getTriangleShape(), m_targetTriangle.getTriangleShape()), m_query(query),
              m_rayInTreeSpace(&rayInTreeSpace), m_bodies(bodies), m_collector(collector), m_startCollector(startCollector)
        {
            m_origin = query.m_ray.m_origin;
            m_queryContext.m_dispatcher = world.m_collisionQueryDispatcher;
            m_queryContext.m_shapeTagCodec = world.m_shapeTagCodec;
            m_queryShapeInfo.m_body = query.m_body;
            m_direction = query.m_ray.m_direction;
            m_maxFraction.setMin(m_direction.getComponent<3>(), collector->m_earlyOutThreshold);
            m_queryShapeInfo.m_rootShape = query.m_shape;
            m_queryShapeInfo.m_shapeToWorld = &queryToWorld;
        }
        ~ShapeCastVisitor();

        __forceinline void visit(const hknpHybridBroadPhaseTree::LeafData& leaf)
        {
            hknpShapeQueryInfo targetShapeInfo;
            hknpQueryFilterData targetFilterData;
            const int numAabbs = leaf.m_numAabbs;
            for (int i = 0; i < numAabbs; i++)
            {
                const hkAabb16& aabb16 = leaf.m_aabbs[i];
                hkAabb aabb;
                restoreExpandedAabb(aabb16, m_halfExtent, aabb);
                hkSimdFloat32 nearFraction;
                if (!intersectLeafAabb(*m_rayInTreeSpace, aabb, m_collector->m_earlyOutThreshold, nearFraction))
                    continue;

                const hkUint32 bodyId = (hkUint32(aabb16.m_key1) << 16) | aabb16.m_key;
                const hknpBody& body = m_bodies[bodyId];

                const hknpBody* queryBody = m_query.m_body;
                if (queryBody && body.m_id.value() == queryBody->m_id.value())
                    continue;
                if (m_query.m_filter)
                {
                    if (queryBody && !m_query.m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, queryBody->m_id, body.m_id))
                        continue;
                    if (!m_query.m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, m_query.m_filterData, body))
                        continue;
                }

                hkVector4f originInBody;
                hkVector4f directionInBody;
                originInBody._setTransformedInversePos(body.m_transform, m_origin);

                // src: SDK hkVector4f::_setRotatedInverseDir, using the transposed rotation.
                // Q14: Broadcast the direction components before unpacking the columns.
                hkVector4f dx; dx.setAll(m_direction.getComponent<0>());
                hkVector4f dy; dy.setAll(m_direction.getComponent<1>());
                hkVector4f dz; dz.setAll(m_direction.getComponent<2>());
                hkVector4f x, y, z;
                body.m_transform.getRotation().getCols(x, y, z);
                const hkQuadFloat32 xy = _mm_unpacklo_ps(x.m_quad, y.m_quad);
                const hkQuadFloat32 zz = _mm_shuffle_ps(_mm_unpackhi_ps(x.m_quad, y.m_quad), z.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
                x.m_quad = _mm_movelh_ps(xy, z.m_quad);
                y.m_quad = _mm_shuffle_ps(_mm_movehl_ps(x.m_quad, xy), z.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
                z.m_quad = zz;
                hkVector4f prod0; prod0.setMul(x, dx);
                hkVector4f prod1; prod1.setMul(y, dy);
                hkVector4f prod2; prod2.setMul(z, dz);
                directionInBody.setAdd(prod0, prod1);
                directionInBody.add(prod2);

                hkcdRay_setDirection(m_query.m_ray, directionInBody, m_maxFraction);
                m_query.m_ray.m_origin = originInBody;

                const hknpShape* targetShape = body.m_shape;
                targetFilterData.m_materialId = body.m_materialId;
                targetFilterData.m_collisionFilterInfo = body.m_collisionFilterInfo;
                targetFilterData.m_userData = body.m_userData;
                m_queryContext.m_shapeTagCodec->overrideInitialFilterData(hknpCollisionQueryType::SHAPE_CAST, &body, targetShape, &targetFilterData);

                targetShapeInfo.m_body = &body;
                targetShapeInfo.m_rootShape = targetShape;
                targetShapeInfo.m_shapeToWorld = &body.m_transform;
                targetShapeInfo.m_shapeConvexRadius = targetShape->m_convexRadius;
                queryCastShape(&m_queryContext, m_query, m_queryShapeInfo, targetShape, targetFilterData, targetShapeInfo,
                    m_collector, m_startCollector);
                m_maxFraction = m_collector->m_earlyOutThreshold;
            }
        }

        hkVector4f m_origin;   // 0x00
        hkVector4f m_direction;   // 0x10
        hkVector4f m_halfExtent;   // 0x20
        hkSimdFloat32 m_maxFraction;   // 0x30
        hknpInplaceTriangleShape m_queryTriangle;   // 0x40
        hknpInplaceTriangleShape m_targetTriangle;   // 0x130
        hknpCollisionQueryContext m_queryContext;   // 0x220
        hknpShapeCastQuery m_query;   // 0x250
        const hkcdRay* m_rayInTreeSpace;   // 0x2d0
        const hknpBody* m_bodies;   // 0x2d8
        hknpCollisionQueryCollector* m_collector;   // 0x2e0
        hknpCollisionQueryCollector* m_startCollector;   // 0x2e8
        hknpShapeQueryInfo m_queryShapeInfo;   // 0x2f0
    };
}

__forceinline void hknpHybridBroadPhaseUtils::castShape(const hknpHybridBroadPhaseTree* tree, unsigned int rootIdx,
    const hkcdRay& rayInTreeSpace, const hkVector4f& halfExtentInTreeSpace, const hknpShapeCastQuery& query,
    const hkTransformf& queryToWorld, const hknpBody* bodies, const hknpWorld& world, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    typedef hknpHybridBroadPhaseTree Tree;

    ShapeCastVisitor visitor(query, rayInTreeSpace, halfExtentInTreeSpace, queryToWorld, bodies, world, collector, startCollector);

    if (tree->m_rootNodeIdx != Tree::INVALID_IDX)
    {
        hkInplaceArray<unsigned int, 128> stack;
        unsigned int iIdx = rootIdx;
        for (;;)
        {
            const Tree::Node& node = tree->m_nodeManager.getNode(iIdx);
            if (!node.isLeaf())
            {
                int iIdx0 = node.m_childIdx[0];
                int iIdx1 = node.m_childIdx[1];
                const Tree::Node& node1 = tree->m_nodeManager.getNode(iIdx1);
                const Tree::Node& node0 = tree->m_nodeManager.getNode(iIdx0);
                hkAabb aabb0; restoreExpandedAabb(node0.m_volume, halfExtentInTreeSpace, aabb0);
                hkAabb aabb1; restoreExpandedAabb(node1.m_volume, halfExtentInTreeSpace, aabb1);
                hkSimdFloat32 near0, near1;
                hkBool32 intersect0 = intersectRayAabb(rayInTreeSpace, aabb0, visitor.m_maxFraction, near0);
                hkBool32 intersect1 = intersectRayAabb(rayInTreeSpace, aabb1, visitor.m_maxFraction, near1);
                if (intersect0 & intersect1)
                {
                    if (near0 < near1)
                    {
                        iIdx = iIdx0;
                        stack.pushBack(iIdx1);
                    }
                    else
                    {
                        iIdx = iIdx1;
                        stack.pushBack(iIdx0);
                    }
                    continue;
                }
                else if (intersect0)
                {
                    iIdx = iIdx0;
                    continue;
                }
                else if (intersect1)
                {
                    iIdx = iIdx1;
                    continue;
                }
            }
            else
            {
                visitor.visit(tree->m_leafDatas[node.m_childIdx[0]]);
            }

            if (stack.isEmpty())
                break;
            iIdx = stack.back();
            stack.popBack();
        }
    }
}

// src: PC_PDB_2019 0x14178c460
void hknpHybridBroadPhase::castShape(const hknpShapeCastQuery& query, const hkRotationf& queryShapeOrientation,
    const hknpBody* bodies, const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector) const
{
    hkTransformf queryToWorld;
    queryToWorld.set(queryShapeOrientation, query.m_ray.m_origin);

    hkAabb aabb;
    query.m_shape->calcAabb(queryToWorld, aabb);
    hkSimdFloat32 aabbExpansion;
    aabbExpansion.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::fromFloat(query.m_startTolerance));
    aabb.expandBy(aabbExpansion);

    // Both endpoints are continuous positions in tree space, without integer rounding.
    const hkVector4f offset = intSpaceUtil.m_bitOffsetLow;
    hkAabb intAabb;
    intAabb.m_min.setAdd(aabb.m_min, offset);
    intAabb.m_max.setAdd(aabb.m_max, offset);
    intAabb.m_min.setMul(intAabb.m_min, intSpaceUtil.m_bitScale);
    intAabb.m_max.setMul(intAabb.m_max, intSpaceUtil.m_bitScale);
    hkVector4f intHalfExtents;
    intAabb.getHalfExtents(intHalfExtents);
    hkVector4f intOrigin;
    intAabb.getCenter(intOrigin);

    // Q14: Copy the direction after computing the bounds, then transform it in place.
    const hkVector4f direction = query.m_ray.m_direction;
    hkVector4f intDirection;
    intSpaceUtil.transformDirectionIntoIntSpace(direction, intDirection);
    hkcdRay intRay;
    hkcdRay_setDirection(intRay, intDirection, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    intRay.m_origin = intOrigin;

    for (hkUint8 i = 0; i < m_numLayers; i++)
    {
        if (query.m_filter && !query.m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, i))
            continue;

        const hknpHybridBroadPhaseTree* tree = m_trees[i];
        hknpHybridBroadPhaseUtils::castShape(tree, tree->m_rootNodeIdx, intRay, intHalfExtents, query, queryToWorld,
            bodies, world, collector, startCollector);
    }
}
}   // namespace ns_hknpHybridBroadPhase_castShape
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14178d920  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase.cpp:778
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpHybridBroadPhase_getClosestPoints {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/Aabb16/hkAabb16.h (shared layout + getKey helper)
static inline void getKey(const hkAabb16& a, unsigned int& key) { key = (a.m_key1 << 16) | a.m_key; }

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/IntSpaceUtil/hkIntSpaceUtil.h (the one used member)
class hkIntSpaceUtil
{
public:
    inline hkAabb restoreAabb(const hkAabb16& aabbI) const
    {
        hkAabb aabbOut;
        hkIntVector iZero; iZero.setZero();
        hkIntVector intAabb; intAabb.load<4>((const unsigned int*)&aabbI);
        hkIntVector iMi; iMi.setCombineHead16To32(iZero, intAabb);
        hkIntVector iMa; iMa.setCombineTail16To32(iZero, intAabb);
        hkVector4f mi; iMi.convertS32ToF32(mi);
        hkVector4f ma; iMa.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        ma.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
        return aabbOut;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Distance/hkcdDistanceAabbAabb.inl
inline hkSimdFloat32 hkcdAabbAabbDistanceSquared(const hkAabb& a, const hkVector4f& center, const hkVector4f& halfExtents)
{
    hkVector4f expandedMin; expandedMin.setSub(a.m_min, halfExtents);
    hkVector4f expandedMax; expandedMax.setAdd(a.m_max, halfExtents);

    hkVector4f projection;
    projection.setMin(expandedMax, center);
    projection.setMax(expandedMin, projection);

    return projection.distanceToSquared(center);
}

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.h (members and the used inline members)
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    static inline hkMonitorStream* getInstancePtr() { return hkMonitorStream__m_instance.getData(); }
    inline char* getEnd() { return m_end.val(); }
    inline char* getCapacityMinus16() { return m_capacityMinus16.val(); }
    inline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    inline void setEnd(char* ptr) { m_end = ptr; }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.inl (the scoped timer helper: its constructor and destructor)
class hkTimeFunctionHelper
{
public:
    inline hkTimeFunctionHelper(hkMonitorStream* ptr) : m_streamPtr(ptr) {}
    inline ~hkTimeFunctionHelper()
    {
        if (m_streamPtr->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(m_streamPtr->getEnd());
            h->m_commandAndMonitor = "Et";
            h->m_time0 = (unsigned int)__rdtsc();
            m_streamPtr->setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
    hkMonitorStream* m_streamPtr;
};

// src: PDB 1.10.155 (the discriminant of the body id handle)
struct hknpBodyIdBaseDiscriminant {};
// src: PDB 1.10.155 (the discriminant of the material id handle)
struct hknpMaterialIdBaseDiscriminant {};

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 2147483647,
        PRESET_WORLD = 0
    };

    hknpBodyId() {}
    hknpBodyId(Preset aePreset) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(aePreset) {}
};

struct hknpMaterialId : public hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 65535,
        PRESET_DEFAULT = 0
    };

    hknpMaterialId() {}
    hknpMaterialId(Preset aePreset) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(aePreset) {}
};

// src: PDB 1.10.155 (the query type enumeration with its enumerators)
struct hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0,
        RAY_CAST = 1,
        SHAPE_CAST = 2,
        POINT_QUERY = 3,
        GET_CLOSEST_POINTS = 4,
        QUERY_AABB = 5
    };
};

class hknpBody;
class hknpShape;
class hknpShapeKeyMask;

// src: PDB 1.10.155 (class layouts)
struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    void reset() { m_key = 0xffffffff; m_size = 0; }

    unsigned int m_key;
    int m_size;
};

// src: PDB 1.10.155 (the shape query info: its members at their offsets, the constructors and setFromInfo)
struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    hknpShapeQueryInfo()
    {
        m_body = (const hknpBody*)0;
        m_rootShape = (const hknpShape*)0;
        m_shapeKeyPath.reset();
        m_parentShape = (const hknpShape*)0;
        m_shapeScale.setAll(1.0f);
        m_shapeToWorld = (const hkTransformf*)0;
        m_shapeKeyMask = (const hknpShapeKeyMask*)0;
        m_shapeScaleOffset.setZero();
        m_shapeIsScaled = 0;
        m_shapeScaleMode = 0;
        m_shapeConvexRadius = 0.0f;
    }

    hknpShapeQueryInfo(const hknpShapeQueryInfo& other) { setFromInfo(other); }

    void setFromInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }
};

// src: PDB 1.10.155 (the query filter data: its members, the constructor and setFromBody)
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;

    hknpQueryFilterData() : m_materialId(hknpMaterialId::INVALID), m_collisionFilterInfo(0), m_userData(0) {}

    void setFromBody(const hknpBody& body);
};

// src: PDB 1.10.155 (the shape: the convex radius at its offset; the rest is a gap named by its offset)
class hkRefCountedProperties;
class hknpShape : public hkReferencedObject
{
public:
    virtual void unknownSlot020();
    virtual void unknownSlot028();
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    const hkRefCountedProperties* m_properties;
    hkUint64 unknown028;
};

// src: PDB 1.10.155 (the body: its members at their offsets)
class hknpBody
{
public:
    hkTransformf m_transform;
    uint8_t unknown040[4];
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    uint8_t unknown068[4];
    unsigned int m_broadPhaseId;
    hknpMaterialId m_materialId;
    uint8_t unknown072;
    unsigned char m_timAngle;
    unsigned short m_maxTimDistance;
    unsigned short m_maxContactDistance;
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
    uint8_t unknown07c[3];
    unsigned char m_shapeSizeDiv16;
    uint8_t unknown080[8];
    unsigned __int64 m_userData;
};

// src: PDB 1.10.155 (setFromBody)
inline void hknpQueryFilterData::setFromBody(const hknpBody& body)
{
    m_materialId = body.m_materialId;
    m_collisionFilterInfo = body.m_collisionFilterInfo;
    m_userData = body.m_userData;
}

// src: PDB 1.10.155 (the collision filter: the two isCollisionEnabled overloads)
class hknpCollisionFilter
{
public:
    virtual ~hknpCollisionFilter();
    virtual void unknown008();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void filterBodyPairs();
    virtual void unknown028();
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, unsigned char layerIndex) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpQueryFilterData& queryFilterData, const hknpBody& body) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId queryBodyId, hknpBodyId targetBodyId) const;
};

// src: PDB 1.10.155 (the shape tag codec: overrideInitialFilterData)
class hknpShapeTagCodec
{
public:
    virtual ~hknpShapeTagCodec();
    virtual void unknown008();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* targetShape, hknpQueryFilterData* targetShapeFilterData) const;
};

// src: PDB 1.10.155 (the collector: the early-out threshold at its offset)
class hknpCollisionQueryCollector
{
public:
    uint8_t unknown000[0x10];
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: PDB 1.10.155 (the query context: its members)
struct hknpCollisionQueryContext
{
    hknpCollisionQueryContext(struct hknpTriangleShape* queryTriangle, struct hknpTriangleShape* targetTriangle)
        : m_dispatcher(0), m_shapeTagCodec(0), m_queryTriangle(queryTriangle), m_targetTriangle(targetTriangle), m_externallyAllocatedTriangles(true)
    {
    }

    inline ~hknpCollisionQueryContext();

    const class hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    struct hknpTriangleShape* m_queryTriangle;
    struct hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

// src: PDB 1.10.155 (the query: the filter, the filter data and the level of detail)
struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
    uint8_t unknown019[7];
};

// src: PDB 1.10.155 (the closest-points query: its members)
struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

// src: PDB 1.10.155 (the dispatcher base: getClosestPoints)
class hknpCollisionQueryDispatcherBase
{
public:
    void getClosestPoints(hknpCollisionQueryContext* context, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape, const hknpQueryFilterData& filterData, const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget, bool queryShapeIsBody, hknpCollisionQueryCollector* collector) const;
};

// src: Havok 2014.1.0 SDK, Physics/Physics/Collide/Query/hknpShapeQueryInterface.inl (setEOT)
inline void hknpShapeQueryInterface_setEOT(const hkSimdFloat32& maxFractionOrDistance, hkSimdFloat32* collectorEOT)
{
    collectorEOT->setMin(*collectorEOT, maxFractionOrDistance);
}

// src: Havok 2014.1.0 SDK, Physics/Physics/Collide/Query/hknpShapeQueryInterface.h (getClosestPoints, the timed closest-points helper)
class hknpShapeQueryInterface
{
public:
    static __forceinline void getClosestPoints(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo, const hknpShape& targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) // inlined at its call site, as in the game
    {
        hkMonitorStream* timerStream = hkMonitorStream::getInstancePtr();
        if (timerStream->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(timerStream->getEnd());
            h->m_commandAndMonitor = "TtGetClosestPoints";
            h->m_time0 = (unsigned int)__rdtsc();
            timerStream->setEnd(reinterpret_cast<char*>(h + 1));
        }
        hkTimeFunctionHelper timerHelper(timerStream);

        hknpShapeQueryInfo queryShapeInfoWithConvexRadius(queryShapeInfo);
        queryShapeInfoWithConvexRadius.m_shapeConvexRadius = query.m_shape->m_convexRadius;

        hknpShapeQueryInfo targetShapeInfoWithConvexRadius(targetShapeInfo);
        targetShapeInfoWithConvexRadius.m_shapeConvexRadius = targetShape.m_convexRadius;

        hkTransformf queryToTarget;
        queryToTarget._setMulInverseMul(*targetShapeInfo.m_shapeToWorld, *queryShapeInfo.m_shapeToWorld);

        hkSimdFloat32 maxDist = hkSimdFloat32::fromFloat(query.m_maxDistance);
        hknpShapeQueryInterface_setEOT(maxDist, &collector->m_earlyOutThreshold);

        queryContext->m_dispatcher->getClosestPoints(queryContext, query, queryShapeInfoWithConvexRadius, &targetShape, targetShapeFilterData, targetShapeInfoWithConvexRadius, queryToTarget, false, collector);
    }
};

// src: PDB 1.10.155 (the triangle shape: its size; the rest is a gap named by its offset)
struct hknpTriangleShape : public hkReferencedObject
{
    uint8_t getClassType[0xe0];
};

// src: PDB 1.10.155 (the in-place triangle shape: its buffer and constructor)
class hknpInplaceTriangleShape
{
public:
    hknpInplaceTriangleShape(float radius = 0.0f);

    hknpTriangleShape* getTriangleShape() { return reinterpret_cast<hknpTriangleShape*>(m_buffer); }

    __declspec(align(16)) hkUint8 m_buffer[0xf0];
};

// src: PDB 1.10.155 (the hybrid tree: its node, leaf data, node manager and members at their offsets)
template <typename AabbTreeNodeIndex, typename AabbTreeLeafIndex, typename AabbTreeBox>
class hknpHybridAabbTree
{
public:
    struct Node
    {
        struct NodeDataType
        {
            unsigned int m_childIdx[2];
        };

        struct NodeLeafType
        {
            unsigned int m_leafArrayIdx;
            unsigned int m_leafFlg;
        };

        bool isLeaf() const { return m_leafData.m_leafFlg == 0x7fffffff; }

        AabbTreeBox m_volume;
        union
        {
            NodeDataType m_nodeData;
            NodeLeafType m_leafData;
        };
        int m_totalNumberOfLeafs;
        uint8_t unknown01c[4];
    };

    struct LeafData
    {
        int m_numAabbs;
        unsigned int m_age;
        uint8_t unknown008[8];
        AabbTreeBox m_aabbs[31];
    };

    class NodeManager
    {
    public:
        const Node* getNode(unsigned int idx) const { return &m_nodes[idx]; }
        Node* getNode(unsigned int idx) { return &m_nodes[idx]; }

        hkArray<Node, hkContainerHeapAllocator> m_nodes;
        hkArray<unsigned int, hkContainerHeapAllocator> m_freeList;
    };

    const Node* getNode(unsigned int idx) const { return m_nodeManager.getNode(idx); }

    template <typename Visitor>
    static void closestPoint(const hknpHybridAabbTree* tree, AabbTreeNodeIndex rootNodeIdx, const hkVector4f& posInWorldSpace, const hkVector4f& halfExtentInWorldSpace, const hkIntSpaceUtil& intSpaceUtil, Visitor& visitor);

    NodeManager m_nodeManager;
    unsigned int m_rootNodeIdx;
    int m_numLeaves;
    int m_numObjects;
    uint8_t unknown02c[4];
    hkArray<LeafData, hkContainerHeapAllocator> m_leafDatas;
    hkArray<unsigned int, hkContainerHeapAllocator> m_freeLeafDataIdx;
    int m_numObjPerLeaf;
};

// src: PDB 1.10.155 (the context destructor)
__forceinline hknpCollisionQueryContext::~hknpCollisionQueryContext()
{
    if (!m_externallyAllocatedTriangles)
    {
        m_queryTriangle->removeReference();
        m_targetTriangle->removeReference();
    }
}

// src: PDB 1.10.155 (the world: the dispatcher and the shape tag codec at their offsets; the rest is a gap named by its offset)
class hknpWorld : public hkReferencedObject
{
public:
    uint8_t getClassType[0x1f0];
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    uint8_t unknown208[0x430];
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    uint8_t unknown640[0x90];
};

namespace
{
    // src: PC_PDB_2019 `anonymous-namespace'::ClosestPointVisitor (members at their offsets); constructor signature from PC_PDB_2019 0x1417986a0
    struct ClosestPointVisitor
    {
        hkVector4f m_queryStartPoint;
        hkVector4f m_posInWorldSpace;
        hkVector4f m_halfExtentInWorldSpace;
        hkSimdFloat32 m_maxDistSquared;
        hknpInplaceTriangleShape m_queryTriangle;
        hknpInplaceTriangleShape m_targetTriangle;
        hknpCollisionQueryContext m_queryContext;
        const hknpClosestPointsQuery& m_query;
        const hknpBody* m_bodies;
        hknpCollisionQueryCollector* m_collector;
        hknpShapeQueryInfo m_queryShapeInfo;
        const hkIntSpaceUtil& m_intSpaceUtil;

        ClosestPointVisitor(const hknpClosestPointsQuery& query, const hkVector4f& posInWorldSpace, const hkVector4f& halfExtentInWorldSpace, const hknpBody* bodies, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector)
            : m_posInWorldSpace(posInWorldSpace)
            , m_halfExtentInWorldSpace(halfExtentInWorldSpace)
            , m_queryContext(m_queryTriangle.getTriangleShape(), m_targetTriangle.getTriangleShape())
            , m_query(query)
            , m_bodies(bodies)
            , m_collector(collector)
            , m_intSpaceUtil(intSpaceUtil)
        {
        }

        hkSimdFloat32 maxDistSquared() const { return m_maxDistSquared; }

        // Q14: Return the expanded corners together to retain one aligned half-extent load.
        inline hkAabb getExpandedBounds(const hkAabb16& aabb16, const hkVector4f& extent) const
        {
            const hkAabb aabb = m_intSpaceUtil.restoreAabb(aabb16);
            hkVector4f expandedMin;
            expandedMin.setSub(aabb.m_min, extent);
            hkVector4f expandedMax;
            expandedMax.m_quad = _mm_add_ps(
                _mm_load_ps(reinterpret_cast<const float*>(&aabb.m_max)),
                _mm_load_ps(reinterpret_cast<const float*>(&extent)));
            return hkAabb(expandedMin, expandedMax);
        }

        __forceinline void visit(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData& leafData)
        {
            hknpShapeQueryInfo targetShapeInfo;
            hknpQueryFilterData targetShapeFilterData;

            const int numAabbs = leafData.m_numAabbs;
            for (int aabbIndex = 0; aabbIndex < numAabbs; ++aabbIndex)
            {
                const hkAabb16& aabb16 = leafData.m_aabbs[aabbIndex];

                hkAabb bounds = getExpandedBounds(aabb16, m_halfExtentInWorldSpace);
                hkVector4f projection;
                projection.setMin(bounds.m_max, m_posInWorldSpace);
                projection.setMax(bounds.m_min, projection);
                projection.sub(m_posInWorldSpace);
                // Q14: Reuse the lower corner for the squared displacement after clamping.
                bounds.m_min.setMul(projection, projection);
                if (bounds.m_min.horizontalAdd<3>().isGreater(m_maxDistSquared))
                {
                    continue;
                }

                unsigned int targetBodyId;
                getKey(aabb16, targetBodyId);
                const hknpBody* body = &m_bodies[targetBodyId];
                const hknpBody* queryBody = m_query.m_body;

                if (queryBody && (body->m_id == queryBody->m_id))
                {
                    continue;
                }

                if (m_query.m_filter)
                {
                    if (queryBody && !m_query.m_filter->isCollisionEnabled(hknpCollisionQueryType::GET_CLOSEST_POINTS, queryBody->m_id, body->m_id))
                    {
                        continue;
                    }
                    if (!m_query.m_filter->isCollisionEnabled(hknpCollisionQueryType::GET_CLOSEST_POINTS, m_query.m_filterData, *body))
                    {
                        continue;
                    }
                }

                const hknpShape* targetShape = body->m_shape;
                targetShapeFilterData.setFromBody(*body);
                m_queryContext.m_shapeTagCodec->overrideInitialFilterData(hknpCollisionQueryType::GET_CLOSEST_POINTS, body, targetShape, &targetShapeFilterData);

                targetShapeInfo.m_rootShape = targetShape;
                targetShapeInfo.m_body = body;
                targetShapeInfo.m_shapeToWorld = &body->m_transform;
                targetShapeInfo.m_shapeConvexRadius = targetShape->m_convexRadius;

                hknpShapeQueryInterface::getClosestPoints(&m_queryContext, m_query, m_queryShapeInfo, *targetShape, targetShapeFilterData, targetShapeInfo, m_collector);

                m_maxDistSquared = m_collector->m_earlyOutThreshold * m_collector->m_earlyOutThreshold;
            }
        }
    };
}

// src: Havok 2014.1.0 SDK, Physics/Physics/Collide/BroadPhase/Hybrid/hknpHybridAabbTree.inl (closestPoint)
template <typename AabbTreeNodeIndex, typename AabbTreeLeafIndex, typename AabbTreeBox>
template <typename Visitor>
__forceinline void hknpHybridAabbTree<AabbTreeNodeIndex, AabbTreeLeafIndex, AabbTreeBox>::closestPoint(const hknpHybridAabbTree* tree, AabbTreeNodeIndex rootNodeIdx, const hkVector4f& posInWorldSpace, const hkVector4f& halfExtentInWorldSpace, const hkIntSpaceUtil& intSpaceUtil, Visitor& visitor)
{
    if (tree->m_rootNodeIdx == 0x7fffffff)
    {
        return;
    }

    hkInplaceArray<unsigned int, 128, hkContainerHeapAllocator> stack;
    unsigned int iIdx = rootNodeIdx;
    while (true)
    {
        const Node* node = tree->getNode(iIdx);
        if (!node->isLeaf())
        {
            unsigned int iIdx0 = node->m_nodeData.m_childIdx[0];
            unsigned int iIdx1 = node->m_nodeData.m_childIdx[1];
            const Node* node0 = tree->getNode(iIdx0);
            const Node* node1 = tree->getNode(iIdx1);

            hkAabb aabb0 = intSpaceUtil.restoreAabb(node0->m_volume);
            hkAabb aabb1 = intSpaceUtil.restoreAabb(node1->m_volume);

            const hkSimdFloat32 maxDist = visitor.maxDistSquared();
            hkSimdFloat32 squaredDist0 = hkcdAabbAabbDistanceSquared(aabb0, posInWorldSpace, halfExtentInWorldSpace);
            unsigned int intersect0 = squaredDist0.isLessEqual(maxDist);

            hkSimdFloat32 squaredDist1 = hkcdAabbAabbDistanceSquared(aabb1, posInWorldSpace, halfExtentInWorldSpace);
            unsigned int intersect1 = squaredDist1.isLessEqual(maxDist);

            if ((intersect0 & intersect1) != 0)
            {
                if (squaredDist0 < squaredDist1)
                {
                    iIdx = iIdx0;
                    stack.pushBack(iIdx1);
                }
                else
                {
                    iIdx = iIdx1;
                    stack.pushBack(iIdx0);
                }
                continue;
            }
            if (intersect0)
            {
                iIdx = iIdx0;
                continue;
            }
            if (intersect1)
            {
                iIdx = iIdx1;
                continue;
            }
        }
        else
        {
            const unsigned int leafIdx = node->m_leafData.m_leafArrayIdx;
            visitor.visit(tree->m_leafDatas[leafIdx]);
        }

        if (stack.isEmpty())
        {
            break;
        }
        iIdx = stack.back();
        stack.popBack();
    }
}

class hknpBroadPhaseConfig;

// src: PDB 1.10.155 (the broad phase base)
class hknpBroadPhase
{
public:
    virtual ~hknpBroadPhase();
    hkRefPtr<const hknpBroadPhaseConfig> m_broadPhaseConfig;
};

// src: PDB 1.10.155 (the hybrid broad phase: the trees and the layer count at their offsets)
class hknpHybridBroadPhase : public hknpBroadPhase
{
public:
    typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> Tree;

    virtual void getClosestPoints(const hknpClosestPointsQuery& query, const hkTransformf& queryShapeTransform, const hknpBody* bodies, const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector) const;

    Tree* m_trees[8];
    hkBool m_isTreeVolatile[8];
    hkBool m_isTreeDirty[8];
    int m_numLayers;
    hkArray<int, hkContainerHeapAllocator> m_collideTreePairs;
    uint8_t unknown078[0x18];  // m_dirtyBodies (hkBitField)
    unsigned int m_minDirtyBodiesBit;
    unsigned int m_maxDirtyBodiesBit;
    class hknpHybridBroadPhaseTaskContext* m_taskContext;
};

// src: PC_PDB_2019 0x14178d920
void hknpHybridBroadPhase::getClosestPoints(const hknpClosestPointsQuery& query, const hkTransformf& queryShapeTransform, const hknpBody* bodies, const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector) const
{
    hkAabb queryShapeAabb;
    query.m_shape->calcAabb(queryShapeTransform, queryShapeAabb);

    hkVector4f halfExtent;
    hkVector4f center;
    queryShapeAabb.getCenter(center);
    queryShapeAabb.getHalfExtents(halfExtent);

    for (unsigned char i = 0; i < m_numLayers; i++)
    {
        if (query.m_filter && !query.m_filter->isCollisionEnabled(hknpCollisionQueryType::GET_CLOSEST_POINTS, i))
        {
            continue;
        }

        // Q14: Read the root before constructing the per-layer visitor.
        const Tree* tree = m_trees[i];
        const unsigned int rootNodeIdx = tree->m_rootNodeIdx;
        {
            ClosestPointVisitor visitor(query, center, halfExtent, bodies, intSpaceUtil, collector);
            visitor.m_queryContext.m_dispatcher = world.m_collisionQueryDispatcher;
            visitor.m_queryContext.m_shapeTagCodec = world.m_shapeTagCodec;
            visitor.m_queryShapeInfo.m_body = query.m_body;
            visitor.m_queryShapeInfo.m_rootShape = query.m_shape;
            visitor.m_queryShapeInfo.m_shapeToWorld = &queryShapeTransform;
            hkSimdFloat32 maxDist = hkSimdFloat32::fromFloat(query.m_maxDistance);
            maxDist.setMin(maxDist, collector->m_earlyOutThreshold);
            visitor.m_maxDistSquared = maxDist * maxDist;
            Tree::closestPoint(tree, rootNodeIdx, center, halfExtent, intSpaceUtil, visitor);
        }
    }
}
}   // namespace ns_hknpHybridBroadPhase_getClosestPoints
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14178e380  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase.cpp:396
namespace ns_hknpHybridBroadPhase_updateDirtyBodies {
extern unsigned long hkMonitorStream_m_instance;   // hkMonitorStream's thread-local slot

class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;

        void setTime()
        {
            m_time0 = static_cast<hkUint32>(__rdtsc());
        }
    };

    static hkMonitorStream& getInstance()
    {
        return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }

    bool memoryAvailable() const
    {
        return m_end < m_capacityMinus16;
    }

    void setEnd(char* ptr)
    {
        m_end = ptr;
    }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, struct hknpMotionIdBaseDiscriminant> {};
struct hknpMaterialId : hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant> {};
struct hknpBodyQualityId : hkHandle<hkUint8, 0xff, struct hknpBodyQualityIdBaseDiscriminant> {};
struct hknpCollisionFlags : hkFlags<void, int> {};

struct hkAabb16
{
    hkUint16 m_min[3], m_key;
    hkUint16 m_max[3], m_key1;
};

class hknpBody
{
public:
    enum SpuFlagsEnum {};
    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    hkUint32 m_collisionFilterInfo;
    const class hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id, m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    hkUint32 m_broadPhaseId;
    hknpMaterialId m_materialId;
    hknpBodyQualityId m_qualityId;
    hkUint8 m_timAngle;
    hkUint16 m_maxTimDistance, m_maxContactDistance;
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    hkFlags<SpuFlagsEnum, hkUint8> m_spuFlags;
    hkUint8 m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUint64 m_userData;
};

class hkBitField
{
public:
    void assignAll(int value)
    {
        const int fill = value ? -1 : 0;
        hkString::memSet4(m_words.begin(), fill, m_words.getSize());
    }

    hkArray<hkUint32> m_words;
    int m_numBits;
};

class hknpBroadPhaseConfig;
class hknpHybridBroadPhaseTaskContext;

class hknpHybridBroadPhase : public hknpBroadPhase
{
public:
    void updateDirtyBodies(hknpBody* bodies);

    hkRefPtr<const hknpBroadPhaseConfig> m_broadPhaseConfig;
    void* m_trees[8];
    hkBool m_isTreeVolatile[8];
    hkBool m_isTreeDirty[8];
    int m_numLayers;
    hkArray<int> m_collideTreePairs;
    hkBitField m_dirtyBodies;
    unsigned int m_minDirtyBodiesBit;
    unsigned int m_maxDirtyBodiesBit;
    hknpHybridBroadPhaseTaskContext* m_taskContext;
};

// `anonymous namespace'::hknpHybridBroadPhaseInternals::assignBodiesToTrees
void hknpHybridBroadPhaseInternals_assignBodiesToTrees(hknpHybridBroadPhase* broadPhase, hknpBodyId* ids, hkUint8* layerIndices, int numIds, hknpBody* bodies);

namespace {

template<int Capacity>
struct DirtyBodyDispatcher
{
    DirtyBodyDispatcher(hknpHybridBroadPhase* broadPhase, hknpBody* bodies)
        : m_broadPhase(broadPhase), m_bodies(bodies)
    {
    }

    ~DirtyBodyDispatcher()
    {
        if (m_bodyIds.getSize())
        {
            hknpHybridBroadPhaseInternals_assignBodiesToTrees(m_broadPhase, m_bodyIds.begin(), m_layerIndices, m_bodyIds.getSize(), m_bodies);
        }
    }

    void onBitSet(int index)
    {
        if (m_bodies[index].m_broadPhaseId + 1u != 0)
        {
            hknpBodyId id;
            id.m_value = index;
            m_bodyIds.pushBackUnchecked(id);
            if (m_bodyIds.getSize() == Capacity)
            {
                hknpHybridBroadPhaseInternals_assignBodiesToTrees(m_broadPhase, m_bodyIds.begin(), m_layerIndices, m_bodyIds.getSize(), m_bodies);
                m_bodyIds.clear();
            }
        }
    }

    hknpHybridBroadPhase* m_broadPhase;
    hknpBody* m_bodies;
    hkInplaceArray<hknpBodyId, Capacity> m_bodyIds;
    hkUint8 m_layerIndices[Capacity];
};

struct hkBitFieldEx
{
    template<class Collector>
    static __forceinline void forEach(const hkBitField& bitField, int firstBit, int lastBit, Collector& collector)
    {
        firstBit = hkMath::max2(firstBit, 0);
        lastBit = hkMath::min2(lastBit, bitField.m_numBits - 1);
        if (lastBit < firstBit)
            return;
        const int firstWordIndex = firstBit >> 5;
        const int lastWordIndex = lastBit >> 5;
        const int numWords = lastWordIndex - firstWordIndex + 1;
        const hkUint32* word = bitField.m_words.begin() + firstWordIndex;
        for (int i = 0; i < numWords; ++i, ++word)
        {
            hkUint32 mask = ~0u;
            while (*word & mask)
            {
                int bitIndex = hkMath::countTrailingZeros(*word & mask);
                mask &= (~0u << bitIndex) << 1;
                bitIndex += (firstWordIndex + i) << 5;
                collector.onBitSet(bitIndex);
            }
        }
    }
};

}

// src: PC_PDB_2019 0x14178e380
void hknpHybridBroadPhase::updateDirtyBodies(hknpBody* bodies)
{
    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.m_end);
            h->m_commandAndMonitor = "TtUpdateDirtyBodies";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    {
        DirtyBodyDispatcher<256> dispatcher(this, bodies);
        hkBitFieldEx::forEach(m_dirtyBodies, m_minDirtyBodiesBit, m_maxDirtyBodiesBit, dispatcher);
    }

    m_dirtyBodies.assignAll(0);
    m_minDirtyBodiesBit = 0xffffffff;
    m_maxDirtyBodiesBit = 0;

    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.m_end);
            h->m_commandAndMonitor = "Et";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
}
}   // namespace ns_hknpHybridBroadPhase_updateDirtyBodies

// @f4 0x1417904c0  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseUtils.cxx:555
namespace ns_hknpHybridBroadPhaseUtils_build {
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) {
    m_initialCapacity = capacity;
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->m_size = 0;
    }
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};

struct __declspec(align(16)) hkAabb16 {
  unsigned short m_min[3], m_key, m_max[3], m_key1;

  unsigned getKey() const { return (unsigned(m_key1) << 16) | m_key; }
};
struct hknpBodyId {
  unsigned m_value;
};
class hknpShape;
class hknpBody {
public:
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const hknpShape* m_shape;
  hkAabb16 m_aabb;
  const hkAabb16 &getAabb() const { return m_aabb; }
  hknpBodyId m_id, m_nextAttachedBodyId;
  unsigned m_motionId, m_broadPhaseId;
  char materialAndMotion[32];
};
template <class T, class Index, class Volume> class hknpHybridAabbTree {
public:
  struct Node {
    Volume m_volume;
    Index m_leafData;
    int m_sibling, m_totalNumberOfLeafs;
  };
  struct LeafData {
    int m_numAabbs;
    unsigned m_age;
    Volume m_aabbs[31];
  };
  hkArray<Node> m_nodes;
  hkArray<Index> m_freeList;
  Index m_rootNodeIdx;
  int m_numLeaves, m_numObjects;
  hkArray<LeafData> m_leafDatas;
  void build(Volume *, T *, int);
  static void collectLeaves(Index, const hknpHybridAabbTree *,
                            hkArray<Index> &);
};
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> Tree;
class hknpHybridBroadPhaseUtils {
public:
  static void build(Tree *, hknpBody *, hknpBodyId *, int);
};

// src: PC_PDB_2019 0x1417904c0
void hknpHybridBroadPhaseUtils::build(Tree *tree, hknpBody *bodies,
                                      hknpBodyId *ids, int numObjects) {
  hkAabb16 *volumes = hkAllocateStack<hkAabb16>(numObjects);
  for (int i = 0; i < numObjects; ++i)
    volumes[i] = bodies[ids[i].m_value].getAabb();
  tree->build(volumes, reinterpret_cast<unsigned *>(ids), numObjects);
  hkDeallocateStack(volumes, numObjects);
  hkLocalArray<unsigned> leafIdx(numObjects);
  Tree::collectLeaves(tree->m_rootNodeIdx, tree, leafIdx);
  for (int iLeaf = 0; iLeaf < leafIdx.getSize(); ++iLeaf) {
    const unsigned dataIndex = tree->m_nodes[leafIdx[iLeaf]].m_leafData;
    for (int ib = 0; ib < tree->m_leafDatas[dataIndex].m_numAabbs; ++ib) {
      const hkUlong bIdx = tree->m_leafDatas[dataIndex].m_aabbs[ib].getKey();
      hknpBody &body = bodies[bIdx];
      body.m_broadPhaseId = (body.m_broadPhaseId & 0xe0000000) | leafIdx[iLeaf];
    }
  }
}
}   // namespace ns_hknpHybridBroadPhaseUtils_build

// @f4 0x141790980  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseUtils.cxx:937
namespace ns_hknpHybridBroadPhaseUtils_addBodyBatch {
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {};
struct hknpMotionId : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
class hknpShape;
class hknpBody {
  public:
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const hknpShape *m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id, m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned m_broadPhaseId;
    hkUint16 m_materialId;
    unsigned char m_qualityId, m_timAngle;
    unsigned short m_maxTimDistance, m_maxContactDistance;
    unsigned m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags, m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUlong m_userData;
};
template <class Index, class Data, class Bounds> class hknpHybridAabbTree {
  public:
    struct __declspec(align(16)) Node {
        Bounds m_volume;
        struct NodeDataType {
            Index m_childIdx[2];
        };
        struct NodeLeafType {
            Index m_leafArrayIdx;
            unsigned m_leafFlg;
        };
        union {
            NodeDataType m_nodeData;
            NodeLeafType m_leafData;
        };
        int m_totalNumberOfLeafs;
    };
    struct NodeManager {
        hkArray<Node> m_nodes;
        hkArray<Index> m_freeList;
    } m_nodeManager;
    Index m_rootNodeIdx;
    int m_numLeaves, m_numObjects;
    Node *getRootNodeNonZero() { return &m_nodeManager.m_nodes[m_rootNodeIdx]; }
    static unsigned queryClosestLeaf(const Node *, const hknpHybridAabbTree *, unsigned *const, unsigned);
    int fixupVolume(Node *);
};
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> BroadPhaseTree;
template <class T> class hkFixedArray {
  protected:
    hkPadSpu<T *> m_data;
    hkPadSpu<int> m_size;
    hkFixedArray(T *ptr, int size) : m_data(ptr), m_size(size) {}

  public:
    T *begin() { return m_data; }
    T &operator[](int i) { return m_data[i]; }
    int getSize() const { return m_size; }
};
template <class T> class hkLocalBuffer : public hkFixedArray<T> {
  public:
    hkLocalBuffer(int n) : hkFixedArray<T>(hkAllocateStack<T>(n), n) {}
    ~hkLocalBuffer() { hkDeallocateStack(begin(), getSize()); }
};
struct TreeSortData {
    unsigned m_key, m_userData;
};
namespace hkAlgorithm {
template <class T> class less {
  public:
    bool operator()(const T &, const T &) const;
};
template <class T, class Less> void quickSortRecursive(T *, int, int, Less);
template <class T, class Less> inline void quickSort(T *data, int size, Less less) {
    if (size > 1)
        quickSortRecursive(data, 0, size - 1, less);
}
template <class T> inline void quickSort(T *data, int size) { quickSort(data, size, less<T>()); }
} // namespace hkAlgorithm
static inline void getCenter(const hkAabb16 &box, unsigned *center) {
    for (int axis = 0; axis < 3; ++axis)
        center[axis] = (box.m_min[axis] >> 1) + (box.m_max[axis] >> 1);
}
class hknpHybridBroadPhaseUtils {
    static void insertToLeaf(hknpBodyId *, int, hknpBody *, BroadPhaseTree *, unsigned);

  public:
    static void addBody(BroadPhaseTree *, hknpBodyId, hknpBody *);
    static void addBodyBatch(BroadPhaseTree *, unsigned char, const hknpBodyId *, int, hknpBody *);
};

// src: PC_PDB_2019 0x141790980
void hknpHybridBroadPhaseUtils::addBodyBatch(BroadPhaseTree *tree, unsigned char treeIndex, const hknpBodyId *idx,
                                             int numIdx, hknpBody *bodies) {
    if (tree->m_rootNodeIdx == 0x7fffffff) {
        hknpBody &body = bodies[idx[numIdx - 1].value()];
        body.m_broadPhaseId = (body.m_broadPhaseId & 0x1fffffff) | (unsigned(treeIndex) << 29);
        addBody(tree, idx[numIdx - 1], bodies);
        if (!--numIdx)
            return;
    }
    tree->m_numObjects += numIdx;
    {
        hkLocalBuffer<unsigned> closestNodesIdx(numIdx);
        hkLocalBuffer<TreeSortData> sortDatas(numIdx);
        for (int i = 0; i < numIdx; ++i) {
            hknpBody &body = bodies[idx[i].value()];
            unsigned center[3];
            getCenter(body.m_aabb, center);
            body.m_broadPhaseId = (body.m_broadPhaseId & 0x1fffffff) | (unsigned(treeIndex) << 29);
            closestNodesIdx[i] = BroadPhaseTree::queryClosestLeaf(tree->getRootNodeNonZero(), tree, center, ~0u);
        }
        for (int i = 0; i < numIdx; ++i) {
            sortDatas[i].m_key = closestNodesIdx[i];
            sortDatas[i].m_userData = i;
        }
        hkAlgorithm::quickSort(sortDatas.begin(), numIdx);
        unsigned currentLeafIdx = ~0u;
        int iStart = -1;
        for (int i = 0; i < numIdx; ++i) {
            const int iBody = sortDatas[i].m_userData;
            if (closestNodesIdx[iBody] != currentLeafIdx) {
                if (currentLeafIdx != ~0u) {
                    int size = i - iStart;
                    hkLocalBuffer<hknpBodyId> ids(size);
                    for (int iIdx = 0; iIdx < size; ++iIdx)
                        ids[iIdx] = idx[sortDatas[iIdx + iStart].m_userData];
                    insertToLeaf(ids.begin(), size, bodies, tree, currentLeafIdx);
                }
                iStart = i;
                currentLeafIdx = closestNodesIdx[iBody];
            }
        }
        int size = numIdx - iStart;
        hkLocalBuffer<hknpBodyId> ids(size);
        for (int iIdx = 0; iIdx < size; ++iIdx)
            ids[iIdx] = idx[sortDatas[iIdx + iStart].m_userData];
        insertToLeaf(ids.begin(), size, bodies, tree, currentLeafIdx);
    }
    tree->fixupVolume(tree->getRootNodeNonZero());
}
}   // namespace ns_hknpHybridBroadPhaseUtils_addBodyBatch

// @f4 0x141790ea0  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseUtils.cxx:1024
namespace ns_hknpHybridBroadPhaseUtils_removeBodyBatch {
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {};
struct hknpMotionId
    : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
class hknpShape;
class hknpBody {
public:
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const hknpShape* m_shape;
  hkUint16 m_aabb[8];
  hknpBodyId m_id, m_nextAttachedBodyId;
  hknpMotionId m_motionId;
  unsigned m_broadPhaseId;
  hkUint16 m_materialId;
  unsigned char m_qualityAndMotionProperties[22];
  hkUlong m_userData;
};
struct hkAabb16;
template <class Index, class Data, class Bounds> class hknpHybridAabbTree;
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> BroadPhaseTree;
template <class T> class hkFixedArray {
protected:
  hkPadSpu<T *> m_data;
  hkPadSpu<int> m_size;
  hkFixedArray(T *ptr, int size) : m_data(ptr), m_size(size) {}

public:
  T *begin() { return m_data; }
  T &operator[](int i) { return m_data[i]; }
  int getSize() const { return m_size; }
};
template <class T> class hkLocalBuffer : public hkFixedArray<T> {
public:
  hkLocalBuffer(int n) : hkFixedArray<T>(hkAllocateStack<T>(n), n) {}
  ~hkLocalBuffer() { hkDeallocateStack(begin(), getSize()); }
};
struct TreeSortData {
  unsigned m_key, m_userData;
};
namespace hkAlgorithm {
template <class T> class less {
public:
  bool operator()(const T&, const T&) const;
};
template <class T, class Less> void quickSortRecursive(T *, int, int, Less);
template <class T, class Less>
inline void quickSort(T *data, int size, Less less) {
  if (size > 1)
    quickSortRecursive(data, 0, size - 1, less);
}
template <class T> inline void quickSort(T *data, int size) {
  quickSort(data, size, less<T>());
}
} // namespace hkAlgorithm
class hknpHybridBroadPhaseUtils {
  static void removeFromLeaf(hknpBodyId *, int, hknpBody *, BroadPhaseTree *,
                             unsigned);

public:
  static void removeBodyBatch(BroadPhaseTree *, const hknpBodyId *, int,
                              hknpBody *);
};

// src: PC_PDB_2019 0x141790ea0
void hknpHybridBroadPhaseUtils::removeBodyBatch(BroadPhaseTree *tree,
                                                const hknpBodyId *idx,
                                                int numIdx, hknpBody *bodies) {
  if (!numIdx)
    return;
  int numSortData = 0;
  hkLocalBuffer<TreeSortData> sortDatas(numIdx);
  for (int i = 0; i < numIdx; ++i) {
    unsigned broadPhaseId = bodies[idx[i].value()].m_broadPhaseId;
    if (broadPhaseId != ~0u) {
      sortDatas[numSortData].m_key = broadPhaseId & 0x1fffffff;
      sortDatas[numSortData++].m_userData = i;
    }
  }
  if (numSortData) {
    hkAlgorithm::quickSort(sortDatas.begin(), numSortData);
    unsigned currentLeafidx = ~0u;
    int iStart = -1;
    for (int i = 0; i < numSortData; ++i) {
      if (sortDatas[i].m_key != currentLeafidx) {
        if (currentLeafidx != ~0u) {
          int size = i - iStart;
          hkLocalBuffer<hknpBodyId> ids(size);
          for (int iIdx = 0; iIdx < size; ++iIdx)
            ids[iIdx] = idx[sortDatas[iStart + iIdx].m_userData];
          removeFromLeaf(ids.begin(), size, bodies, tree, currentLeafidx);
        }
        currentLeafidx = sortDatas[i].m_key;
        iStart = i;
      }
    }
    int size = numSortData - iStart;
    hkLocalBuffer<hknpBodyId> ids(size);
    for (int iIdx = 0; iIdx < size; ++iIdx)
      ids[iIdx] = idx[sortDatas[iStart + iIdx].m_userData];
    removeFromLeaf(ids.begin(), size, bodies, tree, currentLeafidx);
  }
}
}   // namespace ns_hknpHybridBroadPhaseUtils_removeBodyBatch

// @f4 0x141791240  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseUtils.cxx:1338
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace ns_hknpHybridBroadPhaseUtils_update {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

struct hknpThreadContext;

struct hknpBodyIdBaseDiscriminant {};

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
    __forceinline hknpBodyId() {}
    explicit __forceinline hknpBodyId(hkUint32 v) : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>(static_cast<int>(v)) {}
    explicit __forceinline hknpBodyId(int v) : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>(v) {}
};

struct __declspec(align(16)) hkAabb16
{
    void setExtents(const hkAabb16*, int);
    void setExtentsOfCenters(const hkAabb16*, int);

    __forceinline void set(const hkAabb16& other)
    {
        *this = other;
    }

    __forceinline void setEmpty()
    {
        m_min[0] = m_min[1] = m_min[2] = 0xffff;
        m_max[0] = m_max[1] = m_max[2] = 0;
        m_key = 0;
        m_key1 = 0;
    }

    __forceinline void getKey(unsigned int& keyOut) const
    {
        keyOut = (static_cast<unsigned int>(m_key1) << 16) | static_cast<unsigned int>(m_key);
    }

    __forceinline void setKey(unsigned int key)
    {
        m_key = static_cast<unsigned short>(key);
        m_key1 = static_cast<unsigned short>(key >> 16);
    }

    __forceinline void getExtent(unsigned int e[3]) const
    {
        e[0] = m_max[0] - m_min[0];
        e[1] = m_max[1] - m_min[1];
        e[2] = m_max[2] - m_min[2];
    }

    __forceinline void getCenter2(unsigned int c[3]) const
    {
        c[0] = m_max[0] + m_min[0];
        c[1] = m_max[1] + m_min[1];
        c[2] = m_max[2] + m_min[2];
    }

    __forceinline void includeAabb(const hkAabb16& in)
    {
        m_max[0] = hkMath::max2(m_max[0], in.m_max[0]);
        m_max[1] = hkMath::max2(m_max[1], in.m_max[1]);
        m_max[2] = hkMath::max2(m_max[2], in.m_max[2]);
        m_min[0] = hkMath::min2(m_min[0], in.m_min[0]);
        m_min[1] = hkMath::min2(m_min[1], in.m_min[1]);
        m_min[2] = hkMath::min2(m_min[2], in.m_min[2]);
    }

    __forceinline void includePoint(unsigned int c[3])
    {
        m_max[0] = hkMath::max2(m_max[0], static_cast<unsigned short>(c[0]));
        m_max[1] = hkMath::max2(m_max[1], static_cast<unsigned short>(c[1]));
        m_max[2] = hkMath::max2(m_max[2], static_cast<unsigned short>(c[2]));
        m_min[0] = hkMath::min2(m_min[0], static_cast<unsigned short>(c[0]));
        m_min[1] = hkMath::min2(m_min[1], static_cast<unsigned short>(c[1]));
        m_min[2] = hkMath::min2(m_min[2], static_cast<unsigned short>(c[2]));
    }

    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};

class __declspec(align(16)) hknpBody
{
public:
    hkTransformf m_transform;
    unsigned int m_flags;
    unsigned int m_collisionFilterInfo;
    const class hknpShape* m_shape;
    hkAabb16 m_aabb;
    unsigned char m_remainingBodyState[48];
};

namespace hkRadixSort
{
    struct SortData32
    {
        unsigned int m_key;
        int m_data;
    };
}

class Less
{
public:
    bool operator()(const hkRadixSort::SortData32& a, const hkRadixSort::SortData32& b) const
    {
        return a.m_key < b.m_key;
    }
};

namespace hkAlgorithm
{
    template <class T>
    __forceinline void swap(T& a, T& b)
    {
        T t = a;
        a = b;
        b = t;
    }
    template <class T> void insertionSort(T* data, int size);
    template <class T, class Compare> void quickSortRecursive(T* data, int first, int last, Compare less);

    template <class T, class Compare>
    __forceinline void quickSort(T* data, int size, Compare less)
    {
        if (size > 1)
            quickSortRecursive(data, 0, size - 1, less);
    }
}

template <class Index, class Key, class Aabb>
class hknpHybridAabbTree
{
public:
    struct Node
    {
        struct NodeDataType
        {
            Index m_childIdx[2];
        };

        struct NodeLeafType
        {
            Index m_leafArrayIdx;
            Index m_leafFlg;
        };

        __forceinline bool isLeaf() const { return m_leafData.m_leafFlg == 0x7fffffff; }
        __forceinline Index getChildIdx(int idx) const { return m_nodeData.m_childIdx[idx]; }
        __forceinline void setChild(int idx, Index childIdx) { m_nodeData.m_childIdx[idx] = childIdx; }

        Aabb m_volume;
        union
        {
            NodeDataType m_nodeData;
            NodeLeafType m_leafData;
        };
        int m_totalNumberOfLeafs;
    };

    struct LeafData
    {
        __forceinline void incrementAge() { ++m_age; }
        __forceinline void calcLeafAabb(Aabb& aabbOut) const { aabbOut.setExtents(m_aabbs, m_numAabbs); }

        int m_numAabbs;
        unsigned int m_age;
        Aabb m_aabbs[31];
    };

    class NodeManager
    {
    public:
        void reserve(Index count);
        void removeAt(Index index);
        Node* newNode(Index& newNodeIdx);
        __forceinline Node* getNode(Index index) { return &m_nodes[index]; }

        hkArray<Node> m_nodes;
        hkArray<Index> m_freeList;
    };

    __forceinline Node* getNode(Index index) { return m_nodeManager.getNode(index); }
    __forceinline Node* getChild(const Node* node, int childIdx) { return m_nodeManager.getNode(node->m_nodeData.m_childIdx[childIdx]); }
    __forceinline Node* getRootNodeNonZero() { return m_nodeManager.getNode(m_rootNodeIdx); }

    __forceinline void deallocateLeafDataIdx(Index index)
    {
        m_freeLeafDataIdx.pushBack(index);
        --m_numLeaves;
    }

    static void collectNodes(Index root, const hknpHybridAabbTree* tree,
                             hkArray<Index>* internals, hkArray<Index>* leaves);
    int fixupVolume(Node* root);

    NodeManager m_nodeManager;
    Index m_rootNodeIdx;
    int m_numLeaves;
    int m_numObjects;
    hkArray<LeafData> m_leafDatas;
    hkArray<Index> m_freeLeafDataIdx;
    int m_numObjPerLeaf;
};

typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> HybridTree;

template <class Index, class Key, class Aabb>
class TraverseHelper
{
public:
    typedef hknpHybridAabbTree<Index, Key, Aabb> Tree;
    typedef typename Tree::Node Node;

    struct LevelData
    {
        int m_startIdx;
        int m_numLeft;
        int m_numRight;
        int m_lIdx;
        int m_rIdx;
    };

    TraverseHelper(int numLeaves, Node* root, const Tree* tree);
    ~TraverseHelper();

    __forceinline int getLeftStartIdx(int idx) const { return m_treeStructure[idx].m_startIdx; }
    __forceinline int getRightStartIdx(int idx) const { return m_treeStructure[idx].m_startIdx + m_treeStructure[idx].m_numLeft; }
    __forceinline int getNumLeft(int idx) const { return m_treeStructure[idx].m_numLeft; }
    __forceinline int getNumRight(int idx) const { return m_treeStructure[idx].m_numRight; }

    hkInplaceArray<LevelData, 32, hkContainerTempAllocator> m_treeStructure;
    hkInplaceArray<const Node*, 128, hkContainerTempAllocator> m_leaves;
    const Tree* m_tree;
};

class UpdateHelper
{
public:
    __forceinline UpdateHelper(int numLeaves, int freeListSize,
                               const hkArrayBase<const HybridTree::Node*>& leaves)
    {
        m_idxMap.setSize(freeListSize);
        m_leafSpace.setSize(numLeaves);
        m_leafOpened.setSize(numLeaves);

        for (int i = 0; i < leaves.getSize(); ++i)
            m_idxMap[leaves[i]->m_leafData.m_leafArrayIdx] = i;
        for (int i = 0; i < numLeaves; ++i)
            m_leafOpened[i] = 0;
    }

    ~UpdateHelper();

    __forceinline hkAabb16& getAabb(unsigned int leafIdx) { return m_leafSpace[m_idxMap[leafIdx]]; }
    __forceinline const hkAabb16& getAabb(unsigned int leafIdx) const { return m_leafSpace[m_idxMap[leafIdx]]; }
    __forceinline char& getLeafOpened(unsigned int leafIdx) { return m_leafOpened[m_idxMap[leafIdx]]; }
    __forceinline char getLeafOpened(unsigned int leafIdx) const { return m_leafOpened[m_idxMap[leafIdx]]; }

    hkInplaceArray<int, 128, hkContainerTempAllocator> m_idxMap;
    hkInplaceArray<char, 1024, hkContainerTempAllocator> m_leafOpened;
    hkInplaceArrayAligned16<hkAabb16, 64, hkContainerHeapAllocator> m_leafSpace;
};

template <class T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline explicit hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    __forceinline hkBool wasReallocated() const { return m_localMemory != this->m_data; }

    __forceinline ~hkLocalArray()
    {
        if (!wasReallocated())
            this->clear();
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }

private:
    T* m_localMemory;
    int m_initialCapacity;
};

template <class T>
class hkFixedArray
{
public:
    __forceinline hkFixedArray() {}
    __forceinline hkFixedArray(T* data, int size) : m_data(data), m_size(size) {}
    __forceinline T& operator[](int i) { return m_data[i]; }
    __forceinline const T& operator[](int i) const { return m_data[i]; }
    __forceinline T* begin() { return m_data; }
    __forceinline const T* begin() const { return m_data; }
    __forceinline int getSize() const { return m_size; }

protected:
    hkPadSpu<T*> m_data;
    hkPadSpu<int> m_size;
};

template <class T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    __forceinline hkLocalBuffer(int capacity, const char* what = "")
    {
        this->m_data = hkAllocateStack<T>(capacity, what);
        this->m_size = capacity;
    }

    __forceinline ~hkLocalBuffer()
    {
        hkDeallocateStack(this->m_data.val(), this->m_size.val());
    }
};

struct KeyCenter2
{
    hknpBodyId m_key;
    unsigned int m_center2[3];
};

struct UpdateWorkStruct
{
    unsigned int m_nodeIdx;
    int m_bufferStartIdx;
    int m_numValidEntries;
    int m_bufferSize;
    int m_writeIdxBufferIdx;
    int m_tHelperIdx;
};

struct BuildWorkStruct
{
    unsigned int m_nodeIdx;
    KeyCenter2* m_singleBodyInfos;
    int m_numSingleBodies;
    int m_bufferSize;
};

class hknpHybridBroadPhaseUtils
{
public:
    static void update(hknpThreadContext* threadContext, HybridTree* tree, hknpBody* bodies,
                       hkAabb16* previousAabbsCurrentlyUnused, bool staticBodies, int numLeavesToUpdate);
    static void buildInternal(HybridTree* tree, unsigned int rootIdx, hkAabb16& rootSpace,
                              hknpBody* bodies, hknpBodyId* ids, int numObjects);
    static void buildLeaf(HybridTree* tree, unsigned int node, hknpBody* bodies, hknpBodyId* ids, int size);
};

static_assert(sizeof(hknpBody) == 144 && offsetof(hknpBody, m_aabb) == 0x50, "hknpBody layout");
static_assert(sizeof(HybridTree::Node) == 32 && sizeof(HybridTree::LeafData) == 512, "tree record layout");
static_assert(offsetof(HybridTree, m_rootNodeIdx) == 0x20 && offsetof(HybridTree, m_numObjPerLeaf) == 0x50, "tree layout");
static_assert(offsetof(UpdateHelper, m_leafSpace) == 0x620, "update helper layout");
static_assert(sizeof(hkLocalBuffer<KeyCenter2>) == 16, "hkLocalBuffer size");
static_assert(sizeof(hknpBodyId) == 4, "hknpBodyId size");

static __forceinline void includeCentersToAabb(KeyCenter2* idxStart, int numIdx, hkAabb16& aabbInOut)
{
    for (int i = 0; i < numIdx; ++i)
    {
        unsigned int center[3];
        center[0] = idxStart[i].m_center2[0] >> 1;
        center[1] = idxStart[i].m_center2[1] >> 1;
        center[2] = idxStart[i].m_center2[2] >> 1;
        aabbInOut.includePoint(center);
    }
}

static __forceinline int getMajorAxis(const unsigned int extent[3])
{
    int majorAxis = extent[0] < extent[1] ? 1 : 0;
    if (extent[majorAxis] < extent[2])
        majorAxis = 2;
    return majorAxis;
}

static __forceinline void buildLeafIncremental(HybridTree::Node* node, HybridTree::LeafData& leaf, hknpBody*)
{
    leaf.calcLeafAabb(node->m_volume);
    hkAlgorithm::insertionSort(leaf.m_aabbs, leaf.m_numAabbs);
}

static __forceinline void recomputeLeafCSpaces(HybridTree* tree, const HybridTree::Node* leaf,
                                               UpdateHelper& uHelper, const HybridTree::LeafData* leafDatas)
{
    const unsigned int leafIdx = leaf->m_leafData.m_leafArrayIdx;
    const HybridTree::LeafData& thisLeaf = leafDatas[leafIdx];
    if (thisLeaf.m_numAabbs != 0) {
        hkAabb16& aabb = uHelper.getAabb(leafIdx);
        aabb.setExtentsOfCenters(thisLeaf.m_aabbs, thisLeaf.m_numAabbs);
        aabb.m_key = 0;
    } else {
        char& isOpened = uHelper.getLeafOpened(leafIdx);
        tree->deallocateLeafDataIdx(leafIdx);
        isOpened = 1;
    }
}

static __forceinline void fillKeysWithLeafData(const HybridTree::LeafData& leafData, KeyCenter2* idxStartBufferOut)
{
    for (int i = 0; i < leafData.m_numAabbs; ++i) {
        unsigned int key;
        leafData.m_aabbs[i].getKey(key);
        idxStartBufferOut->m_key = hknpBodyId(key);
        leafData.m_aabbs[i].getCenter2(idxStartBufferOut->m_center2);
        idxStartBufferOut++;
    }
}

// src: PC_PDB_2019 0x141791240
void hknpHybridBroadPhaseUtils::update(hknpThreadContext*, HybridTree* tree, hknpBody* bodies,
                                      hkAabb16*, bool staticBodies, const int numLeavesToUpdate)
{
    if (tree->m_rootNodeIdx == 0x7fffffff || tree->m_numObjects == 0)
        return;

    tree->m_nodeManager.reserve(4 * tree->m_numLeaves);
    TraverseHelper<unsigned int, unsigned int, hkAabb16> tHelper(tree->m_numLeaves, tree->getRootNodeNonZero(), tree);
    const hkInplaceArray<const HybridTree::Node*, 128, hkContainerTempAllocator>& leaves = tHelper.m_leaves;
    unsigned int maxLeafIdx = 0;
    for (int i = 0; i < leaves.getSize(); ++i)
        maxLeafIdx = hkMath::max2(maxLeafIdx, leaves[i]->m_leafData.m_leafArrayIdx);
    const int numLeaves = tree->m_numLeaves;
    UpdateHelper uHelper(numLeaves, maxLeafIdx + 1, leaves);

    if (!staticBodies) {
        for (int i = 0; i < tree->m_numLeaves; ++i) {
            HybridTree::LeafData* __restrict leaf = &tree->m_leafDatas[leaves[i]->m_leafData.m_leafArrayIdx];
            const int numAabbs = leaf->m_numAabbs;
            int j = 0;
            for (; j < (numAabbs & ~1); j += 2) {
                unsigned int idx0, idx1;
                leaf->m_aabbs[j].getKey(idx0);
                leaf->m_aabbs[j + 1].getKey(idx1);
                leaf->m_aabbs[j].set(bodies[idx0].m_aabb);
                leaf->m_aabbs[j + 1].set(bodies[idx1].m_aabb);
                leaf->m_aabbs[j].setKey(idx0);
                leaf->m_aabbs[j + 1].setKey(idx1);
            }
            for (; j < numAabbs; ++j) {
                unsigned int idx;
                leaf->m_aabbs[j].getKey(idx);
                leaf->m_aabbs[j].set(bodies[idx].m_aabb);
                leaf->m_aabbs[j].setKey(idx);
            }
        }
    }

    if (tree->m_numLeaves > numLeavesToUpdate) {
        hkLocalArray<hkRadixSort::SortData32> sortDatas(leaves.getSize());
        sortDatas.setSize(leaves.getSize());
        for (int i = 0; i < leaves.getSize(); ++i) {
            HybridTree::LeafData& leafData = tree->m_leafDatas[leaves[i]->m_leafData.m_leafArrayIdx];
            sortDatas[i].m_key = leafData.m_age;
            sortDatas[i].m_data = i;
            leafData.incrementAge();
        }
        hkAlgorithm::quickSort(sortDatas.begin(), sortDatas.getSize(), Less());
        for (int i = leaves.getSize() - numLeavesToUpdate; i < leaves.getSize(); ++i)
            tree->m_leafDatas[leaves[sortDatas[i].m_data]->m_leafData.m_leafArrayIdx].m_age = 0;
    }

    for (int i = 0; i < leaves.getSize(); ++i) {
        const HybridTree::Node* leaf = leaves[i];
        HybridTree::LeafData& leafData = tree->m_leafDatas[leaf->m_leafData.m_leafArrayIdx];
        recomputeLeafCSpaces(tree, leaf, uHelper, tree->m_leafDatas.begin());
        if (!staticBodies && leafData.m_age != 0)
            buildLeafIncremental(const_cast<HybridTree::Node*>(leaf), leafData, bodies);
    }

    hkArray<BuildWorkStruct, hkContainerTempAllocator> buildWorks;
    buildWorks.reserve(tree->m_numLeaves);
    hkLocalBuffer<KeyCenter2> singleBodyBuffer[2] = {
        hkLocalBuffer<KeyCenter2>(tree->m_numObjects),
        hkLocalBuffer<KeyCenter2>(tree->m_numObjects)
    };
    hkInplaceArray<UpdateWorkStruct, 64, hkContainerTempAllocator> stack;
    {
        UpdateWorkStruct* rootWork = stack.expandByUnchecked(1);
        rootWork->m_nodeIdx = tree->m_rootNodeIdx;
        rootWork->m_bufferStartIdx = 0;
        rootWork->m_numValidEntries = 0;
        rootWork->m_bufferSize = tree->m_numObjects;
        rootWork->m_writeIdxBufferIdx = 0;
        rootWork->m_tHelperIdx = 0;
    }
    hkInplaceArray<unsigned int, 64, hkContainerTempAllocator> toDeleteRootNodes;

    do {
        UpdateWorkStruct thisWork = stack.back();
        stack.popBack();
        const int readBufferIdx = thisWork.m_writeIdxBufferIdx ^ 1;
        HybridTree::Node* const thisWorkNode = tree->getNode(thisWork.m_nodeIdx);
        if (thisWorkNode->isLeaf() || thisWork.m_bufferSize <= tree->m_numObjPerLeaf) {
            BuildWorkStruct& bWork = buildWorks.expandOne();
            bWork.m_nodeIdx = thisWork.m_nodeIdx;
            bWork.m_singleBodyInfos = &singleBodyBuffer[readBufferIdx][thisWork.m_bufferStartIdx];
            bWork.m_numSingleBodies = thisWork.m_numValidEntries;
            bWork.m_bufferSize = thisWork.m_bufferSize;
            continue;
        }

        int numObjInChildTrees[2] = { 0, 0 };
        int numOpenedInChild[2] = { 0, 0 };
        const HybridTree::Node* const* childLeaves[2] = {
            &leaves[tHelper.getLeftStartIdx(thisWork.m_tHelperIdx)],
            &leaves[tHelper.getRightStartIdx(thisWork.m_tHelperIdx)]
        };
        const int numLeavesArr[2] = {
            tHelper.getNumLeft(thisWork.m_tHelperIdx),
            tHelper.getNumRight(thisWork.m_tHelperIdx)
        };
        hkAabb16 childCenterSpaces[2];
        childCenterSpaces[0].setEmpty();
        for (int i = 0; i < numLeavesArr[0]; ++i) {
            const unsigned int leafIdx = childLeaves[0][i]->m_leafData.m_leafArrayIdx;
            if (!uHelper.getLeafOpened(leafIdx)) {
                numObjInChildTrees[0] += tree->m_leafDatas[leafIdx].m_numAabbs;
                childCenterSpaces[0].includeAabb(uHelper.getAabb(leafIdx));
            }
        }
        childCenterSpaces[1].setEmpty();
        for (int i = 0; i < numLeavesArr[1]; ++i) {
            const unsigned int leafIdx = childLeaves[1][i]->m_leafData.m_leafArrayIdx;
            if (!uHelper.getLeafOpened(leafIdx)) {
                numObjInChildTrees[1] += tree->m_leafDatas[leafIdx].m_numAabbs;
                childCenterSpaces[1].includeAabb(uHelper.getAabb(leafIdx));
            }
        }

        hkAabb16 centerSpace = childCenterSpaces[0];
        centerSpace.includeAabb(childCenterSpaces[1]);
        includeCentersToAabb(&singleBodyBuffer[readBufferIdx][thisWork.m_bufferStartIdx], thisWork.m_numValidEntries, centerSpace);

        unsigned int extent[3];
        centerSpace.getExtent(extent);
        const int majorAxis = getMajorAxis(extent);
        const unsigned int centerR = (centerSpace.m_max[majorAxis] >> 1) + (centerSpace.m_min[majorAxis] >> 1);
        const unsigned int centerMod = extent[majorAxis] >> 4;
        const unsigned int centerRPlus = centerR + (extent[majorAxis] >> 4);

        if (childCenterSpaces[0].m_max[majorAxis] > centerRPlus) {
            for (int i = 0; i < numLeavesArr[0]; ++i) {
                const unsigned int leafIdx = childLeaves[0][i]->m_leafData.m_leafArrayIdx;
                char& isOpened = uHelper.getLeafOpened(leafIdx);
                if (tree->m_leafDatas[leafIdx].m_age != 0)
                    continue;
                if (isOpened)
                    continue;
                if (uHelper.getAabb(leafIdx).m_max[majorAxis] > centerRPlus) {
                    const HybridTree::LeafData& leafData = tree->m_leafDatas[leafIdx];
                    fillKeysWithLeafData(leafData, &singleBodyBuffer[readBufferIdx][thisWork.m_bufferStartIdx + thisWork.m_numValidEntries]);
                    numOpenedInChild[0] += leafData.m_numAabbs;
                    thisWork.m_numValidEntries += leafData.m_numAabbs;
                    tree->deallocateLeafDataIdx(leafIdx);
                    isOpened = 1;
                }
            }
        }
        if (childCenterSpaces[1].m_min[majorAxis] < centerR - centerMod) {
            for (int i = 0; i < numLeavesArr[1]; ++i) {
                const unsigned int leafIdx = childLeaves[1][i]->m_leafData.m_leafArrayIdx;
                char& isOpened = uHelper.getLeafOpened(leafIdx);
                if (tree->m_leafDatas[leafIdx].m_age != 0)
                    continue;
                if (isOpened)
                    continue;
                if (uHelper.getAabb(leafIdx).m_min[majorAxis] < centerR - centerMod) {
                    const HybridTree::LeafData& leafData = tree->m_leafDatas[leafIdx];
                    fillKeysWithLeafData(leafData, &singleBodyBuffer[readBufferIdx][thisWork.m_bufferStartIdx + thisWork.m_numValidEntries]);
                    numOpenedInChild[1] += leafData.m_numAabbs;
                    thisWork.m_numValidEntries += leafData.m_numAabbs;
                    tree->deallocateLeafDataIdx(leafIdx);
                    isOpened = 1;
                    numObjInChildTrees[1] -= leafData.m_numAabbs;
                }
            }
        }

        KeyCenter2* const starts[2] = {
            &singleBodyBuffer[thisWork.m_writeIdxBufferIdx][thisWork.m_bufferStartIdx],
            &singleBodyBuffer[thisWork.m_writeIdxBufferIdx][thisWork.m_bufferStartIdx + thisWork.m_bufferSize - numObjInChildTrees[1] - 1]
        };
        KeyCenter2* leftEntry = starts[0];
        KeyCenter2* rightEntry = starts[1];
        const unsigned int centerR2 = centerR + centerR;
        for (int i = 0; i < thisWork.m_numValidEntries; ++i) {
            const KeyCenter2 thisData = singleBodyBuffer[readBufferIdx][thisWork.m_bufferStartIdx + i];
            if (thisData.m_center2[majorAxis] <= centerR2) {
                *leftEntry = thisData;
                leftEntry++;
            } else {
                *rightEntry = thisData;
                rightEntry--;
            }
        }

        const int rightStartIdx = thisWork.m_bufferStartIdx + static_cast<int>(rightEntry - starts[0]) + 1;
        UpdateWorkStruct childWorks[2];
        childWorks[0].m_bufferStartIdx = thisWork.m_bufferStartIdx;
        childWorks[0].m_numValidEntries = static_cast<int>(leftEntry - starts[0]);
        childWorks[0].m_bufferSize = rightStartIdx - thisWork.m_bufferStartIdx;
        childWorks[0].m_writeIdxBufferIdx = readBufferIdx;
        childWorks[0].m_nodeIdx = thisWorkNode->getChildIdx(0);
        childWorks[0].m_tHelperIdx = tHelper.m_treeStructure[thisWork.m_tHelperIdx].m_lIdx;

        childWorks[1].m_bufferStartIdx = rightStartIdx;
        childWorks[1].m_numValidEntries = static_cast<int>(starts[1] - rightEntry);
        childWorks[1].m_bufferSize = thisWork.m_bufferSize - childWorks[0].m_bufferSize;
        childWorks[1].m_writeIdxBufferIdx = readBufferIdx;
        childWorks[1].m_nodeIdx = thisWorkNode->getChildIdx(1);
        childWorks[1].m_tHelperIdx = tHelper.m_treeStructure[thisWork.m_tHelperIdx].m_rIdx;

        const unsigned int childIdx[2] = {
            thisWorkNode->getChildIdx(0),
            thisWorkNode->getChildIdx(1)
        };
        HybridTree::Node* childNode[2] = {
            tree->getChild(thisWorkNode, 0),
            tree->getChild(thisWorkNode, 1)
        };

        if (childWorks[0].m_bufferSize == 0) {
            *thisWorkNode = *childNode[1];
            childWorks[1].m_nodeIdx = thisWork.m_nodeIdx;
            tree->m_nodeManager.removeAt(childIdx[1]);
            toDeleteRootNodes.pushBack(childIdx[0]);
        }
        if (childWorks[1].m_bufferSize == 0) {
            *thisWorkNode = *childNode[0];
            childWorks[0].m_nodeIdx = thisWork.m_nodeIdx;
            tree->m_nodeManager.removeAt(childIdx[0]);
            toDeleteRootNodes.pushBack(childIdx[1]);
        }
        if (childWorks[0].m_bufferSize != 0)
            stack.pushBack(childWorks[0]);
        if (childWorks[1].m_bufferSize != 0)
            stack.pushBack(childWorks[1]);
    } while (stack.getSize() != 0);

    for (int i = 0; i < toDeleteRootNodes.getSize(); ++i) {
        hkLocalArray<unsigned int> internals(tree->m_numLeaves);
        hkLocalArray<unsigned int> leaves(tree->m_numLeaves);
        HybridTree::collectNodes(toDeleteRootNodes[i], tree, &internals, &leaves);
        for (int il = 0; il < leaves.getSize(); ++il)
            tree->m_nodeManager.removeAt(leaves[il]);
        for (int il = 0; il < internals.getSize(); ++il)
            tree->m_nodeManager.removeAt(internals[il]);
    }

    while (buildWorks.getSize() != 0) {
        BuildWorkStruct buildWork = buildWorks.back();
        buildWorks.popBack();
        HybridTree::Node* const buildWorkNode = tree->getNode(buildWork.m_nodeIdx);
        if (buildWork.m_numSingleBodies == 0 && buildWorkNode->isLeaf()) {
            HybridTree::LeafData& thisLeaf = tree->m_leafDatas[buildWorkNode->m_leafData.m_leafArrayIdx];
            if (!staticBodies && thisLeaf.m_age == 0)
                buildLeafIncremental(buildWorkNode, thisLeaf, bodies);
            continue;
        }

        const bool haveToBuild = buildWork.m_bufferSize > tree->m_numObjPerLeaf;
        hkAabb16 localRootCenterSpace;
        localRootCenterSpace.setEmpty();
        if (haveToBuild)
            includeCentersToAabb(buildWork.m_singleBodyInfos, buildWork.m_numSingleBodies, localRootCenterSpace);

        hkLocalArray<unsigned int> leaves(tree->m_numLeaves + 1);
        hkLocalArray<unsigned int> internals(tree->m_numLeaves);
        if (buildWorkNode->isLeaf())
            leaves.pushBackUnchecked(buildWork.m_nodeIdx);

        hkArray<hknpBodyId, hkContainerTempAllocator> thisIdxBuffer(buildWork.m_numSingleBodies);
        thisIdxBuffer.reserve(buildWork.m_bufferSize);
        for (int i = 0; i < buildWork.m_numSingleBodies; ++i)
            thisIdxBuffer[i] = buildWork.m_singleBodyInfos[i].m_key;

        for (int child = 0; child < 2; ++child) {
            if (!buildWorkNode->isLeaf())
                HybridTree::collectNodes(buildWorkNode->m_nodeData.m_childIdx[child], tree, &internals, &leaves);
            for (int ileaf = 0; ileaf < leaves.getSize(); ++ileaf) {
                const unsigned int leafIdx = tree->getNode(leaves[ileaf])->m_leafData.m_leafArrayIdx;
                if (!uHelper.getLeafOpened(leafIdx)) {
                    if (haveToBuild)
                        localRootCenterSpace.includeAabb(uHelper.getAabb(leafIdx));
                    const HybridTree::LeafData& thisLeaf = tree->m_leafDatas[leafIdx];
                    for (int ie = 0; ie < thisLeaf.m_numAabbs; ++ie) {
                        unsigned int key;
                        thisLeaf.m_aabbs[ie].getKey(key);
                        const hknpBodyId bid(key);
                        thisIdxBuffer.pushBackUnchecked(bid);
                    }
                    buildWork.m_numSingleBodies += thisLeaf.m_numAabbs;
                    tree->deallocateLeafDataIdx(leafIdx);
                }
                if (buildWork.m_nodeIdx != leaves[ileaf])
                    tree->m_nodeManager.removeAt(leaves[ileaf]);
            }
            for (int iInt = 0; iInt < internals.getSize(); ++iInt)
                tree->m_nodeManager.removeAt(internals[iInt]);
            leaves.clear();
            internals.clear();
        }

        if (haveToBuild)
            buildInternal(tree, buildWork.m_nodeIdx, localRootCenterSpace, bodies, thisIdxBuffer.begin(), buildWork.m_numSingleBodies);
        else
            buildLeaf(tree, buildWork.m_nodeIdx, bodies, thisIdxBuffer.begin(), buildWork.m_numSingleBodies);
    }

    tree->fixupVolume(tree->getRootNodeNonZero());
}

struct OptimizeStruct
{
    hkAabb16 m_centerSpace;
    int m_leafStartIdx;
    int m_numLeaves;
    unsigned int m_internalNodeIdx;
    int m_childIdx;
};

static __forceinline void setEmpty(unsigned int max[3], unsigned int min[3])
{
    max[0] = max[1] = max[2] = 0;
    min[0] = min[1] = min[2] = 0xffffffff;
}

static __forceinline void includePoint(unsigned int max[3], unsigned int min[3], unsigned int p[3])
{
    max[0] = hkMath::max2(max[0], p[0]);
    max[1] = hkMath::max2(max[1], p[1]);
    max[2] = hkMath::max2(max[2], p[2]);
    min[0] = hkMath::min2(min[0], p[0]);
    min[1] = hkMath::min2(min[1], p[1]);
    min[2] = hkMath::min2(min[2], p[2]);
}

static __forceinline void setToAabb16(unsigned int max2[3], unsigned int min2[3], hkAabb16& out)
{
    out.m_max[0] = static_cast<unsigned short>(max2[0] >> 1);
    out.m_max[1] = static_cast<unsigned short>(max2[1] >> 1);
    out.m_max[2] = static_cast<unsigned short>(max2[2] >> 1);
    out.m_min[0] = static_cast<unsigned short>(min2[0] >> 1);
    out.m_min[1] = static_cast<unsigned short>(min2[1] >> 1);
    out.m_min[2] = static_cast<unsigned short>(min2[2] >> 1);
}

static __forceinline void splitInto2(HybridTree* tree, const hkAabb16& centerSpace, hknpBody* bodies, hknpBodyId* ids,
                                     int leafStartIdx, int numLeaves, hkAabb16& leftCSpace, hkAabb16& rightCSpace,
                                     int& numChildrenLeft, int& numChildrenRight)
{
    (void)tree;
    unsigned int leftMax[3], leftMin[3];
    unsigned int rightMax[3], rightMin[3];
    setEmpty(leftMax, leftMin);
    setEmpty(rightMax, rightMin);

    unsigned int extentV[3];
    centerSpace.getExtent(extentV);
    const int majorAxis = getMajorAxis(extentV);
    const unsigned int center2 = centerSpace.m_min[majorAxis] + centerSpace.m_max[majorAxis];

    int l;
    if (extentV[majorAxis] > 1)
    {
        l = leafStartIdx;
        int r = leafStartIdx + numLeaves - 1;
        do
        {
            unsigned int centerL[3];
            while (l < r)
            {
                const int bodyIdx = static_cast<int>(ids[l].value());
                bodies[bodyIdx].m_aabb.getCenter2(centerL);
                if (centerL[majorAxis] > center2)
                    break;
                l++;
                includePoint(leftMax, leftMin, centerL);
            }
            unsigned int centerR[3];
            while (r > l)
            {
                const int bodyIdx = static_cast<int>(ids[r].value());
                bodies[bodyIdx].m_aabb.getCenter2(centerR);
                if (centerR[majorAxis] <= center2)
                    break;
                r--;
                includePoint(rightMax, rightMin, centerR);
            }
            if (l < r)
            {
                hkAlgorithm::swap(ids[l], ids[r]);
                includePoint(leftMax, leftMin, centerR);
                includePoint(rightMax, rightMin, centerL);
                l++;
                r--;
            }
            else
            {
                break;
            }
        }
        while (l <= r);
        setToAabb16(leftMax, leftMin, leftCSpace);
        setToAabb16(rightMax, rightMin, rightCSpace);
    }
    else
    {
        leftCSpace = centerSpace;
        rightCSpace = centerSpace;
        l = leafStartIdx + (numLeaves >> 1);
    }

    numChildrenLeft = l - leafStartIdx;
    numChildrenRight = numLeaves - numChildrenLeft;
}

// @f4-second-body 0x141793100
void hknpHybridBroadPhaseUtils::buildInternal(HybridTree* tree, unsigned int rootIdx, hkAabb16& rootSpace,
                                              hknpBody* bodies, hknpBodyId* ids, int numObjects)
{
    hkInplaceArrayAligned16<OptimizeStruct, 64, hkContainerTempAllocator> leafStack;
    {
        hkInplaceArrayAligned16<OptimizeStruct, 64, hkContainerTempAllocator> stack;
        OptimizeStruct* init = stack.expandByUnchecked(1);
        init->m_leafStartIdx = 0;
        init->m_numLeaves = numObjects;
        init->m_centerSpace = rootSpace;
        init->m_internalNodeIdx = rootIdx;

        while (!stack.isEmpty())
        {
            OptimizeStruct os = stack.back();
            stack.popBack();

            if (os.m_numLeaves < tree->m_numObjPerLeaf)
            {
                leafStack.pushBack(os);
                continue;
            }

            OptimizeStruct childOs[2];
            hkAabb16 childCSpace[2];
            int numChildren[2];
            splitInto2(tree, os.m_centerSpace, bodies, ids, os.m_leafStartIdx, os.m_numLeaves,
                       childCSpace[0], childCSpace[1], numChildren[0], numChildren[1]);

            {
                unsigned int childIdx;
                tree->m_nodeManager.newNode(childIdx);
                childOs[0].m_internalNodeIdx = childIdx;
                childOs[0].m_numLeaves = numChildren[0];
                childOs[0].m_leafStartIdx = os.m_leafStartIdx;
                childOs[0].m_centerSpace = childCSpace[0];
                tree->getNode(os.m_internalNodeIdx)->setChild(0, childIdx);
            }
            {
                unsigned int childIdx;
                tree->m_nodeManager.newNode(childIdx);
                childOs[1].m_internalNodeIdx = childIdx;
                childOs[1].m_leafStartIdx = os.m_leafStartIdx + numChildren[0];
                childOs[1].m_numLeaves = numChildren[1];
                childOs[1].m_centerSpace = childCSpace[1];
                tree->getNode(os.m_internalNodeIdx)->setChild(1, childIdx);
            }

            if (childOs[1].m_numLeaves < tree->m_numObjPerLeaf)
                leafStack.pushBack(childOs[1]);
            else
                stack.pushBack(childOs[1]);

            if (childOs[0].m_numLeaves < tree->m_numObjPerLeaf)
                leafStack.pushBack(childOs[0]);
            else
                stack.pushBack(childOs[0]);
        }
    }

    for (int i = 0; i < leafStack.getSize(); ++i)
    {
        const OptimizeStruct& os = leafStack[i];
        buildLeaf(tree, os.m_internalNodeIdx, bodies, ids + os.m_leafStartIdx, os.m_numLeaves);
    }
}
}   // namespace ns_hknpHybridBroadPhaseUtils_update
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

// @f4 0x141793100  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseUtils.cxx:1189
namespace ns_hknpHybridBroadPhaseUtils_buildInternal {
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
class hknpBody {
  public:
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const class hknpShape *m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id, m_nextAttachedBodyId;
    unsigned m_motionId, m_broadPhaseId;
    unsigned short m_materialId;
    unsigned char m_qualityId, m_timAngle;
    unsigned short m_maxTimDistance, m_maxContactDistance;
    unsigned m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags, m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUlong m_userData;
};

template<class Key, class Index, class Volume> class hknpHybridAabbTree {
  public:
    struct Node {
        __declspec(align(16)) Volume m_volume;
        struct NodeDataType {
            Index m_childIdx[2];
        } m_nodeData;
        int m_totalNumberOfLeafs;

        __forceinline void setChild(int side, Index index) {
            m_nodeData.m_childIdx[side] = index;
        }
    };
    struct LeafData;
    class NodeManager {
      public:
        hkArray<Node> m_nodes;
        hkArray<Index> m_freeNodes;
        Node *newNode(Index &newNodeIdx);
        __forceinline Node &getNode(int index) { return m_nodes[index]; }
    } m_nodeManager;
    Index m_rootNodeIdx;
    int m_numLeaves, m_numObjects;
    hkArray<LeafData> m_leafDatas;
    hkArray<Index> m_freeLeafDataIdx;
    int m_numObjPerLeaf;
};

typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> Tree;

struct ObjectSet {
    __declspec(align(16)) hkAabb16 centerSpace;
    int startIdx, numObjects;
    unsigned nodeIdx;
};

class hknpHybridBroadPhaseUtils {
  public:
    static void buildLeaf(Tree *, unsigned, hknpBody *, hknpBodyId *, int);
    static void buildInternal(Tree *, unsigned, hkAabb16 &, hknpBody *, hknpBodyId *, int);
};

struct CenterBounds {
    unsigned max[3], min[3];

    __forceinline CenterBounds() {
        max[0] = max[1] = max[2] = 0;
        min[0] = min[1] = min[2] = ~0u;
    }

    __forceinline void includePoint(const unsigned (&center)[3]) {
        max[0] = hkMath::max2(max[0], center[0]);
        max[1] = hkMath::max2(max[1], center[1]);
        max[2] = hkMath::max2(max[2], center[2]);
        min[0] = hkMath::min2(min[0], center[0]);
        min[1] = hkMath::min2(min[1], center[1]);
        min[2] = hkMath::min2(min[2], center[2]);
    }

    __forceinline void setToAabb16(hkAabb16 &bounds) const {
        bounds.m_max[0] = static_cast<unsigned short>(max[0] >> 1);
        bounds.m_max[1] = static_cast<unsigned short>(max[1] >> 1);
        bounds.m_max[2] = static_cast<unsigned short>(max[2] >> 1);
        bounds.m_min[0] = static_cast<unsigned short>(min[0] >> 1);
        bounds.m_min[1] = static_cast<unsigned short>(min[1] >> 1);
        bounds.m_min[2] = static_cast<unsigned short>(min[2] >> 1);
    }
};

static __forceinline void getCenter2(const hkAabb16 &box, unsigned (&center)[3]) {
    center[0] = box.m_min[0] + box.m_max[0];
    center[1] = box.m_min[1] + box.m_max[1];
    center[2] = box.m_min[2] + box.m_max[2];
}

static __forceinline void splitInto2(hknpHybridAabbTree<unsigned, unsigned, hkAabb16> *tree, const hkAabb16 &centerSpace,
                hknpBody *bodies, hknpBodyId *ids, int leafStartIdx, int numLeaves, hkAabb16 &leftCSpace,
                hkAabb16 &rightCSpace, int &numChildrenLeft, int &numChildrenRight) {
    CenterBounds left, right;
    unsigned extentV[3];
    extentV[0] = centerSpace.m_max[0] - centerSpace.m_min[0];
    extentV[1] = centerSpace.m_max[1] - centerSpace.m_min[1];
    extentV[2] = centerSpace.m_max[2] - centerSpace.m_min[2];
    int majorAxis = extentV[0] < extentV[1] ? 1 : 0;
    if (extentV[majorAxis] < extentV[2])
        majorAxis = 2;
    unsigned center2 = centerSpace.m_min[majorAxis] + centerSpace.m_max[majorAxis];
    int l;
    if (extentV[majorAxis] > 1) {
        l = leafStartIdx;
        int r = leafStartIdx + numLeaves - 1;
        do {
            unsigned centerL[3], centerR[3];
            while (l < r) {
                getCenter2(bodies[static_cast<int>(ids[l].m_value)].m_aabb, centerL);
                if (centerL[majorAxis] > center2)
                    break;
                ++l;
                left.includePoint(centerL);
            }
            while (r > l) {
                getCenter2(bodies[static_cast<int>(ids[r].m_value)].m_aabb, centerR);
                if (centerR[majorAxis] <= center2)
                    break;
                --r;
                right.includePoint(centerR);
            }
            if (l >= r)
                break;
            hkMath::swap(ids[l], ids[r]);
            left.includePoint(centerR);
            right.includePoint(centerL);
            ++l;
            --r;
        } while (l <= r);
        left.setToAabb16(leftCSpace);
        right.setToAabb16(rightCSpace);
    } else {
        leftCSpace = centerSpace;
        rightCSpace = centerSpace;
        l = leafStartIdx + (numLeaves >> 1);
    }
    numChildrenLeft = l - leafStartIdx;
    numChildrenRight = numLeaves - numChildrenLeft;
}

// src: PC_PDB_2019 0x141793100
void hknpHybridBroadPhaseUtils::buildInternal(Tree *tree, unsigned rootIdx, hkAabb16 &rootSpace,
                                              hknpBody *bodies, hknpBodyId *ids, int numObjects) {
    hkInplaceArrayAligned16<ObjectSet, 64, hkContainerTempAllocator> leafStack;
    {
        hkInplaceArrayAligned16<ObjectSet, 64, hkContainerTempAllocator> stack;
        ObjectSet *root = stack.expandByUnchecked(1);
        const __m128 bounds = _mm_load_ps(reinterpret_cast<const float *>(rootSpace.m_min));
        _mm_store_si128(reinterpret_cast<__m128i *>(&root->centerSpace), _mm_castps_si128(bounds));
        root->startIdx = 0;
        root->numObjects = numObjects;
        root->nodeIdx = rootIdx;

        do {
            ObjectSet os = stack.back();
            stack.popBack();
            if (os.numObjects < tree->m_numObjPerLeaf) {
                leafStack.pushBack(os);
                continue;
            }

            ObjectSet childOs[2];
            __declspec(align(16)) hkAabb16 childCSpace[2];
            int numChildren[2];
            splitInto2(tree, os.centerSpace, bodies, ids, os.startIdx, os.numObjects,
                       childCSpace[0], childCSpace[1], numChildren[0], numChildren[1]);

            unsigned leftIdx, rightIdx;
            tree->m_nodeManager.newNode(leftIdx);
            childOs[0].nodeIdx = leftIdx;
            childOs[0].numObjects = numChildren[0];
            tree->m_nodeManager.getNode(os.nodeIdx).setChild(0, childOs[0].nodeIdx);
            childOs[0].centerSpace = childCSpace[0];
            childOs[0].startIdx = os.startIdx;
            tree->m_nodeManager.newNode(rightIdx);
            childOs[1].centerSpace = childCSpace[1];
            childOs[1].startIdx = os.startIdx + numChildren[0];
            childOs[1].nodeIdx = rightIdx;
            tree->m_nodeManager.getNode(os.nodeIdx).setChild(1, childOs[1].nodeIdx);
            childOs[1].numObjects = numChildren[1];
            if (childOs[1].numObjects < tree->m_numObjPerLeaf)
                leafStack.pushBack(childOs[1]);
            else
                stack.pushBack(childOs[1]);
            if (childOs[0].numObjects < tree->m_numObjPerLeaf)
                leafStack.pushBack(childOs[0]);
            else
                stack.pushBack(childOs[0]);
        } while (!stack.isEmpty());
    }
    for (int istack = 0; istack < leafStack.getSize(); ++istack) {
        const ObjectSet &os = leafStack[istack];
        buildLeaf(tree, os.nodeIdx, bodies, ids + os.startIdx, os.numObjects);
    }
}
}   // namespace ns_hknpHybridBroadPhaseUtils_buildInternal

// @f4 0x141793b40  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseUtils.cxx:1956
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpHybridBroadPhaseUtils_castRay {
// src: PC_PDB_2019 0x141793b40 in hknpHybridBroadPhase.cpp
// Shared Havok type declarations and inline math follow the sibling 0x1415392d0 ray query.
// Local reconstruction of the hybrid tree and visitor fields is based on their observed offsets.
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x141793b40 and 0x1415392d0 (shape query types).
class hknpWorld;
struct hknpCollisionDispatchType { enum Enum {}; };
struct hknpShapeType { enum Enum {}; };
struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST = 1,
        SHAPE_CAST = 2,
        CLOSEST_POINTS = 4
    };
};
struct hkcdRayQueryFlags { enum Enum {}; };

class hkRefCountedProperties;
class hknpBody;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
struct hknpRayCastQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
struct hknpShapeKeyMask;
class hknpShapeSignals;
class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpMaterialIdBaseDiscriminant {};
class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum { IS_CONVEX_SHAPE = 1 };

    virtual ~hknpShape();
    virtual hknpShapeType::Enum getType() const; // slot 4 (+0x20)
    virtual void vfn_5();
    virtual void vfn_6();
    virtual void vfn_7();
    virtual void vfn_8();
    virtual void vfn_9();
    virtual void vfn_10();
    virtual void vfn_11();
    virtual void vfn_12();
    virtual void vfn_13();
    virtual void vfn_14();
    virtual void vfn_15();
    virtual void vfn_16();
    virtual void vfn_17();
    virtual void vfn_18();
    virtual void vfn_19();
    virtual void vfn_20();
    virtual void vfn_21();
    virtual void castRayImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpRayCastQuery& query,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector) const; // slot 22 (+0xb0)

    hkFlags<FlagsEnum, unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, unsigned char> m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    hkRefCountedProperties* m_properties;
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpMaterialId : public hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>
{
    hknpMaterialId() {}
    explicit hknpMaterialId(int value) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(value) {}
    hknpMaterialId(const hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(handle) {}
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;

    __forceinline hknpQueryFilterData()
    {
        m_materialId = hknpMaterialId::invalid();
        m_collisionFilterInfo = 0;
        m_userData = 0;
    }
};

struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};

struct hknpRayCastQuery : public hknpCollisionQuery
{
    hkcdRay m_ray;
    hkFlags<hkcdRayQueryFlags::Enum, unsigned int> m_flags;
};

struct hknpShapeKeyPath
{
    unsigned int m_key;
    int m_size;

    __forceinline void reset()
    {
        m_key = 0xffffffff;
        m_size = 0;
    }

    __forceinline hknpShapeKeyPath() { reset(); }

};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    __forceinline hknpShapeQueryInfo()
    {
        m_body = 0;
        m_rootShape = 0;
        m_parentShape = 0;
        m_shapeToWorld = 0;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = 0;
        m_shapeScaleMode = 0;
        m_shapeConvexRadius = 0.0f;
        // Q14: use literal scale components, matching the packed ones constant.
        m_shapeScale.set(1.0f, 1.0f, 1.0f, 1.0f);
        m_shapeScaleOffset.setZero();
    }
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    enum Type {};

    virtual ~hknpShapeTagCodec();
    virtual void overrideInitialFilterData(
        hknpCollisionQueryType::Enum queryType,
        const hknpBody* body,
        const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const;
    virtual void decode(
        unsigned short shapeTag,
        hknpCollisionQueryType::Enum queryType,
        const hknpBody* body,
        const hknpShape* rootShape,
        const hknpShape* parentShape,
        unsigned int shapeKey,
        const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const;

    hkEnum<Type, unsigned char> m_type;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    virtual ~hknpCollisionFilter();
    virtual void vfn_4();
    virtual void vfn_5();
    virtual void vfn_6();
    virtual bool isCollisionEnabled(
        hknpCollisionQueryType::Enum queryType,
        const hknpQueryFilterData& filterData,
        const hknpBody& body) const; // slot 7 (+0x38)
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual void vfn_2();
    virtual void vfn_3();
    virtual bool hasHit() const; // slot 4 (+0x20)

    __forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: PDB 1.10.155
struct __declspec(align(16)) hknpInplaceTriangleShape
{
    unsigned char m_buffer[240];
};

class hknpBody
{
public:
    hkTransformf m_transform;   // 0x0
    unsigned int m_flags;   // 0x40
    unsigned int m_collisionFilterInfo;   // 0x44
    const hknpShape* m_shape;   // 0x48
    hkAabb16 m_aabb;   // 0x50
    unsigned int m_id;   // 0x60
    unsigned int m_nextAttachedBodyId;   // 0x64
    unsigned int m_motionId;   // 0x68
    unsigned int m_broadPhaseId;   // 0x6c
    hknpMaterialId m_materialId;   // 0x70
    unsigned char m_qualityId;   // 0x72
    unsigned char m_timAngle;   // 0x73
    unsigned short m_maxTimDistance;   // 0x74
    unsigned short m_maxContactDistance;   // 0x76
    unsigned int m_indexIntoActiveList;   // 0x78
    unsigned short m_radiusOfComCenteredBoundingSphere;   // 0x7c
    unsigned char m_spuFlags;   // 0x7e
    unsigned char m_shapeSizeDiv16;   // 0x7f
    unsigned long long m_motionToBodyRotation;   // 0x80
    unsigned long long m_userData;   // 0x88
};

namespace {
// src: PDB 1.10.155
struct __declspec(align(16)) RayCastVisitor
{
    hkVector4f m_rayStartPoint;   // 0x0
    hkVector4f m_rayDirection;   // 0x10
    hkSimdFloat32 m_hitFraction;   // 0x20
    unsigned int m_stopAtFirstHit;   // 0x30
    hknpInplaceTriangleShape m_targetTriangle;   // 0x40
    hknpCollisionQueryContext m_queryContext;   // 0x130
    hknpRayCastQuery m_targetQuery;   // 0x160
    const hkcdRay* m_rayInTreeSpace;   // 0x1c0
    const hknpBody* m_bodies;   // 0x1c8
    hknpCollisionQueryCollector* m_collector;   // 0x1d0
};
}

// src: PDB 1.10.155
template <typename KeyType, typename ValueType, typename AabbType>
class hknpHybridAabbTree
{
public:
    enum { INVALID_IDX = 0x7fffffff };

    struct Node
    {
        struct NodeDataType
        {
            unsigned int m_childIdx[2];
        };
        struct NodeLeafType
        {
            unsigned int m_leafArrayIdx;
            unsigned int m_leafFlg;
        };

        __declspec(align(16)) AabbType m_volume;
        union
        {
            NodeDataType m_nodeData;
            NodeLeafType m_leafData;
        };
        int m_totalNumberOfLeafs;

        bool isLeaf() const { return m_nodeData.m_childIdx[1] == INVALID_IDX; }
        unsigned int getChildIdx(int i) const { return m_nodeData.m_childIdx[i]; }
    };

    struct LeafData
    {
        int m_numAabbs;
        unsigned int m_age;
        __declspec(align(16)) AabbType m_aabbs[31];
    };

    struct NodeManager
    {
        hkArray<Node, hkContainerHeapAllocator> m_nodes;
        hkArray<unsigned int, hkContainerHeapAllocator> m_freeList;
    };

    NodeManager m_nodeManager;
    unsigned int m_rootNodeIdx;
    int m_numLeaves;
    int m_numObjects;
    hkArray<LeafData, hkContainerHeapAllocator> m_leafDatas;
    hkArray<unsigned int, hkContainerHeapAllocator> m_freeLeafDataIdx;
    int m_numObjPerLeaf;
};

// src: PDB 1.10.155
class hknpHybridBroadPhaseUtils
{
public:
    typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> Tree;
    static void castRay(const Tree* tree, unsigned int rootIdx, const hknpRayCastQuery& query,
        const hkcdRay& rayInTreeSpace, const hknpWorld& world, RayCastVisitor& visitor,
        hknpCollisionQueryCollector* collector);

    // One vector per spatial component, with one AABB in each SIMD lane.
    struct Coordinates4 { hkVector4f x, y, z; };

    static __forceinline hkBool32 visit(const Tree::LeafData* leaf, RayCastVisitor& visitor);
    static __forceinline void traverse(const Tree* tree, unsigned int rootIdx,
        const hkcdRay& rayInTreeSpace, RayCastVisitor& visitor);
    static __forceinline void castShape(const hknpShape* shape, hknpCollisionQueryContext* context,
        const hknpRayCastQuery& query, const hknpQueryFilterData& filterData,
        const hknpShapeQueryInfo& targetInfo, hknpCollisionQueryCollector* hitCollector);

    static __forceinline void loadFourAabbs(const hkAabb16* box,
        hkIntVector& aabb0, hkIntVector& aabb1, hkIntVector& aabb2, hkIntVector& aabb3)
    {
        aabb0.load<4>(reinterpret_cast<const hkUint32*>(&box[0]));
        aabb1.load<4>(reinterpret_cast<const hkUint32*>(&box[1]));
        aabb2.load<4>(reinterpret_cast<const hkUint32*>(&box[2]));
        aabb3.load<4>(reinterpret_cast<const hkUint32*>(&box[3]));
    }

    // Q14: nearest enters as a cutoff and returns the entry fraction for ordering the children.
    static __forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& rayInTreeSpace,
        const hkAabb& bounds, hkSimdFloat32& nearest)
    {
        const hkSimdFloat32 limit = nearest;
        hkAabb relative;
        relative.m_min.setSub(bounds.m_min, rayInTreeSpace.m_origin);
        relative.m_max.setSub(bounds.m_max, rayInTreeSpace.m_origin);
        hkVector4f ta; ta.setMul(relative.m_min, rayInTreeSpace.m_invDirection);
        hkVector4f tb; tb.setMul(relative.m_max, rayInTreeSpace.m_invDirection);
        hkVector4f low; low.setMin(ta, tb);
        hkVector4f high; high.setMax(ta, tb);
        nearest = low.horizontalMax<3>();
        hkSimdFloat32 farthest = high.horizontalMin<3>();
        nearest.setMax(nearest, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        farthest.setMin(farthest, limit);
        return nearest.isLessEqual(farthest);
    }
};

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: Havok 2014.1.0 SDK Common/Base/Monitor/hkMonitorStream.h:59-167
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;

        __forceinline void setTime()
        {
            m_time0 = static_cast<hkUint32>(__rdtsc());
        }
    };

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;

    static __forceinline hkMonitorStream* getInstancePtr()
    {
        return hkMonitorStream__m_instance.getData();
    }

    __forceinline char* getEnd() const { return m_end.val(); }
    __forceinline char* getCapacityMinus16() const { return m_capacityMinus16.val(); }
    __forceinline hkBool memoryAvailable() const { return getEnd() < getCapacityMinus16(); }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }
};

static __forceinline void monitorEvent(hkMonitorStream* stream, const char* name)
{
    if (stream->memoryAvailable())
    {
        hkMonitorStream::TimerCommand* __restrict event =
            reinterpret_cast<hkMonitorStream::TimerCommand*>(stream->getEnd());
        event->m_commandAndMonitor = name;
        event->setTime();
        stream->setEnd(reinterpret_cast<char*>(event + 1));
    }
}

// src: Havok 2014.1.0 SDK Geometry/Internal/Types/hkcdRay.inl:10-36
__forceinline void hkcdRay_setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction, hkcdRay* __restrict ray)
{
    hkVector4f directionV;
    directionV.setXYZ_W(direction, fraction);
    directionV.zeroIfTrue(directionV.equalZero());

    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(directionV);
    invDirection.setInt24W(int(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray->m_direction = directionV;
    ray->m_invDirection = invDirection;
}

static __forceinline void setOriginDirection(hkcdRay& ray, hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
{
    hkcdRay_setDirection(direction, fraction, &ray);
    ray.m_origin = origin;
}

// The 16-bit limits are unsigned. The fourth word in each limit is a key, not a spatial coordinate.
static __forceinline void convertIntToFloatAabbIntSpace(const hkAabb16& volume, hkAabb& bounds)
{
    hkIntVector packed, lo, hi;
    packed.load<4>(reinterpret_cast<const hkUint32*>(&volume));
    lo.setConvertHeadU16ToU32(packed);
    hi.setConvertTailU16ToU32(packed);
    lo.convertS32ToF32(bounds.m_min);
    hi.convertS32ToF32(bounds.m_max);
}

__forceinline void hknpHybridBroadPhaseUtils::castShape(const hknpShape* shape, hknpCollisionQueryContext* context,
        const hknpRayCastQuery& query, const hknpQueryFilterData& filterData,
        const hknpShapeQueryInfo& targetInfo, hknpCollisionQueryCollector* hitCollector)
{
    hkMonitorStream* stream = hkMonitorStream::getInstancePtr();
    monitorEvent(stream, "TtCastRay");
    hitCollector->m_earlyOutThreshold.setMin(hitCollector->m_earlyOutThreshold,
        query.m_ray.m_direction.getComponent<3>());

    shape->castRayImpl(context, query, filterData, targetInfo, hitCollector);

    monitorEvent(stream, "Et");
}

__forceinline hkBool32 hknpHybridBroadPhaseUtils::visit(const Tree::LeafData* leaf, RayCastVisitor& visitor)
{
    hknpShapeQueryInfo targetInfo;
    hknpQueryFilterData filterData;

    const int numAabbs = leaf->m_numAabbs;
    const int last = numAabbs - 4;

    // Start with the final four boxes, then scan full groups from the start.
    // The lane check skips boxes already visited when the count is not a multiple of four.
    int group = last > 0 ? last : 0;
    for (int scanned = 0; scanned < numAabbs; scanned += 4)
    {
        // Q14: pass the first packed box to the four-load helper before transposing the lanes.
        hkIntVector aabb0, aabb1, aabb2, aabb3;
        loadFourAabbs(&leaf->m_aabbs[group], aabb0, aabb1, aabb2, aabb3);
        hkIntVector min01; min01.setMergeHead16(aabb0, aabb1);
        hkIntVector min23; min23.setMergeHead16(aabb2, aabb3);
        hkIntVector minXY; minXY.setMergeHead32(min01, min23);
        hkIntVector minZK; minZK.setMergeTail32(min01, min23);
        hkIntVector iminX; iminX.setConvertHeadU16ToU32(minXY);
        Coordinates4 min; iminX.convertS32ToF32(min.x);
        hkIntVector iminY; iminY.setConvertTailU16ToU32(minXY);
        iminY.convertS32ToF32(min.y);
        hkIntVector iminZ; iminZ.setConvertHeadU16ToU32(minZK);
        iminZ.convertS32ToF32(min.z);

        hkIntVector max01; max01.setMergeTail16(aabb0, aabb1);
        hkIntVector max23; max23.setMergeTail16(aabb2, aabb3);
        hkIntVector maxXY; maxXY.setMergeHead32(max01, max23);
        hkIntVector maxZK; maxZK.setMergeTail32(max01, max23);
        hkIntVector imaxX; imaxX.setConvertHeadU16ToU32(maxXY);
        Coordinates4 max; imaxX.convertS32ToF32(max.x);
        hkIntVector imaxY; imaxY.setConvertTailU16ToU32(maxXY);
        imaxY.convertS32ToF32(max.y);
        hkIntVector imaxZ; imaxZ.setConvertHeadU16ToU32(maxZK);
        imaxZ.convertS32ToF32(max.z);

        const hkcdRay& treeRay = *visitor.m_rayInTreeSpace;
        Coordinates4 origin, tmin, tmax;
        origin.x.setBroadcast<0>(treeRay.m_origin);
        origin.y.setBroadcast<1>(treeRay.m_origin);
        origin.z.setBroadcast<2>(treeRay.m_origin);

        // Q14: subtract Y, X, Z in pairs, then scale minima and maxima separately.
        min.y.setSub(min.y, origin.y);
        max.y.setSub(max.y, origin.y);
        min.x.setSub(min.x, origin.x);
        max.x.setSub(max.x, origin.x);
        min.z.setSub(min.z, origin.z);
        max.z.setSub(max.z, origin.z);
        tmin.x.setMul(min.x, treeRay.m_invDirection.getComponent<0>());
        tmin.y.setMul(min.y, treeRay.m_invDirection.getComponent<1>());
        tmin.z.setMul(min.z, treeRay.m_invDirection.getComponent<2>());
        tmax.x.setMul(max.x, treeRay.m_invDirection.getComponent<0>());
        tmax.y.setMul(max.y, treeRay.m_invDirection.getComponent<1>());
        tmax.z.setMul(max.z, treeRay.m_invDirection.getComponent<2>());

        Coordinates4 lo; lo.x.setMin(tmin.x, tmax.x);
        lo.y.setMin(tmin.y, tmax.y);
        lo.z.setMin(tmin.z, tmax.z);
        Coordinates4 hi; hi.x.setMax(tmin.x, tmax.x);
        hi.y.setMax(tmin.y, tmax.y);
        hi.z.setMax(tmin.z, tmax.z);

        hkVector4f nearX, nearYZ, farX, farYZ, nearPlane, farPlane;
        nearX.setMax(lo.x, hkVector4f::getConstant<HK_QUADREAL_0>());
        nearYZ.setMax(lo.y, lo.z);
        hkVector4f limit;
        limit.setAll(visitor.m_hitFraction);
        farX.setMin(hi.x, limit);
        farYZ.setMin(hi.y, hi.z);
        nearPlane.setMax(nearX, nearYZ);
        farPlane.setMin(farX, farYZ);
        int mask = nearPlane.lessEqual(farPlane).getMask();

        if (mask != 0)
        {
            for (int lane = 0; lane < 4; mask >>= 1, ++lane)
            {
                if ((mask & 1) != 0 && lane < numAabbs - scanned)
                {
                    const hkAabb16* laneBox = &leaf->m_aabbs[group + lane];
                    const hknpBody* body = &visitor.m_bodies[
                        hkUlong(laneBox->m_key) | (unsigned(laneBox->m_key1) << 16)];

                    // Q14: the invalid broadphase ID is the unsigned value that wraps to zero.
                    if (body->m_broadPhaseId + 1u != 0 &&
                        (visitor.m_targetQuery.m_filter == 0 ||
                            visitor.m_targetQuery.m_filter->isCollisionEnabled(
                                hknpCollisionQueryType::RAY_CAST,
                                visitor.m_targetQuery.m_filterData, *body)))
                    {
                        hkVector4f origin;
                        origin._setTransformedInversePos(body->m_transform, visitor.m_rayStartPoint);
                        hkVector4f direction;
                        direction._setRotatedInverseDir(body->m_transform.getRotation(), visitor.m_rayDirection);
                        setOriginDirection(visitor.m_targetQuery.m_ray, origin, direction, visitor.m_hitFraction);

                        // Q14: keep the shape and filter inputs local until the virtual codec call.
                        const hknpShape* shape = body->m_shape;
                        targetInfo.m_body = body;
                        targetInfo.m_rootShape = shape;
                        targetInfo.m_shapeToWorld = &body->m_transform;
                        targetInfo.m_shapeConvexRadius = shape->m_convexRadius;

                        filterData.m_materialId = body->m_materialId;
                        filterData.m_collisionFilterInfo = body->m_collisionFilterInfo;
                        filterData.m_userData = body->m_userData;
                        visitor.m_queryContext.m_shapeTagCodec->overrideInitialFilterData(
                            hknpCollisionQueryType::RAY_CAST, body, shape, &filterData);

                        castShape(shape, &visitor.m_queryContext, visitor.m_targetQuery,
                            filterData, targetInfo, visitor.m_collector);

                        visitor.m_hitFraction = visitor.m_collector->m_earlyOutThreshold;
                        if (visitor.m_stopAtFirstHit != 0 && visitor.m_collector->hasHit())
                            return true;
                    }
                }
            }
        }

        group = scanned;
    }
    return false;
}

// src: Havok 2014.1.0 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:14-75 (slab test)
__forceinline void hknpHybridBroadPhaseUtils::traverse(const Tree* tree, unsigned int rootIdx,
    const hkcdRay& rayInTreeSpace, RayCastVisitor& visitor)
{
    if (tree->m_rootNodeIdx != Tree::INVALID_IDX)
    {
        hkInplaceArray<unsigned int, 128> stack;
        unsigned int nodeIdx = rootIdx;

        for (;;)
        {
            const Tree::Node* node = &tree->m_nodeManager.m_nodes[nodeIdx];
            if (!node->isLeaf())
            {
                const unsigned int child0 = node->getChildIdx(0);
                const unsigned int child1 = node->getChildIdx(1);
                const Tree::Node* node0 = &tree->m_nodeManager.m_nodes[child0];
                const Tree::Node* node1 = &tree->m_nodeManager.m_nodes[child1];

                hkAabb bounds0; convertIntToFloatAabbIntSpace(node0->m_volume, bounds0);
                hkAabb bounds1; convertIntToFloatAabbIntSpace(node1->m_volume, bounds1);
                hkSimdFloat32 near0 = visitor.m_hitFraction;
                const hkBool32 hit0 = hkcdIntersectRayAabb(rayInTreeSpace, bounds0, near0);
                hkSimdFloat32 near1 = visitor.m_hitFraction;
                const hkBool32 hit1 = hkcdIntersectRayAabb(rayInTreeSpace, bounds1, near1);

                if (hit0 & hit1)
                {
                    if (near0.isLess(near1))
                    {
                        nodeIdx = child0;
                        stack.pushBack(child1);
                    }
                    else
                    {
                        nodeIdx = child1;
                        stack.pushBack(child0);
                    }
                    continue;
                }
                if (hit0)
                {
                    nodeIdx = child0;
                    continue;
                }
                if (hit1)
                {
                    nodeIdx = child1;
                    continue;
                }
            }
            else
            {
                const Tree::LeafData* leaf = &tree->m_leafDatas[node->m_leafData.m_leafArrayIdx];
                if (visit(leaf, visitor))
                    return;
            }

            if (stack.getSize() == 0)
                break;
            nodeIdx = stack.back();
            stack.popBack();
        }
    }
}

// Walks the hybrid tree from rootIdx, queues the children whose 16-bit AABBs the ray can reach,
// and for a leaf tests its AABBs four at a time before handing each candidate body to its shape.
// src: PC_PDB_2019 0x141793b40
void hknpHybridBroadPhaseUtils::castRay(const Tree* tree, unsigned int rootIdx, const hknpRayCastQuery& query,
    const hkcdRay& rayInTreeSpace, const hknpWorld& world, RayCastVisitor& visitor,
    hknpCollisionQueryCollector* collector)
{
    visitor.m_hitFraction.setMin(query.m_ray.m_direction.getComponent<3>(), collector->m_earlyOutThreshold);

    traverse(tree, rootIdx, rayInTreeSpace, visitor);
}
}   // namespace ns_hknpHybridBroadPhaseUtils_castRay
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141794c40  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseUtils.cxx:783
namespace ns_hknpHybridBroadPhaseUtils_cleanupLeaf {
// Quantized 16-bit AABB.  // src: PDB 1.10.155
struct __declspec(align(16)) hkAabb16
{
	union
	{
		struct
		{
			hkUint16 m_min[3];
			hkUint16 m_key;
			hkUint16 m_max[3];
			hkUint16 m_key1;
		};
		__m128i m_quad;
	};

	void setEmpty()
	{
		m_min[0] = m_min[1] = m_min[2] = 0xffff;
		m_max[0] = m_max[1] = m_max[2] = 0;
		m_key = 0;
		m_key1 = 0;
	}
};

// src: PDB 1.10.155
template <typename KeyType, typename ValueType, typename AabbType>
class hknpHybridAabbTree
{
public:
	enum { INVALID_IDX = 0x7fffffff };

	struct Node
	{
		struct NodeDataType
		{
			unsigned int m_childIdx[2];
		};
		struct NodeLeafType
		{
			unsigned int m_leafArrayIdx;
			unsigned int m_leafFlg;
		};

		AabbType m_volume;
		union
		{
			NodeDataType m_nodeData;
			NodeLeafType m_leafData;
		};
		int m_totalNumberOfLeafs;

		bool isLeaf() const { return m_nodeData.m_childIdx[1] == INVALID_IDX; }
		unsigned int getChildIdx(int i) const { return m_nodeData.m_childIdx[i]; }
		void setChild(int i, unsigned int idx) { m_nodeData.m_childIdx[i] = idx; }
	};

	struct LeafData
	{
		int m_numAabbs;
		unsigned int m_age;
		AabbType m_aabbs[31];
	};

	struct NodeManager
	{
		hkArray<Node, hkContainerHeapAllocator> m_nodes;
		hkArray<unsigned int, hkContainerHeapAllocator> m_freeList;

		void removeAt(unsigned int idx);
	};

	Node* getNode(int idx) { return &m_nodeManager.m_nodes[idx]; }
	Node* getRootNode() { return m_rootNodeIdx == INVALID_IDX ? 0 : getNode(m_rootNodeIdx); }
	Node* getChild(const Node* node, int i) { return getNode(node->getChildIdx(i)); }

	void deallocateLeafDataIdx(unsigned int idx)
	{
		m_freeLeafDataIdx.pushBack(idx);
		m_numLeaves--;
	}

	NodeManager m_nodeManager;
	unsigned int m_rootNodeIdx;
	int m_numLeaves;
	int m_numObjects;
	hkArray<LeafData, hkContainerHeapAllocator> m_leafDatas;
	hkArray<unsigned int, hkContainerHeapAllocator> m_freeLeafDataIdx;
	int m_numObjPerLeaf;
};

// src: PDB 1.10.155
class hknpHybridBroadPhaseUtils
{
	typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> Tree;
	static void cleanupLeaf(Tree* tree, unsigned int leafIndex);
};

// Removes a leaf from the hybrid tree: frees its leaf data, then collapses its parent into the remaining child.
// src: PC_PDB_2019 0x141794c40
void hknpHybridBroadPhaseUtils::cleanupLeaf(Tree* tree, unsigned int leafIndex)
{
	Tree::Node* targetNode = tree->getNode(leafIndex);
	Tree::LeafData* leafData = &tree->m_leafDatas[targetNode->m_leafData.m_leafArrayIdx];

	hkAabb16 removeAabb = targetNode->m_volume;
	unsigned int centerX = (removeAabb.m_max[0] >> 1) + (removeAabb.m_min[0] >> 1);
	unsigned int centerY = (removeAabb.m_max[1] >> 1) + (removeAabb.m_min[1] >> 1);
	unsigned int centerZ = (removeAabb.m_max[2] >> 1) + (removeAabb.m_min[2] >> 1);

	// Walk down to the leaf, recording the path.
	hkInplaceArray<Tree::Node*, 32> traversalStack;
	Tree::Node* traverseNode = tree->getRootNode();
	traversalStack.pushBack(traverseNode);
	Tree::Node* previousNode = 0;
	while (traverseNode != targetNode)
	{
		if (traverseNode->isLeaf())
		{
			traversalStack.popBack();
		}
		else
		{
			Tree::Node* child0 = tree->getChild(traverseNode, 0);
			Tree::Node* child1 = tree->getChild(traverseNode, 1);
			if (previousNode != child0 && previousNode != child1)
			{
				if (child1 && centerX >= child1->m_volume.m_min[0] && centerY >= child1->m_volume.m_min[1] &&
					centerZ >= child1->m_volume.m_min[2])
				{
					traversalStack.pushBack(child1);
				}
				if (child0 && centerX <= child0->m_volume.m_max[0] && centerY <= child0->m_volume.m_max[1] &&
					centerZ <= child0->m_volume.m_max[2])
				{
					traversalStack.pushBack(child0);
				}
			}
			if (traverseNode == traversalStack.back())
			{
				traversalStack.popBack();
			}
		}
		previousNode = traverseNode;
		traverseNode = traversalStack.back();
	}

	leafData->m_numAabbs = 0;
	tree->deallocateLeafDataIdx(targetNode->m_leafData.m_leafArrayIdx);

	// Find the leaf's parent and grandparent on the path.
	Tree::Node* leafParent = traverseNode;
	int parentOffset = 2;
	for (; parentOffset < 4; parentOffset++)
	{
		if (traversalStack.getSize() < parentOffset)
		{
			break;
		}
		Tree::Node* candidate = traversalStack[traversalStack.getSize() - parentOffset];
		if (!candidate->isLeaf() && (tree->getChild(candidate, 0) == traverseNode || tree->getChild(candidate, 1) == traverseNode))
		{
			leafParent = candidate;
			break;
		}
	}
	Tree::Node* leafGrandParent = leafParent;
	for (; parentOffset < 6; parentOffset++)
	{
		if (traversalStack.getSize() < parentOffset)
		{
			break;
		}
		Tree::Node* candidate = traversalStack[traversalStack.getSize() - parentOffset];
		if (!candidate->isLeaf() && (tree->getChild(candidate, 0) == leafParent || tree->getChild(candidate, 1) == leafParent))
		{
			leafGrandParent = candidate;
			break;
		}
	}

	if (traverseNode == tree->getRootNode())
	{
		tree->getNode(leafIndex)->m_volume.setEmpty();
		tree->m_nodeManager.removeAt(leafIndex);
		tree->m_rootNodeIdx = Tree::INVALID_IDX;
	}
	else
	{
		unsigned int remainingChildIndex = leafParent->getChildIdx(0);
		if (remainingChildIndex == leafIndex)
		{
			remainingChildIndex = leafParent->getChildIdx(1);
		}
		if (leafGrandParent == leafParent)
		{
			tree->getNode(leafIndex)->m_volume.setEmpty();
			tree->getNode(tree->m_rootNodeIdx)->m_volume.setEmpty();
			tree->m_nodeManager.removeAt(leafIndex);
			tree->m_nodeManager.removeAt(tree->m_rootNodeIdx);
			tree->m_rootNodeIdx = remainingChildIndex;
		}
		else
		{
			int replaceBranch = tree->getChild(leafGrandParent, 0) != leafParent;
			unsigned int parentIndex = leafGrandParent->getChildIdx(replaceBranch);
			leafGrandParent->setChild(replaceBranch, remainingChildIndex);
			tree->getNode(leafIndex)->m_volume.setEmpty();
			tree->getNode(parentIndex)->m_volume.setEmpty();
			tree->m_nodeManager.removeAt(leafIndex);
			tree->m_nodeManager.removeAt(parentIndex);
		}
	}
}
}   // namespace ns_hknpHybridBroadPhaseUtils_cleanupLeaf

// @f4 0x141795150  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridAabbTree.inl:177
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpHybridAabbTree_aabbCast {
// src: PC_PDB_2019 0x141795150; Havok 2014.1.0 SDK (hkcdIntersectRayAabb.inl, hkIntSpaceUtil.inl, hkcdRay.inl, hkMonitorStream.h, hkMonitorStream.inl, hkAabb16.inl, hkTransformf.inl)
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMonitorStream_m_instance; // hkMonitorStream__m_instance

struct hknpMaterialIdBaseDiscriminant {};
typedef hkHandle<hkUint16, 65535, hknpMaterialIdBaseDiscriminant> hknpMaterialId; // src: PC_PDB_2019

// Havok 2014.1.0 SDK: Common/Base/Types/Geometry/IntSpaceUtil/hkIntSpaceUtil.inl:98-148
class hkIntSpaceUtil
{
public:
    static __forceinline void convertIntToFloatAabbIntSpace(const hkAabb16& aabbI, hkAabb& aabbOut) // hkIntSpaceUtil.inl:98
    {
        hkIntVector iZero; iZero.setZero();
        hkIntVector intAabb; intAabb.load<4>((const hkUint32*)&aabbI);

        hkIntVector iMi; iMi.setCombineHead16To32(iZero, intAabb);
        hkIntVector iMa; iMa.setCombineTail16To32(iZero, intAabb);

        hkVector4f mi; iMi.convertS32ToF32(mi);
        hkVector4f ma; iMa.convertS32ToF32(ma);

        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }
};

// Havok 2014.1.0 SDK: Common/Base/Types/Geometry/Aabb16/hkAabb16.inl:28-31
static __forceinline void getKey(const hkAabb16& aabb, hkUint32& key) // hkAabb16.inl:28
{
    key = (aabb.m_key1 << 16) | aabb.m_key;
}

// Havok 2014.1.0 SDK: Geometry/Internal/Types/hkcdRay.h:47, hkcdRay.inl:10-36
static __forceinline hkSimdFloat32 hkcdRay_getFraction(const hkcdRay& ray) // hkcdRay.h:47
{
    return ray.m_direction.getComponent<3>();
}

static __forceinline void hkcdRay_setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction, hkcdRay* __restrict ray) // hkcdRay.inl:10
{
    hkVector4f directionV;
    directionV.setXYZ_W(direction, fraction);
    directionV.zeroIfTrue(directionV.equalZero());

    hkVector4f invDirection; invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(directionV);
    invDirection.setInt24W(int(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray->m_direction = directionV;
    ray->m_invDirection = invDirection;
}

static __forceinline void setOriginDirection(hkcdRay& ray, hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction) // hkcdRay.inl:32
{
    hkcdRay_setDirection(direction, fraction, &ray);
    ray.m_origin = origin;
}

// Havok 2014.1.0 SDK: Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:14-76,179-207
static __forceinline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4fParameter rayInvDirection, const hkAabb& aabb, hkSimdFloat32* __restrict fractionInOut) // hkcdIntersectRayAabb.inl:14
{
    hkVector4f dNearTemp; dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4f dFarTemp;  dFarTemp.setMul(aabb.m_max, rayInvDirection);

    hkVector4f dNear; dNear.setMin(dNearTemp, dFarTemp);
    hkVector4f dFar;  dFar.setMax(dNearTemp, dFarTemp);

    const hkSimdFloat32 fraction = *fractionInOut;

    hkSimdFloat32 nearMax = dNear.horizontalMax<3>();
    hkSimdFloat32 farMin  = dFar.horizontalMin<3>();

    nearMax.setMax(nearMax, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    farMin.setMin(farMin, fraction);

    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

static __forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdFloat32* fractionInOut) // hkcdIntersectRayAabb.inl:59
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, relAabb, fractionInOut);
}

// Havok 2014.1.0 SDK: Common/Base/Monitor/hkMonitorStream.h + hkMonitorStream.inl
class hkMonitorStream
{
public:
    static inline hkMonitorStream* getInstancePtr() // hkMonitorStream.h:59
    {
        return static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }

    __forceinline char* getEnd() { return m_end.val(); } // hkMonitorStream.h:89
    __forceinline char* getCapacityMinus16() { return m_capacityMinus16.val(); } // hkMonitorStream.h:92
    __forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); } // hkMonitorStream.h:98
    __forceinline void setEnd(char* ptr) { m_end = ptr; } // hkMonitorStream.h:112

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;

    typedef hkUint32 TimerValue;

    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        TimerValue m_time0;
        TimerValue m_time1;
        __forceinline void setTime() // hkMonitorStream.inl:36,88
        {
            m_time0 = static_cast<hkUint32>(__rdtsc());
        }
    };
};

class hkTimeFunctionHelper
{
public:
    __forceinline hkTimeFunctionHelper(hkMonitorStream* ptr) : m_streamPtr(ptr) {} // hkMonitorStream.inl:259
    __forceinline ~hkTimeFunctionHelper() // hkMonitorStream.inl:265
    {
        if (m_streamPtr->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(m_streamPtr->getEnd());
            h->m_commandAndMonitor = "Et";
            h->setTime();
            m_streamPtr->setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
    hkMonitorStream* m_streamPtr;
};


// src: PC_PDB_2019 types for hknpPhysics
struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST = 1,
        SHAPE_CAST = 2
    };
};

class hknpWorld;
class hknpShape;
class hknpTriangleShape;
class hknpCollisionQueryDispatcherBase;
class hknpShapeKeyMask;
class hkRefCountedProperties;
struct hknpBodyIdBaseDiscriminant {};
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyId; // src: PC_PDB_2019
struct hknpBodyIdPair;
struct hknpCollisionResult;

struct hknpShapeKeyPath // src: PC_PDB_2019 (0x8)
{
    hkUint32 m_key;
    int m_size;

    // @f4-second-body 0x140069650
    inline void reset() // physics/hknptypes.inl:14
    {
        m_key = 0xffffffff;
        m_size = 0;
    }

    // @f4-second-body 0x1400650c0
    inline hknpShapeKeyPath() // physics/hknptypes.inl:20
    {
        reset();
    }
};

struct hknpQueryFilterData // src: PC_PDB_2019 (0x10)
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;

    // @f4-second-body 0x14001fa30
    inline hknpQueryFilterData() // query/hknpcollisionquery.inl:41
    {
        m_materialId = hknpMaterialId::invalid();
        m_collisionFilterInfo = 0;
        m_userData = 0;
    }

    inline void setFromBody(const class hknpBody& body); // query/hknpcollisionquery.inl:53
};

__declspec(align(16)) class hknpBody // src: PC_PDB_2019 (0x90)
{
public:
    hkTransformf m_transform;                                // 0x00
    hkUint32 m_flags;                                        // 0x40
    hkUint32 m_collisionFilterInfo;                          // 0x44
    const hknpShape* m_shape;                                // 0x48
    hkAabb16 m_aabb;                                         // 0x50
    hknpBodyId m_id;                                         // 0x60
    hknpBodyId m_nextAttachedBodyId;                         // 0x64
    hkUint32 m_motionId;                                     // 0x68
    hkUint32 m_broadPhaseId;                                 // 0x6c
    hknpMaterialId m_materialId;                             // 0x70
    hkUint8 m_qualityId;                                     // 0x72
    hkUint8 m_timAngle;                                      // 0x73
    hkUint16 m_maxTimDistance;                               // 0x74
    hkUint16 m_maxContactDistance;                           // 0x76
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;     // 0x78
    hkHalf m_radiusOfComCenteredBoundingSphere;              // 0x7c
    hkUint8 m_spuFlags;                                      // 0x7e
    hkUint8 m_shapeSizeDiv16;                                // 0x7f
    hkUint64 m_motionToBodyRotation;                         // 0x80
    hkUint64 m_userData;                                     // 0x88
};

// @f4-second-body 0x140644730
inline void hknpQueryFilterData::setFromBody(const hknpBody& body)
{
    m_materialId = body.m_materialId;
    m_collisionFilterInfo = body.m_collisionFilterInfo;
    m_userData = body.m_userData;
}

__declspec(align(16)) struct hknpShapeQueryInfo // src: PC_PDB_2019 (0x60)
{
    hkPadSpu<const hknpBody*> m_body;                 // 0x00
    hkPadSpu<const hknpShape*> m_rootShape;           // 0x08
    hkPadSpu<const hknpShape*> m_parentShape;         // 0x10
    hknpShapeKeyPath m_shapeKeyPath;                  // 0x18
    hkPadSpu<const hkTransformf*> m_shapeToWorld;     // 0x20
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask; // 0x28
    hkPadSpu<float> m_shapeConvexRadius;              // 0x30
    hkPadSpu<hkBool32> m_shapeIsScaled;               // 0x34
    hkPadSpu<hkUint32> m_shapeScaleMode;              // 0x38
    hkVector4f m_shapeScale;                          // 0x40
    hkVector4f m_shapeScaleOffset;                    // 0x50

    // @f4-second-body 0x140237b10
    inline hknpShapeQueryInfo() // query/hknpcollisionquery.inl:64-74
    {
        m_body = 0;
        m_rootShape = 0;
        m_parentShape = 0;
        m_shapeToWorld = 0;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = 0;
        m_shapeScaleMode = 0;
        m_shapeScale.setAll(1.0f);
        m_shapeScaleOffset.setZero();
        m_shapeConvexRadius = 0.0f;
    }

    // @f4-second-body 0x1400650e0
    inline hknpShapeQueryInfo(const hknpShapeQueryInfo* other) // query/hknpcollisionquery.inl:79
    {
        setFromInfo(*other);
    }

    // @f4-second-body 0x140069810
    inline void setFromInfo(const hknpShapeQueryInfo& other) // query/hknpcollisionquery.inl:85-95
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }
};

class hknpCollisionFilter : public hkReferencedObject // src: PC_PDB_2019 (0x18)
{
public:
    enum Type {};
    struct FilterInput;

    virtual int filterBodyPairs(const hknpWorld&, hknpBodyIdPair*, int) const = 0; // slot 4
    // MSVC places overloaded virtuals in reverse declaration order:
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hkUint8) const = 0; // slot 8
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData&, const hknpBody&) const = 0; // slot 7
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hknpBodyId, hknpBodyId) const = 0; // slot 6
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput&, const FilterInput&) const = 0; // slot 5

    hkEnum<Type, hkUint8> m_type;
};

class hknpShapeTagCodec : public hkReferencedObject // src: PC_PDB_2019 (0x18)
{
public:
    enum Type {};

    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum, const hknpBody*, const hknpShape*, hknpQueryFilterData*) const; // slot 4

    hkEnum<Type, hkUint8> m_type;
};

struct hknpCollisionQuery // src: PC_PDB_2019 (0x20)
{
    hkPadSpu<hknpCollisionFilter*> m_filter; // 0x00
    hknpQueryFilterData m_filterData;        // 0x08
    hkUint8 m_levelOfDetail;                 // 0x18
};

__declspec(align(16)) struct hknpShapeCastQuery : public hknpCollisionQuery // src: PC_PDB_2019 (0x80 in the game)
{
    hkPadSpu<const hknpShape*> m_shape;      // 0x20
    hkcdRay m_ray;                           // 0x30
    hkPadSpu<float> m_accuracy;              // 0x60
    hkPadSpu<float> m_startTolerance;        // 0x64
    hkUint8 m_unknown68[8];                  // 0x68: the game's layout has m_body at 0x70 (this listing and 0x14179b0b0 copy 0x80 bytes; PC_PDB_2019 says 0x68)
    hkPadSpu<const hknpBody*> m_body;        // 0x70
};

struct hknpCollisionQueryContext // src: PC_PDB_2019 (0x28)
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    hkBool32 m_externallyAllocatedTriangles;
};

__declspec(align(16)) class hknpCollisionQueryCollector : public hkBaseObject // src: PC_PDB_2019 (0x20)
{
public:
    virtual void reset() = 0;                                        // slot 2
    virtual void addHit(const hknpCollisionResult&) = 0;             // slot 3
    virtual bool hasHit() const = 0;                                 // slot 4
    virtual int getNumHits() const = 0;                              // slot 5
    virtual const hknpCollisionResult* getHits() const = 0;          // slot 6

    int m_hints;                       // 0x08
    hkSimdFloat32 m_earlyOutThreshold; // 0x10
};

class hknpShape : public hkReferencedObject // src: PC_PDB_2019 (0x30)
{
public:
    hkUint16 m_flags;                                              // 0x10
    hkUint8 m_numShapeKeyBits;                                     // 0x12
    hkUint8 m_dispatchType;                                        // 0x13
    float m_convexRadius;                                          // 0x14
    hkUint64 m_userData;                                           // 0x18
    hkRefCountedProperties* m_properties;                          // 0x20
};

class hknpCollisionQueryDispatcherBase // src: PC_PDB_2019
{
public:
    void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
        const hknpShape* targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryShapeIsScaled, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startPointCollector) const;
};

// @f4-second-body 0x140254430
static inline void hknpShapeQueryInterface_setEOT(hkSimdFloat32Parameter fraction, hkSimdFloat32* eot) // shape/hknpshapequeryinterface.inl:16
{
    eot->setMin(*eot, fraction);
}

struct hknpShapeQueryInterface
{
    // @f4-second-body 0x14179bb90
    static __forceinline void castShape(
        hknpCollisionQueryContext* queryContext,
        const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpShape& targetShape,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startPointCollector) // shape/hknpshapequeryinterface.inl:129-162
    {
        hkMonitorStream* _timerStreamPtr129 = hkMonitorStream::getInstancePtr();
        if (_timerStreamPtr129->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(_timerStreamPtr129->getEnd());
            h->m_commandAndMonitor = "TtCastShape";
            h->setTime();
            _timerStreamPtr129->setEnd(reinterpret_cast<char*>(h + 1));
        }
        hkTimeFunctionHelper _timerHelper129(_timerStreamPtr129);

        // Q14: the game copy-constructs this transform with the compiler's member-wise copy (its build has no user copy
        // constructor under HK_DISABLE_MATH_CONSTRUCTORS); the kit keeps the SDK's explicit one unless
        // HK_DISABLE_ALL_MATH_CONSTRUCTORS, which also strips hkVector4f(). Copy-assignment gives the game's member-wise copy.
        hkTransformf queryShapeToWorldFullTransform;
        queryShapeToWorldFullTransform = *queryShapeInfo.m_shapeToWorld;
        queryShapeToWorldFullTransform.getTranslation()._setTransformedPos(*targetShapeInfo.m_shapeToWorld, query.m_ray.m_origin);

        hknpShapeQueryInfo queryShapeInfoWithFullTransform(&queryShapeInfo);
        queryShapeInfoWithFullTransform.m_shapeToWorld = &queryShapeToWorldFullTransform;

        hknpShapeQueryInterface_setEOT(hkcdRay_getFraction(query.m_ray), &collector->m_earlyOutThreshold);

        hkTransformf queryToTarget;
        queryToTarget._setMulInverseMul(*targetShapeInfo.m_shapeToWorld, *queryShapeInfo.m_shapeToWorld);

        queryContext->m_dispatcher->castShape(queryContext, query, queryShapeInfoWithFullTransform, &targetShape, targetShapeFilterData,
            targetShapeInfo, queryToTarget, false, collector, startPointCollector);
    }
};

__declspec(align(16)) class hknpInplaceTriangleShape // src: PC_PDB_2019 (0xf0)
{
public:
    hkUint8 m_buffer[240];
};

template <typename NODE_IDX, typename LEAF_IDX, typename AABB_TYPE>
class hknpHybridAabbTree;

template <>
class hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> // src: PC_PDB_2019 (0x58)
{
public:
    enum { INVALID_NODE_IDX = 0x7fffffff };

    __declspec(align(16)) struct Node // 0x20
    {
        struct NodeDataType
        {
            unsigned int m_childIdx[2];
        };
        struct NodeLeafType
        {
            unsigned int m_leafArrayIdx;
            unsigned int m_leafFlg;
        };

        hkAabb16 m_volume;          // 0x00
        union
        {
            NodeDataType m_nodeData; // 0x10
            NodeLeafType m_leafData; // 0x10
        };
        int m_totalNumberOfLeafs;   // 0x18

        // @f4-second-body 0x14179db00
        inline bool isLeaf() const // hybrid/hknphybridaabbtree.h:63
        {
            return m_leafData.m_leafFlg == INVALID_NODE_IDX;
        }
    };

    __declspec(align(16)) struct LeafData // 0x200
    {
        int m_numAabbs;                          // 0x00
        unsigned int m_age;                      // 0x04
        __declspec(align(16)) hkAabb16 m_aabbs[31]; // 0x10
    };

    class NodeManager // 0x20
    {
    public:
        hkArray<Node, hkContainerHeapAllocator> m_nodes;
        hkArray<unsigned int, hkContainerHeapAllocator> m_freeList;

        // @f4-second-body 0x14179d530
        inline const Node* getNode(unsigned int idx) const // hybrid/hknphybridaabbtree.inl:416
        {
            return &m_nodes[idx];
        }
    };

    // @f4-second-body 0x14179d520
    inline const Node* getNode(unsigned int idx) const // hybrid/hknphybridaabbtree.h:70
    {
        return m_nodeManager.getNode(idx);
    }

    template <typename VISITOR>
    static void aabbCast(
        const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree,
        unsigned int rootNodeIdx,
        const hkcdRay& rayInTreeSpace,
        const hkVector4f& halfExtentInTreeSpace,
        VISITOR& visitor);

    NodeManager m_nodeManager;                                       // 0x00
    unsigned int m_rootNodeIdx;                                      // 0x20
    int m_numLeaves;                                                 // 0x24
    int m_numObjects;                                                // 0x28
    hkArray<LeafData, hkContainerHeapAllocator> m_leafDatas;         // 0x30
    hkArray<unsigned int, hkContainerHeapAllocator> m_freeLeafDataIdx; // 0x40
    int m_numObjPerLeaf;                                             // 0x50
};

namespace {

__declspec(align(16)) struct ShapeCastVisitor // src: PC_PDB_2019 (0x350)
{
    hkVector4f m_queryStartPoint;                  // 0x000
    hkVector4f m_queryDirection;                   // 0x010
    hkVector4f m_halfExtentInTreeSpace;            // 0x020
    hkSimdFloat32 m_hitFraction;                   // 0x030
    hknpInplaceTriangleShape m_queryTriangle;      // 0x040
    hknpInplaceTriangleShape m_targetTriangle;     // 0x130
    hknpCollisionQueryContext m_queryContext;      // 0x220
    hknpShapeCastQuery m_localQuery;               // 0x250
    const hkcdRay& m_rayInTreeSpace;               // 0x2d0
    const hknpBody* m_bodies;                      // 0x2d8
    hknpCollisionQueryCollector* m_collector;      // 0x2e0
    hknpCollisionQueryCollector* m_startCollector; // 0x2e8
    hknpShapeQueryInfo m_queryShapeInfo;           // 0x2f0

    // @f4-second-body 0x1417a06e0
    __forceinline void visit(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData& leaf) // hybrid/hknphybridbroadphaseutils.cxx:2251
    {
        hknpShapeQueryInfo targetShapeInfo;
        hknpQueryFilterData targetShapeFilterData;

        int numAabbs = leaf.m_numAabbs;
        for (int i = 0; i < numAabbs; i++)
        {
            const hkAabb16& aabb = leaf.m_aabbs[i];
            hkAabb nodeAabbInTreeSpace;
            hkIntSpaceUtil::convertIntToFloatAabbIntSpace(aabb, nodeAabbInTreeSpace);
            nodeAabbInTreeSpace.m_min.sub(m_halfExtentInTreeSpace);
            nodeAabbInTreeSpace.m_max.add(m_halfExtentInTreeSpace);

            hkSimdFloat32 fraction = m_collector->m_earlyOutThreshold;
            if (!hkcdIntersectRayAabb(m_rayInTreeSpace, nodeAabbInTreeSpace, &fraction))
            {
                continue;
            }

            unsigned int targetBodyId;
            getKey(aabb, targetBodyId);
            const hknpBody* body = &m_bodies[targetBodyId];

            const hknpBody* queryBody = m_localQuery.m_body;
            if (queryBody && body->m_id == queryBody->m_id)
            {
                continue;
            }

            if (m_localQuery.m_filter)
            {
                if (queryBody && !m_localQuery.m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, queryBody->m_id, body->m_id))
                {
                    continue;
                }
                if (!m_localQuery.m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, m_localQuery.m_filterData, *body))
                {
                    continue;
                }
            }

            hkVector4f queryStartTargetSpace;
            queryStartTargetSpace._setTransformedInversePos(body->m_transform, m_queryStartPoint);
            hkVector4f queryDirTargetSpace;
            queryDirTargetSpace._setRotatedInverseDir(body->m_transform.getRotation(), m_queryDirection);
            setOriginDirection(m_localQuery.m_ray, queryStartTargetSpace, queryDirTargetSpace, m_hitFraction);

            const hknpShape* targetShape = body->m_shape;
            targetShapeFilterData.setFromBody(*body);
            m_queryContext.m_shapeTagCodec->overrideInitialFilterData(hknpCollisionQueryType::SHAPE_CAST, body, targetShape, &targetShapeFilterData);

            targetShapeInfo.m_rootShape = targetShape;
            targetShapeInfo.m_body = body;
            targetShapeInfo.m_shapeToWorld = &body->m_transform;
            targetShapeInfo.m_shapeConvexRadius = targetShape->m_convexRadius;

            hknpShapeQueryInterface::castShape(&m_queryContext, m_localQuery, m_queryShapeInfo, *targetShape, targetShapeFilterData, targetShapeInfo, m_collector, m_startCollector);

            m_hitFraction = m_collector->m_earlyOutThreshold;
        }
    }
};

} // anonymous namespace

// src: PC_PDB_2019 0x141795150
template <>
void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::aabbCast<ShapeCastVisitor>(
    const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree,
    unsigned int rootNodeIdx,
    const hkcdRay& rayInTreeSpace,
    const hkVector4f& halfExtentInTreeSpace,
    ShapeCastVisitor& visitor)
{
    if (tree->m_rootNodeIdx == INVALID_NODE_IDX)
    {
        return;
    }

    hkInplaceArray<unsigned int, 128, hkContainerHeapAllocator> stack;
    unsigned int iIdx = rootNodeIdx;

    while (true)
    {
        const Node* node = tree->getNode(iIdx);
        if (!node->isLeaf())
        {
            unsigned int iIdx0 = node->m_nodeData.m_childIdx[0];
            unsigned int iIdx1 = node->m_nodeData.m_childIdx[1];

            const Node* node0 = tree->getNode(iIdx0);
            const Node* node1 = tree->getNode(iIdx1);

            hkAabb nodeVolume0;
            hkAabb nodeVolume1;
            hkIntSpaceUtil::convertIntToFloatAabbIntSpace(node0->m_volume, nodeVolume0);
            hkIntSpaceUtil::convertIntToFloatAabbIntSpace(node1->m_volume, nodeVolume1);
            nodeVolume0.m_min.sub(halfExtentInTreeSpace);
            nodeVolume0.m_max.add(halfExtentInTreeSpace);
            nodeVolume1.m_min.sub(halfExtentInTreeSpace);
            nodeVolume1.m_max.add(halfExtentInTreeSpace);

            hkSimdFloat32 fraction0 = visitor.m_hitFraction;
            hkSimdFloat32 fraction1 = visitor.m_hitFraction;
            hkBool32 intersect0 = hkcdIntersectRayAabb(rayInTreeSpace, nodeVolume0, &fraction0);
            hkBool32 intersect1 = hkcdIntersectRayAabb(rayInTreeSpace, nodeVolume1, &fraction1);

            if (intersect0 & intersect1)
            {
                if (fraction0 < fraction1)
                {
                    iIdx = iIdx0;
                    stack.pushBack(iIdx1);
                }
                else
                {
                    iIdx = iIdx1;
                    stack.pushBack(iIdx0);
                }
                continue;
            }
            else if (intersect0)
            {
                iIdx = iIdx0;
                continue;
            }
            else if (intersect1)
            {
                iIdx = iIdx1;
                continue;
            }
        }
        else
        {
            const LeafData* leaf = &tree->m_leafDatas[node->m_leafData.m_leafArrayIdx];
            visitor.visit(*leaf);
        }

        if (stack.isEmpty())
        {
            break;
        }
        iIdx = stack.back();
        stack.popBack();
    }
}
}   // namespace ns_hknpHybridAabbTree_aabbCast
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141795a90  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridAabbTree.inl:79
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpHybridAabbTree_castRay {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x141795a90, hknpHybridBroadPhase.cpp.
// Query and body declarations follow the related casts at 0x141793b40 and 0x1415392d0.
// Only the virtual slots reached by this query are named below.
struct hknpCollisionDispatchType { enum Enum {}; };
struct hknpShapeType { enum Enum {}; };
struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST = 1,
        SHAPE_CAST = 2,
        CLOSEST_POINTS = 4
    };
};
struct hkcdRayQueryFlags { enum Enum {}; };

class hkRefCountedProperties;
class hknpBody;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
struct hknpRayCastQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
struct hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpMaterialIdBaseDiscriminant {};
class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum { IS_CONVEX_SHAPE = 1 };

    virtual ~hknpShape();
    virtual hknpShapeType::Enum getType() const; // slot 4 (+0x20)
    virtual void vfn_5();
    virtual void vfn_6();
    virtual void vfn_7();
    virtual void vfn_8();
    virtual void vfn_9();
    virtual void vfn_10();
    virtual void vfn_11();
    virtual void vfn_12();
    virtual void vfn_13();
    virtual void vfn_14();
    virtual void vfn_15();
    virtual void vfn_16();
    virtual void vfn_17();
    virtual void vfn_18();
    virtual void vfn_19();
    virtual void vfn_20();
    virtual void vfn_21();
    virtual void castRayImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpRayCastQuery& query,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector) const; // slot 22 (+0xb0)

    hkFlags<FlagsEnum, unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, unsigned char> m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    hkRefCountedProperties* m_properties;
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpMaterialId : public hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>
{
    hknpMaterialId() {}
    explicit hknpMaterialId(int value) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(value) {}
    hknpMaterialId(const hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(handle) {}
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;

    __forceinline hknpQueryFilterData()
    {
        m_materialId = hknpMaterialId::invalid();
        m_collisionFilterInfo = 0;
        m_userData = 0;
    }
};

struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};

struct hknpRayCastQuery : public hknpCollisionQuery
{
    hkcdRay m_ray;
    hkFlags<hkcdRayQueryFlags::Enum, unsigned int> m_flags;
};

struct hknpShapeKeyPath
{
    unsigned int m_key;
    int m_size;

    __forceinline void reset()
    {
        m_key = 0xffffffff;
        m_size = 0;
    }

    __forceinline hknpShapeKeyPath() { reset(); }
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    __forceinline hknpShapeQueryInfo()
    {
        m_body = 0;
        m_rootShape = 0;
        m_parentShape = 0;
        m_shapeToWorld = 0;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = 0;
        m_shapeScaleMode = 0;
        m_shapeConvexRadius = 0.0f;
        // Q14: Four literal ones use the packed unit constant for the unscaled query.
        m_shapeScale.set(1.0f, 1.0f, 1.0f, 1.0f);
        m_shapeScaleOffset.setZero();
    }
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    enum Type {};

    virtual ~hknpShapeTagCodec();
    virtual void overrideInitialFilterData(
        hknpCollisionQueryType::Enum queryType,
        const hknpBody* body,
        const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const;
    virtual void decode(
        unsigned short shapeTag,
        hknpCollisionQueryType::Enum queryType,
        const hknpBody* body,
        const hknpShape* rootShape,
        const hknpShape* parentShape,
        unsigned int shapeKey,
        const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const;

    hkEnum<Type, unsigned char> m_type;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    virtual ~hknpCollisionFilter();
    virtual void vfn_4();
    virtual void vfn_5();
    virtual void vfn_6();
    virtual bool isCollisionEnabled(
        hknpCollisionQueryType::Enum queryType,
        const hknpQueryFilterData& filterData,
        const hknpBody& body) const; // slot 7 (+0x38)
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual void vfn_2();
    virtual void vfn_3();
    virtual bool hasHit() const; // slot 4 (+0x20)

    __forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: PC_PDB_2019 1.10.155
struct __declspec(align(16)) hknpInplaceTriangleShape
{
    unsigned char m_buffer[240];
};

class hknpBody
{
public:
    hkTransformf m_transform;   // 0x0
    unsigned int m_flags;   // 0x40
    unsigned int m_collisionFilterInfo;   // 0x44
    const hknpShape* m_shape;   // 0x48
    hkAabb16 m_aabb;   // 0x50
    unsigned int m_id;   // 0x60
    unsigned int m_nextAttachedBodyId;   // 0x64
    unsigned int m_motionId;   // 0x68
    unsigned int m_broadPhaseId;   // 0x6c
    hknpMaterialId m_materialId;   // 0x70
    unsigned char m_qualityId;   // 0x72
    unsigned char m_timAngle;   // 0x73
    unsigned short m_maxTimDistance;   // 0x74
    unsigned short m_maxContactDistance;   // 0x76
    unsigned int m_indexIntoActiveList;   // 0x78
    unsigned short m_radiusOfComCenteredBoundingSphere;   // 0x7c
    unsigned char m_spuFlags;   // 0x7e
    unsigned char m_shapeSizeDiv16;   // 0x7f
    unsigned long long m_motionToBodyRotation;   // 0x80
    unsigned long long m_userData;   // 0x88
};

namespace {
// src: PC_PDB_2019 1.10.155
struct __declspec(align(16)) RayCastVisitor
{
    hkVector4f m_rayStartPoint;   // 0x0
    hkVector4f m_rayDirection;   // 0x10
    hkSimdFloat32 m_hitFraction;   // 0x20
    unsigned int m_stopAtFirstHit;   // 0x30
    hknpInplaceTriangleShape m_targetTriangle;   // 0x40
    hknpCollisionQueryContext m_queryContext;   // 0x130
    hknpRayCastQuery m_targetQuery;   // 0x160
    const hkcdRay* m_rayInTreeSpace;   // 0x1c0
    const hknpBody* m_bodies;   // 0x1c8
    hknpCollisionQueryCollector* m_collector;   // 0x1d0
};
}

// src: PC_PDB_2019 1.10.155
template <typename KeyType, typename ValueType, typename AabbType>
class hknpHybridAabbTree
{
public:
    enum { INVALID_IDX = 0x7fffffff };

    struct Node
    {
        struct NodeDataType
        {
            unsigned int m_childIdx[2];
        };
        struct NodeLeafType
        {
            unsigned int m_leafArrayIdx;
            unsigned int m_leafFlg;
        };

        __declspec(align(16)) AabbType m_volume;
        union
        {
            NodeDataType m_nodeData;
            NodeLeafType m_leafData;
        };
        int m_totalNumberOfLeafs;

        bool isLeaf() const { return m_nodeData.m_childIdx[1] == INVALID_IDX; }
        unsigned int getChildIdx(int i) const { return m_nodeData.m_childIdx[i]; }
    };

    struct LeafData
    {
        int m_numAabbs;
        unsigned int m_age;
        __declspec(align(16)) AabbType m_aabbs[31];
    };

    struct NodeManager
    {
        hkArray<Node, hkContainerHeapAllocator> m_nodes;
        hkArray<unsigned int, hkContainerHeapAllocator> m_freeList;
    };

    NodeManager m_nodeManager;
    unsigned int m_rootNodeIdx;
    int m_numLeaves;
    int m_numObjects;
    hkArray<LeafData, hkContainerHeapAllocator> m_leafDatas;
    hkArray<unsigned int, hkContainerHeapAllocator> m_freeLeafDataIdx;
    int m_numObjPerLeaf;

    template <typename Visitor>
    static void castRay(const hknpHybridAabbTree* tree, KeyType rootNodeIdx,
        const hkcdRay& rayInTreeSpace, Visitor& visitor);
};

// Inline helpers for the broad-phase visitor shared with 0x141793b40.
class hknpHybridBroadPhaseUtils
{
public:
    typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> Tree;

    // Each vector holds one axis for four adjacent boxes.
    struct Coordinates4 { hkVector4f x, y, z; };

    static __forceinline hkBool32 visit(const Tree::LeafData* leaf, RayCastVisitor& visitor);
    static __forceinline void castShape(const hknpShape* shape, hknpCollisionQueryContext* context,
        const hknpRayCastQuery& query, const hknpQueryFilterData& filterData,
        const hknpShapeQueryInfo& targetInfo, hknpCollisionQueryCollector* hitCollector);
    static __forceinline hkBool32 visitBody(RayCastVisitor& visitor, const hkAabb16* laneBox,
        hknpShapeQueryInfo& targetInfo, hknpQueryFilterData& filterData);
    static __forceinline void fillInfo(hknpShapeQueryInfo& targetInfo, const hknpBody* body, const hknpShape* shape);

    // Q14: Load one contiguous group before transposing its packed limits.
    static __forceinline void loadFourAabbs(const hkAabb16* box,
        hkIntVector& aabb0, hkIntVector& aabb1, hkIntVector& aabb2, hkIntVector& aabb3)
    {
        aabb0.load<4>(reinterpret_cast<const hkUint32*>(&box[0]));
        aabb1.load<4>(reinterpret_cast<const hkUint32*>(&box[1]));
        aabb2.load<4>(reinterpret_cast<const hkUint32*>(&box[2]));
        aabb3.load<4>(reinterpret_cast<const hkUint32*>(&box[3]));
    }
};

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: Havok 2014.1.0 SDK Common/Base/Monitor/hkMonitorStream.h:59-167
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;

        __forceinline void setTime()
        {
            m_time0 = static_cast<hkUint32>(__rdtsc());
        }
    };

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;

    static __forceinline hkMonitorStream* getInstancePtr()
    {
        return hkMonitorStream__m_instance.getData();
    }

    __forceinline char* getEnd() const { return m_end.val(); }
    __forceinline char* getCapacityMinus16() const { return m_capacityMinus16.val(); }
    __forceinline hkBool memoryAvailable() const { return getEnd() < getCapacityMinus16(); }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }
};

static __forceinline void monitorEvent(hkMonitorStream* stream, const char* name)
{
    if (stream->memoryAvailable())
    {
        hkMonitorStream::TimerCommand* __restrict event =
            reinterpret_cast<hkMonitorStream::TimerCommand*>(stream->getEnd());
        event->m_commandAndMonitor = name;
        event->setTime();
        stream->setEnd(reinterpret_cast<char*>(event + 1));
    }
}

// src: Havok 2014.1.0 SDK Geometry/Internal/Types/hkcdRay.inl:10-36
static __forceinline void hkcdRay_setDirection(hkVector4fParameter direction,
    hkSimdFloat32Parameter fraction, hkcdRay* __restrict ray)
{
    hkVector4f directionV;
    directionV.setXYZ_W(direction, fraction);
    directionV.zeroIfTrue(directionV.equalZero());

    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(directionV);
    invDirection.setInt24W(int(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray->m_direction = directionV;
    ray->m_invDirection = invDirection;
}

static __forceinline void setOriginDirection(hkcdRay& ray,
    hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
{
    hkcdRay_setDirection(direction, fraction, &ray);
    ray.m_origin = origin;
}

// The fourth lane of each packed endpoint contains part of the body key.
static __forceinline void convertIntToFloatAabbIntSpace(const hkAabb16& volume, hkAabb& bounds)
{
    hkIntVector packed, lo, hi;
    packed.load<4>(reinterpret_cast<const hkUint32*>(&volume));
    lo.setConvertHeadU16ToU32(packed);
    hi.setConvertTailU16ToU32(packed);
    lo.convertS32ToF32(bounds.m_min);
    hi.convertS32ToF32(bounds.m_max);
}

__forceinline void hknpHybridBroadPhaseUtils::castShape(const hknpShape* shape, hknpCollisionQueryContext* context,
    const hknpRayCastQuery& query, const hknpQueryFilterData& filterData,
    const hknpShapeQueryInfo& targetInfo, hknpCollisionQueryCollector* hitCollector)
{
    hkMonitorStream* stream = hkMonitorStream::getInstancePtr();
    monitorEvent(stream, "TtCastRay");
    hitCollector->m_earlyOutThreshold.setMin(hitCollector->m_earlyOutThreshold,
        query.m_ray.m_direction.getComponent<3>());

    shape->castRayImpl(context, query, filterData, targetInfo, hitCollector);

    monitorEvent(stream, "Et");
}

__forceinline hkBool32 hknpHybridBroadPhaseUtils::visitBody(RayCastVisitor& visitor, const hkAabb16* laneBox,
    hknpShapeQueryInfo& targetInfo, hknpQueryFilterData& filterData)
{
    // The low and high halves of the body index are in the two W lanes.
    const hknpBody* body = &visitor.m_bodies[
        hkUlong(laneBox->m_key) | (unsigned(laneBox->m_key1) << 16)];

    if (body->m_broadPhaseId + 1u != 0 &&
        (visitor.m_targetQuery.m_filter == 0 ||
            visitor.m_targetQuery.m_filter->isCollisionEnabled(
                hknpCollisionQueryType::RAY_CAST,
                visitor.m_targetQuery.m_filterData, *body)))
    {
        hkVector4f origin;
        origin._setTransformedInversePos(body->m_transform, visitor.m_rayStartPoint);
        hkVector4f direction;
        direction._setRotatedInverseDir(body->m_transform.getRotation(), visitor.m_rayDirection);
        setOriginDirection(visitor.m_targetQuery.m_ray, origin, direction, visitor.m_hitFraction);

        const hknpShape* shape = body->m_shape;
        fillInfo(targetInfo, body, shape);
        filterData.m_materialId = body->m_materialId;
        filterData.m_collisionFilterInfo = body->m_collisionFilterInfo;
        filterData.m_userData = body->m_userData;
        visitor.m_queryContext.m_shapeTagCodec->overrideInitialFilterData(
            hknpCollisionQueryType::RAY_CAST, body, shape, &filterData);

        castShape(shape, &visitor.m_queryContext, visitor.m_targetQuery,
            filterData, targetInfo, visitor.m_collector);

        visitor.m_hitFraction = visitor.m_collector->m_earlyOutThreshold;
        if (visitor.m_stopAtFirstHit != 0 && visitor.m_collector->hasHit())
            return true;
    }

    return false;
}

__forceinline void hknpHybridBroadPhaseUtils::fillInfo(hknpShapeQueryInfo& targetInfo, const hknpBody* body, const hknpShape* shape)
{
    targetInfo.m_body = body;
    targetInfo.m_rootShape = shape;
    targetInfo.m_shapeToWorld = &body->m_transform;
    targetInfo.m_shapeConvexRadius = shape->m_convexRadius;
}

__forceinline hkBool32 hknpHybridBroadPhaseUtils::visit(const Tree::LeafData* leaf, RayCastVisitor& visitor)
{
    hknpShapeQueryInfo targetInfo;
    hknpQueryFilterData filterData;

    const int numAabbs = leaf->m_numAabbs;
    // Start with the final group. Then scan from zero, masking the overlap
    // on the last iteration so that each active box is visited exactly once.
    const int last = numAabbs - 4;
    int group = last > 0 ? last : 0;
    for (int scanned = 0; scanned < numAabbs; scanned += 4)
    {
        hkIntVector aabb0, aabb1, aabb2, aabb3;
        loadFourAabbs(&leaf->m_aabbs[group], aabb0, aabb1, aabb2, aabb3);

        // Transpose packed 16-bit lower and upper corners into XYZ vectors.
        hkIntVector min01;
        min01.setMergeHead16(aabb0, aabb1);
        hkIntVector min23;
        min23.setMergeHead16(aabb2, aabb3);
        hkIntVector minXY;
        minXY.setMergeHead32(min01, min23);
        hkIntVector minZK;
        minZK.setMergeTail32(min01, min23);
        hkIntVector iminX;
        iminX.setConvertHeadU16ToU32(minXY);
        Coordinates4 min;
        iminX.convertS32ToF32(min.x);
        hkIntVector iminY;
        iminY.setConvertTailU16ToU32(minXY);
        iminY.convertS32ToF32(min.y);
        hkIntVector iminZ;
        iminZ.setConvertHeadU16ToU32(minZK);
        iminZ.convertS32ToF32(min.z);

        hkIntVector max01;
        max01.setMergeTail16(aabb0, aabb1);
        hkIntVector max23;
        max23.setMergeTail16(aabb2, aabb3);
        hkIntVector maxXY;
        maxXY.setMergeHead32(max01, max23);
        hkIntVector maxZK;
        maxZK.setMergeTail32(max01, max23);
        hkIntVector imaxX;
        imaxX.setConvertHeadU16ToU32(maxXY);
        Coordinates4 max;
        imaxX.convertS32ToF32(max.x);
        hkIntVector imaxY;
        imaxY.setConvertTailU16ToU32(maxXY);
        imaxY.convertS32ToF32(max.y);
        hkIntVector imaxZ;
        imaxZ.setConvertHeadU16ToU32(maxZK);
        imaxZ.convertS32ToF32(max.z);

        const hkcdRay& treeRay = *visitor.m_rayInTreeSpace;
        Coordinates4 origin, tmin, tmax;
        origin.x.setBroadcast<0>(treeRay.m_origin);
        origin.y.setBroadcast<1>(treeRay.m_origin);
        origin.z.setBroadcast<2>(treeRay.m_origin);

        // Q14: Subtract in Y, X, Z pairs. Scale in XYZ order using the ray components.
        min.y.setSub(min.y, origin.y);
        max.y.setSub(max.y, origin.y);
        min.x.setSub(min.x, origin.x);
        max.x.setSub(max.x, origin.x);
        min.z.setSub(min.z, origin.z);
        max.z.setSub(max.z, origin.z);

        tmin.x.setMul(min.x, treeRay.m_invDirection.getComponent<0>());
        tmin.y.setMul(min.y, treeRay.m_invDirection.getComponent<1>());
        tmin.z.setMul(min.z, treeRay.m_invDirection.getComponent<2>());
        tmax.x.setMul(max.x, treeRay.m_invDirection.getComponent<0>());
        tmax.y.setMul(max.y, treeRay.m_invDirection.getComponent<1>());
        tmax.z.setMul(max.z, treeRay.m_invDirection.getComponent<2>());

        Coordinates4 lo;
        lo.x.setMin(tmin.x, tmax.x);
        lo.y.setMin(tmin.y, tmax.y);
        lo.z.setMin(tmin.z, tmax.z);
        Coordinates4 hi;
        hi.x.setMax(tmin.x, tmax.x);
        hi.y.setMax(tmin.y, tmax.y);
        hi.z.setMax(tmin.z, tmax.z);

        // Intersect all three slab intervals with [0, hitFraction].
        hkVector4f nearX, nearYZ, farX, farYZ, nearPlane, farPlane;
        nearX.setMax(lo.x, hkVector4f::getConstant<HK_QUADREAL_0>());
        nearYZ.setMax(lo.y, lo.z);
        hkVector4f limit;
        limit.setAll(visitor.m_hitFraction);
        farX.setMin(hi.x, limit);
        farYZ.setMin(hi.y, hi.z);
        nearPlane.setMax(nearX, nearYZ);
        farPlane.setMin(farX, farYZ);
        int mask = nearPlane.lessEqual(farPlane).getMask();

        if (mask != 0)
        {
            for (int lane = 0; lane < 4; mask >>= 1, ++lane)
            {
                if ((mask & 1) != 0 && lane < numAabbs - scanned)
                {
                    const hkAabb16* laneBox = &leaf->m_aabbs[group + lane];
                    if (visitBody(visitor, laneBox, targetInfo, filterData))
                        return true;
                }
            }
        }

        group = scanned;
    }
    return false;
}

// src: Havok 2014.1.0 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:14-75
// Q14: Pass the current limit by value and keep the entry fraction as the output.
// The two child tests share a limit until one of the leaves updates the visitor.
static __forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& rayInTreeSpace, const hkAabb& bounds,
    hkSimdFloat32 limit, hkSimdFloat32& nearest)
{
    hkAabb relative;
    relative.m_min.setSub(bounds.m_min, rayInTreeSpace.m_origin);
    relative.m_max.setSub(bounds.m_max, rayInTreeSpace.m_origin);
    hkVector4f ta;
    ta.setMul(relative.m_min, rayInTreeSpace.m_invDirection);
    hkVector4f tb;
    tb.setMul(relative.m_max, rayInTreeSpace.m_invDirection);
    hkVector4f low;
    low.setMin(ta, tb);
    hkVector4f high;
    high.setMax(ta, tb);
    nearest = low.horizontalMax<3>();
    hkSimdFloat32 farthest = high.horizontalMin<3>();
    nearest.setMax(nearest, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    farthest.setMin(farthest, limit);
    return nearest.isLessEqual(farthest);
}

// src: PC_PDB_2019 0x141795a90
// Visit the nearer child first. The explicit stack holds deferred nodes while
// the visitor tightens the ray interval or asks to stop after the first hit.
template <>
template <>
void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::castRay<RayCastVisitor>(
    const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree,
    unsigned int rootNodeIdx, const hkcdRay& rayInTreeSpace, RayCastVisitor& visitor)
{
    if (tree->m_rootNodeIdx != INVALID_IDX)
    {
        hkInplaceArray<unsigned int, 128> stack;
        unsigned int nodeIdx = rootNodeIdx;

        for (;;)
        {
            const Node* node = &tree->m_nodeManager.m_nodes[nodeIdx];
            if (!node->isLeaf())
            {
                const unsigned int child0 = node->getChildIdx(0);
                const unsigned int child1 = node->getChildIdx(1);
                const Node* node0 = &tree->m_nodeManager.m_nodes[child0];
                const Node* node1 = &tree->m_nodeManager.m_nodes[child1];

                hkAabb bounds0;
                convertIntToFloatAabbIntSpace(node0->m_volume, bounds0);
                hkAabb bounds1;
                convertIntToFloatAabbIntSpace(node1->m_volume, bounds1);
                hkSimdFloat32 near0;
                const hkBool32 hit0 = hkcdIntersectRayAabb(rayInTreeSpace, bounds0, visitor.m_hitFraction, near0);
                hkSimdFloat32 near1;
                const hkBool32 hit1 = hkcdIntersectRayAabb(rayInTreeSpace, bounds1, visitor.m_hitFraction, near1);

                if (hit0 & hit1)
                {
                    if (near0.isLess(near1))
                    {
                        nodeIdx = child0;
                        stack.pushBack(child1);
                    }
                    else
                    {
                        nodeIdx = child1;
                        stack.pushBack(child0);
                    }
                    continue;
                }
                if (hit0)
                {
                    nodeIdx = child0;
                    continue;
                }
                if (hit1)
                {
                    nodeIdx = child1;
                    continue;
                }
            }
            else
            {
                const LeafData* leaf = &tree->m_leafDatas[node->m_leafData.m_leafArrayIdx];
                if (hknpHybridBroadPhaseUtils::visit(leaf, visitor))
                    break;
            }

            if (stack.getSize() == 0)
                break;
            nodeIdx = stack.back();
            stack.popBack();
        }
    }
}
}   // namespace ns_hknpHybridAabbTree_castRay
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141796360  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridAabbTree.inl:313
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpHybridAabbTree_closestPoint_ClosestPointVisitor {
// src: PC_PDB_2019 0x141796360
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/Aabb16/hkAabb16.h (shared layout + getKey helper)
static inline void getKey(const hkAabb16& a, unsigned int& key) { key = (a.m_key1 << 16) | a.m_key; }

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/IntSpaceUtil/hkIntSpaceUtil.h (the one used member)
class hkIntSpaceUtil
{
public:
    inline hkAabb restoreAabb(const hkAabb16& aabbI) const
    {
        hkAabb aabbOut;
        hkIntVector iZero; iZero.setZero();
        hkIntVector intAabb; intAabb.load<4>((const unsigned int*)&aabbI);
        hkIntVector iMi; iMi.setCombineHead16To32(iZero, intAabb);
        hkIntVector iMa; iMa.setCombineTail16To32(iZero, intAabb);
        hkVector4f mi; iMi.convertS32ToF32(mi);
        hkVector4f ma; iMa.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        ma.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
        return aabbOut;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Distance/hkcdDistanceAabbAabb.inl
inline hkSimdFloat32 hkcdAabbAabbDistanceSquared(const hkAabb& a, const hkVector4f& center, const hkVector4f& halfExtents)
{
    hkAabb aabb;
    aabb.m_min.setSub(a.m_min, halfExtents);
    aabb.m_max.setAdd(a.m_max, halfExtents);

    hkVector4f projection;
    projection.setMin(aabb.m_max, center);
    projection.setMax(aabb.m_min, projection);

    return projection.distanceToSquared(center);
}

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.h (members and the used inline members)
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    static inline hkMonitorStream* getInstancePtr() { return hkMonitorStream__m_instance.getData(); }
    inline char* getEnd() { return m_end.val(); }
    inline char* getCapacityMinus16() { return m_capacityMinus16.val(); }
    inline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    inline void setEnd(char* ptr) { m_end = ptr; }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.inl (the scoped timer helper: its constructor and destructor)
class hkTimeFunctionHelper
{
public:
    inline hkTimeFunctionHelper(hkMonitorStream* ptr) : m_streamPtr(ptr) {}
    inline ~hkTimeFunctionHelper()
    {
        if (m_streamPtr->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(m_streamPtr->getEnd());
            h->m_commandAndMonitor = "Et";
            h->m_time0 = (unsigned int)__rdtsc();
            m_streamPtr->setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
    hkMonitorStream* m_streamPtr;
};

// src: PDB 1.10.155 (the discriminant of the body id handle)
struct hknpBodyIdBaseDiscriminant {};
// src: PDB 1.10.155 (the discriminant of the material id handle)
struct hknpMaterialIdBaseDiscriminant {};

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 2147483647,
        PRESET_WORLD = 0
    };

    hknpBodyId() {}
    hknpBodyId(Preset aePreset) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(aePreset) {}
};

struct hknpMaterialId : public hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 65535,
        PRESET_DEFAULT = 0
    };

    hknpMaterialId() {}
    hknpMaterialId(Preset aePreset) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(aePreset) {}
};

// src: PDB 1.10.155 (the query type enumeration with its enumerators)
struct hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0,
        RAY_CAST = 1,
        SHAPE_CAST = 2,
        POINT_QUERY = 3,
        GET_CLOSEST_POINTS = 4,
        QUERY_AABB = 5
    };
};

class hknpBody;
class hknpShape;
class hknpShapeKeyMask;

// src: PDB 1.10.155 (class layouts)
struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    void reset() { m_key = 0xffffffff; m_size = 0; }

    unsigned int m_key;
    int m_size;
};

// src: PDB 1.10.155 (the shape query info: its members at their offsets, the constructors and setFromInfo)
struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    hknpShapeQueryInfo()
    {
        m_body = (const hknpBody*)0;
        m_rootShape = (const hknpShape*)0;
        m_shapeKeyPath.reset();
        m_parentShape = (const hknpShape*)0;
        m_shapeScale.setAll(1.0f);
        m_shapeToWorld = (const hkTransformf*)0;
        m_shapeKeyMask = (const hknpShapeKeyMask*)0;
        m_shapeScaleOffset.setZero();
        m_shapeIsScaled = 0;
        m_shapeScaleMode = 0;
        m_shapeConvexRadius = 0.0f;
    }

    hknpShapeQueryInfo(const hknpShapeQueryInfo& other) { setFromInfo(other); }

    void setFromInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }
};

// src: PDB 1.10.155 (the query filter data: its members, the constructor and setFromBody)
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;

    hknpQueryFilterData() : m_materialId(hknpMaterialId::INVALID), m_collisionFilterInfo(0), m_userData(0) {}

    void setFromBody(const hknpBody& body);
};

// src: PDB 1.10.155 (the shape: the convex radius at its offset; the rest is a gap named by its offset)
class hknpShape
{
public:
    uint8_t unknown000[0x14];
    float m_convexRadius;
    uint8_t deleteThisReferencedObject[0x18];
};

// src: PDB 1.10.155 (the body: its members at their offsets)
class hknpBody
{
public:
    hkTransformf m_transform;
    uint8_t unknown040[4];
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    const hknpShape* m_shape;
    uint8_t unknown050[0x10];
    hknpBodyId m_id;
    uint8_t unknown064[0xc];
    hknpMaterialId m_materialId;
    uint8_t unknown072[0x16];
    hkPadSpu<unsigned __int64> m_userData;
};

// src: PDB 1.10.155 (setFromBody)
inline void hknpQueryFilterData::setFromBody(const hknpBody& body)
{
    m_materialId = body.m_materialId;
    m_collisionFilterInfo = body.m_collisionFilterInfo;
    m_userData = body.m_userData;
}

// src: PDB 1.10.155 (the collision filter: the two isCollisionEnabled overloads)
class hknpCollisionFilter
{
public:
    virtual ~hknpCollisionFilter();
    virtual void unknown008();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void filterBodyPairs();
    virtual void unknown028();
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpQueryFilterData& queryFilterData, const hknpBody& body) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId queryBodyId, hknpBodyId targetBodyId) const;
};

// src: PDB 1.10.155 (the shape tag codec: overrideInitialFilterData)
class hknpShapeTagCodec
{
public:
    virtual ~hknpShapeTagCodec();
    virtual void unknown008();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* targetShape, hknpQueryFilterData* targetShapeFilterData) const;
};

// src: PDB 1.10.155 (the collector: the early-out threshold at its offset)
class hknpCollisionQueryCollector
{
public:
    uint8_t unknown000[0x10];
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: PDB 1.10.155 (the query context: its members)
struct hknpCollisionQueryContext
{
    const class hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    struct hknpTriangleShape* m_queryTriangle;
    struct hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

// src: PDB 1.10.155 (the query: the filter, the filter data and the level of detail)
struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
    uint8_t unknown019[7];
};

// src: PDB 1.10.155 (the closest-points query: its members)
struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

// src: PDB 1.10.155 (the dispatcher base: getClosestPoints)
class hknpCollisionQueryDispatcherBase
{
public:
    void getClosestPoints(hknpCollisionQueryContext* context, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape, const hknpQueryFilterData& filterData, const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget, bool unknownBool, hknpCollisionQueryCollector* collector) const;
};

// src: Havok 2014.1.0 SDK, Physics/Physics/Collide/Query/hknpShapeQueryInterface.inl (setEOT)
inline void hknpShapeQueryInterface_setEOT(const hkSimdFloat32& maxFractionOrDistance, hkSimdFloat32* collectorEOT)
{
    collectorEOT->setMin(*collectorEOT, maxFractionOrDistance);
}

// src: Havok 2014.1.0 SDK, Physics/Physics/Collide/Query/hknpShapeQueryInterface.h (getClosestPoints, the timed closest-points helper)
class hknpShapeQueryInterface
{
public:
    static __forceinline void getClosestPoints(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo, const hknpShape& targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) // inlined at its call site, as in the game
    {
        hkMonitorStream* _timerStreamPtr246 = hkMonitorStream::getInstancePtr();
        if (_timerStreamPtr246->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(_timerStreamPtr246->getEnd());
            h->m_commandAndMonitor = "TtGetClosestPoints";
            h->m_time0 = (unsigned int)__rdtsc();
            _timerStreamPtr246->setEnd(reinterpret_cast<char*>(h + 1));
        }
        hkTimeFunctionHelper timerHelper(_timerStreamPtr246);

        hknpShapeQueryInfo queryShapeInfoWithConvexRadius(queryShapeInfo);
        queryShapeInfoWithConvexRadius.m_shapeConvexRadius = query.m_shape->m_convexRadius;

        hknpShapeQueryInfo targetShapeInfoWithConvexRadius(targetShapeInfo);
        targetShapeInfoWithConvexRadius.m_shapeConvexRadius = targetShape.m_convexRadius;

        hkTransformf queryToTarget;
        queryToTarget._setMulInverseMul(*targetShapeInfo.m_shapeToWorld, *queryShapeInfo.m_shapeToWorld);

        hkSimdFloat32 maxDist = hkSimdFloat32::fromFloat(query.m_maxDistance);
        hknpShapeQueryInterface_setEOT(maxDist, &collector->m_earlyOutThreshold);

        queryContext->m_dispatcher->getClosestPoints(queryContext, query, queryShapeInfoWithConvexRadius, &targetShape, targetShapeFilterData, targetShapeInfoWithConvexRadius, queryToTarget, false, collector);
    }
};

// src: PDB 1.10.155 (the triangle shape: its size; the rest is a gap named by its offset)
struct hknpTriangleShape
{
    uint8_t unknown000[0xf0];
};

// src: PDB 1.10.155 (the hybrid tree: its node, leaf data, node manager and members at their offsets)
template <typename AabbTreeNodeIndex, typename AabbTreeLeafIndex, typename AabbTreeBox>
class hknpHybridAabbTree
{
public:
    struct Node
    {
        struct NodeDataType
        {
            unsigned int m_childIdx[2];
        };

        struct NodeLeafType
        {
            unsigned int m_leafArrayIdx;
            unsigned int m_leafFlg;
        };

        bool isLeaf() const { return m_leafData.m_leafFlg == 0x7fffffff; }

        AabbTreeBox m_volume;
        union
        {
            NodeDataType m_nodeData;
            NodeLeafType m_leafData;
        };
        int m_totalNumberOfLeafs;
        uint8_t unknown01c[4];
    };

    struct LeafData
    {
        int m_numAabbs;
        unsigned int m_age;
        uint8_t unknown008[8];
        AabbTreeBox m_aabbs[31];
    };

    class NodeManager
    {
    public:
        const Node* getNode(unsigned int idx) const { return &m_nodes[idx]; }
        Node* getNode(unsigned int idx) { return &m_nodes[idx]; }

        hkArray<Node, hkContainerHeapAllocator> m_nodes;
        hkArray<unsigned int, hkContainerHeapAllocator> m_freeList;
    };

    const Node* getNode(unsigned int idx) const { return m_nodeManager.getNode(idx); }

    template <typename Visitor>
    static void closestPoint(const hknpHybridAabbTree* tree, AabbTreeNodeIndex rootNodeIdx, const hkVector4f& posInWorldSpace, const hkVector4f& halfExtentInWorldSpace, const hkIntSpaceUtil& intSpaceUtil, Visitor& visitor);

    NodeManager m_nodeManager;
    unsigned int m_rootNodeIdx;
    int m_numLeaves;
    int m_numObjects;
    uint8_t unknown02c[4];
    hkArray<LeafData, hkContainerHeapAllocator> m_leafDatas;
    hkArray<unsigned int, hkContainerHeapAllocator> m_freeLeafDataIdx;
    int m_numObjPerLeaf;
};

namespace
{
    // src: PDB 1.10.155 (the visitor: its members and visit)
    struct ClosestPointVisitor
    {
        hkVector4f m_queryStartPoint;
        hkVector4f m_posInWorldSpace;
        hkVector4f m_halfExtentInWorldSpace;
        hkSimdFloat32 m_maxDistSquared;
        hknpTriangleShape m_queryTriangle;
        hknpTriangleShape m_targetTriangle;
        hknpCollisionQueryContext m_queryContext;
        const hknpClosestPointsQuery& m_query;
        const hknpBody* m_bodies;
        hknpCollisionQueryCollector* m_collector;
        hknpShapeQueryInfo m_queryShapeInfo;
        const hkIntSpaceUtil& m_intSpaceUtil;

        hkSimdFloat32 maxDistSquared() const { return m_maxDistSquared; }

        __forceinline void visit(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData& leafData) // __forceinline: the game inlines this call (measured: a call without it)
        {
            hknpShapeQueryInfo targetShapeInfo;
            hknpQueryFilterData targetShapeFilterData;

            const int numAabbs = leafData.m_numAabbs;
            for (int aabbIndex = 0; aabbIndex < numAabbs; ++aabbIndex)
            {
                const hkAabb16& aabb16 = leafData.m_aabbs[aabbIndex];

                hkAabb aabb = m_intSpaceUtil.restoreAabb(aabb16);
                if (hkcdAabbAabbDistanceSquared(aabb, m_posInWorldSpace, m_halfExtentInWorldSpace).isGreater(m_maxDistSquared))
                {
                    continue;
                }

                unsigned int targetBodyId;
                getKey(aabb16, targetBodyId);
                const hknpBody* body = &m_bodies[targetBodyId];
                const hknpBody* queryBody = m_query.m_body;

                if (queryBody && (body->m_id == queryBody->m_id))
                {
                    continue;
                }

                if (m_query.m_filter)
                {
                    if (queryBody && !m_query.m_filter->isCollisionEnabled(hknpCollisionQueryType::GET_CLOSEST_POINTS, queryBody->m_id, body->m_id))
                    {
                        continue;
                    }
                    if (!m_query.m_filter->isCollisionEnabled(hknpCollisionQueryType::GET_CLOSEST_POINTS, m_query.m_filterData, *body))
                    {
                        continue;
                    }
                }

                const hknpShape* targetShape = body->m_shape;
                targetShapeFilterData.setFromBody(*body);
                m_queryContext.m_shapeTagCodec->overrideInitialFilterData(hknpCollisionQueryType::GET_CLOSEST_POINTS, body, targetShape, &targetShapeFilterData);

                targetShapeInfo.m_rootShape = targetShape;
                targetShapeInfo.m_body = body;
                targetShapeInfo.m_shapeToWorld = &body->m_transform;
                targetShapeInfo.m_shapeConvexRadius = targetShape->m_convexRadius;

                hknpShapeQueryInterface::getClosestPoints(&m_queryContext, m_query, m_queryShapeInfo, *targetShape, targetShapeFilterData, targetShapeInfo, m_collector);

                m_maxDistSquared = m_collector->m_earlyOutThreshold * m_collector->m_earlyOutThreshold;
            }
        }
    };
}

// src: PC_PDB_2019 0x141796360
template <>
template <>
void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::closestPoint<ClosestPointVisitor>(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree, unsigned int rootNodeIdx, const hkVector4f& posInWorldSpace, const hkVector4f& halfExtentInWorldSpace, const hkIntSpaceUtil& intSpaceUtil, ClosestPointVisitor& visitor)
{
    if (tree->m_rootNodeIdx == 0x7fffffff)
    {
        return;
    }

    hkInplaceArray<unsigned int, 128, hkContainerHeapAllocator> stack;
    unsigned int iIdx = rootNodeIdx;
    while (true)
    {
        const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node* node = tree->getNode(iIdx);
        if (!node->isLeaf())
        {
            unsigned int iIdx0 = node->m_nodeData.m_childIdx[0];
            unsigned int iIdx1 = node->m_nodeData.m_childIdx[1];
            const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node* node0 = tree->getNode(iIdx0);
            const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node* node1 = tree->getNode(iIdx1);

            hkAabb aabb0 = intSpaceUtil.restoreAabb(node0->m_volume);
            hkAabb aabb1 = intSpaceUtil.restoreAabb(node1->m_volume);

            const hkSimdFloat32 maxDist = visitor.maxDistSquared();
            hkSimdFloat32 squaredDist0 = hkcdAabbAabbDistanceSquared(aabb0, posInWorldSpace, halfExtentInWorldSpace);
            unsigned int intersect0 = squaredDist0.isLessEqual(maxDist);

            hkSimdFloat32 squaredDist1 = hkcdAabbAabbDistanceSquared(aabb1, posInWorldSpace, halfExtentInWorldSpace);
            unsigned int intersect1 = squaredDist1.isLessEqual(maxDist);

            if ((intersect0 & intersect1) != 0)
            {
                if (squaredDist0 < squaredDist1)
                {
                    iIdx = iIdx0;
                    stack.pushBack(iIdx1);
                }
                else
                {
                    iIdx = iIdx1;
                    stack.pushBack(iIdx0);
                }
                continue;
            }
            if (intersect0)
            {
                iIdx = iIdx0;
                continue;
            }
            if (intersect1)
            {
                iIdx = iIdx1;
                continue;
            }
        }
        else
        {
            const unsigned int leafIdx = node->m_leafData.m_leafArrayIdx;
            visitor.visit(tree->m_leafDatas[leafIdx]);
        }

        if (stack.isEmpty())
        {
            break;
        }
        iIdx = stack.back();
        stack.popBack();
    }
}
}   // namespace ns_hknpHybridAabbTree_closestPoint_ClosestPointVisitor
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141796aa0  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridAabbTree.inl:313
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpHybridAabbTree_closestPoint_PointQueryVisitor {
// src: PC_PDB_2019 0x141796aa0
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/Aabb16/hkAabb16.h (shared layout + getKey helper)
static inline void getKey(const hkAabb16& a, unsigned int& key) { key = (a.m_key1 << 16) | a.m_key; }

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/IntSpaceUtil/hkIntSpaceUtil.h (the one used member)
class hkIntSpaceUtil
{
public:
    inline hkAabb restoreAabb(const hkAabb16& aabbI) const
    {
        hkAabb aabbOut;
        hkIntVector iZero; iZero.setZero();
        hkIntVector intAabb; intAabb.load<4>((const unsigned int*)&aabbI);
        hkIntVector iMi; iMi.setCombineHead16To32(iZero, intAabb);
        hkIntVector iMa; iMa.setCombineTail16To32(iZero, intAabb);
        hkVector4f mi; iMi.convertS32ToF32(mi);
        hkVector4f ma; iMa.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        ma.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
        return aabbOut;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Distance/hkcdDistanceAabbAabb.inl
inline hkSimdFloat32 hkcdAabbAabbDistanceSquared(const hkAabb& a, const hkVector4f& center, const hkVector4f& halfExtents)
{
    hkAabb aabb;
    aabb.m_min.setSub(a.m_min, halfExtents);
    aabb.m_max.setAdd(a.m_max, halfExtents);

    hkVector4f projection;
    projection.setMin(aabb.m_max, center);
    projection.setMax(aabb.m_min, projection);

    return projection.distanceToSquared(center);
}

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.h (members and the used inline members)
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    static inline hkMonitorStream* getInstancePtr() { return hkMonitorStream__m_instance.getData(); }
    inline char* getEnd() { return m_end.val(); }
    inline char* getCapacityMinus16() { return m_capacityMinus16.val(); }
    inline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    inline void setEnd(char* ptr) { m_end = ptr; }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.inl (the scoped timer helper: its constructor and destructor)
class hkTimeFunctionHelper
{
public:
    inline hkTimeFunctionHelper(hkMonitorStream* ptr) : m_streamPtr(ptr) {}
    inline ~hkTimeFunctionHelper()
    {
        if (m_streamPtr->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(m_streamPtr->getEnd());
            h->m_commandAndMonitor = "Et";
            h->m_time0 = (unsigned int)__rdtsc();
            m_streamPtr->setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
    hkMonitorStream* m_streamPtr;
};

// src: PDB 1.10.155 (the discriminant of the body id handle)
struct hknpBodyIdBaseDiscriminant {};
// src: PDB 1.10.155 (the discriminant of the material id handle)
struct hknpMaterialIdBaseDiscriminant {};

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 2147483647,
        PRESET_WORLD = 0
    };

    hknpBodyId() {}
    hknpBodyId(Preset aePreset) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(aePreset) {}
};

struct hknpMaterialId : public hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 65535,
        PRESET_DEFAULT = 0
    };

    hknpMaterialId() {}
    hknpMaterialId(Preset aePreset) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(aePreset) {}
};

// src: PDB 1.10.155 (the query type enumeration with its enumerators)
struct hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0,
        RAY_CAST = 1,
        SHAPE_CAST = 2,
        POINT_QUERY = 3,
        GET_CLOSEST_POINTS = 4,
        QUERY_AABB = 5
    };
};

class hknpBody;
class hknpShape;
class hknpShapeKeyMask;

// src: PDB 1.10.155 (class layouts)
struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    void reset() { m_key = 0xffffffff; m_size = 0; }

    unsigned int m_key;
    int m_size;
};

// src: PDB 1.10.155 (the shape query info: its members at their offsets, the constructors and setFromInfo)
struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    hknpShapeQueryInfo()
    {
        m_body = (const hknpBody*)0;
        m_rootShape = (const hknpShape*)0;
        m_shapeKeyPath.reset();
        m_parentShape = (const hknpShape*)0;
        m_shapeScale.setAll(1.0f);
        m_shapeToWorld = (const hkTransformf*)0;
        m_shapeKeyMask = (const hknpShapeKeyMask*)0;
        m_shapeScaleOffset.setZero();
        m_shapeIsScaled = 0;
        m_shapeScaleMode = 0;
        m_shapeConvexRadius = 0.0f;
    }

    hknpShapeQueryInfo(const hknpShapeQueryInfo& other) { setFromInfo(other); }

    void setFromInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }
};

// src: PDB 1.10.155 (the query filter data: its members, the constructor and setFromBody)
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;

    hknpQueryFilterData() : m_materialId(hknpMaterialId::INVALID), m_collisionFilterInfo(0), m_userData(0) {}

    void setFromBody(const hknpBody& body);
};

// src: PDB 1.10.155 (the shape: queryPointImpl at its vtable slot and the convex radius at its offset)
class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void unknown008(); virtual void getClassType(); virtual void deleteThisReferencedObject(); virtual void getType();
    virtual void calcSize(); virtual void calcAabb(); virtual void getMutationSignals(); virtual void getNumberOfSupportVertices();
    virtual void getSupportVertices(); virtual void getSupportingVertex(); virtual void convertVertexIdsToVertices(); virtual void getNumberOfFaces();
    virtual void getFaceInfo(); virtual void getFaceVertices(); virtual void getSupportingFace(); virtual void calcMinAngleBetweenFaces();
    virtual void getSignedDistances(); virtual void getSignedDistanceContacts(); virtual void createShapeKeyMask(); virtual void getShapeKeys();
    virtual void getLeafShapes(); virtual void castRayImpl();
    virtual void queryPointImpl(struct hknpCollisionQueryContext* queryContext, const struct hknpPointQuery& query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, class hknpCollisionQueryCollector* collector) const;

    uint8_t unknownData008[0xc];
    float m_convexRadius;
    uint8_t unknownData018[0x18];
};

// src: PDB 1.10.155 (the body: its members at their offsets)
class hknpBody
{
public:
    hkTransformf m_transform;
    uint8_t getNumberOfSupportVertices[4];
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    const hknpShape* m_shape;
    uint8_t getSupportingVertex[0x10];
    hknpBodyId m_id;
    uint8_t unknown064[0xc];
    hknpMaterialId m_materialId;
    uint8_t unknown072[0x16];
    hkPadSpu<unsigned __int64> m_userData;
};

// src: PDB 1.10.155 (setFromBody)
inline void hknpQueryFilterData::setFromBody(const hknpBody& body)
{
    m_materialId = body.m_materialId;
    m_collisionFilterInfo = body.m_collisionFilterInfo;
    m_userData = body.m_userData;
}

// src: PDB 1.10.155 (the collision filter: the two isCollisionEnabled overloads)
class hknpCollisionFilter
{
public:
    virtual ~hknpCollisionFilter();
    virtual void unknown008();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void filterBodyPairs();
    virtual void unknown028();
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpQueryFilterData& queryFilterData, const hknpBody& body) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId queryBodyId, hknpBodyId targetBodyId) const;
};

// src: PDB 1.10.155 (the shape tag codec: overrideInitialFilterData)
class hknpShapeTagCodec
{
public:
    virtual ~hknpShapeTagCodec();
    virtual void unknown008();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* targetShape, hknpQueryFilterData* targetShapeFilterData) const;
};

// src: PDB 1.10.155 (the collector: the early-out threshold at its offset)
class hknpCollisionQueryCollector
{
public:
    uint8_t unknown000[0x10];
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: PDB 1.10.155 (the query context: its members)
struct hknpCollisionQueryContext
{
    const class hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    struct hknpTriangleShape* m_queryTriangle;
    struct hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

// src: PDB 1.10.155 (the query: the filter, the filter data and the level of detail)
struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
    uint8_t unknown019[7];
};

// src: PDB 1.10.155 (the point query: its members)
struct hknpPointQuery : hknpCollisionQuery
{
    hkVector4f m_position;
    hkPadSpu<float> m_maxDistance;
};

// src: Havok 2014.1.0 SDK, Physics/Physics/Collide/Query/hknpShapeQueryInterface.inl (setEOT)
inline void hknpShapeQueryInterface_setEOT(const hkSimdFloat32& maxFractionOrDistance, hkSimdFloat32* collectorEOT)
{
    collectorEOT->setMin(*collectorEOT, maxFractionOrDistance);
}

// src: Havok 2014.1.0 SDK, Physics/Physics/Collide/Query/hknpShapeQueryInterface.h (queryPoint, the timed point query helper)
class hknpShapeQueryInterface
{
public:
    static __forceinline void queryPoint(hknpCollisionQueryContext* queryContext, const hknpPointQuery& query, const hknpShape& targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) // inlined at its call site, as in the game
    {
        hkMonitorStream* _timerStreamPtr = hkMonitorStream::getInstancePtr();
        if (_timerStreamPtr->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(_timerStreamPtr->getEnd());
            h->m_commandAndMonitor = "TtQueryPoint";
            h->m_time0 = (unsigned int)__rdtsc();
            _timerStreamPtr->setEnd(reinterpret_cast<char*>(h + 1));
        }
        hkTimeFunctionHelper timerHelper(_timerStreamPtr);

        hknpShapeQueryInfo targetShapeInfoWithConvexRadius(targetShapeInfo);
        targetShapeInfoWithConvexRadius.m_shapeConvexRadius = targetShape.m_convexRadius;

        hkSimdFloat32 maxDist = hkSimdFloat32::fromFloat(query.m_maxDistance);
        hknpShapeQueryInterface_setEOT(maxDist, &collector->m_earlyOutThreshold);

        targetShape.queryPointImpl(queryContext, query, targetShapeFilterData, targetShapeInfoWithConvexRadius, collector);
    }
};

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Distance/hkcdDistancePointAabb.inl
inline hkSimdFloat32 hkcdPointAaabbDistanceSquared(const hkVector4f& point, const hkAabb& aabb)
{
    hkVector4f clampedPoint;
    clampedPoint.setMin(aabb.m_max, point);
    clampedPoint.setMax(aabb.m_min, clampedPoint);
    return clampedPoint.distanceToSquared(point);
}

// src: PDB 1.10.155 (the hybrid tree: its node, leaf data, node manager and members at their offsets)
template <typename AabbTreeNodeIndex, typename AabbTreeLeafIndex, typename AabbTreeBox>
class hknpHybridAabbTree
{
public:
    struct Node
    {
        struct NodeDataType
        {
            unsigned int m_childIdx[2];
        };

        struct NodeLeafType
        {
            unsigned int m_leafArrayIdx;
            unsigned int m_leafFlg;
        };

        bool isLeaf() const { return m_leafData.m_leafFlg == 0x7fffffff; }

        AabbTreeBox m_volume;
        union
        {
            NodeDataType m_nodeData;
            NodeLeafType m_leafData;
        };
        int m_totalNumberOfLeafs;
        uint8_t unknown01c[4];
    };

    struct LeafData
    {
        int m_numAabbs;
        unsigned int m_age;
        uint8_t unknown008[8];
        AabbTreeBox m_aabbs[31];
    };

    class NodeManager
    {
    public:
        const Node* getNode(unsigned int idx) const { return &m_nodes[idx]; }
        Node* getNode(unsigned int idx) { return &m_nodes[idx]; }

        hkArray<Node, hkContainerHeapAllocator> m_nodes;
        hkArray<unsigned int, hkContainerHeapAllocator> m_freeList;
    };

    const Node* getNode(unsigned int idx) const { return m_nodeManager.getNode(idx); }

    template <typename Visitor>
    static void closestPoint(const hknpHybridAabbTree* tree, AabbTreeNodeIndex rootNodeIdx, const hkVector4f& posInWorldSpace, const hkVector4f& halfExtentInWorldSpace, const hkIntSpaceUtil& intSpaceUtil, Visitor& visitor);

    NodeManager m_nodeManager;
    unsigned int m_rootNodeIdx;
    int m_numLeaves;
    int m_numObjects;
    uint8_t unknown02c[4];
    hkArray<LeafData, hkContainerHeapAllocator> m_leafDatas;
    hkArray<unsigned int, hkContainerHeapAllocator> m_freeLeafDataIdx;
    int m_numObjPerLeaf;
};

namespace
{
    // src: PDB 1.10.155 (the visitor: its members and visit)
    struct PointQueryVisitor
    {
        hkSimdFloat32 m_maxDistSquared;
        uint8_t getClassType[0x1e0];
        hknpCollisionQueryContext m_queryContext;
        const hknpPointQuery& m_query;
        const hknpBody* m_bodies;
        hknpCollisionQueryCollector* m_collector;
        const hkIntSpaceUtil& m_intSpaceUtil;

        hkSimdFloat32 maxDistSquared() const { return m_maxDistSquared; }

        __forceinline void visit(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData& leafData) // __forceinline: the game inlines this call
        {
            hknpShapeQueryInfo targetShapeInfo;
            hknpQueryFilterData targetShapeFilterData;

            const int numAabbs = leafData.m_numAabbs;
            for (int aabbIndex = 0; aabbIndex < numAabbs; ++aabbIndex)
            {
                const hkAabb16& aabb16 = leafData.m_aabbs[aabbIndex];

                hkAabb aabb = m_intSpaceUtil.restoreAabb(aabb16);
                if (hkcdPointAaabbDistanceSquared(m_query.m_position, aabb).isGreater(m_maxDistSquared))
                {
                    continue;
                }

                unsigned int targetBodyId;
                getKey(aabb16, targetBodyId);
                const hknpBody* body = &m_bodies[targetBodyId];

                if (m_query.m_filter && !m_query.m_filter->isCollisionEnabled(hknpCollisionQueryType::POINT_QUERY, m_query.m_filterData, *body))
                {
                    continue;
                }

                const hknpShape* targetShape = body->m_shape;
                targetShapeFilterData.setFromBody(*body);
                m_queryContext.m_shapeTagCodec->overrideInitialFilterData(hknpCollisionQueryType::POINT_QUERY, body, targetShape, &targetShapeFilterData);

                targetShapeInfo.m_rootShape = targetShape;
                targetShapeInfo.m_body = body;
                targetShapeInfo.m_shapeToWorld = &body->m_transform;

                hknpShapeQueryInterface::queryPoint(&m_queryContext, m_query, *targetShape, targetShapeFilterData, targetShapeInfo, m_collector);

                m_maxDistSquared = m_collector->m_earlyOutThreshold * m_collector->m_earlyOutThreshold;
            }
        }
    };
}

// src: PC_PDB_2019 0x141796aa0
template <>
template <>
void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::closestPoint<PointQueryVisitor>(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree, unsigned int rootNodeIdx, const hkVector4f& posInWorldSpace, const hkVector4f& halfExtentInWorldSpace, const hkIntSpaceUtil& intSpaceUtil, PointQueryVisitor& visitor)
{
    if (tree->m_rootNodeIdx == 0x7fffffff)
    {
        return;
    }

    hkInplaceArray<unsigned int, 128, hkContainerHeapAllocator> stack;
    unsigned int iIdx = rootNodeIdx;
    while (true)
    {
        const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node* node = tree->getNode(iIdx);
        if (!node->isLeaf())
        {
            unsigned int iIdx0 = node->m_nodeData.m_childIdx[0];
            unsigned int iIdx1 = node->m_nodeData.m_childIdx[1];
            const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node* node0 = tree->getNode(iIdx0);
            const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node* node1 = tree->getNode(iIdx1);

            hkAabb aabb0 = intSpaceUtil.restoreAabb(node0->m_volume);
            hkAabb aabb1 = intSpaceUtil.restoreAabb(node1->m_volume);

            const hkSimdFloat32 maxDist = visitor.maxDistSquared();
            hkSimdFloat32 squaredDist0 = hkcdAabbAabbDistanceSquared(aabb0, posInWorldSpace, halfExtentInWorldSpace);
            unsigned int intersect0 = squaredDist0.isLessEqual(maxDist);

            hkSimdFloat32 squaredDist1 = hkcdAabbAabbDistanceSquared(aabb1, posInWorldSpace, halfExtentInWorldSpace);
            unsigned int intersect1 = squaredDist1.isLessEqual(maxDist);

            if ((intersect0 & intersect1) != 0)
            {
                if (squaredDist0 < squaredDist1)
                {
                    iIdx = iIdx0;
                    stack.pushBack(iIdx1);
                }
                else
                {
                    iIdx = iIdx1;
                    stack.pushBack(iIdx0);
                }
                continue;
            }
            if (intersect0)
            {
                iIdx = iIdx0;
                continue;
            }
            if (intersect1)
            {
                iIdx = iIdx1;
                continue;
            }
        }
        else
        {
            const unsigned int leafIdx = node->m_leafData.m_leafArrayIdx;
            visitor.visit(tree->m_leafDatas[leafIdx]);
        }

        if (stack.isEmpty())
        {
            break;
        }
        iIdx = stack.back();
        stack.popBack();
    }
}
}   // namespace ns_hknpHybridAabbTree_closestPoint_PointQueryVisitor
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417983e0  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hkRadixSort_SortData32_ctor {
// Havok array with an initial buffer taken from the thread's stack allocator: construction takes room for
// the requested capacity from the stack allocator (none for a capacity of zero).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Last-in first-out allocator for short-lived per-thread buffers.
class hkLifoAllocator
{
public:
    void* fastBlockAlloc(int numBytes)
    {
        void* oldCur = m_cur;
        void* nextCur = static_cast<char*>(oldCur) + numBytes;
        if (numBytes <= m_slabSize && nextCur <= m_end)
        {
            m_cur = nextCur;
            return oldCur;
        }
        return allocateFromNewSlab(numBytes);
    }

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }

    void* vtable;
    void* m_jobQueue;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);
    void* allocateFromNewSlab(int numBytes);
};

// The thread-local memory router index.
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;
};

// Takes room for n elements from the thread's stack allocator.
template <class T>
inline T* hkAllocateStack(int n)
{
    hkLifoAllocator& stack = hkMemoryRouter::getInstance().stack();
    return static_cast<T*>(stack.fastBlockAlloc((sizeof(T) * n + 127) & ~127));
}

// Returns a buffer of n elements to the thread's stack allocator.
template <class T>
inline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (sizeof(T) * n + 127) & ~127);
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    hkLocalArray(int capacity);
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

class hkRadixSort
{
public:
    struct SortData32
    {
    public:
        int unk00;
        int unk04;
    };
};

// src: PC_PDB_2019 0x1417983e0
template <>
hkLocalArray<hkRadixSort::SortData32>::hkLocalArray(int capacity) : m_initialCapacity(capacity)
{
    m_data = capacity ? hkAllocateStack<hkRadixSort::SortData32>(capacity) : 0;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
    m_localMemory = m_data;
}
}   // namespace ns_hkLocalArray_hkRadixSort_SortData32_ctor

// @f4 0x141798cf0
namespace ns_TraverseHelper_unsigned_int_unsigned_int_hkAabb16_dtor {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void bufFree(void* p, int numBytes);  // 20
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;  // container temp allocator

struct hkContainerTempAllocator
{
	static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};

template <class T, class Allocator> class hkArray
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
	void clear() { m_size = 0; }
	void releaseMemory()
	{
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
			Allocator::get().bufFree(m_data, getCapacity() * sizeof(T));
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}
	~hkArray()
	{
		clear();
		releaseMemory();
	}

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

struct hkAabb16 { uint8_t raw[0x10]; };

template <class A, class B, class C>
struct TraverseHelper
{
	struct Entry { uint8_t raw[0x14]; };
	~TraverseHelper();
	hkArray<Entry, hkContainerTempAllocator> m_stack;           // 00
	uint8_t unk10[0x280];
	hkArray<unsigned __int64, hkContainerTempAllocator> m_pairs; // 290
};

// src: PC_PDB_2019 0x141798cf0
template <>
TraverseHelper<unsigned int, unsigned int, hkAabb16>::~TraverseHelper()
{
}
}   // namespace ns_TraverseHelper_unsigned_int_unsigned_int_hkAabb16_dtor

// @f4 0x1417995e0  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_unsigned_char_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

template <class T>
class hkLocalArray;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkLifoAllocator
{
    template <class T>
    friend class hkLocalArray;

public:
    void* unk00;
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);
};

class hkContainerHeapAllocator
{
};

template <class T, class Allocator>
class hkArray
{
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
            allocator->bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x1417995e0
template <>
hkLocalArray<unsigned char>::~hkLocalArray()
{
    // Local storage still in use: nothing on the heap to release.
    if (m_localMemory == m_data)
        m_size = 0;

    // Hand the stack block back to this thread's LIFO allocator.
    unsigned char* memory = m_localMemory;
    int numBytes = (m_initialCapacity * static_cast<int>(sizeof(unsigned char)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int alignedBytes = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && memory + alignedBytes == lifo->m_cur && lifo->m_firstNonLifoEnd != memory)
        lifo->m_cur = memory;
    else
        lifo->slowBlockFree(memory, alignedBytes);
}
}   // namespace ns_hkLocalArray_unsigned_char_dtor

// @f4 0x141799690  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hkRadixSort_SortData32_dtor {
// Havok array with an initial buffer taken from the thread's stack allocator: on destruction the local
// buffer goes back to the stack allocator, then the heap buffer (if the array grew) is freed.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Last-in first-out allocator for short-lived per-thread buffers.
class hkLifoAllocator
{
public:
    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }

    void* vtable;
    void* m_jobQueue;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);
};

// The thread-local memory router index.
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;
};

// Returns a buffer of n elements to the thread's stack allocator.
template <class T>
inline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (sizeof(T) * n + 127) & ~127);
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

class hkRadixSort
{
public:
    struct SortData32
    {
    public:
        int unk00;
        int unk04;
    };
};

// src: PC_PDB_2019 0x141799690
template <>
hkLocalArray<hkRadixSort::SortData32>::~hkLocalArray()
{
    if (m_localMemory == m_data)
        m_size = 0;
    hkDeallocateStack(m_localMemory, m_initialCapacity);
}
}   // namespace ns_hkLocalArray_hkRadixSort_SortData32_dtor

// @f4 0x141799ca0
namespace ns_UpdateHelper_dtor {
// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// src: Havok (hkContainerTempAllocator::s_alloc)
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
// src: Havok (hkContainerHeapAllocator::s_alloc)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (hkContainerTempAllocator)
struct hkContainerTempAllocator
{
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (hkArray<T, Allocator>)
template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray() { releaseMemory(); }

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }

    void releaseMemory()
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, getCapacity() * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkInplaceArray<T, N, Allocator>)
template <class T, unsigned int N, class Allocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    T m_storage[N];
};

// src: Havok (hkInplaceArrayAligned16<T, N, Allocator>)
template <class T, unsigned int N, class Allocator>
class hkInplaceArrayAligned16 : public hkArray<T, Allocator>
{
public:
    __declspec(align(16)) char m_storage[N * sizeof(T)];
};

// src: Havok (hkAabb16)
struct hkAabb16
{
    unsigned short m_min[3];   // 00
    unsigned short m_key;      // 06
    unsigned short m_max[3];   // 08
    unsigned short m_key1;     // 0e
};

// src: PC_PDB_2019 (UpdateHelper, hknpHybridBroadPhase.cpp)
class UpdateHelper
{
public:
    ~UpdateHelper();

    hkInplaceArray<int, 128, hkContainerTempAllocator> m_idxMap;                        // 000
    hkInplaceArray<char, 1024, hkContainerTempAllocator> m_leafOpened;                  // 210
    hkInplaceArrayAligned16<hkAabb16, 64, hkContainerHeapAllocator> m_leafSpace;        // 620
};

// src: PC_PDB_2019 0x141799ca0
UpdateHelper::~UpdateHelper()
{
}
}   // namespace ns_UpdateHelper_dtor

// @f4 0x14179aa80  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase.cpp:84
namespace ns_hknpHybridBroadPhaseInternals_assignBodiesToTrees {
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
struct hkMonitorStream {
    struct TimerCommand {
        const char* command;
        unsigned time;
    };
    char* m_start;
    TimerCommand* m_end;
    char* m_capacity;
    TimerCommand* m_capacityMinus16;
    static hkMonitorStream& getInstance() {
        return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }
    void timer(const char* name) {
        TimerCommand* entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->command = name;
            entry->time = static_cast<unsigned>(__rdtsc());
            m_end = entry + 1;
        }
    }
};
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {
    hknpBodyId();
};
class hknpShape;
class hknpBody {
public:
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id, m_nextAttachedBodyId;
    unsigned m_motionId, m_broadPhaseId;
    unsigned short m_materialId;
    unsigned char m_qualityId, m_timAngle;
    unsigned short m_maxTimDistance, m_maxContactDistance;
    unsigned m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags, m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUint64 m_userData;
};
class hknpBroadPhaseConfig : public hkReferencedObject {
public:
    struct Layer;
    virtual int getNumLayers() const = 0;
    virtual const Layer& getLayer(hkUint8) const = 0;
    virtual void getLayerIndices(const hknpBodyId*, int, hknpBody*, hkUint8*) const = 0;
};
template<class Index, class Data, class Bounds> class hknpHybridAabbTree;
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> BroadPhaseTree;
class hknpHybridBroadPhaseUtils {
public:
    static void removeBodyBatch(BroadPhaseTree*, const hknpBodyId*, int, hknpBody*);
    static void addBodyBatch(BroadPhaseTree*, hkUint8, const hknpBodyId*, int, hknpBody*);
};
class hknpHybridBroadPhase {
public:
    virtual ~hknpHybridBroadPhase();
    hkRefPtr<const hknpBroadPhaseConfig> m_broadPhaseConfig;
    BroadPhaseTree* m_trees[8];
    hkBool m_isTreeVolatile[8];
    hkBool m_isTreeDirty[8];
    int m_numLayers;
};
class hknpHybridBroadPhaseInternals : public hknpHybridBroadPhase {
public:
    void assignBodiesToTrees(hknpBodyId* ids, hkUint8* layerIndices, int numIds, hknpBody* bodies);
};

// src: PC_PDB_2019 0x14179aa80
void hknpHybridBroadPhaseInternals::assignBodiesToTrees(hknpBodyId* ids, hkUint8* layerIndices,
                                                         int numIds, hknpBody* bodies) {
    hkMonitorStream::getInstance().timer("TtGetLayerIndices");
    m_broadPhaseConfig->getLayerIndices(ids, numIds, bodies, layerIndices);
    hkMonitorStream::getInstance().timer(str_Et);
    hkInplaceArray<hknpBodyId,64> bodiesToRemove[8];
    hkInplaceArray<hknpBodyId,64> bodiesToAdd[8];
    for (int i = 0; i < numIds; ++i) {
        unsigned prevTree = bodies[ids[i].m_value].m_broadPhaseId >> 29;
        int newTree = layerIndices[i];
        if (prevTree == newTree && m_isTreeVolatile[newTree])
            continue;
        bodiesToRemove[prevTree].pushBackUnchecked(ids[i]);
        bodiesToAdd[newTree].pushBackUnchecked(ids[i]);
        if (bodiesToRemove[prevTree].getSize() == 64 || bodiesToAdd[newTree].getSize() == 64) {
            for (hkUint8 j = 0; j < m_numLayers; ++j) {
                if (bodiesToRemove[j].getSize() > 0) {
                    hknpHybridBroadPhaseUtils::removeBodyBatch(m_trees[j], bodiesToRemove[j].begin(), bodiesToRemove[j].getSize(), bodies);
                    m_isTreeDirty[j] = true;
                    bodiesToRemove[j].clear();
                }
            }
            for (hkUint8 j = 0; j < m_numLayers; ++j) {
                if (bodiesToAdd[j].getSize() > 0) {
                    hknpHybridBroadPhaseUtils::addBodyBatch(m_trees[j], j, bodiesToAdd[j].begin(), bodiesToAdd[j].getSize(), bodies);
                    m_isTreeDirty[j] = true;
                    bodiesToAdd[j].clear();
                }
            }
        }
    }
    for (hkUint8 j = 0; j < m_numLayers; ++j) {
        if (bodiesToRemove[j].getSize() > 0) {
            hknpHybridBroadPhaseUtils::removeBodyBatch(m_trees[j], bodiesToRemove[j].begin(), bodiesToRemove[j].getSize(), bodies);
            m_isTreeDirty[j] = true;
        }
    }
    for (hkUint8 j = 0; j < m_numLayers; ++j) {
        if (bodiesToAdd[j].getSize() > 0) {
            hknpHybridBroadPhaseUtils::addBodyBatch(m_trees[j], j, bodiesToAdd[j].begin(), bodiesToAdd[j].getSize(), bodies);
            m_isTreeDirty[j] = true;
        }
    }
}
}   // namespace ns_hknpHybridBroadPhaseInternals_assignBodiesToTrees

// @f4 0x14179b0b0  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseUtils.cxx:2349
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpHybridBroadPhaseUtils_castShape {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
struct hkMonitorStream {
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    // Each timestamp advances the stream by one complete timer command.
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->m_commandAndMonitor = name;
            unsigned ticks = static_cast<unsigned>(__rdtsc());
            entry->m_time0 = ticks;
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};

template <class Index, class Data, class Bounds> class hknpHybridAabbTree {
  public:
    struct Node {
        Bounds m_volume;
        int m_children[2];
        int m_totalNumberOfLeafs, m_parent;
    };
    struct LeafData {
        int m_numAabbs;
        unsigned m_age;
        __declspec(align(16)) Bounds m_aabbs[31];
    };
    struct NodeManager {
        hkArray<Node> m_nodes;
        hkArray<Index> m_freeNodes;
    } m_nodeManager;
    Index m_rootNodeIdx;
    int m_numLeaves, m_numObjects;
    hkArray<LeafData> m_leafDatas;
    template <class Visitor>
    static void aabbCast(const hknpHybridAabbTree *, unsigned, const hkcdRay &, const hkVector4f &,
                         Visitor &);
};
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> BroadPhaseTree;
typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdDiscriminant> hknpMaterialId;
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
class hknpShape;
class hknpBody {
  public:
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const hknpShape *m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id, m_nextAttachedBodyId;
    unsigned m_motionId, m_broadPhaseId;
    hknpMaterialId m_materialId;
    char motionProperties[22];
    hkUlong m_userData;
};
struct hknpQueryFilterData {
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
    void setFromBody(const hknpBody &body) {
        m_materialId = body.m_materialId;
        m_collisionFilterInfo = body.m_collisionFilterInfo;
        m_userData = body.m_userData;
    }
    hknpQueryFilterData()
        : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQueryType {
    enum Enum { CAST_SHAPE = 2 };
};
class hknpWorld;
struct hknpBodyIdPair;
class hknpCollisionFilter : public hkReferencedObject {
  public:
    struct FilterInput;
    virtual int filterBodyPairs(const hknpWorld &, hknpBodyIdPair *, int) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, unsigned char) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData &,
                                    const hknpBody &) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hknpBodyId, hknpBodyId) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput &,
                                    const FilterInput &) const;
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter *> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};
extern const __m128 xmm_7f7fffee7f7fffee7f7fffee7f7fffee;
struct hknpShapeCastQuery : hknpCollisionQuery {
    hkPadSpu<const hknpShape *> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy, m_startTolerance, m_hitTolerance;
    hkPadSpu<const hknpBody *> m_body;
    static __forceinline void setOriginDirection(hkcdRay &m_ray, const hkVector4f &start,
                                                 const hkVector4f &direction, const hkSimdFloat32 &fraction) {
        hkVector4f dir;
        dir.setXYZ_W(direction, fraction);
        dir.zeroIfTrue(dir.equalZero());
        hkVector4f inv;
        const hkVector4Comparison zero = dir.equalZero();
        hkVector4f reciprocal, limit;
        reciprocal.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(dir);
        limit.m_quad = xmm_7f7fffee7f7fffee7f7fffee7f7fffee;
        limit.setFlipSign(limit, dir);
        inv.setSelect(zero, limit, reciprocal);
        inv.setInt24W(int(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
        m_ray.m_direction = dir;
        m_ray.m_invDirection = inv;
        m_ray.m_origin = start;
    }
};
class hknpShapeTagCodec : public hkReferencedObject {
  public:
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum, const hknpBody *, const hknpShape *,
                                           hknpQueryFilterData *) const;
};
class hknpCollisionQueryDispatcherBase;
class hknpWorld {
  public:
    char m_worldState[0x200];
    const hknpCollisionQueryDispatcherBase *m_collisionQueryDispatcher;
    char m_simulationState[0x638 - 0x208];
    const hknpShapeTagCodec *m_shapeTagCodec;
};
class hknpInplaceTriangleShape {
    __declspec(align(16)) unsigned char m_buffer[240];

  public:
    hknpInplaceTriangleShape(float radius);
    hkReferencedObject *getTriangle() { return reinterpret_cast<hkReferencedObject *>(m_buffer); }
};
struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase *m_dispatcher;
    const hknpShapeTagCodec *m_shapeTagCodec;
    hkReferencedObject *m_queryTriangle, *m_targetTriangle;
    unsigned m_externallyAllocatedTriangles;
    hknpCollisionQueryContext(hkReferencedObject *query, hkReferencedObject *target)
        : m_queryTriangle(query), m_targetTriangle(target), m_externallyAllocatedTriangles(1) {}
};
struct hknpShapeKeyPath {
    unsigned m_key;
    int m_size;
    hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};
struct hknpShapeQueryInfo {
    // The query copies each pointer at native width and loads the radius separately.
    hkPadSpu<const hknpBody *> m_body;
    hkPadSpu<const hknpShape *> m_rootShape, m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf *> m_shapeToWorld;
    hkPadSpu<const void *> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned> m_shapeIsScaled, m_shapeScaleMode;
    hkVector4f m_shapeScale, m_shapeScaleOffset;
    hknpShapeQueryInfo(const hknpShapeQueryInfo& o) {
        m_body = o.m_body;
        m_rootShape = o.m_rootShape;
        m_parentShape = o.m_parentShape;
        m_shapeKeyPath = o.m_shapeKeyPath;
        m_shapeToWorld = o.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = o.m_shapeIsScaled;
        m_shapeScaleMode = o.m_shapeScaleMode;
        m_shapeConvexRadius = o.m_shapeConvexRadius;
        m_shapeScale = o.m_shapeScale;
        m_shapeScaleOffset = o.m_shapeScaleOffset;
    }
    hknpShapeQueryInfo() {
        m_body = 0;
        m_rootShape = 0;
        m_parentShape = 0;
        m_shapeToWorld = 0;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = 0;
        m_shapeScaleMode = 0;
        m_shapeConvexRadius = 0.0f;
        m_shapeScale.setAll(1.0f);
        m_shapeScaleOffset.setZero();
    }
};
class hknpCollisionQueryCollector : public hkBaseObject {
  public:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
class hknpShape : public hkReferencedObject {
  public:
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
};
extern void hknpCollisionQueryDispatcherBase_castShape(const hknpCollisionQueryDispatcherBase *, hknpCollisionQueryContext *,
                          const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *,
                          const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool,
                          hknpCollisionQueryCollector *, hknpCollisionQueryCollector *);
class hknpShapeQueryInterface {
  public:
    static __forceinline void
    castShape(hknpCollisionQueryContext *queryContext, const hknpShapeCastQuery &query,
              const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
              const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
              hknpCollisionQueryCollector *collector, hknpCollisionQueryCollector *startCollector) {
        hkMonitorStream &monitor = hkMonitorStream::getInstance();
        monitor.timer("TtCastShape");
        hkTransformf queryShapeToWorldFullTransform;
        queryShapeToWorldFullTransform = *queryShapeInfo.m_shapeToWorld;
        queryShapeToWorldFullTransform.getTranslation()._setTransformedPos(*targetShapeInfo.m_shapeToWorld,
                                                                           query.m_ray.m_origin);
        hknpShapeQueryInfo queryShapeInfoWithFullTransform(queryShapeInfo);
        queryShapeInfoWithFullTransform.m_shapeToWorld = &queryShapeToWorldFullTransform;
        collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold,
                                              query.m_ray.m_direction.getComponent<3>());
        hkTransformf queryToTarget;
        queryToTarget._setMulInverseMul(*targetShapeInfo.m_shapeToWorld, *queryShapeInfo.m_shapeToWorld);
        hknpCollisionQueryDispatcherBase_castShape(queryContext->m_dispatcher, queryContext, query, queryShapeInfoWithFullTransform,
                      &targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, false, collector,
                      startCollector);
        monitor.timer(str_Et);
    }
};

static __forceinline void convertIntToFloatAabbIntSpace(const hkAabb16 &box, hkAabb &bounds) {
    hkIntVector packed, lo, hi;
    packed.load<4>(reinterpret_cast<const unsigned *>(&box));
    lo.setConvertLowerU16ToU32(packed);
    hi.setConvertUpperU16ToU32(packed);
    lo.convertS32ToF32(bounds.m_min);
    hi.convertS32ToF32(bounds.m_max);
}

static __forceinline hkBool32 hkcdRayDirectionAabbIntersect(const hkVector4f &inv, const hkAabb &offsets,
                                        const hkSimdFloat32 &limit, hkSimdFloat32 &fraction) {
    hkVector4f low, high, nearT, farT;
    low.setMul(offsets.m_min, inv);
    high.setMul(offsets.m_max, inv);
    nearT.setMin(low, high);
    farT.setMax(low, high);
    hkSimdFloat32 start = nearT.horizontalMax<3>();
    hkSimdFloat32 end = farT.horizontalMin<3>();
    start.setMax(start, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    end.setMin(end, limit);
    fraction = start;
    return start.isLessEqual(end);
}

static __forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay &ray, const hkAabb &bounds,
                                                   const hkSimdFloat32 &limit, hkSimdFloat32 &fraction) {
    hkAabb offsets;
    offsets.m_min.setSub(bounds.m_min, ray.m_origin);
    offsets.m_max.setSub(bounds.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, offsets, limit, fraction);
}

namespace {
struct ShapeCastVisitor {
    hkVector4f m_start, m_direction, m_halfExtents;
    hkSimdFloat32 m_hitFraction;
    hknpInplaceTriangleShape m_queryTriangle, m_targetTriangle;
    hknpCollisionQueryContext m_queryContext;
    hknpShapeCastQuery m_query;
    const hkcdRay &m_rayInTreeSpace;
    const hknpBody *m_bodies;
    hknpCollisionQueryCollector *m_collector, *m_startCollector;
    hknpShapeQueryInfo m_queryShapeInfo;

  public:
    __forceinline ShapeCastVisitor(const hkcdRay &ray, const hkVector4f &halfExtent,
                                   const hknpShapeCastQuery &query, const hkTransformf &queryToWorld,
                                   const hknpBody *bodies, const hknpWorld &world,
                                   hknpCollisionQueryCollector *collector, hknpCollisionQueryCollector *startCollector)
        : m_halfExtents(halfExtent), m_queryTriangle(0.0f), m_targetTriangle(0.0f),
          m_queryContext(m_queryTriangle.getTriangle(), m_targetTriangle.getTriangle()),
          m_query(query), m_rayInTreeSpace(ray), m_bodies(bodies),
          m_collector(collector), m_startCollector(startCollector) {
        m_queryContext.m_dispatcher = world.m_collisionQueryDispatcher;
        m_queryContext.m_shapeTagCodec = world.m_shapeTagCodec;
        m_queryShapeInfo.m_body = query.m_body;
        m_queryShapeInfo.m_rootShape = query.m_shape;
        m_queryShapeInfo.m_shapeToWorld = &queryToWorld;
        m_start = query.m_ray.m_origin;
        m_direction = query.m_ray.m_direction;
    }
    ~ShapeCastVisitor();
    void visit(const BroadPhaseTree::LeafData &leafData);
};

__forceinline void ShapeCastVisitor::visit(const BroadPhaseTree::LeafData &leafData) {
    hknpShapeQueryInfo targetInfo;
    hknpQueryFilterData targetFilter;
    const int count = leafData.m_numAabbs;
    for (int i = 0; i < count; ++i) {
        const hkAabb16 &box = leafData.m_aabbs[i];
        hkAabb bounds;
        convertIntToFloatAabbIntSpace(box, bounds);
        bounds.m_min.sub(m_halfExtents);
        bounds.m_max.add(m_halfExtents);
        hkSimdFloat32 fraction;
        if (!hkcdIntersectRayAabb(m_rayInTreeSpace, bounds, m_collector->m_earlyOutThreshold, fraction))
            continue;
        const hknpBody &body = m_bodies[(unsigned(box.m_key1) << 16) | box.m_key];
        const hknpBody *queryBody = m_query.m_body;
        if (queryBody && body.m_id == queryBody->m_id)
            continue;
        if (m_query.m_filter) {
            if (queryBody && !m_query.m_filter->isCollisionEnabled(hknpCollisionQueryType::CAST_SHAPE,
                                                                        queryBody->m_id, body.m_id))
                continue;
            if (!m_query.m_filter->isCollisionEnabled(hknpCollisionQueryType::CAST_SHAPE,
                                                      m_query.m_filterData, body))
                continue;
        }
        hkVector4f origin, direction;
        origin._setTransformedInversePos(body.m_transform, m_start);
        direction._setRotatedInverseDir(body.m_transform.getRotation(), m_direction);
        hknpShapeCastQuery::setOriginDirection(m_query.m_ray, origin, direction, m_hitFraction);
        const hknpShape *shape = body.m_shape;
        targetFilter.setFromBody(body);
        m_queryContext.m_shapeTagCodec->overrideInitialFilterData(hknpCollisionQueryType::CAST_SHAPE, &body,
                                                                  shape, &targetFilter);
        targetInfo.m_body = &body;
        targetInfo.m_rootShape = shape;
        targetInfo.m_shapeToWorld = &body.m_transform;
        targetInfo.m_shapeConvexRadius = shape->m_convexRadius;
        hknpShapeQueryInterface::castShape(&m_queryContext, m_query, m_queryShapeInfo, *shape, targetFilter,
                                           targetInfo, m_collector, m_startCollector);
        m_hitFraction = m_collector->m_earlyOutThreshold;
    }
}
} // namespace

template <>
template <>
__forceinline void BroadPhaseTree::aabbCast<ShapeCastVisitor>(const BroadPhaseTree *tree, unsigned rootNodeIdx,
                                                const hkcdRay &rayInTreeSpace,
                                                const hkVector4f &halfExtentInTreeSpace,
                                                ShapeCastVisitor &visitor) {
    if (tree->m_rootNodeIdx == 0x7fffffff)
        return;
    hkInplaceArray<int, 128> stack;
    int iIdx = rootNodeIdx;
    for (;;) {
        const Node &node = tree->m_nodeManager.m_nodes[iIdx];
        const int iIdx1 = node.m_children[1];
        if (iIdx1 != 0x7fffffff) {
            const int iIdx0 = node.m_children[0];
            const Node &left = tree->m_nodeManager.m_nodes[iIdx0];
            const Node &right = tree->m_nodeManager.m_nodes[iIdx1];
            hkAabb nodeVolume0, nodeVolume1;
            convertIntToFloatAabbIntSpace(left.m_volume, nodeVolume0);
            convertIntToFloatAabbIntSpace(right.m_volume, nodeVolume1);
            nodeVolume0.m_min.sub(halfExtentInTreeSpace);
            nodeVolume0.m_max.add(halfExtentInTreeSpace);
            nodeVolume1.m_min.sub(halfExtentInTreeSpace);
            nodeVolume1.m_max.add(halfExtentInTreeSpace);
            hkSimdFloat32 entry0, entry1;
            hkBool32 intersect0 = hkcdIntersectRayAabb(rayInTreeSpace, nodeVolume0, visitor.m_hitFraction, entry0);
            hkBool32 intersect1 = hkcdIntersectRayAabb(rayInTreeSpace, nodeVolume1, visitor.m_hitFraction, entry1);
            if (intersect0 & intersect1) {
                if (entry0 < entry1) {
                    iIdx = iIdx0;
                    stack.pushBack(iIdx1);
                } else {
                    iIdx = iIdx1;
                    stack.pushBack(iIdx0);
                }
                continue;
            }
            if (intersect0) {
                iIdx = iIdx0;
                continue;
            }
            if (intersect1) {
                iIdx = iIdx1;
                continue;
            }
        } else {
            const LeafData &leaf = tree->m_leafDatas[node.m_children[0]];
            visitor.visit(leaf);
        }
        if (stack.isEmpty())
            break;
        iIdx = stack.back();
        stack.popBack();
    }
}


class hknpHybridBroadPhaseUtils {
  public:
    static void castShape(const BroadPhaseTree *, unsigned, const hkcdRay &, const hkVector4f &,
                          const hknpShapeCastQuery &, const hkTransformf &, const hknpBody *,
                          const hknpWorld &, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *);
};

// src: PC_PDB_2019 0x14179b0b0
void hknpHybridBroadPhaseUtils::castShape(const BroadPhaseTree *tree, unsigned rootIdx,
                                         const hkcdRay &rayInTreeSpace, const hkVector4f &halfExtentInTreeSpace,
                                         const hknpShapeCastQuery &query, const hkTransformf &queryToWorld,
                                         const hknpBody *bodies, const hknpWorld &world,
                                         hknpCollisionQueryCollector *collector, hknpCollisionQueryCollector *startCollector) {
    ShapeCastVisitor visitor(rayInTreeSpace, halfExtentInTreeSpace, query, queryToWorld,
                             bodies, world, collector, startCollector);
    visitor.m_hitFraction.setMin(query.m_ray.m_direction.getComponent<3>(), collector->m_earlyOutThreshold);
    BroadPhaseTree::aabbCast(tree, rootIdx, rayInTreeSpace, halfExtentInTreeSpace, visitor);
}
}   // namespace ns_hknpHybridBroadPhaseUtils_castShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14179c6f0  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase.cpp:162
namespace ns_hknpHybridBroadPhaseInternals_fullRebuild {
class hknpBody;
struct hknpBodyId {
    unsigned serialAndIndex;
};
struct HybridNode {
    unsigned short bounds[8];
    int leaf;
    unsigned links[3];
};
struct PackedBodyBounds {
    unsigned short min[4], max[4];
};
struct HybridLeaf {
    int count;
    unsigned header[3];
    PackedBodyBounds bounds[31];
};
struct HybridTree {
    HybridNode *nodes;
    char nodeStorage[24];
    unsigned root;
    int leafCount;
    char state[8];
    hkArray<HybridLeaf, hkContainerHeapAllocator> leaves;
    char leafStorage[16];
    int objectsPerLeaf;
};

template <class T> class hkLocalArray : public hkArray<T, hkContainerHeapAllocator> {
    T *stackBuffer;
    int requested;

  public:
    explicit hkLocalArray(int size) : requested(size) {
        this->m_data = size ? hkAllocateStack<T>(size) : 0;
        this->m_capacityAndFlags = size | this->DONT_DEALLOCATE_FLAG;
        stackBuffer = this->m_data;
    }
    ~hkLocalArray() {
        if (stackBuffer == this->begin())
            this->clear();
        hkDeallocateStack(stackBuffer, requested);
    }
};
extern void hknpHybridAabbTree_unsigned_int_unsigned_int_hkAabb16_collectLeaves(unsigned, void *, void *);
extern void hknpHybridBroadPhaseUtils_build(void *, hknpBody *, hknpBodyId *, int);

class hknpHybridBroadPhaseInternals {
    char base[16];
    HybridTree *layers[256];

  public:
    void fullRebuild(hknpBody *bodies, unsigned char layerIndex);
};

// src: PC_PDB_2019 0x14179c6f0
void hknpHybridBroadPhaseInternals::fullRebuild(hknpBody *bodies, unsigned char layerIndex) {
    HybridTree *tree = layers[layerIndex];
    hkLocalArray<unsigned> leafIndices(tree->leafCount);
    hknpHybridAabbTree_unsigned_int_unsigned_int_hkAabb16_collectLeaves(tree->root, tree, &leafIndices);
    hkLocalArray<hknpBodyId> ids(tree->objectsPerLeaf * leafIndices.getSize());
    for (int i = 0; i < leafIndices.getSize(); ++i) {
        unsigned iLeaf = tree->nodes[static_cast<int>(leafIndices[i])].leaf;
        int ib = 0;
        if (tree->leaves[static_cast<int>(iLeaf)].count <= 0) continue;
        do {
            const PackedBodyBounds &bounds = tree->leaves[iLeaf].bounds[ib];
            hknpBodyId bIdx = {(unsigned(bounds.max[3]) << 16) | bounds.min[3]};
            ids.pushBackUnchecked(bIdx);
        } while (++ib < tree->leaves[iLeaf].count);
    }
    hknpHybridBroadPhaseUtils_build(tree, bodies, ids.begin(), ids.getSize());
}
}   // namespace ns_hknpHybridBroadPhaseInternals_fullRebuild

// @f4 0x14179cb20  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseUtils.cxx:2194
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpHybridBroadPhaseUtils_getClosestPoints {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
extern const char str_TtGetClosestPoints[];
struct hkMonitorStream {
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->m_commandAndMonitor = name;
            unsigned ticks = static_cast<unsigned>(__rdtsc());
            entry->m_time0 = ticks;
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};

template <class Index, class Data, class Bounds> class hknpHybridAabbTree {
  public:
    struct Node {
        Bounds m_volume;
        int m_children[2];
        int m_totalNumberOfLeafs;
        int m_parent;
    };
    struct LeafData {
        int m_numAabbs;
        unsigned m_age;
        unsigned m_reserved[2];
        Bounds m_aabbs[31];
    };
    struct NodeManager {
        hkArray<Node> m_nodes;
        hkArray<Index> m_freeNodes;
    } m_nodeManager;
    Index m_rootNodeIdx;
    int m_numLeaves, m_numObjects;
    hkArray<LeafData> m_leafDatas;
};
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> BroadPhaseTree;
class hkIntSpaceUtil {
  public:
    hkVector4f m_bitOffsetLow, m_bitOffsetHigh, m_bitScale, m_bitScaleInv;
    hkAabb m_aabb;

    __forceinline void unpackAndScale(const hkAabb16 &aabbI, hkVector4f &loOut, hkVector4f &hiOut) const {
        hkIntVector packed, lo, hi;
        packed.load<4>(reinterpret_cast<const unsigned *>(&aabbI));
        lo.setConvertLowerU16ToU32(packed);
        hi.setConvertUpperU16ToU32(packed);
        lo.convertS32ToF32(loOut);
        hi.convertS32ToF32(hiOut);
        loOut.mul(m_bitScaleInv);
        hiOut.mul(m_bitScaleInv);
    }
    __forceinline void restoreAabb(const hkAabb16 &packed, hkAabb &box) const {
        hkVector4f mi, ma;
        unpackAndScale(packed, mi, ma);
        box.m_min.setSub(mi, m_bitOffsetLow);
        box.m_max.setSub(ma, m_bitOffsetLow);
    }
    __forceinline void restoreNode(const BroadPhaseTree::Node &node, hkAabb &box) const {
        unpackAndScale(node.m_volume, box.m_min, box.m_max);
        box.m_min.sub(m_bitOffsetLow);
        box.m_max.sub(m_bitOffsetLow);
    }
};
typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdDiscriminant> hknpMaterialId;
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
class hknpShape;
class hknpBody {
  public:
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const hknpShape *m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id, m_nextAttachedBodyId;
    unsigned m_motionId, m_broadPhaseId;
    hknpMaterialId m_materialId;
    char motionProperties[22];
    hkUlong m_userData;
};
struct hknpQueryFilterData {
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
    void setFromBody(const hknpBody& body) {
        m_materialId = body.m_materialId;
        m_collisionFilterInfo = body.m_collisionFilterInfo;
        m_userData = body.m_userData;
    }
    hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQueryType {
    enum Enum { GET_CLOSEST_POINTS = 4 };
};
class hknpWorld;
struct hknpBodyIdPair;
class hknpCollisionFilter : public hkReferencedObject {
public:
    struct FilterInput;
    virtual int filterBodyPairs(const hknpWorld&, hknpBodyIdPair*, int) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, unsigned char) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData&, const hknpBody&) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hknpBodyId, hknpBodyId) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput&, const FilterInput&) const;
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter *> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};
struct hknpClosestPointsQuery : hknpCollisionQuery {
    hkPadSpu<const hknpShape *> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody *> m_body;
};
class hknpShapeTagCodec : public hkReferencedObject {
public:
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum, const hknpBody*, const hknpShape*, hknpQueryFilterData*) const;
};
class hknpCollisionQueryDispatcherBase;
class hknpWorld {
  public:
    char m_worldState[0x200];
    const hknpCollisionQueryDispatcherBase *m_collisionQueryDispatcher;
    char m_simulationState[0x638 - 0x208];
    const hknpShapeTagCodec *m_shapeTagCodec;
};
class hknpInplaceTriangleShape {
    __declspec(align(16)) unsigned char m_buffer[240];

  public:
    hknpInplaceTriangleShape(float radius);
    hkReferencedObject *getTriangle() { return reinterpret_cast<hkReferencedObject *>(m_buffer); }
};
struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase *m_dispatcher;
    const hknpShapeTagCodec *m_shapeTagCodec;
    hkReferencedObject *m_queryTriangle, *m_targetTriangle;
    unsigned m_externallyAllocatedTriangles;
    hknpCollisionQueryContext(hkReferencedObject *query, hkReferencedObject *target)
        : m_queryTriangle(query), m_targetTriangle(target), m_externallyAllocatedTriangles(1) {}
    __forceinline ~hknpCollisionQueryContext() {
        if (!m_externallyAllocatedTriangles) {
            m_queryTriangle->removeReference();
            m_targetTriangle->removeReference();
        }
    }
};
struct hknpShapeKeyPath {
    unsigned m_key;
    int m_size;
    hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};
struct hknpShapeQueryInfo {
    // The query copies each pointer at native width and loads the radius separately.
    hkPadSpu<const hknpBody *> m_body;
    hkPadSpu<const hknpShape *> m_rootShape, m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf *> m_shapeToWorld;
    hkPadSpu<const void *> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned> m_shapeIsScaled, m_shapeScaleMode;
    hkVector4f m_shapeScale, m_shapeScaleOffset;
    hknpShapeQueryInfo(const hknpShapeQueryInfo& o) {
        m_body = o.m_body;
        m_rootShape = o.m_rootShape;
        m_parentShape = o.m_parentShape;
        m_shapeKeyPath = o.m_shapeKeyPath;
        m_shapeToWorld = o.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = o.m_shapeIsScaled;
        m_shapeScaleMode = o.m_shapeScaleMode;
        m_shapeConvexRadius = o.m_shapeConvexRadius;
        m_shapeScale = o.m_shapeScale;
        m_shapeScaleOffset = o.m_shapeScaleOffset;
    }
    hknpShapeQueryInfo()
        : m_body(0), m_rootShape(0), m_shapeToWorld(0) {
        m_parentShape = 0;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = 0;
        m_shapeScaleMode = 0;
        m_shapeConvexRadius = 0.0f;
        m_shapeScale.setAll(1.0f);
        m_shapeScaleOffset.setZero();
    }
};
class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
class hknpShape : public hkReferencedObject {
  public:
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
};
class hknpCollisionQueryDispatcherBase {
public:
    void getClosestPoints(hknpCollisionQueryContext*, const hknpClosestPointsQuery&,
        const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&,
        const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*) const;
};

class hknpShapeQueryInterface {
public:
    static __forceinline void getClosestPoints(hknpCollisionQueryContext* context, const hknpClosestPointsQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape& targetShape, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) {
        hkMonitorStream& monitor = hkMonitorStream::getInstance();
        monitor.timer(str_TtGetClosestPoints);
        hknpShapeQueryInfo queryInfo(queryShapeInfo);
        queryInfo.m_shapeConvexRadius = query.m_shape->m_convexRadius;
        hknpShapeQueryInfo targetInfo(targetShapeInfo);
        targetInfo.m_shapeConvexRadius = targetShape.m_convexRadius;
        hkTransformf queryToTarget;
        queryToTarget._setMulInverseMul(*targetInfo.m_shapeToWorld, *queryInfo.m_shapeToWorld);
        const hkSimdFloat32 maxDist = hkSimdFloat32::fromFloat(query.m_maxDistance);
        collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold, maxDist);
        context->m_dispatcher->getClosestPoints(context, query, queryInfo, &targetShape,
            targetShapeFilterData, targetInfo, queryToTarget, false, collector);
        monitor.timer(str_Et);
    }
};

static __forceinline hkSimdFloat32 hkcdAabbAabbDistanceSquared(const hkVector4f& center, const hkVector4f& halfExtents, const hkAabb& box) {
    hkVector4f low, high, closest;
    low.setSub(box.m_min, halfExtents);
    high.setAdd(box.m_max, halfExtents);
    closest.setMin(high, center);
    closest.setMax(low, closest);
    closest.sub(center);
    return closest.lengthSquared<3>();
}

class ClosestPointVisitor {
    char m_traversalHeader[0x10];
    hkVector4f m_center, m_halfExtents;
    hkSimdFloat32 m_maxDistSquared;
    hknpInplaceTriangleShape m_queryTriangle, m_targetTriangle;
    hknpCollisionQueryContext m_queryContext;
    hkPadSpu<const hknpClosestPointsQuery*> m_query;
    hkPadSpu<const hknpBody*> m_bodies;
    hkPadSpu<hknpCollisionQueryCollector*> m_collector;
    hknpShapeQueryInfo m_queryShapeInfo;
    const hkIntSpaceUtil *m_intSpaceUtil;

  public:
    __forceinline ClosestPointVisitor(const hkVector4f &center, const hkVector4f &halfExtents,
                        const hknpClosestPointsQuery &query, const hkTransformf &queryShapeTransform,
                        const hknpBody *bodies, const hknpWorld &world, const hkIntSpaceUtil &intSpaceUtil,
                        hknpCollisionQueryCollector *collector)
        : m_center(center), m_halfExtents(halfExtents), m_queryTriangle(0.0f), m_targetTriangle(0.0f),
          m_queryContext(m_queryTriangle.getTriangle(), m_targetTriangle.getTriangle()), m_query(&query), m_bodies(bodies), m_collector(collector) {
        m_intSpaceUtil = &intSpaceUtil;
        m_queryContext.m_dispatcher = world.m_collisionQueryDispatcher;
        m_queryContext.m_shapeTagCodec = world.m_shapeTagCodec;
        m_queryShapeInfo.m_body = query.m_body;
        m_queryShapeInfo.m_rootShape = query.m_shape;
        m_queryShapeInfo.m_shapeToWorld = &queryShapeTransform;
    }
    void setMaxDistance(hkSimdFloat32Parameter dist) { m_maxDistSquared = dist * dist; }
    __forceinline void visit(const BroadPhaseTree::LeafData &leafData);
    __forceinline void closestPoint(const BroadPhaseTree *tree, const unsigned &rootIdx,
                                const hkIntSpaceUtil &space, const hkVector4f &point, const hkVector4f &radius);
};
__forceinline void ClosestPointVisitor::visit(const BroadPhaseTree::LeafData& leafData) {
    hknpShapeQueryInfo targetShapeInfo;
    hknpQueryFilterData targetShapeFilterData;
    const int count = leafData.m_numAabbs;
    for (int i = 0; i < count; ++i) {
        const hkAabb16& packed = leafData.m_aabbs[i];
        hkAabb box;
        m_intSpaceUtil->restoreAabb(packed, box);
        if (!hkcdAabbAabbDistanceSquared(m_center, m_halfExtents, box).isLessEqual(m_maxDistSquared))
            continue;
        const unsigned targetBodyId = packed.m_key | (unsigned(packed.m_key1) << 16);
        const hknpBody& body = m_bodies[targetBodyId];
        if (m_query->m_body && body.m_id == m_query->m_body->m_id)
            continue;
        if (m_query->m_filter) {
            if (m_query->m_body && !m_query->m_filter->isCollisionEnabled(
                hknpCollisionQueryType::GET_CLOSEST_POINTS, m_query->m_body->m_id, body.m_id))
                continue;
            if (!m_query->m_filter->isCollisionEnabled(
                hknpCollisionQueryType::GET_CLOSEST_POINTS, m_query->m_filterData, body))
                continue;
        }
        const hknpShape* targetShape = body.m_shape;
        targetShapeFilterData.setFromBody(body);
        targetShapeInfo.m_body = &body;
        targetShapeInfo.m_rootShape = targetShape;
        targetShapeInfo.m_shapeToWorld = &body.m_transform;
        const hknpShapeTagCodec* codec = m_queryContext.m_shapeTagCodec;
        codec->overrideInitialFilterData(hknpCollisionQueryType::GET_CLOSEST_POINTS, &body, targetShape, &targetShapeFilterData);

        hknpShapeQueryInterface::getClosestPoints(&m_queryContext, *m_query, m_queryShapeInfo,
            *targetShape, targetShapeFilterData, targetShapeInfo, m_collector);
        const hkSimdFloat32 maxDist = m_collector->m_earlyOutThreshold;
        m_maxDistSquared = maxDist * maxDist;
    }
}

__forceinline void ClosestPointVisitor::closestPoint(const BroadPhaseTree *tree, const unsigned &rootIdx,
                                               const hkIntSpaceUtil &space, const hkVector4f &point, const hkVector4f &radius) {
    if (tree->m_rootNodeIdx == 0x7fffffff)
        return;
    int index = rootIdx;
    hkInplaceArray<int, 128> stack;
    for (;;) {
        const BroadPhaseTree::Node &node = tree->m_nodeManager.m_nodes[index];
        const int right = node.m_children[1];
        if (right != 0x7fffffff) {
            const int left = node.m_children[0];
            const BroadPhaseTree::Node &leftNode = tree->m_nodeManager.m_nodes[left];
            const BroadPhaseTree::Node &rightNode = tree->m_nodeManager.m_nodes[right];
            hkAabb leftBox, rightBox;
            space.restoreNode(leftNode, leftBox);
            space.restoreNode(rightNode, rightBox);
            const hkSimdFloat32 leftDist = hkcdAabbAabbDistanceSquared(point, radius, leftBox);
            const hkSimdFloat32 rightDist = hkcdAabbAabbDistanceSquared(point, radius, rightBox);
            const hkBool32 visitLeft = leftDist.isLessEqual(m_maxDistSquared);
            const hkBool32 visitRight = rightDist.isLessEqual(m_maxDistSquared);
            if (visitLeft & visitRight) {
                if (leftDist.isLess(rightDist)) {
                    index = left;
                    stack.pushBack(right);
                } else {
                    index = right;
                    stack.pushBack(left);
                }
                continue;
            }
            if (visitLeft) {
                index = left;
                continue;
            }
            if (visitRight) {
                index = right;
                continue;
            }
        } else {
            visit(tree->m_leafDatas[node.m_children[0]]);
        }
        if (stack.getSize() == 0)
            break;
        index = stack.back();
        stack.popBack();
    }
}

class hknpHybridBroadPhaseUtils {
  public:
    static void getClosestPoints(const BroadPhaseTree *, unsigned, const hkVector4f &, const hkVector4f &,
                                 const hknpClosestPointsQuery &, const hkTransformf &, const hknpBody *,
                                 const hknpWorld &, const hkIntSpaceUtil &, hknpCollisionQueryCollector *);
};

// src: PC_PDB_2019 0x14179cb20
void hknpHybridBroadPhaseUtils::getClosestPoints(
    const BroadPhaseTree *tree, unsigned rootIdx, const hkVector4f &pointInWorldSpace,
    const hkVector4f &halfExtentInWorldSpace, const hknpClosestPointsQuery &query,
    const hkTransformf &queryShapeTransform, const hknpBody *bodies, const hknpWorld &world,
    const hkIntSpaceUtil &intSpaceUtil, hknpCollisionQueryCollector *collector) {
    ClosestPointVisitor visitor(pointInWorldSpace, halfExtentInWorldSpace, query, queryShapeTransform,
                                bodies, world, intSpaceUtil, collector);
    hkSimdFloat32 maxDist;
    maxDist.setMin(hkSimdFloat32::fromFloat(query.m_maxDistance), collector->m_earlyOutThreshold);
    visitor.setMaxDistance(maxDist);
    visitor.closestPoint(tree, rootIdx, intSpaceUtil, pointInWorldSpace, halfExtentInWorldSpace);
}
}   // namespace ns_hknpHybridBroadPhaseUtils_getClosestPoints
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14179df10  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseUtils.cxx:1879
namespace ns_hknpHybridBroadPhaseUtils_queryAabb {
struct hkAabb16 {
    union {
        struct { unsigned short m_min[3], m_key, m_max[3], m_key1; };
        unsigned int m_packed[4];
    };
    bool disjoint(const hkAabb16 &other) const {
        unsigned int delta = (m_max[2] - other.m_min[2]) | (other.m_max[2] - m_min[2]) |
            (other.m_packed[2] - m_packed[0]) | (m_packed[2] - other.m_packed[0]);
        return !(delta & 0x80008000u);
    }
};
struct hknpBodyId {
    unsigned m_value;
    explicit hknpBodyId(unsigned value) : m_value(value) {}
};
struct hknpQueryFilterData {
    unsigned short m_materialId;
    unsigned m_collisionFilterInfo;
    hkUint64 m_userData;
};
struct hknpBody { hkTransformf m_transform; char m_properties[80]; };
struct hknpCollisionFilter : hkReferencedObject {
    virtual void filterBodyPairs();
    virtual void filterBodyPair();
    virtual bool isCollisionEnabled(int type, const hknpQueryFilterData& filterData, const hknpBody& body) const;
    virtual bool isCollisionEnabled(int type, unsigned char layer) const;
};
struct hknpBroadPhase {
    struct AabbQuery {
        hkAabb16 m_aabb16;
        const hknpCollisionFilter *m_collisionFilter;
        hknpQueryFilterData m_filterData;
        const hknpBody *m_bodies;
    };
};
template<class Index, class Data, class Bounds>
class hknpHybridAabbTree {
public:
    struct Node { Bounds m_volume; int m_children[2]; int m_totalNumberOfLeafs; int m_parent; };
    struct LeafData { int m_numAabbs; unsigned m_age; unsigned m_reserved[2]; Bounds m_aabbs[31]; };
    struct NodeManager { hkArray<Node> m_nodes; hkArray<Index> m_freeNodes; } m_nodeManager;
    Index m_rootNodeIdx;
    int m_numLeaves, m_numObjects;
    hkArray<LeafData> m_leafDatas;
};
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> BroadPhaseTree;
class hknpHybridBroadPhaseUtils {
public:
    static void queryAabb(const hknpBroadPhase::AabbQuery &, const BroadPhaseTree *, unsigned, hkArray<hknpBodyId> &);
};

// src: PC_PDB_2019 0x14179df10
void hknpHybridBroadPhaseUtils::queryAabb(const hknpBroadPhase::AabbQuery &query, const BroadPhaseTree *tree,
        unsigned rootIdx, hkArray<hknpBodyId> &hits) {
    hkInplaceArray<int,128> leaves;
    if (tree->m_rootNodeIdx != 0x7fffffff) {
        int index = rootIdx;
        hkInplaceArray<int,128> stack;
        for (;;) {
            const BroadPhaseTree::Node &node = tree->m_nodeManager.m_nodes[index];
            if (query.m_aabb16.disjoint(node.m_volume)) {
                if (node.m_children[1] != 0x7fffffff) {
                    int left = node.m_children[0];
                    index = node.m_children[1];
                    stack.pushBack(left);
                    continue;
                }
                leaves.pushBack(node.m_children[0]);
            }
            if (stack.getSize() == 0) break;
            index = stack.back();
            stack.popBack();
        }
    }
    for (int i = 0; i < leaves.getSize(); ++i) {
        const BroadPhaseTree::LeafData &leafData = tree->m_leafDatas[leaves[i]];
        const int count = leafData.m_numAabbs;
        for (int j = 0; j < count; ++j) {
            const hkAabb16 &aabb = leafData.m_aabbs[j];
            if (aabb.disjoint(query.m_aabb16)) {
                const unsigned bodyId = (unsigned(aabb.m_key1) << 16) | aabb.m_key;
                if (!query.m_collisionFilter || query.m_collisionFilter->isCollisionEnabled(5, query.m_filterData, query.m_bodies[bodyId]))
                    hits.pushBack(hknpBodyId(bodyId));
            }
        }
    }
}
}   // namespace ns_hknpHybridBroadPhaseUtils_queryAabb
