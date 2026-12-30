// Functions of Havok/common/serialize/packfile/hkPackfileWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkStringMapOperations.h"
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "hknpCollisionTypes.h"
#include "types/hkClass.h"
#include "types/hkStructureLayout.h"
#include "types/hkObjectWriter.h"
#include "types/hkRelocationInfo.h"

// @f4 0x1417c6360  Havok/common/serialize/packfile/hkPackfileWriter.cpp:34
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkPackfileWriter_ctor {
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

    // Takes a buffer for at least reqNumInOut elements and gives back how many fit.  src: modding community
    // (Havok headers)
    template <class T>
    HK_FORCE_INLINE T* _bufAlloc(int& reqNumInOut)
    {
        int n = reqNumInOut * (int)sizeof(T);
        T* p = bufAlloc(n);
        reqNumInOut = n / (int)sizeof(T);
        return p;
    }
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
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




template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };
template <> struct hkIsPodType<char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<float> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<double> { typedef hkTypeIsPod type; };
template <class T> struct hkIsPodType<T*> { typedef hkTypeIsPod type; };

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
// The storage of Havok's dynamic array.  src: modding community (Havok headers)
template <class T>
class hkArrayBase {
public:
    HK_FORCE_INLINE hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    HK_FORCE_INLINE hkArrayBase(T* buffer, int size, int capacityAndFlags) : m_data(buffer), m_size(size), m_capacityAndFlags(capacityAndFlags) {}
    // Adds n copies of the given elements, growing through the allocator.  src: PC_PDB_2019 (bound name)
    void _append(hkMemoryAllocator& alloc, const T* a, int numElems);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArray() {}
    // An array over a buffer it does not own.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(T* buffer, int size, int capacity)
        : hkArrayBase<T>(buffer, size, capacity | DONT_DEALLOCATE_FLAG) {}
    // An array of n elements.  src: modding community (Havok headers)
    HK_FORCE_INLINE explicit hkArray(int n)
    {
        int cap = n;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
        this->m_data = n ? Allocator::get().template _bufAlloc<T>(cap) : 0;
        this->m_size = n;
        this->m_capacityAndFlags = cap ? cap : DONT_DEALLOCATE_FLAG;
        construct(this->m_data, n, typename hkIsPodType<T>::type());
    }
    // An array of n copies of fill.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(int n, const T& fill)
    {
        int cap = n;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
        this->m_data = n ? Allocator::get().template _bufAlloc<T>(cap) : 0;
        this->m_size = n;
        this->m_capacityAndFlags = cap ? cap : DONT_DEALLOCATE_FLAG;
        constructWithCopy(this->m_data, n, fill, typename hkIsPodType<T>::type());
    }
    // Default-constructs n elements.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void construct(T* p, int n, hkTypeIsPod) {}
    static HK_FORCE_INLINE void construct(T* p, int n, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T;
    }
    // Grows the storage when needed, at least doubling it.  src: modding community (Havok headers)
    HK_FORCE_INLINE void setSize(int n)
    {
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
        this->m_size = n;
    }
    // Grows to n elements, filling the new ones with fill.  src: modding community (Havok headers)
    HK_FORCE_INLINE void setSize(int n, const T& fill)
    {
        const int oldSize = this->m_size;
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
        this->m_size = n;
        for (int i = oldSize; i < n; i++)
            this->m_data[i] = fill;
    }
    // Adds n elements at the end.  src: modding community (Havok headers)
    HK_FORCE_INLINE void append(const T* a, int numElems) { this->_append(Allocator::get(), a, numElems); }
    // A copy of another array.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(const hkArray& a) { this->_append(Allocator::get(), a.m_data, a.m_size); }
    // Adds an element at the end.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (this->m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        this->m_data[this->m_size] = t;
        this->m_size++;
    }
    HK_FORCE_INLINE ~hkArray() { clearAndDeallocate(); }
    HK_FORCE_INLINE int getCapacity() const { return this->m_capacityAndFlags & CAPACITY_MASK; }
    // Destroys the elements, last first.  src: modding community (Havok headers)
    HK_FORCE_INLINE void clear()
    {
        destruct(this->m_data, this->m_size);
        this->m_size = 0;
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
        if ((this->m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, getCapacity() * (int)sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    HK_FORCE_INLINE int getSize() const { return this->m_size; }
    HK_FORCE_INLINE T* begin() { return this->m_data; }
    HK_FORCE_INLINE const T& operator[](int i) const { return this->m_data[i]; }
    HK_FORCE_INLINE T& operator[](int i) { return this->m_data[i]; }
    // Adds an element without growing.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBackUnchecked(const T& t)
    {
        constructWithCopy(this->m_data + this->m_size, 1, t, typename hkIsPodType<T>::type());
        this->m_size++;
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

};





// A hash map that caches the key hashes.  src: modding community (Buffout 4 PDB)
template <typename OPS, typename Allocator>
class hkCachedHashMap {
public:
    // src: PC_PDB_2019 (bound name)
    hkCachedHashMap(OPS ops = OPS());
    void* m_elem;       // +00
    int m_numElems;     // +08
    int m_hashMod;      // +0C
    unsigned char pad10[0x8];
};
// A map keyed by strings.  src: modding community (Havok headers)
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap {
public:
    HK_FORCE_INLINE hkStringMap() {}
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};
// A map from one key to a chain of values.  src: modding community (Havok headers)
template <typename K, typename V, typename M>
class hkSerializeMultiMap {
public:
    HK_FORCE_INLINE hkSerializeMultiMap() : m_freeChainStart(-1) {}
    struct Value {
        V value;
        int next;
    };
    hkArray<Value> m_valueChain;    // +00
    M m_indexMap;                   // +10
    int m_freeChainStart;           // +20  name src: reasoned
};
// The class descriptions the writer always knows.  src: reasoned (the addresses the code inserts)
extern const hkClass hkClassEnumClass;
extern const hkClass hkClassMemberClass_2;
extern const hkClass hkClassClass;
// Writes an object graph as a packfile.  src: PC_PDB_2019 0x1417c6360 (class, field names and types)
class hkPackfileWriter : public hkReferencedObject {
public:
    // One object waiting to be written.  src: PC_PDB_2019 (struct name); fields not needed here
    struct PendingWrite {
        unsigned char pad00[0x28];
    };
    // How the file is written.  src: PC_PDB_2019 (struct, field names and types)
    struct Options {
        unsigned int m_userTag;                        // +00
        hkStructureLayout m_layout;                    // +04
        hkBool m_writeMetaInfo;                        // +08
        hkBool m_writeSerializedFalse;                 // +09
        const char* m_contentsVersion;                 // +10
        hkArray<unsigned short> m_truePredicates;      // +18
    };

    // src: PC_PDB_2019 (bound name)
    hkPackfileWriter(const Options& options);

    hkArray<PendingWrite> m_pendingWrites;                                          // +10
    hkPointerMap<const void*, int> m_knownObjects;                                  // +20
    hkPointerMap<const void*, const char*> m_imports;                               // +30
    hkPointerMap<const void*, const char*> m_exports;                               // +40
    hkStringMap<const hkClass*> m_knownClasses;                                     // +50
    hkPointerMap<const void*, const void*> m_replacements;                          // +68
    hkArray<char*> m_knownSections;                                                 // +78
    hkStringMap<int> m_sectionTagToIndex;                                           // +88
    hkArray<hkVariant> m_objectsWithUnregisteredClass;                              // +A0
    int m_contentsPtrPWIndex;                                                       // +B0
    int m_contentsClassPWIndex;                                                     // +B4
    int m_numDataInstances;                                                         // +B8
    int m_numClassInstances;                                                        // +BC
    hkPointerMap<const void*, unsigned int> m_sectionOverrideByPointer;             // +C0
    hkStringMap<unsigned int> m_sectionOverrideByType;                              // +D0
    hkSerializeMultiMap<const void*, int, hkPointerMap<const void*, int> > m_pwIndexesFromReferencedPointer;  // +E8
    Options m_startOptions;                                                         // +110
};

// Keeps the options and marks the class-description classes as already known.  src: PC_PDB_2019 0x1417c6360
hkPackfileWriter::hkPackfileWriter(const Options& options)
    : m_contentsPtrPWIndex(-1), m_contentsClassPWIndex(-1), m_numDataInstances(0), m_numClassInstances(0),
      m_startOptions(options)
{
    m_knownObjects.insert(&hkClassEnumClass, -1);
    m_knownObjects.insert(&hkClassMemberClass_2, -1);
    m_knownObjects.insert(&hkClassClass, -1);
}
}   // namespace ns_hkPackfileWriter_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1417c6550  Havok/common/serialize/packfile/hkPackfileWriter.cpp:43
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkPackfileWriter_dtor {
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
    hkMemoryAllocator& heap() { return *m_heap; }
    // src: PC_PDB_2019 (bound name)
    static void easyFree(hkMemoryAllocator& b, void* p);
    hkLifoAllocator m_stack;    // +00
    // The temp and solver allocators before the heap.  src: reasoned
    unsigned char pad30[0x28];
    hkMemoryAllocator* m_heap;  // +58
};
// Frees a block from the thread's heap.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE void hkDeallocate(T* p)
{
    hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), p);
}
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


// The operations a map uses on its keys.  src: modding community (Havok headers)
template <typename KEY>
struct hkMapOperations {
};
// Havok's open-addressing hash map.  src: modding community (Buffout 4 PDB)
template <typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkMapBase();
    // src: PC_PDB_2019 (bound name)
    void clearAndDeallocate(hkMemoryAllocator& alloc);
    void* m_elem;       // +00
    int m_numElems;     // +08
    int m_hashMod;      // +0C
};
// A hash map that frees through its allocator.  src: modding community (Havok headers)
template <typename KEY, typename VAL, typename OPS = hkMapOperations<KEY>, typename Allocator = hkContainerHeapAllocator>
class hkMap : public hkMapBase<KEY, VAL, OPS> {
public:
    HK_FORCE_INLINE ~hkMap() { this->clearAndDeallocate(Allocator::get()); }
};
// A map keyed by pointers, stored as pointer-sized integers.  src: modding community (Havok headers)
template <typename KEY, typename VAL, typename Allocator = hkContainerHeapAllocator>
class hkPointerMap {
public:
    hkMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>, Allocator> m_map;
};
// A hash map that caches the key hashes.  src: modding community (Buffout 4 PDB)
template <typename OPS, typename Allocator>
class hkCachedHashMap {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkCachedHashMap();
    void* m_elem;       // +00
    int m_numElems;     // +08
    int m_hashMod;      // +0C
    unsigned char pad10[0x8];
};
// A map keyed by strings.  src: modding community (Havok headers)
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap {
public:
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};
// A map from one key to a chain of values.  src: modding community (Havok headers)
template <typename K, typename V, typename M>
class hkSerializeMultiMap {
public:
    struct Value {
        V value;
        int next;
    };
    hkArray<Value> m_valueChain;    // +00
    M m_indexMap;                   // +10
    int m_numFreeElements;          // +20  name src: reasoned
};
class hkClass;
// An object with its class.  src: modding community (Buffout 4 PDB)
struct hkVariant {
    void* m_object;
    const hkClass* m_class;
};

// Writes an object graph as a packfile.  src: PC_PDB_2019 (class name, field names and types of 0x1417c6550)
class hkPackfileWriter : public hkReferencedObject {
public:
    // One object waiting to be written.  src: PC_PDB_2019 (struct name); fields not needed here
    struct PendingWrite {
        unsigned char pad00[0x28];
    };
    // How the file is written.  src: PC_PDB_2019 (struct name); fields src: reasoned
    struct Options {
        unsigned char pad00[0x18];
        hkArray<unsigned short> m_sectionIds;    // +18  name src: reasoned
    };

    // src: PC_PDB_2019 (bound name)
    virtual ~hkPackfileWriter();

    hkArray<PendingWrite> m_pendingWrites;                                          // +10
    hkPointerMap<const void*, int> m_knownObjects;                                  // +20
    hkPointerMap<const void*, const char*> m_imports;                               // +30
    hkPointerMap<const void*, const char*> m_exports;                               // +40
    hkStringMap<const hkClass*> m_knownClasses;                                     // +50
    hkPointerMap<const void*, const void*> m_replacements;                          // +68
    hkArray<char*> m_knownSections;                                                 // +78
    hkStringMap<int> m_sectionTagToIndex;                                           // +88
    hkArray<hkVariant> m_objectsWithUnregisteredClass;                              // +A0
    int m_contentsPtrPWIndex;                                                       // +B0
    int m_contentsClassPWIndex;                                                     // +B4
    int m_numDataInstances;                                                         // +B8
    int m_numClassInstances;                                                        // +BC
    hkPointerMap<const void*, unsigned int> m_sectionOverrideByPointer;             // +C0
    hkStringMap<unsigned int> m_sectionOverrideByType;                              // +D0
    hkSerializeMultiMap<const void*, int, hkPointerMap<const void*, int> > m_pwIndexesFromReferencedPointer;  // +E8
    Options m_startOptions;                                                         // +110
};

// Frees the section names it copied.  src: PC_PDB_2019 0x1417c6550
hkPackfileWriter::~hkPackfileWriter()
{
    for (int i = 0; i < m_knownSections.getSize(); ++i) {
        hkDeallocate<char>(m_knownSections[i]);
    }
}
}   // namespace ns_hkPackfileWriter_dtor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1417c7370  Havok/common/serialize/packfile/hkPackfileWriter.cpp:157
namespace ns_chasePointers {
class hkStructureLayout {
public:
    struct LayoutRules {
        unsigned char m_bytesInPointer;
        unsigned char m_littleEndian;
        unsigned char m_reusePaddingOptimization;
        unsigned char m_emptyBaseClassOptimization;
    };
    hkStructureLayout();
    LayoutRules m_rules;
};

class hkOffsetOnlyStreamWriter : public hkStreamWriter {
public:
    hkOffsetOnlyStreamWriter();
    virtual hkBool isOk() const;
    virtual int write(const void*, int);
    int m_offset;
    int m_eofOffset;
};
class hkObjectCopier {
public:
    enum ObjectCopierFlagBits { FLAG_NONE = 0, FLAG_RESPECT_SERIALIZE_IGNORED = 2 };
};

class hkPlatformObjectWriter : public hkObjectWriter {
public:
    class Cache;
    hkPlatformObjectWriter(const hkStructureLayout&, Cache*, hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int>);
    virtual ~hkPlatformObjectWriter();
    virtual hkResult writeObject(hkStreamWriter*, const void*, const hkClass&, hkRelocationInfo&);
    hkObjectCopier* m_copier;
    Cache* m_cache;
};

// src: PC_PDB_2019 0x1417c7370
void chasePointers(const void* pointer, const hkClass& klass, hkRelocationInfo& reloc, hkBool writeSerializeIgnore) {
    hkStructureLayout layout;
    unsigned int flags = 0;
    if (!writeSerializeIgnore)
        flags = 2;
    hkPlatformObjectWriter writer(layout, 0, flags);
    hkOffsetOnlyStreamWriter stream;
    writer.writeObject(&stream, pointer, klass, reloc);
}

}   // namespace ns_chasePointers
