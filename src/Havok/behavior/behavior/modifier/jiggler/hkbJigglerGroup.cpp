// Functions of Havok/behavior/behavior/modifier/jiggler/hkbJigglerGroup in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/HkReferencedObject.h"

// @f4 0x141ee5850  Havok/behavior/behavior/modifier/jiggler/hkbJigglerGroup.cpp:46
namespace ns_hkbJigglerGroup_dtor {
struct hkbJigglerGroup;

class hkbBoneIndexArray;
struct hkbJigglerGroup
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    hkbBoneIndexArray* m_boneIndices; // +0x30
};

extern unsigned char hkbJigglerGroup_vftable[];
void hkbBindable_dtor(void*);

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkbJigglerGroup_dtor(hkbJigglerGroup* apArg1)
{
    apArg1->m0 = hkbJigglerGroup_vftable;
    if (apArg1->m_boneIndices != 0)
    {
        HkRemoveReference(apArg1->m_boneIndices);
    }
    apArg1->m_boneIndices = 0;
    hkbBindable_dtor(apArg1);
}
}   // namespace ns_hkbJigglerGroup_dtor

// @f4 0x141ee58c0  Havok/behavior/behavior/modifier/jiggler/hkbJigglerGroup.cpp:50
namespace ns_hkbJigglerGroup_collectBindables {
struct hkbBindableCollector;
struct hkbJigglerGroup;
struct hkbBoneIndexArray;

struct hkbBindableCollector
{
    virtual void collectBindable(void*);
};

struct hkbJigglerGroup
{
    uint8_t pad0[0x30];
    hkbBoneIndexArray* m_boneIndices; // +0x30
};

struct hkbBoneIndexArray
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void collectBindables(hkbBindableCollector*);
};


void hkbJigglerGroup_collectBindables(hkbJigglerGroup* apArg1, hkbBindableCollector& collector)
{
    collector.collectBindable(apArg1);
    if (apArg1->m_boneIndices != 0)
    {
        apArg1->m_boneIndices->collectBindables(&collector);
    }
}
}   // namespace ns_hkbJigglerGroup_collectBindables

// @f4 0x141ee5a10  Havok/behavior/behavior/character/hkbBoneIndexArray.h:23
namespace ns_hkbBoneIndexArray_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbBoneIndexArray_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbBoneIndexArray_operator_new

// @f4 0x141ee5a40  Havok/common/base/types/hkrefptr.inl:73
namespace ns_hkRefPtr_hkbBoneIndexArray_operator_assign {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141ee5a40)

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;

    void hkRefPtr_hkbBoneIndexArray_operator_assign(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call(hkRefPtr* a, const hkRefPtr& b) {
    a->hkRefPtr_hkbBoneIndexArray_operator_assign(b);
}
}   // namespace ns_hkRefPtr_hkbBoneIndexArray_operator_assign

// @f4 0x141ee5af0  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hkbBoneIndexArray_setAndDontIncrementRefCount {

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141ee5af0
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkbBoneIndexArray_setAndDontIncrementRefCount
