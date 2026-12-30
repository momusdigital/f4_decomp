// Functions of Havok/behavior/behavior/generator/blender/hkbBlenderGeneratorChild in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <cstdint>
#include "shared/HkReferencedObject.h"

// @f4 0x1419b9c60  Havok/behavior/behavior/generator/blender/hkbBlenderGeneratorChild.cpp:42
namespace ns_hkbBlenderGeneratorChild_dtor {
struct hkbBlenderGeneratorChild;

class hkbBoneWeightArray;
struct hkbBlenderGeneratorChild
{
    void* m0; // +0x0
    uint8_t pad8[0x30];
    hkbBoneWeightArray* m_boneWeights; // +0x38
};

extern unsigned char hkbBlenderGeneratorChild_vftable[];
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

void hkbBlenderGeneratorChild_dtor(hkbBlenderGeneratorChild* apArg1)
{
    apArg1->m0 = hkbBlenderGeneratorChild_vftable;
    if (apArg1->m_boneWeights != 0)
    {
        HkRemoveReference(apArg1->m_boneWeights);
    }
    apArg1->m_boneWeights = 0;
    hkbBindable_dtor(apArg1);
}
}   // namespace ns_hkbBlenderGeneratorChild_dtor

// @f4 0x1419b9cd0  Havok/behavior/behavior/generator/blender/hkbBlenderGeneratorChild.cpp:46
namespace ns_hkbBlenderGeneratorChild_collectBindables {
struct hkbBindableCollector;
struct hkbBlenderGeneratorChild;
struct hkbBoneWeightArray;

struct hkbBindableCollector
{
    virtual void collectBindable(void*);
};

struct hkbBlenderGeneratorChild
{
    uint8_t pad0[0x38];
    hkbBoneWeightArray* m_boneWeights; // +0x38
};

struct hkbBoneWeightArray
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void collectBindables(hkbBindableCollector*);
};


void hkbBlenderGeneratorChild_collectBindables(hkbBlenderGeneratorChild* apArg1, hkbBindableCollector& collector)
{
    collector.collectBindable(apArg1);
    if (apArg1->m_boneWeights != 0)
    {
        apArg1->m_boneWeights->collectBindables(&collector);
    }
}
}   // namespace ns_hkbBlenderGeneratorChild_collectBindables

// @f4 0x1419b9ec0  Havok/common/base/types/hkrefptr.inl:73
// src: PC_PDB_2019 0x14165cd30 (twin 0x1419b9ec0)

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

    void hkRefPtr_hkbBoneWeightArray_operator_assign(const hkRefPtr& rp) {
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
    a->hkRefPtr_hkbBoneWeightArray_operator_assign(b);
}
