// Functions of Havok/cloth/cloth/operator/bonespaceskin/hclBoneSpaceSkinOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "havok_base.h"
#include "types/hclTransformSetUsage.h"

// @f4 0x141f80260  Havok/cloth/cloth/operator/bonespaceskin/hclBoneSpaceSkinOperatorCpu.cpp:22
namespace ns_hclBoneSpaceSkinOperator_ctor_hclOperatorType {
extern "C" void* hclOperator_vftable;
extern "C" void hkStringPtr_ctor_char(void* self, const char* s);
extern "C" void* hkStringPtr_operator_assign_char(void* self, const char* s);

struct hkStringPtr {
    const char* m_stringAndFlag;
    hkStringPtr(const char* s) { hkStringPtr_ctor_char(this, s); }
    hkStringPtr& operator=(const char* s) { hkStringPtr_operator_assign_char(this, s); return *this; }
};


struct hclOperator {
    virtual void Dummy() {}
    uint32_t m_memSizeAndFlags;
    uint32_t m_pad;
    hkStringPtr m_name;
    int m_type;

    hclOperator(int type) : m_memSizeAndFlags(0xffff0001), m_name(0), m_type(type) {
        ((void**)this)[0] = &hclOperator_vftable;
    }
};

struct hclBoneSpaceDeformer {
    hkArray<uint8_t> m_fourBlendEntries;
    hkArray<uint8_t> m_threeBlendEntries;
    hkArray<uint8_t> m_twoBlendEntries;
    hkArray<uint8_t> m_oneBlendEntries;
    hkArray<uint8_t> m_controlBytes;
    uint64_t m_pad;
};

class hclBoneSpaceSkinOperator : public hclOperator {
public:
    virtual void Dummy() {}
    hkArray<uint16_t> m_transformSubset;
    uint32_t m_outputBufferIndex;
    uint32_t m_transformSetIndex;
    hclBoneSpaceDeformer m_boneSpaceDeformer;

    hclBoneSpaceSkinOperator(int type);
};

hclBoneSpaceSkinOperator::hclBoneSpaceSkinOperator(int type)
    : hclOperator(type)
    , m_outputBufferIndex(0)
    , m_transformSetIndex(0)
{
    m_name = "Skin Operator";
}
}   // namespace ns_hclBoneSpaceSkinOperator_ctor_hclOperatorType

// @f4 0x141f80330  Havok/cloth/cloth/operator/bonespaceskin/hclBoneSpaceSkinOperatorCpu.cpp:27
namespace ns_hclBoneSpaceSkinOperator_dtor {

class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

void hkStringPtr_dtor(void* p) throw();

struct hkStringPtr
{
    ~hkStringPtr() throw();
    void* m_stringAndFlag;
};

struct hclBoneSpaceDeformer
{
    ~hclBoneSpaceDeformer() throw();
    char pad[0x10];
};

struct ByteArray
{
    ~ByteArray() throw()
    {
        count = 0;
        const uint32_t capacity = capacityAndFlags;
        if ((int32_t)capacity >= 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.Free(data, (capacity & 0x3fffffff) * 2);
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }

    void* data;                 // 0x20
    int count;                  // 0x28
    uint32_t capacityAndFlags;  // 0x2c
};

class hclOperator : public hkBaseObject
{
public:
    virtual ~hclOperator() throw() {}

    char pad08[8];
    hkStringPtr name;     // 0x10
    char pad18[8];
};

class hclBoneSpaceSkinOperator : public hclOperator
{
public:
    virtual ~hclBoneSpaceSkinOperator() throw();

    ByteArray array;          // 0x20
    char pad30[8];
    hclBoneSpaceDeformer member;        // 0x38
};

// src: RTTI (class name)
hclBoneSpaceSkinOperator::~hclBoneSpaceSkinOperator() throw()
{
}
}   // namespace ns_hclBoneSpaceSkinOperator_dtor

// @f4 0x141f803c0  Havok/cloth/cloth/operator/bonespaceskin/hclBoneSpaceSkinOperatorCpu.cpp:32
namespace ns_hclBoneSpaceSkinOperator_getTransformSetUsage {
// src: RTTI (hclBoneSpaceSkinOperator) and Havok Cloth's operator shape. Virtual slot 8: registers which transforms
// of the transform set (+0x34) the operator reads: each listed bone index when the subset (+0x20) is non-empty,
// otherwise everything the member at +0x38 describes. Real Havok names unknown.

struct hclTransformSetUsage;
void hclTransformSetUsageTracker_flagTransformRead(hclTransformSetUsage* usage, uint32_t transformSetIndex, uint32_t transformIndex,
                   uint32_t flags);

// src: Havok (hkArray<T>)
template <class T>
struct LocalHkArray
{
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hclBoneSpaceDeformer
{
    void hclBoneSpaceDeformer_flagTransformsRead(hclTransformSetUsage* usage, uint32_t transformSetIndex);
};

// src: RTTI (hclBoneSpaceSkinOperator)
class hclBoneSpaceSkinOperator
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void spuSupported();
    virtual void spuElfsSupported();
    virtual void notifyPreExecution();
    virtual void getBufferUsage();
    virtual void UpdateTransformUsage(hclTransformSetUsage* usage);   // slot 8

    char unk08[0x20 - 0x08];
    LocalHkArray<uint16_t> m_transformSubset;   // 20
    uint32_t m_outputBufferIndex;                                // 30
    uint32_t m_transformSetIndex;                  // 34
    hclBoneSpaceDeformer m_skinning;                  // 38
};

void hclBoneSpaceSkinOperator::UpdateTransformUsage(hclTransformSetUsage* tracker)
{
    const int numTransforms = m_transformSubset.getSize();
    if (numTransforms > 0) {
        for (int i = 0; i < numTransforms; i++)
            hclTransformSetUsageTracker_flagTransformRead(tracker, m_transformSetIndex, m_transformSubset[i], ::hclTransformSetUsage::COMPONENT_TRANSFORM);
    } else {
        m_skinning.hclBoneSpaceDeformer_flagTransformsRead(tracker, m_transformSetIndex);
    }
}
}   // namespace ns_hclBoneSpaceSkinOperator_getTransformSetUsage
