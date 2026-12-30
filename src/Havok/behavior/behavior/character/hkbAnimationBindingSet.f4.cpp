// Functions of Havok/behavior/behavior/character/hkbAnimationBindingSet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418784c0  Havok/behavior/behavior/character/hkbAnimationBindingSet.cpp:19
namespace ns_hkbAnimationBindingWithTriggers_dtor {
// src: PC_PDB_2019 0x1418784c0

extern "C" void* hkContainerHeapAllocator_s_alloc[];


class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
    virtual void v1() {}
    virtual void getClassType() {}
    virtual void destroy() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    unsigned short m_memSizeAndFlags;
    short m_referenceCount;

    void removeReference() const {
        if (m_referenceCount != 0) {
            long* p = (long*)&m_memSizeAndFlags;
            long cur, next;
            do {
                cur = *p;
                next = (cur & ~0xffffL) | ((cur - 1) & 0xffffL);
            } while (_InterlockedCompareExchange(p, next, cur) != cur);
            if ((next & 0xffff) == 0) {
                ((hkReferencedObject*)this)->destroy();
            }
        }
    }
};

class hkbAnimationBinding : public hkReferencedObject {
public:
    int m_dummy;
};

template <typename T>
struct hkRefPtr {
    T* m_pntr;
    ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
    void set(T* p) {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = p;
    }
};



struct hkbTrigger {
    unsigned long long m_fields[2];
    hkRefPtr<hkbAnimationBinding> m_event;
};

class hkbAnimationBindingWithTriggers : public hkReferencedObject {
public:
    hkRefPtr<hkbAnimationBinding> m_binding;
    hkArray<hkbTrigger> m_triggers;
    hkStringPtr m_animationPath;

    virtual ~hkbAnimationBindingWithTriggers();
};

hkbAnimationBindingWithTriggers::~hkbAnimationBindingWithTriggers() {
    m_binding.set(0);
}
}   // namespace ns_hkbAnimationBindingWithTriggers_dtor

// @f4 0x141878640  Havok/behavior/behavior/character/hkbAnimationBindingSet.cpp:26
namespace ns_hkbAnimationBindingSet_dtor {
// src: PC_PDB_2019 0x141878640


extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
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

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hkbAnimationBindingSet : public hkReferencedObject {
public:
    virtual ~hkbAnimationBindingSet();
    void clear();
    hkPodArray<uint64_t> m_unk10;                      // +0x10
    hkObjArray<hkRefPtr<hkReferencedObject> > m_unk20; // +0x20
};

hkbAnimationBindingSet::~hkbAnimationBindingSet() {
    clear();
}
}   // namespace ns_hkbAnimationBindingSet_dtor
