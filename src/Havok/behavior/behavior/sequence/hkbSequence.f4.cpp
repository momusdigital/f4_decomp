// Functions of Havok/behavior/behavior/sequence/hkbSequence in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkbEventSequencedData.h"
#include "types/hkbBoolVariableSequencedData.h"
#include "types/hkbIntVariableSequencedData.h"

// @f4 0x1419cd1d0  Havok/behavior/behavior/sequence/hkbSequence.cpp:43
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbSequence_ctor_2 {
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
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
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
    virtual void deleteThisReferencedObject();

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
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
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

class hkbVariableBindingSet : public hkReferencedObject {
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    uint8_t m_cachedBindables[0x10];                       // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanges;                               // +29
};
// A node of a behavior graph.  src: modding community (Buffout 4 PDB)
class hkbNode : public hkbBindable {
protected:
    // src: PC_PDB_2019 (bound name)
    hkbNode(const hkbNode& other);
public:
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    uint8_t pad40[0x10];
};
// A node that changes the pose or the character.  src: modding community (Buffout 4 PDB)
class hkbModifier : public hkbNode {
protected:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enable(other.m_enable) {}
public:
    bool m_enable;          // +50
};
// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    HK_FORCE_INLINE hkVector4f() {}
    HK_FORCE_INLINE hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    HK_FORCE_INLINE void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    HK_FORCE_INLINE void reserve(int n)
    {
        if (getCapacity() < n)
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n, sizeof(T));
    }
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), &m_data, sizeof(T));
        m_data[m_size++] = t;
    }
    // Assigns the overlapping elements and copy-constructs the rest.  src: reasoned
    HK_FORCE_INLINE hkArray& operator=(const hkArray& a)
    {
        const int n = a.m_size;
        const int numAssigned = n > m_size ? m_size : n;
        if (getCapacity() < n) {
            int capacity = 2 * getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n < capacity ? capacity : n, sizeof(T));
        }
        copy(m_data, a.m_data, numAssigned);
        copyConstruct(m_data + numAssigned, a.m_data + numAssigned, n - numAssigned);
        m_size = n;
        return *this;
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
class hkbRealVariableSequencedData : public hkReferencedObject {
};
class hkbSequenceStringData : public hkReferencedObject {
};
class hkbSymbolIdMap : public hkReferencedObject {
};

// Plays sequences of events and variable values.  src: PC_PDB_2019 (class name, field names and types)
class hkbSequence : public hkbModifier {
protected:
    // src: PC_PDB_2019 0x1419cd1d0
    hkbSequence(const hkbSequence& seq);
public:
    hkArray<hkbEventSequencedData*, hkContainerHeapAllocator> m_eventSequencedData;                // +58
    hkArray<hkbRealVariableSequencedData*, hkContainerHeapAllocator> m_realVariableSequencedData;  // +68
    hkArray<hkbBoolVariableSequencedData*, hkContainerHeapAllocator> m_boolVariableSequencedData;  // +78
    hkArray<hkbIntVariableSequencedData*, hkContainerHeapAllocator> m_intVariableSequencedData;    // +88
    int m_enableEventId;                                                                         // +98
    int m_disableEventId;                                                                        // +9C
    hkRefPtr<hkbSequenceStringData> m_stringData;                                                // +A0
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;                                                    // +A8
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;                                                       // +B0
    hkArray<int, hkContainerHeapAllocator> m_nextSampleEvents;                                 // +B8
    hkArray<int, hkContainerHeapAllocator> m_nextSampleReals;                                  // +C8
    hkArray<int, hkContainerHeapAllocator> m_nextSampleBools;                                  // +D8
    hkArray<int, hkContainerHeapAllocator> m_nextSampleInts;                                   // +E8
    float m_time;                                                                                // +F8
    hkBool m_isEnabled;                                                                          // +FC
};

// Copies the sequence and shares its sequenced data.  src: PC_PDB_2019 0x1419cd1d0
hkbSequence::hkbSequence(const hkbSequence& seq) :
    hkbModifier(seq), m_enableEventId(seq.m_enableEventId), m_disableEventId(seq.m_disableEventId),
    m_stringData(seq.m_stringData), m_variableIdMap(seq.m_variableIdMap), m_eventIdMap(seq.m_eventIdMap),
    m_time(0.0f), m_isEnabled(false)
{
    const int numEvent = seq.m_eventSequencedData.getSize();
    for (int i = 0; i < numEvent; i++) {
        hkbEventSequencedData* data = seq.m_eventSequencedData[i];
        m_eventSequencedData.pushBack(data);
        data->addReference();
    }
    const int numRealVariable = seq.m_realVariableSequencedData.getSize();
    for (int i = 0; i < numRealVariable; i++) {
        hkbRealVariableSequencedData* data = seq.m_realVariableSequencedData[i];
        m_realVariableSequencedData.pushBack(data);
        data->addReference();
    }
    const int numBoolVariable = seq.m_boolVariableSequencedData.getSize();
    for (int i = 0; i < numBoolVariable; i++) {
        hkbBoolVariableSequencedData* data = seq.m_boolVariableSequencedData[i];
        m_boolVariableSequencedData.pushBack(data);
        data->addReference();
    }
    const int numIntVariable = seq.m_intVariableSequencedData.getSize();
    for (int i = 0; i < numIntVariable; i++) {
        hkbIntVariableSequencedData* data = seq.m_intVariableSequencedData[i];
        m_intVariableSequencedData.pushBack(data);
        data->addReference();
    }
}
}   // namespace ns_hkbSequence_ctor_2
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1419cd5d0  Havok/behavior/behavior/sequence/hkbSequence.cpp:102
namespace ns_hkbSequence_dtor {

extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};


template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hkbNode : public hkReferencedObject {
public:
    virtual ~hkbNode();
    uint8_t unk10[0x48];
};

class hkbSequence : public hkbNode {
public:
    virtual ~hkbSequence();

    hkPodArray<hkReferencedObject*> m_eventSequencedData;
    hkPodArray<hkReferencedObject*> m_realVariableSequencedData;
    hkPodArray<hkReferencedObject*> m_boolVariableSequencedData;
    hkPodArray<hkReferencedObject*> m_intVariableSequencedData;
    uint64_t unk98;
    hkRefPtr<hkReferencedObject> m_stringData;
    hkRefPtr<hkReferencedObject> m_variableIdMap;
    hkRefPtr<hkReferencedObject> m_eventIdMap;
    hkPodArray<int32_t> m_nextSampleEvents;
    hkPodArray<int32_t> m_nextSampleReals;
    hkPodArray<int32_t> m_nextSampleBools;
    hkPodArray<int32_t> m_nextSampleInts;
};

// src: PC_PDB_2019 0x1419cd5d0
hkbSequence::~hkbSequence() {
    for (int i = 0; i < m_eventSequencedData.m_size; ++i) {
        m_eventSequencedData.m_data[i]->removeReference();
    }
    for (int i = 0; i < m_realVariableSequencedData.m_size; ++i) {
        m_realVariableSequencedData.m_data[i]->removeReference();
    }
    for (int i = 0; i < m_boolVariableSequencedData.m_size; ++i) {
        m_boolVariableSequencedData.m_data[i]->removeReference();
    }
    for (int i = 0; i < m_intVariableSequencedData.m_size; ++i) {
        m_intVariableSequencedData.m_data[i]->removeReference();
    }
}
}   // namespace ns_hkbSequence_dtor
