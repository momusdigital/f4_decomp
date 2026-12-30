// Functions of Havok/behavior/behavior/node/hkbNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418bb5a0  Havok/behavior/behavior/node/hkbNode.cpp:31
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbNode_ctor {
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
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const;

    hkReferencedObject(const hkReferencedObject&) : m_memSizeAndRefCount(0xffff0001) {}

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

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
    // Drops one reference.  src: reasoned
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
            uint16_t m_referenceCount;
            uint16_t m_memSize;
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

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    HK_FORCE_INLINE hkVector4f() {}
    HK_FORCE_INLINE hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    HK_FORCE_INLINE void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};
// A rotation.  src: modding community (Buffout 4 PDB)
class hkQuaternionf {
public:
    hkVector4f m_vec;
};
template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };
template <class T> struct hkIsPodType<T*> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<bool> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkBool> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<signed char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<float> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkQsTransformf> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkVector4f> { typedef hkTypeIsPod type; };

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    int getSize() const { return m_size; }
    HK_FORCE_INLINE hkArray& operator=(const hkArray& a)
    {
        copyFromArray(a, typename hkIsPodType<T>::type());
        return *this;
    }
    // Plain elements: a new buffer when the old one is too small, then a plain copy.  src: reasoned
    HK_FORCE_INLINE void copyFromArray(const hkArray& a, hkTypeIsPod)
    {
        if (getCapacity() < a.m_size) {
            if (m_capacityAndFlags >= 0)
                Allocator::get().bufFree(m_data, getCapacity() * (int)sizeof(T));
            int n = a.m_size * (int)sizeof(T);
            m_data = Allocator::get().bufAlloc(n);
            m_capacityAndFlags = n / (int)sizeof(T);
        }
        m_size = a.m_size;
        copy(m_data, a.m_data, m_size);
    }
    // Elements with their own copy code: assign the overlap, construct the rest.  src: reasoned
    HK_FORCE_INLINE void copyFromArray(const hkArray& a, hkTypeIsClass)
    {
        const int n = a.m_size;
        const int oldSize = m_size;
        const int numAssigned = n > oldSize ? oldSize : n;
        if (getCapacity() < n) {
            int capacity = 2 * getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n < capacity ? capacity : n, sizeof(T));
        }
        destruct(m_data + n, oldSize - n);
        copy(m_data, a.m_data, numAssigned);
        copyConstruct(m_data + numAssigned, a.m_data + numAssigned, n - numAssigned);
        m_size = n;
    }
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    static HK_FORCE_INLINE void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    static HK_FORCE_INLINE void copyConstruct(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            new (dst + i) T(src[i]);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbVariableBindingSet : public hkReferencedObject {
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkbBindable(const hkbBindable& other) :
        hkReferencedObject(other), m_variableBindingSet(other.m_variableBindingSet), m_areBindablesCached(false),
        m_hasEnableChanges(false)
    {
    }
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;              // +10
    hkArray<hkbBindable*, hkContainerHeapAllocator> m_cachedBindables;  // +18
    hkBool m_areBindablesCached;                                       // +28
    hkBool m_hasEnableChanges;                                         // +29
};

// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    hkStringPtr();
    // src: PC_PDB_2019 (bound name)
    void setPointerAligned(const char* s);
    const char* cString() const { return reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(m_stringAndFlag) & ~static_cast<uintptr_t>(1)); }
    const char* m_stringAndFlag;
};
class hkbNodeInfo;
// The kinds of behavior nodes.  src: PC_PDB_2019 (enum name); values src: reasoned
enum hkbNodeType { HKB_NODE_TYPE_INVALID = 0 };

// A node of a behavior graph.  src: PC_PDB_2019 (class name, field names and types of 0x1418bb5a0)
class hkbNode : public hkbBindable {
public:
    enum CloneState { CLONE_STATE_DEFAULT = 0, CLONE_STATE_TEMPLATE = 1, CLONE_STATE_CLONE = 2 };
protected:
    // src: PC_PDB_2019 0x1418bb5a0
    hkbNode(const hkbNode& node);
public:
    uint64_t m_userData;          // +30
    hkStringPtr m_name;           // +38
    unsigned short m_id;                              // +40
    hkEnum<CloneState, signed char> m_cloneState;     // +42
    hkEnum<hkbNodeType, unsigned char> m_type;        // +43
    hkbNodeInfo* m_nodeInfo;      // +48
};

// Copies the node; the copy is a clone and the original becomes a template.  src: PC_PDB_2019 0x1418bb5a0
hkbNode::hkbNode(const hkbNode& node) :
    hkbBindable(node), m_userData(node.m_userData), m_id(node.m_id), m_cloneState(CLONE_STATE_CLONE),
    m_type(node.m_type), m_nodeInfo(0)
{
    m_name.setPointerAligned(node.m_name.cString());
    const_cast<hkbNode&>(node).m_cloneState = CLONE_STATE_TEMPLATE;
}
}   // namespace ns_hkbNode_ctor
#pragma pop_macro("HK_FORCE_INLINE")
