// Functions of Havok/behavior/behavior/variables/hkbVariableBindingSet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "hkPlanarPrelude.h"
#include "types/hkClass.h"

// @f4 0x1419b5fa0  Havok/behavior/behavior/variables/hkbVariableBindingSet.cpp:21
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbVariableBindingSet_dtor {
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
    return static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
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


template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };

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



// Copies of small aligned blocks.  src: modding community (Havok headers); loop form src: reasoned
namespace hkMemUtil {
template <unsigned int ALIGNMENT> struct TypeFromAlign;
template <> struct TypeFromAlign<8> { typedef unsigned __int64 type; };
template <unsigned int ELEMENTSIZE, unsigned int ALIGNMENT>
HK_FORCE_INLINE void memCpyOneAligned(void* dst, const void* src)
{
    typedef typename TypeFromAlign<ALIGNMENT>::type CopyType;
    for (int i = 0; i < int(ELEMENTSIZE); i += sizeof(CopyType))
        *reinterpret_cast<CopyType*>(static_cast<char*>(dst) + i) = *reinterpret_cast<const CopyType*>(static_cast<const char*>(src) + i);
}
}
// The bindings from behavior variables to node members.  src: PC_PDB_2019 0x1419b5fa0 (class, field names and
// types)
class hkbVariableBindingSet : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hkbVariableBindingSet();

    // One binding.  src: PC_PDB_2019 (class name); fields after the path not needed here
    struct Binding {
        hkStringPtr m_memberPath;       // +00
        const hkClass* m_memberClass;   // +08
        unsigned char pad10[0x18];
    };

    // Takes one binding out, moving the last binding into its place.  src: modding community (Havok headers)
    HK_FORCE_INLINE void removeBinding(int index)
    {
        m_bindings[index].~Binding();
        m_bindings.m_size--;
        if (m_bindings.m_size != index) {
            hkMemUtil::memCpyOneAligned<sizeof(Binding), 8>(m_bindings.m_data + index, m_bindings.m_data + m_bindings.m_size);
        }
        if (index == m_indexOfBindingToEnable) {
            m_indexOfBindingToEnable = -1;
        } else if (m_indexOfBindingToEnable == m_bindings.getSize()) {
            m_indexOfBindingToEnable = index;
        }
    }

    hkArray<Binding> m_bindings;        // +10
    int m_indexOfBindingToEnable;       // +20
    hkBool m_hasOutputBinding;          // +24
    hkBool m_initializedOffsets;        // +25
};

// An object made on the heap takes its bindings out one by one, last first.  src: PC_PDB_2019 0x1419b5fa0
hkbVariableBindingSet::~hkbVariableBindingSet()
{
    if (m_memSize & 0x7fff) {
        for (int i = m_bindings.getSize() - 1; i >= 0; i--) {
            removeBinding(i);
        }
    }
}
}   // namespace ns_hkbVariableBindingSet_dtor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1419b6d50  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkbVariableBindingSet_Binding_hkContainerHeapAllocator_pushBack {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};
class hkClass;
class hkbVariableBindingSet {
public:
    struct Binding {
        hkStringPtr m_memberPath;          // 00
        const hkClass* m_memberClass;      // 08
        int m_offsetInObjectPlusOne;       // 10
        int m_offsetInArrayPlusOne;        // 14
        int m_rootVariableIndex;           // 18
        int m_variableIndex;               // 1c
        signed char m_bitIndex;            // 20
        signed char m_bindingType;         // 21
        unsigned char m_memberType;        // 22
        signed char m_variableType;        // 23
        signed char m_flags;               // 24
        __forceinline Binding(const Binding& o)
            : m_memberPath(o.m_memberPath), m_memberClass(o.m_memberClass), m_offsetInObjectPlusOne(o.m_offsetInObjectPlusOne),
              m_offsetInArrayPlusOne(o.m_offsetInArrayPlusOne), m_rootVariableIndex(o.m_rootVariableIndex), m_variableIndex(o.m_variableIndex),
              m_bitIndex(o.m_bitIndex), m_bindingType(o.m_bindingType), m_memberType(o.m_memberType), m_variableType(o.m_variableType), m_flags(o.m_flags) {}
    };
};
template <typename T, typename Allocator>
class hkArray {
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void pushBack(const T& e);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1419b6d50
template <>
void hkArray<hkbVariableBindingSet::Binding, hkContainerHeapAllocator>::pushBack(const hkbVariableBindingSet::Binding& e) {
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(hkbVariableBindingSet::Binding));
    new (m_data + m_size) hkbVariableBindingSet::Binding(e);
    m_size++;
}
}   // namespace ns_hkArray_hkbVariableBindingSet_Binding_hkContainerHeapAllocator_pushBack
