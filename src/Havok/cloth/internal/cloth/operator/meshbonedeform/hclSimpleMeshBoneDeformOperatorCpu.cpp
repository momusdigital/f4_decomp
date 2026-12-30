// Functions of Havok/cloth/internal/cloth/operator/meshbonedeform/hclSimpleMeshBoneDeformOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hclTransformSetUsageTracker.h"

// @f4 0x141ebc6b0  Havok/cloth/internal/cloth/operator/meshbonedeform/hclSimpleMeshBoneDeformOperatorCpu.cpp:24
namespace ns_hclSimpleMeshBoneDeformOperator_ctor_hclSimpleMeshBoneDeformOperatorCpu {
// src: PC_PDB_2019 0x141ebc6b0

struct hkStringPtr {
    const char* m_ptr;
};

extern "C" {
void hkStringPtr_ctor_char(hkStringPtr* self, const char* text);
hkStringPtr& hkStringPtr_operator_assign_char(hkStringPtr* self, const char* text);
}

struct hkArray {
    void*   m_data;
    int     m_size;
    int     m_capacity;
    hkArray() : m_data(nullptr), m_size(0), m_capacity(static_cast<int>(0x80000000u)) {}
};


class hclOperator : public hkReferencedObject {
public:
    hkStringPtr m_name;
    int         m_field18;
    hclOperator() { hkStringPtr_ctor_char(&m_name, nullptr); m_field18 = 0x11; }
    virtual void op() {}
};

class hclSimpleMeshBoneDeformOperator : public hclOperator {
public:
    unsigned int m_inputBufferIdx;
    unsigned int m_outputTransformSetIdx;
    hkArray m_triangleBonePairs;
    hkArray m_localBoneTransforms;
    hclSimpleMeshBoneDeformOperator(int initTag);
    virtual void deform() {}
};

// src: PC_PDB_2019 0x141ebc6b0
hclSimpleMeshBoneDeformOperator::hclSimpleMeshBoneDeformOperator(int)
{
    hkStringPtr_operator_assign_char(&m_name, "Mesh Bone Deform");
}
}   // namespace ns_hclSimpleMeshBoneDeformOperator_ctor_hclSimpleMeshBoneDeformOperatorCpu

// @f4 0x141ebc730  Havok/cloth/internal/cloth/operator/meshbonedeform/hclSimpleMeshBoneDeformOperatorCpu.cpp:29
class hclSimpleMeshBoneDeformOperator;

unsigned int hclSimpleMeshBoneDeformOperator_spuElfsSupported(const hclSimpleMeshBoneDeformOperator*)
{
    return 0x1u;
}

// @f4 0x141ebc740  Havok/cloth/internal/cloth/operator/meshbonedeform/hclSimpleMeshBoneDeformOperatorCpu.cpp:34
// hclSimpleMeshBoneDeformOperator_spuSupported - hclSimpleMeshBoneDeformOperator, virtual function slot 4 (RTTI).
// Checks the bone index stored on the deformer against the per-bone limits.

struct TargetBone {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
};

struct BoneSource {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    TargetBone** bones;
};

struct SimpleMeshBoneDeformOperator {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    int32_t boneIndex;
};

uint8_t* hclSimpleMeshBoneDeformOperator_spuSupported(SimpleMeshBoneDeformOperator* self, uint8_t* out, BoneSource* source)
{
    int32_t index = self->boneIndex;
    TargetBone** bones = source->bones;
    TargetBone* bone = bones[index];
    if (bone->unk18 > 0x400u) {
        *out = 0;
        return out;
    }
    *out = (uint8_t)(bone->unk30 <= 0x400u);
    return out;
}

// @f4 0x141ebc780  Havok/cloth/internal/cloth/operator/meshbonedeform/hclSimpleMeshBoneDeformOperatorCpu.cpp:137
struct Object;

struct Object
{
	char pad00[0x20];
	unsigned int u20;
};

void hclBufferUsageTracker_flagTrianglesRead(unsigned __int64, unsigned int);
void hclBufferUsageTracker_flagAllVerticesRead(unsigned __int64, unsigned int, unsigned int);

void hclSimpleMeshBoneDeformOperator_getBufferUsage(Object* apThis, unsigned __int64 auiArg1)
{
	hclBufferUsageTracker_flagTrianglesRead(auiArg1, apThis->u20);
	hclBufferUsageTracker_flagAllVerticesRead(auiArg1, apThis->u20, 0);
}

// @f4 0x141ebc7c0  Havok/cloth/internal/cloth/operator/meshbonedeform/hclSimpleMeshBoneDeformOperatorCpu.cpp:144
namespace ns_hclSimpleMeshBoneDeformOperator_getTransformSetUsage {
struct hclTransformSetUsage
{
    enum Component
    {
        unknown000 = 0
    };
};


struct TriangleBonePair
{
    uint16_t m_boneOffset;
    uint8_t unknown002[0x2];
};

struct hclSimpleMeshBoneDeformOperator
{
    uint8_t unknown000[0x24];
    uint32_t m_outputTransformSetIdx;
    TriangleBonePair* entries;
    int32_t count;
};

void hclSimpleMeshBoneDeformOperator_getTransformSetUsage(const hclSimpleMeshBoneDeformOperator* object, hclTransformSetUsageTracker& tracker)
{
    int64_t count = object->count;
    for (int64_t index = 0; index < count; ++index)
    {
        tracker.flagTransformWritten(object->m_outputTransformSetIdx, object->entries[index].m_boneOffset >> 6, (hclTransformSetUsage::Component)0);
    }
}
}   // namespace ns_hclSimpleMeshBoneDeformOperator_getTransformSetUsage
