// Functions of Havok/behavior/behavior/classes/reflections/hkbEventsFromRangeModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141de2d10
namespace ns_hkbEventRangeDataArray_dtor {
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class __declspec(novtable) hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject() const;   // 18
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable long m_refCountWord;
        struct { uint16_t m_referenceCount; uint16_t m_memSizeAndFlags; };
    };
};
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
template <typename T, typename Allocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    __forceinline ~hkArray() {
        destruct(m_data, m_size);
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
class hkbEventPayload : public hkReferencedObject {};
class hkbEventBase { public: int m_id; int m_pad04; hkRefPtr<hkbEventPayload> m_payload; };
class hkbEventProperty : public hkbEventBase {};
struct hkbEventRangeData {
    float m_upperBound;           // 00
    int m_pad04;
    hkbEventProperty m_event;     // 08 (payload 10)
    int8_t m_eventMode;           // 18
};
class __declspec(novtable) hkbEventRangeDataArray : public hkReferencedObject {
public:
    virtual ~hkbEventRangeDataArray();
    hkArray<hkbEventRangeData, hkContainerHeapAllocator> m_eventData;   // 10
};

// src: PC_PDB_2019 0x141de2d10
hkbEventRangeDataArray::~hkbEventRangeDataArray() {
}
}   // namespace ns_hkbEventRangeDataArray_dtor
