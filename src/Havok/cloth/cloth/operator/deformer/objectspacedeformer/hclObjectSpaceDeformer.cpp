// Functions of Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hclTransformSetUsageTracker.h"
#include "types/hclBufferUsageTracker.h"

// @f4 0x141fb2930  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cpp:24
namespace ns_hclObjectSpaceDeformer_flagVerticesWritten {
// src: PC_PDB_2019 0x141fb2930
namespace hclBufferUsage {
    enum Component {
        COMPONENT_POSITION = 0
    };
}


struct FourBlendEntryBlock {
    unsigned short m_vertexIndices[16];
    char m_rest[0xe0 - 32];
};

struct Entry5 {
    unsigned short m_vertexIndices[16];
    char m_rest[0xb0 - 32];
};

struct Entry8 {
    unsigned short m_vertexIndices[16];
    char m_rest[0x80 - 32];
};

struct Entry16 {
    unsigned short m_vertexIndices[16];
    char m_rest[0x40 - 32];
};

class hclObjectSpaceDeformer {
public:
    void flagVerticesWritten(hclBufferUsageTracker& tracker, unsigned int bufferIndex, hclBufferUsage::Component component) const;

    FourBlendEntryBlock* m_entries4Data;
    int m_entries4Size;
    int m_entries4Cap;
    Entry5* m_entries5Data;
    int m_entries5Size;
    int m_entries5Cap;
    Entry8* m_entries8Data;
    int m_entries8Size;
    int m_entries8Cap;
    Entry16* m_entries16Data;
    int m_entries16Size;
    int m_entries16Cap;
};

void hclObjectSpaceDeformer::flagVerticesWritten(hclBufferUsageTracker& tracker, unsigned int bufferIndex, hclBufferUsage::Component component) const {
    for (int i = 0; i < m_entries4Size; ++i) {
        for (int j = 0; j < 16; ++j) {
            tracker.flagVertexWritten(bufferIndex, m_entries4Data[i].m_vertexIndices[j], component);
        }
    }
    for (int i = 0; i < m_entries5Size; ++i) {
        for (int j = 0; j < 16; ++j) {
            tracker.flagVertexWritten(bufferIndex, m_entries5Data[i].m_vertexIndices[j], component);
        }
    }
    for (int i = 0; i < m_entries8Size; ++i) {
        for (int j = 0; j < 16; ++j) {
            tracker.flagVertexWritten(bufferIndex, m_entries8Data[i].m_vertexIndices[j], component);
        }
    }
    for (int i = 0; i < m_entries16Size; ++i) {
        for (int j = 0; j < 16; ++j) {
            tracker.flagVertexWritten(bufferIndex, m_entries16Data[i].m_vertexIndices[j], component);
        }
    }
}
}   // namespace ns_hclObjectSpaceDeformer_flagVerticesWritten

// @f4 0x141fb2ac0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cpp:77
namespace ns_hclObjectSpaceDeformer_flagTransformsRead {
// src: PC_PDB_2019 0x141fb2ac0
namespace hclTransformSetUsage {
    enum Component {
        COMPONENT_TRANSFORM = 0
    };
}


struct Entry4 {
    unsigned short m_vertexIndices[16];
    unsigned short m_transformIndices[64];
    char m_rest[0xe0 - 32 - 128];
};

struct Entry3 {
    unsigned short m_vertexIndices[16];
    unsigned short m_transformIndices[48];
    char m_rest[0xb0 - 32 - 96];
};

struct Entry2 {
    unsigned short m_vertexIndices[16];
    unsigned short m_transformIndices[32];
    char m_rest[0x80 - 32 - 64];
};

struct Entry1 {
    unsigned short m_vertexIndices[16];
    unsigned short m_transformIndices[16];
};

class hclObjectSpaceDeformer {
public:
    void flagTransformsRead(hclTransformSetUsageTracker& tracker, unsigned int transformSetIndex) const;

    Entry4* m_entries4Data;
    int m_entries4Size;
    int m_entries4Cap;
    Entry3* m_entries3Data;
    int m_entries3Size;
    int m_entries3Cap;
    Entry2* m_entries2Data;
    int m_entries2Size;
    int m_entries2Cap;
    Entry1* m_entries1Data;
    int m_entries1Size;
    int m_entries1Cap;
};

void hclObjectSpaceDeformer::flagTransformsRead(hclTransformSetUsageTracker& tracker, unsigned int tsetIndex) const {
    for (int i = 0; i < m_entries4Size; ++i) {
        for (int j = 0; j < 64; ++j) {
            tracker.flagTransformRead(tsetIndex, m_entries4Data[i].m_transformIndices[j], hclTransformSetUsage::COMPONENT_TRANSFORM);
        }
    }
    for (int i = 0; i < m_entries3Size; ++i) {
        for (int j = 0; j < 48; ++j) {
            tracker.flagTransformRead(tsetIndex, m_entries3Data[i].m_transformIndices[j], hclTransformSetUsage::COMPONENT_TRANSFORM);
        }
    }
    for (int i = 0; i < m_entries2Size; ++i) {
        for (int j = 0; j < 32; ++j) {
            tracker.flagTransformRead(tsetIndex, m_entries2Data[i].m_transformIndices[j], hclTransformSetUsage::COMPONENT_TRANSFORM);
        }
    }
    for (int i = 0; i < m_entries1Size; ++i) {
        for (int j = 0; j < 16; ++j) {
            tracker.flagTransformRead(tsetIndex, m_entries1Data[i].m_transformIndices[j], hclTransformSetUsage::COMPONENT_TRANSFORM);
        }
    }
}
}   // namespace ns_hclObjectSpaceDeformer_flagTransformsRead

// @f4 0x141fb2c50  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cpp:129
namespace ns_hclObjectSpaceDeformer_buildCompositeMatricesCpu {
// src: PC_PDB_2019 0x141fb2c50

class hclObjectSpaceDeformer {
public:
    static void __cdecl _buildCompositeMatricesCpu(
        const hkMatrix4f& meshFromWorld,
        const hkMatrix4f* __restrict transforms,
        const hkMatrix4f* __restrict bindPoseInverseTransforms,
        hkUint32 numInputTransforms,
        hkMatrix4f* __restrict compositeOut);
};

void __cdecl hclObjectSpaceDeformer::_buildCompositeMatricesCpu(
    const hkMatrix4f& meshFromWorld,
    const hkMatrix4f* __restrict transforms,
    const hkMatrix4f* __restrict bindPoseInverseTransforms,
    hkUint32 numInputTransforms,
    hkMatrix4f* __restrict compositeOut)
{
    const int numBlocks = static_cast<hkUint16>(numInputTransforms >> 4);
    for (hkUint16 i = 0; i < numBlocks; ++i) {
        hkMath::prefetch128(transforms + 16);
        hkMath::prefetch128(transforms + 18);
        hkMath::prefetch128(transforms + 20);
        hkMath::prefetch128(transforms + 22);
        hkMath::prefetch128(transforms + 24);
        hkMath::prefetch128(transforms + 26);
        hkMath::prefetch128(transforms + 28);
        hkMath::prefetch128(transforms + 30);
        hkMath::prefetch128(bindPoseInverseTransforms + 16);
        hkMath::prefetch128(bindPoseInverseTransforms + 18);
        hkMath::prefetch128(bindPoseInverseTransforms + 20);
        hkMath::prefetch128(bindPoseInverseTransforms + 22);
        hkMath::prefetch128(bindPoseInverseTransforms + 24);
        hkMath::prefetch128(bindPoseInverseTransforms + 26);
        hkMath::prefetch128(bindPoseInverseTransforms + 28);
        hkMath::prefetch128(bindPoseInverseTransforms + 30);
        hkMath::prefetch128(compositeOut + 16);
        hkMath::prefetch128(compositeOut + 18);
        hkMath::prefetch128(compositeOut + 20);
        hkMath::prefetch128(compositeOut + 22);
        hkMath::prefetch128(compositeOut + 24);
        hkMath::prefetch128(compositeOut + 26);
        hkMath::prefetch128(compositeOut + 28);
        hkMath::prefetch128(compositeOut + 30);

        hkMatrix4f temp1, temp2, temp3, temp4, temp5, temp6, temp7, temp8, temp9, temp10, temp11, temp12, temp13, temp14, temp15, temp16;
        temp1.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp2.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp3.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp4.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp5.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp6.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp7.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp8.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp9.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp10.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp11.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp12.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp13.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp14.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp15.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        temp16.setMulAffine(*transforms++, *bindPoseInverseTransforms++);


        (compositeOut++)->setMulAffine(meshFromWorld, temp1);
        (compositeOut++)->setMulAffine(meshFromWorld, temp2);
        (compositeOut++)->setMulAffine(meshFromWorld, temp3);
        (compositeOut++)->setMulAffine(meshFromWorld, temp4);
        (compositeOut++)->setMulAffine(meshFromWorld, temp5);
        (compositeOut++)->setMulAffine(meshFromWorld, temp6);
        (compositeOut++)->setMulAffine(meshFromWorld, temp7);
        (compositeOut++)->setMulAffine(meshFromWorld, temp8);
        (compositeOut++)->setMulAffine(meshFromWorld, temp9);
        (compositeOut++)->setMulAffine(meshFromWorld, temp10);
        (compositeOut++)->setMulAffine(meshFromWorld, temp11);
        (compositeOut++)->setMulAffine(meshFromWorld, temp12);
        (compositeOut++)->setMulAffine(meshFromWorld, temp13);
        (compositeOut++)->setMulAffine(meshFromWorld, temp14);
        (compositeOut++)->setMulAffine(meshFromWorld, temp15);
        (compositeOut++)->setMulAffine(meshFromWorld, temp16);

    }

    const int rem = static_cast<int>(numInputTransforms & 0xf);
    for (int i = 0; i < rem; ++i) {
        hkMath::prefetch128(transforms + 1);
        hkMath::prefetch128(bindPoseInverseTransforms + 1);
        hkMatrix4f temp;
        temp.setMulAffine(*transforms++, *bindPoseInverseTransforms++);
        (compositeOut++)->setMulAffine(meshFromWorld, temp);
    }
}
}   // namespace ns_hclObjectSpaceDeformer_buildCompositeMatricesCpu

// @f4 0x141fb4ca0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cpp:210
// src: PC_PDB_2019 0x141fb4ca0

class hclObjectSpaceDeformer {
public:
    static void __cdecl _buildCompositeMatricesSubsetCpu(
        const hkMatrix4f& meshFromWorld,
        const hkMatrix4f* __restrict transforms,
        const hkUint16* __restrict transformSetIndices,
        const hkMatrix4f* __restrict bindPoseInverseTransforms,
        hkUint32 numInputSubsetTransforms,
        hkMatrix4f* __restrict compositeOut);
};

void __cdecl hclObjectSpaceDeformer::_buildCompositeMatricesSubsetCpu(
    const hkMatrix4f& meshFromWorld,
    const hkMatrix4f* __restrict transforms,
    const hkUint16* __restrict transformSetIndices,
    const hkMatrix4f* __restrict bindPoseInverseTransforms,
    hkUint32 numInputSubsetTransforms,
    hkMatrix4f* __restrict compositeOut)
{
    const hkUint16 numBlocks = static_cast<hkUint16>(numInputSubsetTransforms >> 4);
    for (hkUint16 i = 0; i < numBlocks; ++i) {
        hkMath::prefetch128(bindPoseInverseTransforms + 16);
        hkMath::prefetch128(bindPoseInverseTransforms + 18);
        hkMath::prefetch128(bindPoseInverseTransforms + 20);
        hkMath::prefetch128(bindPoseInverseTransforms + 22);
        hkMath::prefetch128(bindPoseInverseTransforms + 24);
        hkMath::prefetch128(bindPoseInverseTransforms + 26);
        hkMath::prefetch128(bindPoseInverseTransforms + 28);
        hkMath::prefetch128(bindPoseInverseTransforms + 30);
        hkMath::prefetch128(compositeOut + 16);
        hkMath::prefetch128(compositeOut + 18);
        hkMath::prefetch128(compositeOut + 20);
        hkMath::prefetch128(compositeOut + 22);
        hkMath::prefetch128(compositeOut + 24);
        hkMath::prefetch128(compositeOut + 26);
        hkMath::prefetch128(compositeOut + 28);
        hkMath::prefetch128(compositeOut + 30);

        hkMatrix4f temp1, temp2, temp3, temp4, temp5, temp6, temp7, temp8, temp9, temp10, temp11, temp12, temp13, temp14, temp15, temp16;
        temp1.setMulAffine(transforms[*transformSetIndices++], *bindPoseInverseTransforms++);
        temp2.setMulAffine(transforms[*transformSetIndices++], *bindPoseInverseTransforms++);
        temp3.setMulAffine(transforms[*transformSetIndices++], *bindPoseInverseTransforms++);
        temp4.setMulAffine(transforms[*transformSetIndices++], *bindPoseInverseTransforms++);
        temp5.setMulAffine(transforms[*transformSetIndices++], *bindPoseInverseTransforms++);
        temp6.setMulAffine(transforms[*transformSetIndices++], *bindPoseInverseTransforms++);
        temp7.setMulAffine(transforms[*transformSetIndices++], *bindPoseInverseTransforms++);
        temp8.setMulAffine(transforms[*transformSetIndices++], *bindPoseInverseTransforms++);
        temp9.setMulAffine(transforms[*transformSetIndices++], *bindPoseInverseTransforms++);
        temp10.setMulAffine(transforms[*transformSetIndices++], *bindPoseInverseTransforms++);
        temp11.setMulAffine(transforms[*transformSetIndices++], *bindPoseInverseTransforms++);
        temp12.setMulAffine(transforms[*transformSetIndices++], *bindPoseInverseTransforms++);
        temp13.setMulAffine(transforms[*transformSetIndices++], *bindPoseInverseTransforms++);
        temp14.setMulAffine(transforms[*transformSetIndices++], *bindPoseInverseTransforms++);
        temp15.setMulAffine(transforms[*transformSetIndices++], *bindPoseInverseTransforms++);
        temp16.setMulAffine(transforms[*transformSetIndices++], *bindPoseInverseTransforms++);

        (compositeOut++)->setMulAffine(meshFromWorld, temp1);
        (compositeOut++)->setMulAffine(meshFromWorld, temp2);
        (compositeOut++)->setMulAffine(meshFromWorld, temp3);
        (compositeOut++)->setMulAffine(meshFromWorld, temp4);
        (compositeOut++)->setMulAffine(meshFromWorld, temp5);
        (compositeOut++)->setMulAffine(meshFromWorld, temp6);
        (compositeOut++)->setMulAffine(meshFromWorld, temp7);
        (compositeOut++)->setMulAffine(meshFromWorld, temp8);
        (compositeOut++)->setMulAffine(meshFromWorld, temp9);
        (compositeOut++)->setMulAffine(meshFromWorld, temp10);
        (compositeOut++)->setMulAffine(meshFromWorld, temp11);
        (compositeOut++)->setMulAffine(meshFromWorld, temp12);
        (compositeOut++)->setMulAffine(meshFromWorld, temp13);
        (compositeOut++)->setMulAffine(meshFromWorld, temp14);
        (compositeOut++)->setMulAffine(meshFromWorld, temp15);
        (compositeOut++)->setMulAffine(meshFromWorld, temp16);
    }

    const int rem = static_cast<int>(numInputSubsetTransforms & 0xf);
    for (int i = 0; i < rem; ++i) {
        hkMath::prefetch128(bindPoseInverseTransforms + 1);
        hkMatrix4f temp;
        temp.setMulAffine(transforms[*transformSetIndices++], *bindPoseInverseTransforms++);
        (compositeOut++)->setMulAffine(meshFromWorld, temp);
    }
}
