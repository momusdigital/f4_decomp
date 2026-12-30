// Functions of Havok/cloth/cloth/operator/skin/hclSkinOperatorCpu in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <windows.h>
#include "shared/hclOperator.h"
#include "fields/hclSkinOperator.h"
#include "types/hclBufferUsageTracker.h"
#include "types/hclVectorBuffer.h"

// @f4 0x141e36a60  Havok/cloth/cloth/operator/skin/hclSkinOperatorCpu.cpp:24
// src: PC_PDB_2019 0x141e36a60 (declaration types; members are read and written at byte offsets)

extern uint8_t hclOperator_vftable[];
extern uint8_t hclSkinOperator_vftable[];
extern uint8_t str_Skin_Operator[];
uint8_t* hkStringPtr_ctor_char(uint8_t*, uint8_t*);
uint8_t* hkStringPtr_operator_assign_char(uint8_t*, uint8_t*);

uint64_t hclSkinOperator_ctor(uint8_t* self)
{
    ((fields::hclSkinOperator *)self)->m_memSizeAndRefCount = 0xffff0001u;
    *(uint64_t*)(self) = (uint64_t)hclOperator_vftable;
    hkStringPtr_ctor_char((self + 0x10), 0);
    ((fields::hclSkinOperator *)self)->m_type_m_storage = 8;
    *(uint64_t*)(self) = (uint64_t)hclSkinOperator_vftable;
    ((uint16_t*)((uint8_t*)(self + 0x2c) + 2))[0] = (uint16_t)0x8000; ((uint16_t*)(self + 0x2c))[0] = (uint16_t)0x0;
    *(uint64_t *)&((fields::hclSkinOperator *)self)->m_boneInfluences_m_data = (uint64_t)0;
    *(uint32_t *)&((fields::hclSkinOperator *)self)->m_boneInfluences_m_size = 0;
    *(uint64_t *)&((fields::hclSkinOperator *)self)->m_boneInfluenceStartPerVertex_m_data = (uint64_t)0;
    *(uint32_t *)&((fields::hclSkinOperator *)self)->m_boneInfluenceStartPerVertex_m_size = 0;
    ((uint16_t*)((uint8_t*)(self + 0x3c) + 2))[0] = (uint16_t)0x8000; ((uint16_t*)(self + 0x3c))[0] = (uint16_t)0x0;
    *(uint64_t *)&((fields::hclSkinOperator *)self)->m_boneFromSkinMeshTransforms_m_data = (uint64_t)0;
    *(uint32_t *)&((fields::hclSkinOperator *)self)->m_boneFromSkinMeshTransforms_m_size = 0;
    *(uint32_t *)&((fields::hclSkinOperator *)self)->m_boneFromSkinMeshTransforms_m_capacityAndFlags = 0x80000000u;
    *(uint64_t *)&((fields::hclSkinOperator *)self)->m_usedBoneGroupIds_m_data = (uint64_t)0;
    *(uint32_t *)&((fields::hclSkinOperator *)self)->m_usedBoneGroupIds_m_size = 0;
    ((uint16_t*)(self + 0x5c))[0] = (uint16_t)0x0; ((uint16_t*)((uint8_t*)(self + 0x5c) + 2))[0] = (uint16_t)0x8000;
    *(uint64_t*)(self + 0x64) = (uint64_t)0;
    ((fields::hclSkinOperator *)self)->m_transformSetIndex = 0;
    hkStringPtr_operator_assign_char((self + 0x10), str_Skin_Operator);
    *(uint32_t*)(self + 0x60) = 0x1010101;
    return (uint64_t)self;
}

// @f4 0x141e36c30  Havok/cloth/cloth/operator/skin/hclSkinOperatorCpu.cpp:38
class hclSkinOperator;

unsigned int hclSkinOperator_spuElfsSupported(const hclSkinOperator*)
{
    return 0x1u;
}

// @f4 0x141e36c40  Havok/cloth/cloth/operator/skin/hclSkinOperatorCpu.cpp:43
unsigned char* hclSkinOperator_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}

// @f4 0x141e36c50  Havok/cloth/cloth/operator/skin/hclSkinOperatorCpu.cpp:252
namespace ns_hclSkinOperator_getBufferUsage {
struct hclBufferUsage {
    enum Component : int { POSITION, NORMAL, TANGENT, BITANGENT };
};



class hclSkinOperator : public hclOperator {
public:
    virtual void getBufferUsage(hclBufferUsageTracker&) const;

private:
    struct BoneInfluence {
        hkUint16 m_boneIndex;
        hkUint16 m_weight;
    };

    hkArray<BoneInfluence> m_boneInfluences;
    hkArray<hkUint16> m_boneInfluenceStartPerVertex;
    hkArray<hkUint16> m_transformSubset;
    hkArray<hkMatrix4f> m_inverseBindPose;
    hkBool m_skinPositions;
    hkBool m_skinNormals;
    hkBool m_skinTangents;
    hkBool m_skinBitangents;
    unsigned int m_inputBufferIdx;
    unsigned int m_outputBufferIdx;
    unsigned int m_transformSetIndex;
    hkUint16 m_startVertex;
    hkUint16 m_endVertex;
};

// src: PC_PDB_2019 0x141e36c50
void hclSkinOperator::getBufferUsage(hclBufferUsageTracker& tracker) const
{
    for (hkUint16 vertex = m_startVertex; vertex < m_endVertex + 1; ++vertex) {
        const hkLong offset = static_cast<hkLong>(vertex) - m_startVertex;
        const hkUint16* influenceStarts = m_boneInfluenceStartPerVertex.begin();
        const int influenceCount = influenceStarts[offset + 1] - influenceStarts[offset];
        if (influenceCount == 0)
            continue;
        if (m_skinPositions) {
            tracker.flagVertexRead(m_inputBufferIdx, vertex, hclBufferUsage::POSITION);
            tracker.flagVertexWritten(m_outputBufferIdx, vertex, hclBufferUsage::POSITION);
        }
        if (m_skinNormals) {
            tracker.flagVertexRead(m_inputBufferIdx, vertex, hclBufferUsage::NORMAL);
            tracker.flagVertexWritten(m_outputBufferIdx, vertex, hclBufferUsage::NORMAL);
        }
        if (m_skinTangents) {
            tracker.flagVertexRead(m_inputBufferIdx, vertex, hclBufferUsage::TANGENT);
            tracker.flagVertexWritten(m_outputBufferIdx, vertex, hclBufferUsage::TANGENT);
        }
        if (m_skinBitangents) {
            tracker.flagVertexRead(m_inputBufferIdx, vertex, hclBufferUsage::BITANGENT);
            tracker.flagVertexWritten(m_outputBufferIdx, vertex, hclBufferUsage::BITANGENT);
        }
    }
}
}   // namespace ns_hclSkinOperator_getBufferUsage

// @f4 0x141e36d80  Havok/cloth/cloth/operator/skin/hclSkinOperatorCpu.cpp:295
namespace ns_hclSkinOperator_getTransformSetUsage {
struct hclSkinOperator
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_name;
    uint64_t unk18;
    uint8_t* m_boneInfluences_m_data;
    int m_boneInfluences_m_size;
    uint32_t m_boneInfluences_m_capacityAndFlags;
    uint64_t m_boneInfluenceStartPerVertex_m_data;
    uint64_t unk38;
    uint64_t m_boneFromSkinMeshTransforms_m_data;
    uint64_t unk48;
    uint64_t m_usedBoneGroupIds_m_data;
    uint64_t unk58;
    uint64_t unk60;
    uint32_t m_outputBufferIndex;
    uint32_t m_transformSetIndex;
};

void hclTransformSetUsageTracker_flagTransformRead(void* context, uint32_t value, uint32_t code, uint8_t flag);

void hclSkinOperator_getTransformSetUsage(const hclSkinOperator* owner, void* tracker)
{
    for (int index = 0; index < owner->m_boneInfluences_m_size; ++index)
    {
        uint8_t code = owner->m_boneInfluences_m_data[index * 2];
        hclTransformSetUsageTracker_flagTransformRead(tracker, owner->m_transformSetIndex, code, 0);
    }
}
}   // namespace ns_hclSkinOperator_getTransformSetUsage

// @f4 0x141e37f70  Havok/cloth/cloth/operator/skin/hclSkinOperator.cxx:562
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_convertTransformToDualQuaternion {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const hkVector4f g_vectorfConstants_18_m128_f32_0;

struct hclDualQuaternion {
  hkQuaternionf m_nondualQuaternion;
  hkQuaternionf m_dualQuaternion;
};

// The three input columns form the rotation and the fourth holds the
// translation. src: PC_PDB_2019 0x141e37f70
void _convertTransformToDualQuaternion(
    const hkMatrix4f &boneTransform, hclDualQuaternion &dualQuaternion,
    const hkQuaternionf &firstBoneOrientation) {
  hkRotationf R;
  boneTransform.getCols(R.getColumn<0>(), R.getColumn<1>(), R.getColumn<2>(),
                        dualQuaternion.m_dualQuaternion.m_vec);
  dualQuaternion.m_nondualQuaternion.set(R);
  hkVector4f referenceOrientation;
  referenceOrientation.m_quad = _mm_load_ps(&firstBoneOrientation.m_vec(0));
  hkVector4f alignment;
  alignment.setDot<4>(referenceOrientation,
                      dualQuaternion.m_nondualQuaternion.m_vec);
  hkVector4f opposite;
  opposite.setNeg<4>(dualQuaternion.m_nondualQuaternion.m_vec);
  dualQuaternion.m_nondualQuaternion.m_vec.setSelect(
      alignment.lessZero(), opposite, dualQuaternion.m_nondualQuaternion.m_vec);
  dualQuaternion.m_dualQuaternion.m_vec.mul(g_vectorfConstants_18_m128_f32_0);
  dualQuaternion.m_dualQuaternion.m_vec.zeroComponent<3>();
  dualQuaternion.m_dualQuaternion.mul(dualQuaternion.m_nondualQuaternion);
}
}   // namespace ns_convertTransformToDualQuaternion
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e4eaf0  Havok/cloth/cloth/operator/skin/hclSkinOperatorCpu.cpp:111
namespace ns_hclSkinOperator_executeCpu_DualQuaternionSkinning {
extern unsigned long hkMonitorStream_m_instance;   // hkMonitorStream TLS slot
extern char str_Et[];          // timer end command string

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};


// src: reasoned (one vertex channel of a cloth buffer, 24 bytes)
struct hclVectorBuffer
{
    void* m_vectors;
    int m_numVectors;
    hkUint8 m_stride;
    hkUint32 m_flags;   // bit 0: SIMD-aligned vectors
};

// src: reasoned (16 bytes)
struct hclTriangleBuffer
{
    void* m_triangles;
    int m_numTriangles;
    hkUint8 m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};

struct hclSkinningParameters;
class hclTransformSet;
class hclWorld;
struct hclDualQuaternion;

class hclSkinOperator : public hclOperator
{
public:
    struct BoneInfluence;

    template <class SKINNING>
    void executeCpu(hclSkinningParameters& parameters, hclBuffer const& bufferIn, hclTransformSet const& transformSetIn,
                    hclBuffer const& bufferOut, hclWorld const* world) const;

    hkArray<BoneInfluence, hkContainerHeapAllocator> m_boneInfluences;
    hkArray<unsigned short, hkContainerHeapAllocator> m_boneInfluenceStartPerVertex;
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_boneFromSkinMeshTransforms;
    hkArray<unsigned short, hkContainerHeapAllocator> m_usedBoneGroupIds;
    hkBool m_skinPositions;
    hkBool m_skinNormals;
    hkBool m_skinTangents;
    hkBool m_skinBiTangents;
    unsigned int m_inputBufferIndex;
    unsigned int m_outputBufferIndex;
    unsigned int m_transformSetIndex;
    unsigned short m_startVertex;
    unsigned short m_endVertex;
    hkBool m_partialSkinning;
    hkBool m_dualQuaternionSkinning;
    unsigned char m_boneGroupSize;
};

struct hclSkinningParameters
{
    const hkMatrix4f* m_compositeMatrices;
    const hclDualQuaternion* m_dualQuaternions;
    const hclSkinOperator::BoneInfluence* m_boneInfluences;
    const unsigned short* m_startInfluencePerVertex;
    hclBuffer m_bufferIn;
    hclBuffer m_bufferOut;
    int m_numBones;
};

class DualQuaternionSkinning;

void hclBuffer_operator_assign(hclBuffer* buffer, hclBuffer const& other);
void skinBatch_hclSkinOperatorCpu_5(hclSkinningParameters& parameters);
void skinBatch_DualQuaternionSkinning_SimdSkinInput_SimdSkinOutput_FloatSkinOutput(hclSkinningParameters& parameters);
void skinBatch_hclSkinOperatorCpu_6(hclSkinningParameters& parameters);
void skinBatch_hclSkinOperatorCpu_7(hclSkinningParameters& parameters);
void skinBatch_hclSkinOperatorCpu_8(hclSkinningParameters& parameters);
void skinBatch_hclSkinOperatorCpu_9(hclSkinningParameters& parameters);
void skinBatch_hclSkinOperatorCpu_10(hclSkinningParameters& parameters);
void skinBatch_hclSkinOperatorCpu_11(hclSkinningParameters& parameters);
void skinBatch_hclSkinOperatorCpu_12(hclSkinningParameters& parameters);
void skinBatch_hclSkinOperatorCpu_13(hclSkinningParameters& parameters);
void skinBatch_hclSkinOperatorCpu_14(hclSkinningParameters& parameters);
void skinBatch_hclSkinOperatorCpu_15(hclSkinningParameters& parameters);

// src: PC_PDB_2019 0x141e4eaf0
template <>
void hclSkinOperator::executeCpu<DualQuaternionSkinning>(hclSkinningParameters& parameters, hclBuffer const& bufferIn,
                                                      hclTransformSet const& transformSetIn, hclBuffer const& bufferOut,
                                                      hclWorld const* world) const
{
    hkMonitorStream& stream = *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    if (stream.m_end < stream.m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
        h->m_commandAndMonitor = "TtSkin";
        h->m_time0 = hkUint32(__rdtsc());
        stream.m_end = reinterpret_cast<char*>(h + 1);
    }

    const bool skinPositions = m_skinPositions && bufferIn.m_positions.m_vectors && bufferOut.m_positions.m_vectors;
    const bool skinNormals = m_skinNormals && bufferIn.m_normals.m_vectors && bufferOut.m_normals.m_vectors;
    const bool skinTangents = m_skinTangents && bufferIn.m_tangents.m_vectors && bufferOut.m_tangents.m_vectors;
    const bool skinBiTangents = m_skinBiTangents && bufferIn.m_biTangents.m_vectors && bufferOut.m_biTangents.m_vectors;

    const bool simdPositions = (bufferIn.m_positions.m_flags & 1) && (bufferOut.m_positions.m_flags & 1);
    const bool simdNormals = (bufferIn.m_normals.m_flags & 1) && (bufferOut.m_normals.m_flags & 1);
    const bool simdTangents = (bufferIn.m_tangents.m_flags & 1) && (bufferOut.m_tangents.m_flags & 1);
    const bool simdBiTangents = (bufferIn.m_biTangents.m_flags & 1) && (bufferOut.m_biTangents.m_flags & 1);

    const int numVertices = m_endVertex - m_startVertex + 1;

    parameters.m_boneInfluences = m_boneInfluences.begin();
    parameters.m_startInfluencePerVertex = m_boneInfluenceStartPerVertex.begin();

    {
        const hkUint32 startVertex = m_startVertex;
        hclBuffer& buffer = parameters.m_bufferIn;
        hclBuffer_operator_assign(&buffer, bufferIn);
        buffer.m_positions.m_vectors = static_cast<char*>(bufferIn.m_positions.m_vectors) + bufferIn.m_positions.m_stride * startVertex;
        buffer.m_normals.m_vectors = static_cast<char*>(bufferIn.m_normals.m_vectors) + bufferIn.m_normals.m_stride * startVertex;
        buffer.m_tangents.m_vectors = static_cast<char*>(bufferIn.m_tangents.m_vectors) + bufferIn.m_tangents.m_stride * startVertex;
        buffer.m_biTangents.m_vectors = static_cast<char*>(bufferIn.m_biTangents.m_vectors) + bufferIn.m_biTangents.m_stride * startVertex;
        buffer.m_positions.m_numVectors = numVertices;
        buffer.m_normals.m_numVectors = numVertices;
        buffer.m_tangents.m_numVectors = numVertices;
        buffer.m_biTangents.m_numVectors = numVertices;
    }

    {
        const hkUint32 startVertex = m_startVertex;
        hclBuffer& buffer = parameters.m_bufferOut;
        hclBuffer_operator_assign(&buffer, bufferOut);
        buffer.m_positions.m_vectors = static_cast<char*>(bufferOut.m_positions.m_vectors) + bufferOut.m_positions.m_stride * startVertex;
        buffer.m_normals.m_vectors = static_cast<char*>(bufferOut.m_normals.m_vectors) + bufferOut.m_normals.m_stride * startVertex;
        buffer.m_tangents.m_vectors = static_cast<char*>(bufferOut.m_tangents.m_vectors) + bufferOut.m_tangents.m_stride * startVertex;
        buffer.m_biTangents.m_vectors = static_cast<char*>(bufferOut.m_biTangents.m_vectors) + bufferOut.m_biTangents.m_stride * startVertex;
        buffer.m_positions.m_numVectors = numVertices;
        buffer.m_normals.m_numVectors = numVertices;
        buffer.m_tangents.m_numVectors = numVertices;
        buffer.m_biTangents.m_numVectors = numVertices;
    }

    // Q14: the stream combinations are chained through named flags (the game tests the positions+normals flag as a
    // materialized value before falling back to positions only).
    const bool skinTwoStreams = skinPositions && skinNormals;
    const bool skinThreeStreams = skinTwoStreams && skinTangents;
    const bool skinFourStreams = skinThreeStreams && skinBiTangents;
    if (skinFourStreams)
    {
        if (simdPositions && simdNormals)
        {
            if (simdTangents && simdBiTangents)
            {
                skinBatch_hclSkinOperatorCpu_5(parameters);
            }
            else if ((bufferIn.m_tangents.m_flags & 1) && (bufferIn.m_biTangents.m_flags & 1))
            {
                skinBatch_DualQuaternionSkinning_SimdSkinInput_SimdSkinOutput_FloatSkinOutput(parameters);
            }
            else
            {
                skinBatch_hclSkinOperatorCpu_6(parameters);
            }
        }
        else
        {
            skinBatch_hclSkinOperatorCpu_7(parameters);
        }
    }
    else if (skinThreeStreams)
    {
        if (simdPositions && simdNormals)
        {
            if (simdTangents)
            {
                skinBatch_hclSkinOperatorCpu_8(parameters);
            }
            else
            {
                skinBatch_hclSkinOperatorCpu_9(parameters);
            }
        }
        else
        {
            skinBatch_hclSkinOperatorCpu_10(parameters);
        }
    }
    else if (skinTwoStreams)
    {
        if (simdPositions)
        {
            if (simdNormals)
            {
                skinBatch_hclSkinOperatorCpu_11(parameters);
            }
            else
            {
                skinBatch_hclSkinOperatorCpu_12(parameters);
            }
        }
        else
        {
            skinBatch_hclSkinOperatorCpu_13(parameters);
        }
    }
    else if (skinPositions)
    {
        if (simdPositions)
        {
            skinBatch_hclSkinOperatorCpu_14(parameters);
        }
        else
        {
            skinBatch_hclSkinOperatorCpu_15(parameters);
        }
    }

    if (stream.m_end < stream.m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
        h->m_commandAndMonitor = str_Et;
        h->m_time0 = hkUint32(__rdtsc());
        stream.m_end = reinterpret_cast<char*>(h + 1);
    }
}
}   // namespace ns_hclSkinOperator_executeCpu_DualQuaternionSkinning

// @f4 0x141e4ee90  Havok/cloth/cloth/operator/skin/hclSkinOperatorCpu.cpp:111
namespace ns_hclSkinOperator_executeCpu_LinearBlendSkinning {
extern unsigned long hkMonitorStream_m_instance;   // hkMonitorStream TLS slot
extern char str_Et[];          // timer end command string

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};


// src: reasoned (one vertex channel of a cloth buffer, 24 bytes)
struct hclVectorBuffer
{
    void* m_vectors;
    int m_numVectors;
    hkUint8 m_stride;
    hkUint32 m_flags;   // bit 0: SIMD-aligned vectors
};

// src: reasoned (16 bytes)
struct hclTriangleBuffer
{
    void* m_triangles;
    int m_numTriangles;
    hkUint8 m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};

struct hclSkinningParameters;
class hclTransformSet;
class hclWorld;
struct hclDualQuaternion;

class hclSkinOperator : public hclOperator
{
public:
    struct BoneInfluence;

    template <class SKINNING>
    void executeCpu(hclSkinningParameters& parameters, hclBuffer const& bufferIn, hclTransformSet const& transformSetIn,
                    hclBuffer const& bufferOut, hclWorld const* world) const;

    hkArray<BoneInfluence, hkContainerHeapAllocator> m_boneInfluences;
    hkArray<unsigned short, hkContainerHeapAllocator> m_boneInfluenceStartPerVertex;
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_boneFromSkinMeshTransforms;
    hkArray<unsigned short, hkContainerHeapAllocator> m_usedBoneGroupIds;
    hkBool m_skinPositions;
    hkBool m_skinNormals;
    hkBool m_skinTangents;
    hkBool m_skinBiTangents;
    unsigned int m_inputBufferIndex;
    unsigned int m_outputBufferIndex;
    unsigned int m_transformSetIndex;
    unsigned short m_startVertex;
    unsigned short m_endVertex;
    hkBool m_partialSkinning;
    hkBool m_dualQuaternionSkinning;
    unsigned char m_boneGroupSize;
};

struct hclSkinningParameters
{
    const hkMatrix4f* m_compositeMatrices;
    const hclDualQuaternion* m_dualQuaternions;
    const hclSkinOperator::BoneInfluence* m_boneInfluences;
    const unsigned short* m_startInfluencePerVertex;
    hclBuffer m_bufferIn;
    hclBuffer m_bufferOut;
    int m_numBones;
};

class LinearBlendSkinning;

void hclBuffer_operator_assign(hclBuffer* buffer, hclBuffer const& other);
void skinBatch_LinearBlendSkinning_SimdSkinInput_SimdSkinOutput_hclSkinOperatorCpu(hclSkinningParameters& parameters);
void skinBatch_LinearBlendSkinning_SimdSkinInput_SimdSkinOutput_FloatSkinOutput(hclSkinningParameters& parameters);
void skinBatch_LinearBlendSkinning_SimdSkinInput_SimdSkinOutput_hclSkinOperatorCpu_2(hclSkinningParameters& parameters);
void skinBatch_hclSkinOperatorCpu(hclSkinningParameters& parameters);
void skinBatch_LinearBlendSkinning_SimdSkinInput_SimdSkinOutput_hclSkinOperatorCpu_3(hclSkinningParameters& parameters);
void skinBatch_LinearBlendSkinning_SimdSkinInput_SimdSkinOutput_hclSkinOperatorCpu_4(hclSkinningParameters& parameters);
void skinBatch_hclSkinOperatorCpu_2(hclSkinningParameters& parameters);
void skinBatch_LinearBlendSkinning_SimdSkinInput_SimdSkinOutput_hclSkinOperatorCpu_5(hclSkinningParameters& parameters);
void skinBatch_LinearBlendSkinning_SimdSkinInput_SimdSkinOutput_hclSkinOperatorCpu_6(hclSkinningParameters& parameters);
void skinBatch_hclSkinOperatorCpu_3(hclSkinningParameters& parameters);
void skinBatch_LinearBlendSkinning_SimdSkinInput_SimdSkinOutput_hclSkinOperatorCpu_7(hclSkinningParameters& parameters);
void skinBatch_hclSkinOperatorCpu_4(hclSkinningParameters& parameters);

// src: PC_PDB_2019 0x141e4ee90
template <>
void hclSkinOperator::executeCpu<LinearBlendSkinning>(hclSkinningParameters& parameters, hclBuffer const& bufferIn,
                                                      hclTransformSet const& transformSetIn, hclBuffer const& bufferOut,
                                                      hclWorld const* world) const
{
    hkMonitorStream& stream = *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    if (stream.m_end < stream.m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
        h->m_commandAndMonitor = "TtSkin";
        h->m_time0 = hkUint32(__rdtsc());
        stream.m_end = reinterpret_cast<char*>(h + 1);
    }

    const bool skinPositions = m_skinPositions && bufferIn.m_positions.m_vectors && bufferOut.m_positions.m_vectors;
    const bool skinNormals = m_skinNormals && bufferIn.m_normals.m_vectors && bufferOut.m_normals.m_vectors;
    const bool skinTangents = m_skinTangents && bufferIn.m_tangents.m_vectors && bufferOut.m_tangents.m_vectors;
    const bool skinBiTangents = m_skinBiTangents && bufferIn.m_biTangents.m_vectors && bufferOut.m_biTangents.m_vectors;

    const bool simdPositions = (bufferIn.m_positions.m_flags & 1) && (bufferOut.m_positions.m_flags & 1);
    const bool simdNormals = (bufferIn.m_normals.m_flags & 1) && (bufferOut.m_normals.m_flags & 1);
    const bool simdTangents = (bufferIn.m_tangents.m_flags & 1) && (bufferOut.m_tangents.m_flags & 1);
    const bool simdBiTangents = (bufferIn.m_biTangents.m_flags & 1) && (bufferOut.m_biTangents.m_flags & 1);

    const int numVertices = m_endVertex - m_startVertex + 1;

    parameters.m_boneInfluences = m_boneInfluences.begin();
    parameters.m_startInfluencePerVertex = m_boneInfluenceStartPerVertex.begin();

    {
        const hkUint32 startVertex = m_startVertex;
        hclBuffer& buffer = parameters.m_bufferIn;
        hclBuffer_operator_assign(&buffer, bufferIn);
        buffer.m_positions.m_vectors = static_cast<char*>(bufferIn.m_positions.m_vectors) + bufferIn.m_positions.m_stride * startVertex;
        buffer.m_normals.m_vectors = static_cast<char*>(bufferIn.m_normals.m_vectors) + bufferIn.m_normals.m_stride * startVertex;
        buffer.m_tangents.m_vectors = static_cast<char*>(bufferIn.m_tangents.m_vectors) + bufferIn.m_tangents.m_stride * startVertex;
        buffer.m_biTangents.m_vectors = static_cast<char*>(bufferIn.m_biTangents.m_vectors) + bufferIn.m_biTangents.m_stride * startVertex;
        buffer.m_positions.m_numVectors = numVertices;
        buffer.m_normals.m_numVectors = numVertices;
        buffer.m_tangents.m_numVectors = numVertices;
        buffer.m_biTangents.m_numVectors = numVertices;
    }

    {
        const hkUint32 startVertex = m_startVertex;
        hclBuffer& buffer = parameters.m_bufferOut;
        hclBuffer_operator_assign(&buffer, bufferOut);
        buffer.m_positions.m_vectors = static_cast<char*>(bufferOut.m_positions.m_vectors) + bufferOut.m_positions.m_stride * startVertex;
        buffer.m_normals.m_vectors = static_cast<char*>(bufferOut.m_normals.m_vectors) + bufferOut.m_normals.m_stride * startVertex;
        buffer.m_tangents.m_vectors = static_cast<char*>(bufferOut.m_tangents.m_vectors) + bufferOut.m_tangents.m_stride * startVertex;
        buffer.m_biTangents.m_vectors = static_cast<char*>(bufferOut.m_biTangents.m_vectors) + bufferOut.m_biTangents.m_stride * startVertex;
        buffer.m_positions.m_numVectors = numVertices;
        buffer.m_normals.m_numVectors = numVertices;
        buffer.m_tangents.m_numVectors = numVertices;
        buffer.m_biTangents.m_numVectors = numVertices;
    }

    // Q14: the stream combinations are chained through named flags (the game tests the positions+normals flag as a
    // materialized value before falling back to positions only).
    const bool skinTwoStreams = skinPositions && skinNormals;
    const bool skinThreeStreams = skinTwoStreams && skinTangents;
    const bool skinFourStreams = skinThreeStreams && skinBiTangents;
    if (skinFourStreams)
    {
        if (simdPositions && simdNormals)
        {
            if (simdTangents && simdBiTangents)
            {
                skinBatch_LinearBlendSkinning_SimdSkinInput_SimdSkinOutput_hclSkinOperatorCpu(parameters);
            }
            else if ((bufferIn.m_tangents.m_flags & 1) && (bufferIn.m_biTangents.m_flags & 1))
            {
                skinBatch_LinearBlendSkinning_SimdSkinInput_SimdSkinOutput_FloatSkinOutput(parameters);
            }
            else
            {
                skinBatch_LinearBlendSkinning_SimdSkinInput_SimdSkinOutput_hclSkinOperatorCpu_2(parameters);
            }
        }
        else
        {
            skinBatch_hclSkinOperatorCpu(parameters);
        }
    }
    else if (skinThreeStreams)
    {
        if (simdPositions && simdNormals)
        {
            if (simdTangents)
            {
                skinBatch_LinearBlendSkinning_SimdSkinInput_SimdSkinOutput_hclSkinOperatorCpu_3(parameters);
            }
            else
            {
                skinBatch_LinearBlendSkinning_SimdSkinInput_SimdSkinOutput_hclSkinOperatorCpu_4(parameters);
            }
        }
        else
        {
            skinBatch_hclSkinOperatorCpu_2(parameters);
        }
    }
    else if (skinTwoStreams)
    {
        if (simdPositions)
        {
            if (simdNormals)
            {
                skinBatch_LinearBlendSkinning_SimdSkinInput_SimdSkinOutput_hclSkinOperatorCpu_5(parameters);
            }
            else
            {
                skinBatch_LinearBlendSkinning_SimdSkinInput_SimdSkinOutput_hclSkinOperatorCpu_6(parameters);
            }
        }
        else
        {
            skinBatch_hclSkinOperatorCpu_3(parameters);
        }
    }
    else if (skinPositions)
    {
        if (simdPositions)
        {
            skinBatch_LinearBlendSkinning_SimdSkinInput_SimdSkinOutput_hclSkinOperatorCpu_7(parameters);
        }
        else
        {
            skinBatch_hclSkinOperatorCpu_4(parameters);
        }
    }

    if (stream.m_end < stream.m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
        h->m_commandAndMonitor = str_Et;
        h->m_time0 = hkUint32(__rdtsc());
        stream.m_end = reinterpret_cast<char*>(h + 1);
    }
}
}   // namespace ns_hclSkinOperator_executeCpu_LinearBlendSkinning

// @f4 0x141e4f230  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hclDualQuaternion {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct hclDualQuaternion { uint64_t d[4]; };

hclDualQuaternion* hkAllocateStack_hclDualQuaternion(int n) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((n * (int)sizeof(hclDualQuaternion)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (hclDualQuaternion*)cur;
    }
    return (hclDualQuaternion*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace ns_hkAllocateStack_hclDualQuaternion

// @f4 0x141e4f280  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hclDualQuaternion {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // memory router TLS slot

struct Stack
{
    char pad00[0x10];
    int limit;                  // 0x10
    int pad14;
    char* top;                  // 0x18
    char pad20[0x08];
    char* base;                 // 0x28
};

void hkLifoAllocator_slowBlockFree(Stack* stack, void* block, int size);

void hkDeallocateStack_hclDualQuaternion(char* ptr, int n)
{
    int size = (n * 32 + 0x7f) & 0xffffff80;
    Stack* stack = (Stack*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (size + 0xf) & 0xfffffff0;
    if (size <= stack->limit && ptr + aligned == stack->top && stack->base != ptr)
    {
        stack->top = ptr;
        return;
    }
    hkLifoAllocator_slowBlockFree(stack, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hclDualQuaternion

// @f4 0x141e5ed30  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hclDualQuaternion_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// class key unknown (no RTTI)
struct hclDualQuaternion {
    uint8_t data[0x20];  // src: reasoned (the size the code uses)
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hclDualQuaternion>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hclDualQuaternion>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_hclDualQuaternion_ctor

// @f4 0x141e5edb0  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hkMatrix4f_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}


// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkMatrix4f>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hkMatrix4f>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_hkMatrix4f_ctor

// @f4 0x141e5ee30
namespace ns_hclSkinningParameters_ctor {
struct Member20
{
	char data[0x110];
};

struct hclBuffer
{
	char data[0x8];
};

struct hclSkinningParameters
{
	char pad00[0x20];
	Member20 m_bufferIn;
	hclBuffer m_bufferOut;
};
void hclBuffer_ctor(void* apThis);

hclSkinningParameters* hclSkinningParameters_ctor(hclSkinningParameters* apThis)
{
	hclBuffer_ctor(&apThis->m_bufferIn);
	hclBuffer_ctor(&apThis->m_bufferOut);
	return apThis;
}
}   // namespace ns_hclSkinningParameters_ctor

// @f4 0x141e5ee60  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hclDualQuaternion_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclDualQuaternion_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclDualQuaternion_hkContainerHeapAllocator_dtor

// @f4 0x141e5ef90  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hkMatrix4f_dtor {
extern "C" __declspec(dllimport) void* TlsGetValue(uint32_t index);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

// The per-thread scrap heap: the small-block threshold, the bump pointer and
// the block that must not be collapsed.  src: reasoned name (ScrapHeap vtable)
struct ScrapHeap
{
    uint8_t m_auGap00[8];      // 0x00
    void* m_pOwner;            // 0x08
    int32_t m_iThreshold;      // 0x10
    uint8_t m_auGap14[4];      // 0x14
    void* m_pBump;             // 0x18
    uint8_t m_auGap20[8];      // 0x20
    void* m_pKeepBlock;        // 0x28
};

// The heap allocator the large blocks come from.  src: reasoned name
struct hkMemoryAllocator
{
    virtual void Unused00();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Free(void* block, uint32_t size);  // 0x20
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];
extern "C" void hkLifoAllocator_slowBlockFree(ScrapHeap* heap, void* block, uint32_t size);

// A two-buffer block: a scrap-heap array and, when it outgrows the heap, a
// large array from the main allocator.  src: reasoned name
struct ScrapBuffer
{
    void* m_pLarge;        // 0x00
    uint32_t m_uiSize;     // 0x08
    uint32_t m_uiCapacity; // 0x0c (bit 31: no large array)
    void* m_pScrap;        // 0x10
    uint32_t m_uiCount;    // 0x18
};

// src: reasoned name — returns both arrays and resets the block to empty.
void ScrapBuffer_Release(ScrapBuffer* self)
{
    void* pScrap = self->m_pScrap;
    if (pScrap == self->m_pLarge)
        self->m_uiSize = 0;

    int32_t size = (self->m_uiCount * 64 + 0x7f) & ~0x7f;

    ScrapHeap* heap = (ScrapHeap*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t aligned = (size + 0xf) & ~0xf;
    if (size > heap->m_iThreshold
        || (char*)pScrap + aligned != heap->m_pBump
        || heap->m_pKeepBlock == pScrap)
    {
        hkLifoAllocator_slowBlockFree(heap, pScrap, aligned);
    }
    else
    {
        heap->m_pBump = pScrap;
    }

    self->m_uiSize = 0;

    if ((int32_t)self->m_uiCapacity >= 0)
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->Free(self->m_pLarge, (uint32_t)((uint64_t)(self->m_uiCapacity & 0x3fffffff) * 64));

    self->m_pLarge = 0;
    self->m_uiCapacity = 0x80000000;
}
}   // namespace ns_hkLocalArray_hkMatrix4f_dtor

// @f4 0x141e5f050
namespace ns_hclSkinningParameters_dtor {
// src: reasoned name
struct hclBuffer {
    char unknown000[1];
};

struct Second {
    char unknown000[1];
};

// An object with members at +0x20 and +0x130.  src: reasoned name
struct hclSkinningParameters {
    char unknown000[0x20];
    hclBuffer m_bufferIn;
    char unknown021[0x10f];
    Second m_bufferOut;

    void hclSkinningParameters_dtor();
};

void hclBuffer_dtor(Second* second);
void hclBuffer_dtor(hclBuffer* first);

// Tears the members down, last first.
void hclSkinningParameters::hclSkinningParameters_dtor()
{
    hclBuffer_dtor(&m_bufferOut);
    hclBuffer_dtor(&m_bufferIn);
}
}   // namespace ns_hclSkinningParameters_dtor

// @f4 0x141e5f080
namespace ns_hclBuffer_operator_assign {
struct Cls {
    uint8_t unk00[0x10];
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    __m128 unk80;
    __m128 unk90;
    __m128 unk_a0;
    __m128 unk_b0;
    __m128 unk_c0;
    __m128 unk_d0;
    __m128 unk_e0;
    __m128 unk_f0;
    uint32_t unk100;
};

extern "C" Cls* hclBuffer_operator_assign(Cls* self, const Cls* other)
{
    self->unk10 = other->unk10;
    self->unk18 = other->unk18;
    self->unk20 = other->unk20;
    self->unk28 = other->unk28;
    self->unk30 = other->unk30;
    self->unk38 = other->unk38;
    self->unk40 = other->unk40;
    self->unk48 = other->unk48;
    self->unk50 = other->unk50;
    self->unk58 = other->unk58;
    self->unk60 = other->unk60;
    self->unk68 = other->unk68;
    self->unk70 = other->unk70;
    self->unk78 = other->unk78;
    self->unk80 = other->unk80;
    self->unk90 = other->unk90;
    self->unk_a0 = other->unk_a0;
    self->unk_b0 = other->unk_b0;
    self->unk_c0 = other->unk_c0;
    self->unk_d0 = other->unk_d0;
    self->unk_e0 = other->unk_e0;
    self->unk_f0 = other->unk_f0;
    self->unk100 = other->unk100;
    return self;
}
}   // namespace ns_hclBuffer_operator_assign

// @f4 0x141e5f170  Havok/common/base/container/array/hkarray.inl:20
// Returns the address of 16-bit entry `index` of the array the object points to.
int16_t* hkArrayBase_hclSkinOperator_BoneInfluence_operator_index(int16_t** array, int index)
{
    return *array + index;
}

// @f4 0x141e5f180  Havok/common/base/math/matrix/hkMatrix4f.inl:511
namespace ns_hkMatrix4f_add_hclSkinOperatorCpu {
// src: Havok 2014.1.0 SDK, Common/Base/Math/Matrix/hkMatrix4f.h and hkMatrix4f.inl,
// Common/Base/Math/Vector/hkVector4f.h and hkVector4f.inl, Common/Base/Math/Vector/Sse/hkSseVector4.inl,
// Common/Base/Math/Types/Sse/hkSseMathTypes.h

typedef __m128 hkQuadFloat32;

typedef const hkVector4f& hkVector4fParameter;


class hkMatrix4f
{
public:
    template <int I>
    const hkVector4f& getColumn() const;

    // src: PC_PDB_2019 0x141e5f180
    void _add(const hkMatrix4f& a);

protected:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

template <>
inline const hkVector4f& hkMatrix4f::getColumn<0>() const
{
    return m_col0;
}

template <>
inline const hkVector4f& hkMatrix4f::getColumn<1>() const
{
    return m_col1;
}

template <>
inline const hkVector4f& hkMatrix4f::getColumn<2>() const
{
    return m_col2;
}

template <>
inline const hkVector4f& hkMatrix4f::getColumn<3>() const
{
    return m_col3;
}

// src: PC_PDB_2019 0x141e5f180 (function name)
void hkMatrix4f::_add(const hkMatrix4f& a)
{
    m_col0.add(a.getColumn<0>());
    m_col1.add(a.getColumn<1>());
    m_col2.add(a.getColumn<2>());
    m_col3.add(a.getColumn<3>());
}
}   // namespace ns_hkMatrix4f_add_hclSkinOperatorCpu

// @f4 0x141e5f1b0  Havok/common/base/container/array/hkarray.inl:169
struct Element { const char* name; int type; const char* valueClass; int flags; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hclDualQuaternion_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hclDualQuaternion_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}

// @f4 0x141e5f230  Havok/cloth/cloth/operator/skin/hclSkinOperator.cxx:588
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("NDEBUG")
namespace ns_hclSkinOperator_buildCompositeMatrices {
#define NDEBUG
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE

extern unsigned int hkMonitorStream_m_instance;
extern const char str_Et[];

// src: PC_PDB_2019 hkMonitorStream, TimerCommand
class hkMonitorStream
{
public:
    struct Command { const char* m_commandAndMonitor; };
    struct TimerCommand : Command { unsigned int m_time0, m_time1; };
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;

    static void timer(const char* label)
    {
        hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
        if (stream->m_end < stream->m_capacityMinus16)
        {
            TimerCommand* event = reinterpret_cast<TimerCommand*>(stream->m_end);
            event->m_commandAndMonitor = label;
            event->m_time0 = static_cast<unsigned int>(__rdtsc());
            stream->m_end = reinterpret_cast<char*>(event + 1);
        }
    }
};

struct hclTriangleBuffer
{
    const void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    hkBool m_use16BitsIndices;
};
class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals, m_tangents, m_biTangents;
    hkMatrix4f m_worldFromMesh, m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};
class hclTransformSet : public hkReferencedObject
{
public:
    hkArray<hkMatrix4f> m_transforms, m_inverseTransposes;
};
class hclSkinOperator : public hclOperator
{
public:
    struct BoneInfluence { unsigned char m_boneIndex, m_weight; };
    hkArray<BoneInfluence> m_boneInfluences;
    hkArray<unsigned short> m_boneInfluenceStartPerVertex;
    hkArray<hkMatrix4f> m_boneFromSkinMeshTransforms;
    hkArray<unsigned short> m_usedBoneGroupIds;
    hkBool m_skinPositions, m_skinNormals, m_skinTangents, m_skinBiTangents;
    unsigned int m_inputBufferIndex, m_outputBufferIndex, m_transformSetIndex;
    unsigned short m_startVertex, m_endVertex;
    hkBool m_partialSkinning, m_dualQuaternionSkinning;
    unsigned char m_boneGroupSize;

    void buildCompositeMatrices(hkArray<hkMatrix4f>& compositeMatrices,
        const hclTransformSet& transformSetIn, const hclBuffer& bufferOut) const;
};

static_assert(offsetof(hclBuffer,m_meshFromWorld)==192, "mesh transform");
static_assert(offsetof(hclSkinOperator,m_boneGroupSize)==118, "group width");

namespace
{
    inline void prefetchNext(const hkMatrix4f* matrix)
    {
        _mm_prefetch(reinterpret_cast<const char*>(matrix + 1), _MM_HINT_NTA);
    }
    __forceinline void compose(hkMatrix4f& out, const hkMatrix4f& boneFromMesh,
                        const hkMatrix4f& worldFromBone, const hkMatrix4f& meshFromWorld)
    {
        hkMatrix4f worldFromSkin;
        worldFromSkin.setMulAffine(worldFromBone, boneFromMesh);
        out.setMulAffine(meshFromWorld, worldFromSkin);
    }
}

// src: PC_PDB_2019 0x141e5f230
void hclSkinOperator::buildCompositeMatrices(hkArray<hkMatrix4f>& compositeMatrices,
    const hclTransformSet& transformSetIn, const hclBuffer& bufferOut) const
{
    hkMonitorStream::timer("TtBuild composite matrices");
    const int groups = m_usedBoneGroupIds.getSize();
    if (groups > 0)
    {
        compositeMatrices.setSizeUnchecked(groups * m_boneGroupSize);
        const unsigned int count = transformSetIn.m_transforms.getSize();
        const hkMatrix4f* bind = m_boneFromSkinMeshTransforms.begin();
        hkMatrix4f* out = compositeMatrices.begin();
        for (unsigned int i = 0; i < static_cast<unsigned int>(groups); ++i)
        {
            const hkMatrix4f* pose = transformSetIn.m_transforms.begin()
                + m_usedBoneGroupIds[i] * m_boneGroupSize;
            for (unsigned int j = 0; j < m_boneGroupSize; ++j, ++bind, ++pose, ++out)
            {
                prefetchNext(bind);
                prefetchNext(pose);
                prefetchNext(out);
                // The final group may extend beyond the pose array.
                if (m_usedBoneGroupIds[i] * m_boneGroupSize + j < count)
                    compose(*out, *bind, *pose, bufferOut.m_meshFromWorld);
            }
        }
    }
    else
    {
        const int count = transformSetIn.m_transforms.getSize();
        compositeMatrices.setSizeUnchecked(count);
        const hkMatrix4f* bind = m_boneFromSkinMeshTransforms.begin();
        const hkMatrix4f* pose = transformSetIn.m_transforms.begin();
        hkMatrix4f* out = compositeMatrices.begin();
        for (unsigned int i = 0; i < static_cast<unsigned int>(count); ++i, ++bind, ++pose, ++out)
        {
            prefetchNext(bind);
            prefetchNext(pose);
            prefetchNext(out);
            compose(*out, *bind, *pose, bufferOut.m_meshFromWorld);
        }
    }
    hkMonitorStream::timer(str_Et);
}
}   // namespace ns_hclSkinOperator_buildCompositeMatrices
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("NDEBUG")

// @f4 0x141e5f790  Havok/cloth/cloth/operator/skin/hclSkinOperator.cxx:661
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclSkinOperator_buildDualQuaternions {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS

extern unsigned long hkMonitorStream_m_instance;   // hkMonitorStream TLS slot

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* uiUnknown00; // meaning unknown
        hkUint32 uiUnknown08; // meaning unknown
    };

    char* uiUnknown00; // meaning unknown
    char* uiUnknown08; // meaning unknown
    char* uiUnknown10; // meaning unknown
    char* uiUnknown18; // meaning unknown
};

struct hclDualQuaternion
{
    hkQuaternionf uiUnknown00; // meaning unknown
    hkQuaternionf uiUnknown10; // meaning unknown
};

enum hclOperatorType : int;


class hclTransformSet : public hkReferencedObject
{
public:
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_transforms;
};

class hclSkinOperator : public hclOperator
{
public:
    struct BoneInfluence;

    void buildDualQuaternions(hkArray<hclDualQuaternion, hkContainerHeapAllocator>& dualQuaternions,
                              hkArray<hkMatrix4f, hkContainerHeapAllocator> const& compositeMatrices,
                              hclTransformSet const& transformSetIn) const;

    hkArray<BoneInfluence, hkContainerHeapAllocator> m_boneInfluences;
    hkArray<unsigned short, hkContainerHeapAllocator> m_boneInfluenceStartPerVertex;
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_boneFromSkinMeshTransforms;
    hkArray<unsigned short, hkContainerHeapAllocator> m_usedBoneGroupIds;
    hkBool m_skinPositions;
    hkBool m_skinNormals;
    hkBool m_skinTangents;
    hkBool m_skinBiTangents;
    unsigned int m_inputBufferIndex;
    unsigned int m_outputBufferIndex;
    unsigned int m_transformSetIndex;
    unsigned short m_startVertex;
    unsigned short m_endVertex;
    hkBool m_partialSkinning;
    hkBool m_dualQuaternionSkinning;
    unsigned char m_boneGroupSize;
};

// src: PC_PDB_2019 0x141e5f790
void hclSkinOperator::buildDualQuaternions(hkArray<hclDualQuaternion, hkContainerHeapAllocator>& dualQuaternions,
                                           hkArray<hkMatrix4f, hkContainerHeapAllocator> const& compositeMatrices,
                                           hclTransformSet const& transformSetIn) const
{
    {
        hkMonitorStream& stream = *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
        if (stream.uiUnknown08 < stream.uiUnknown18)
        {
            hkMonitorStream::TimerCommand* command = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.uiUnknown08);
            command->uiUnknown00 = "TtBuild dual quaternions";
            command->uiUnknown08 = hkUint32(__rdtsc());
            stream.uiUnknown08 = reinterpret_cast<char*>(command + 1);
        }
    }

    hkUint32 numTransforms;
    if (m_usedBoneGroupIds.getSize() > 0)
    {
        numTransforms = m_boneGroupSize * m_usedBoneGroupIds.getSize();
    }
    else
    {
        numTransforms = transformSetIn.m_transforms.getSize();
    }

    dualQuaternions.setSizeUnchecked(numTransforms);

    hclDualQuaternion* dualQuaternion = dualQuaternions.begin();
    const hkMatrix4f* matrix = compositeMatrices.begin();

    hkVector4f alignment = hkVector4f::getConstant<HK_QUADREAL_1>();
    const hkMatrix4f* nextMatrix = matrix + 1;
    hkMath::prefetch128(nextMatrix);
    hclDualQuaternion* nextDualQuaternion = dualQuaternion + 1;
    hkMath::prefetch128(nextDualQuaternion);

    {
        hkRotationf rotation;
        rotation.getColumn<0>() = matrix->getColumn<0>();
        rotation.getColumn<1>() = matrix->getColumn<1>();
        rotation.getColumn<2>() = matrix->getColumn<2>();
        dualQuaternion->uiUnknown10.m_vec = matrix->getColumn<3>();
        dualQuaternion->uiUnknown00.set(rotation);

        alignment.mul(dualQuaternion->uiUnknown00.m_vec);
        const hkSimdFloat32 dot = alignment.horizontalAdd<4>();
        hkVector4f negated;
        negated.setNeg<4>(dualQuaternion->uiUnknown00.m_vec);
        dualQuaternion->uiUnknown00.m_vec.setSelect(dot.lessZero(), negated, dualQuaternion->uiUnknown00.m_vec);

        dualQuaternion->uiUnknown10.m_vec.mul(hkVector4f::getConstant<HK_QUADREAL_INV_2>());
        dualQuaternion->uiUnknown10.m_vec.zeroComponent<3>();
        dualQuaternion->uiUnknown10.setMul(dualQuaternion->uiUnknown10, dualQuaternion->uiUnknown00);
    }

    const hkVector4f referenceOrientation = dualQuaternion->uiUnknown00.m_vec;

    for (hkUint32 i = 1; i < numTransforms; ++i)
    {
        hkMath::prefetch128(nextMatrix + 1);
        hkMath::prefetch128(nextDualQuaternion + 1);

        hkRotationf rotation;
        rotation.getColumn<0>() = nextMatrix->getColumn<0>();
        rotation.getColumn<1>() = nextMatrix->getColumn<1>();
        rotation.getColumn<2>() = nextMatrix->getColumn<2>();
        nextDualQuaternion->uiUnknown10.m_vec = nextMatrix->getColumn<3>();
        nextDualQuaternion->uiUnknown00.set(rotation);

        const hkVector4f orientation = nextDualQuaternion->uiUnknown00.m_vec;
        hkVector4f aligned;
        aligned.setMul(orientation, referenceOrientation);
        const hkSimdFloat32 dot = aligned.horizontalAdd<4>();
        hkVector4f negated;
        negated.setNeg<4>(orientation);
        nextDualQuaternion->uiUnknown00.m_vec.setSelect(dot.lessZero(), negated, orientation);

        nextDualQuaternion->uiUnknown10.m_vec.mul(hkVector4f::getConstant<HK_QUADREAL_INV_2>());
        nextDualQuaternion->uiUnknown10.m_vec.zeroComponent<3>();
        nextDualQuaternion->uiUnknown10.setMul(nextDualQuaternion->uiUnknown10, nextDualQuaternion->uiUnknown00);
        ++nextMatrix;
        ++nextDualQuaternion;
    }

    {
        hkMonitorStream& stream = *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
        if (stream.uiUnknown08 < stream.uiUnknown18)
        {
            hkMonitorStream::TimerCommand* command = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.uiUnknown08);
            command->uiUnknown00 = "Et";
            command->uiUnknown08 = hkUint32(__rdtsc());
            stream.uiUnknown08 = reinterpret_cast<char*>(command + 1);
        }
    }
}
}   // namespace ns_hclSkinOperator_buildDualQuaternions
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e5fad0  Havok/cloth/cloth/buffer/utils/hclBufferUtils.inl:225
namespace ns_hclBufferUtils_clampBuffer {
struct hclBuffer;
struct Object2;

struct hclBuffer
{
    uint8_t pad0[0x10];
    void* m_positions_m_bufferStart; // +0x10
    uint8_t pad18[0x4];
    unsigned char m_positions_m_stride; // +0x1c
    uint8_t pad1d[0x1b];
    void* m_normals_m_bufferStart; // +0x38
    uint8_t pad40[0x4];
    unsigned char m_normals_m_stride; // +0x44
    uint8_t pad45[0xb];
    void* m_tangents_m_bufferStart; // +0x50
    uint8_t pad58[0x4];
    unsigned char m_tangents_m_stride; // +0x5c
    uint8_t pad5d[0xb];
    void* m_biTangents_m_bufferStart; // +0x68
    uint8_t pad70[0x4];
    unsigned char m_biTangents_m_stride; // +0x74
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    int m18; // +0x18
    uint8_t pad1c[0x1c];
    void* m38; // +0x38
    int m40; // +0x40
    uint8_t pad44[0xc];
    void* m50; // +0x50
    int m58; // +0x58
    uint8_t pad5c[0xc];
    void* m68; // +0x68
    int m70; // +0x70
};

void hclBuffer_operator_assign(void*, void*, int, void*);

void hclBufferUtils_clampBuffer(hclBuffer* original, unsigned int startElement, unsigned int numVertices, Object2* bufferInOut)
{
    hclBuffer_operator_assign(bufferInOut, original, numVertices, bufferInOut);
    bufferInOut->m10 = ((uint8_t*)original->m_positions_m_bufferStart + ((unsigned __int64)(unsigned int)(original->m_positions_m_stride * startElement)));
    bufferInOut->m38 = ((uint8_t*)original->m_normals_m_bufferStart + ((unsigned __int64)(unsigned int)(original->m_normals_m_stride * startElement)));
    bufferInOut->m50 = ((uint8_t*)original->m_tangents_m_bufferStart + ((unsigned __int64)(unsigned int)(original->m_tangents_m_stride * startElement)));
    void* value3 = (uint8_t*)original->m_biTangents_m_bufferStart + ((unsigned __int64)(unsigned int)(original->m_biTangents_m_stride * startElement));
    bufferInOut->m18 = numVertices;
    bufferInOut->m40 = numVertices;
    bufferInOut->m58 = numVertices;
    bufferInOut->m70 = numVertices;
    bufferInOut->m68 = value3;
}
}   // namespace ns_hclBufferUtils_clampBuffer

// @f4 0x141e5fb70  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hclDualQuaternion_hkContainerHeapAllocator_clearAndDeallocate {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclDualQuaternion_hkContainerHeapAllocator_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclDualQuaternion_hkContainerHeapAllocator_clearAndDeallocate
