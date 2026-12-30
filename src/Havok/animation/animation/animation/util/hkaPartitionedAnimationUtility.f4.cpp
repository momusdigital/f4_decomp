// Functions of Havok/animation/animation/animation/util/hkaPartitionedAnimationUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <windows.h>
#include <xmmintrin.h>

// @f4 0x1419891d0  Havok/animation/animation/animation/util/hkaPartitionedAnimationUtility.cpp:104
namespace ns_hkaPartitionedAnimationUtility_getPartitionIndices {
class hkaSkeleton : public hkReferencedObject {
public:
  struct Partition {
    hkStringPtr m_name;
    short m_startBoneIndex, m_numBones;
  };
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<class hkaBone> m_bones;
  hkArray<hkQsTransformf> m_referencePose;
  hkArray<float> m_referenceFloats;
  hkArray<hkStringPtr> m_floatSlots;
  struct LocalFrameOnBone;
  hkArray<LocalFrameOnBone> m_localFrames;
  hkArray<Partition> m_partitions;
  short findPartition(const char *name) const {
    const int count = m_partitions.getSize();
    for (short i = 0; i < count; ++i) {
      if (hkString::strCmp(name, m_partitions[i].m_name.cString()) == 0)
        return i;
    }
    return -1;
  }
};
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  explicit __forceinline hkLocalArray(int count) : m_initialCapacity(count) {
    this->m_data = count ? hkAllocateStack<T>(count) : 0;
    this->m_capacityAndFlags = count | this->DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
class hkaPartitionedAnimationUtility {
  static void sortPartitionNames(hkStringPtr *, int, const hkaSkeleton *,
                                 hkStringPtr *);
public:
  static void getPartitionIndices(hkStringPtr *, int, const hkaSkeleton *, short *);
};
// src: PC_PDB_2019 0x1419891d0
void hkaPartitionedAnimationUtility::getPartitionIndices(
    hkStringPtr *partitionNames, int numPartitionNames,
    const hkaSkeleton *skeleton, short *partitionIndicesOut) {
  hkLocalArray<hkStringPtr> sortedNames(numPartitionNames);
  sortedNames.setSize(numPartitionNames);
  sortPartitionNames(partitionNames, numPartitionNames, skeleton, sortedNames.begin());
  for (int i = 0; i < numPartitionNames; ++i)
    partitionIndicesOut[i] = skeleton->findPartition(sortedNames[i].cString());
}
}   // namespace ns_hkaPartitionedAnimationUtility_getPartitionIndices

// @f4 0x141989630  Havok/animation/animation/animation/util/hkaPartitionedAnimationUtility.cpp:185
namespace ns_hkaPartitionedAnimationUtility_getPartitionsFromIndices {
class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};



template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename A>
class hkArray : public hkArrayBase<T> {
public:
    void pushBack(const T& e)
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        new (m_data + m_size) T(e);
        m_size++;
    }
};

class hkaSkeleton
{
public:
    struct Partition
    {
        Partition(const Partition& o) : m_name(o.m_name), m_startBoneIndex(o.m_startBoneIndex), m_numBones(o.m_numBones) {}
        hkStringPtr m_name;
        short m_startBoneIndex;
        short m_numBones;
    };

    char pad[0x78];
    hkArray<Partition, hkContainerHeapAllocator> m_partitions;
};

class hkaPartitionedAnimationUtility
{
public:
    static void getPartitionsFromIndices(const hkaSkeleton* skeleton, const hkArray<short, hkContainerHeapAllocator>& partitionIndices, hkArray<hkaSkeleton::Partition, hkContainerHeapAllocator>& partitionsOut);
};

// src: PC_PDB_2019 0x141989630
void hkaPartitionedAnimationUtility::getPartitionsFromIndices(const hkaSkeleton* skeleton, const hkArray<short, hkContainerHeapAllocator>& partitionIndices, hkArray<hkaSkeleton::Partition, hkContainerHeapAllocator>& partitionsOut)
{
    for (int i = 0; i < partitionIndices.m_size; ++i)
        partitionsOut.pushBack(skeleton->m_partitions.m_data[partitionIndices.m_data[i]]);
}
}   // namespace ns_hkaPartitionedAnimationUtility_getPartitionsFromIndices

// @f4 0x141989c20  Havok/animation/animation/animation/util/hkaPartitionedAnimationUtility.cpp:66
namespace ns_hkaPartitionedAnimationUtility_sortPartitionNames {
class hkaSkeleton : public hkReferencedObject {
public:
  struct Partition {
    hkStringPtr m_name;
    short m_startBoneIndex, m_numBones;
  };
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<class hkaBone> m_bones;
  hkArray<hkQsTransformf> m_referencePose;
  hkArray<float> m_referenceFloats;
  hkArray<hkStringPtr> m_floatSlots;
  struct LocalFrameOnBone;
  hkArray<LocalFrameOnBone> m_localFrames;
  hkArray<Partition> m_partitions;
  short findPartition(const char *name) const {
    const int count = m_partitions.getSize();
    for (short i = 0; i < count; ++i) {
      if (hkString::strCmp(name, m_partitions[i].m_name.cString()) == 0)
        return i;
    }
    return -1;
  }
};
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  explicit __forceinline hkLocalArray(int count) : m_initialCapacity(count) {
    this->m_data = count ? hkAllocateStack<T>(count) : 0;
    this->m_capacityAndFlags = count | this->DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
class hkaPartitionedAnimationUtility {
  static void sortPartitionNames(hkStringPtr *, int, const hkaSkeleton *,
                                 hkStringPtr *);
};
// src: PC_PDB_2019 0x141989c20
void hkaPartitionedAnimationUtility::sortPartitionNames(
    hkStringPtr *partitionNames, int numParitionNames,
    const hkaSkeleton *skeleton, hkStringPtr *partitionNamesOut) {
  const int count = skeleton->m_partitions.getSize();
  hkLocalArray<hkStringPtr> sortedPartitionList(count);
  sortedPartitionList.setSize(count);
  for (int i = 0; i < numParitionNames; ++i) {
    const int index = skeleton->findPartition(partitionNames[i].cString());
    if (index >= 0)
      sortedPartitionList[index] = partitionNames[i];
  }
  int written = 0;
  for (int i = 0; i < count; ++i) {
    if (sortedPartitionList[i].cString()) {
      partitionNamesOut[written] = sortedPartitionList[i];
      ++written;
    }
  }
}
}   // namespace ns_hkaPartitionedAnimationUtility_sortPartitionNames

// @f4 0x14198a0f0  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hkStringPtr_ctor {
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



// The thread-local memory router index.
extern unsigned long hkMemoryRouter_s_memoryRouter;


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


template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    hkLocalArray(int capacity);
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};


// src: PC_PDB_2019 0x14198a0f0
template <>
hkLocalArray<hkStringPtr>::hkLocalArray(int capacity) : m_initialCapacity(capacity)
{
    m_data = capacity ? hkAllocateStack<hkStringPtr>(capacity) : 0;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
    m_localMemory = m_data;
}
}   // namespace ns_hkLocalArray_hkStringPtr_ctor

// @f4 0x14198a180  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hkStringPtr_dtor {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};


// hkMemoryRouter::s_memoryRouter (the TLS slot of the thread's router)
extern DWORD hkMemoryRouter_s_memoryRouter;


template<typename T>
__forceinline T* hkAllocateStack(int n)
{
    return (hkMemoryRouter::getInstance().stack().fastBlockAlloc(n * int(sizeof(T))));
}

template<typename T>
__forceinline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * int(sizeof(T)) + 127) & ~127);
}

class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkArray() {}

    __forceinline ~hkArray() { releaseMemory(); }

    __forceinline void clear()
    {
        hkArrayBase<T>::destruct(this->m_data, this->m_size);
        this->m_size = 0;
    }

    __forceinline void releaseMemory()
    {
        clear();
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get(this).bufFree(this->m_data, this->getCapacity() * int(sizeof(T)));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

template<typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    // Gives the lifo stack memory back (the elements too if they are still in it), then the heap buffer if it grew.
    // src: PC_PDB_2019 0x14198a180
    ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
        {
            hkArrayBase<T>::destruct(this->m_data, this->m_size);
            this->m_size = 0;
        }
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

template hkLocalArray<hkStringPtr>::~hkLocalArray();
}   // namespace ns_hkLocalArray_hkStringPtr_dtor

// @f4 0x14198a290  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkStringPtr_setSize_hkaPartitionedAnimationUtility {

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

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

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x14198a290
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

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
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkStringPtr
{
public:
    hkStringPtr();
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

template void hkArrayBase<hkStringPtr>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkStringPtr_setSize_hkaPartitionedAnimationUtility

// @f4 0x14198a3d0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkStringPtr_hkContainerHeapAllocator_setSize_hkaPartitionedAnimationUtility {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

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

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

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
    // src: PC_PDB_2019 0x14198a3d0
    void setSize(int size)
    {
        this->_setSize(Allocator::get(this), size);
    }

    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};


template void hkArray<hkStringPtr, hkContainerHeapAllocator>::setSize(int n);
}   // namespace ns_hkArray_hkStringPtr_hkContainerHeapAllocator_setSize_hkaPartitionedAnimationUtility
