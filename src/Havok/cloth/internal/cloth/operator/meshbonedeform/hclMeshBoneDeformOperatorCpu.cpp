// Functions of Havok/cloth/internal/cloth/operator/meshbonedeform/hclMeshBoneDeformOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hclOperator.h"
#include "types/hclTransformSetUsageTracker.h"

// @f4 0x141ebbc40  Havok/cloth/internal/cloth/operator/meshbonedeform/hclMeshBoneDeformOperatorCpu.cpp:24
namespace ns_hclMeshBoneDeformOperator_ctor_hclMeshBoneDeformOperatorCpu {
struct hclMeshBoneDeformOperator;

struct hclMeshBoneDeformOperator
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    int m_type; // +0x18
    uint8_t pad1c[0xc];
    void* m_triangleBonePairs_m_data; // +0x28
    int m_triangleBonePairs_m_size; // +0x30
    unsigned int m_triangleBonePairs_m_capacityAndFlags; // +0x34
    void* m_triangleBoneStartForBone_m_data; // +0x38
    int m_triangleBoneStartForBone_m_size; // +0x40
    unsigned int m_triangleBoneStartForBone_m_capacityAndFlags; // +0x44
};

extern unsigned char hclOperator_vftable[];
extern unsigned char hclMeshBoneDeformOperator_vftable[];
void hkStringPtr_ctor_char(void*, int);
void hkStringPtr_operator_assign_char(void*, const char*);

void* hclMeshBoneDeformOperator_ctor(hclMeshBoneDeformOperator* apArg1)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->m0 = hclOperator_vftable;
    hkStringPtr_ctor_char(&apArg1->m10, 0);
    (&apArg1->m_type)[0] = 0x10;
    apArg1->m0 = hclMeshBoneDeformOperator_vftable;
    apArg1->m_triangleBonePairs_m_capacityAndFlags = 0x80000000;
    apArg1->m_triangleBonePairs_m_data = 0;
    (&apArg1->m_triangleBonePairs_m_size)[0] = 0;
    apArg1->m_triangleBoneStartForBone_m_data = 0;
    apArg1->m_triangleBoneStartForBone_m_size = 0;
    apArg1->m_triangleBoneStartForBone_m_capacityAndFlags = 0x80000000;
    hkStringPtr_operator_assign_char(&apArg1->m10, "Mesh Bone Deform");
    return apArg1;
}
}   // namespace ns_hclMeshBoneDeformOperator_ctor_hclMeshBoneDeformOperatorCpu

// @f4 0x141ebbcc0  Havok/cloth/internal/cloth/operator/meshbonedeform/hclMeshBoneDeformOperatorCpu.cpp:29
class hclMeshBoneDeformOperator;

unsigned int hclMeshBoneDeformOperator_spuElfsSupported(const hclMeshBoneDeformOperator*)
{
    return 0x1u;
}

// @f4 0x141ebbcd0  Havok/cloth/internal/cloth/operator/meshbonedeform/hclMeshBoneDeformOperatorCpu.cpp:34
struct Bool {
    char value;
    Bool(bool b) : value(b) {}
};

struct Buffer {
    char unused0[0x18];
    uint32_t vertices;
    char unused1c[0x14];
    uint32_t bones;
};

struct Context {
    char unused0[0x30];
    Buffer** buffers;
};

struct LocalHclMeshBoneDeformOperator {
    char unused0[0x20];
    int bufferIndex;
    Bool hclMeshBoneDeformOperator_spuSupported(const Context* context) const;
};

// src: RTTI (slot 4 of hclMeshBoneDeformOperator's vtable); the function's name is not known. Answers (as a one-byte
// boolean by value) whether the operator's buffer has at most 0x400 vertices and 0x400 bones.
Bool LocalHclMeshBoneDeformOperator::hclMeshBoneDeformOperator_spuSupported(const Context* context) const
{
    const Buffer* buffer = context->buffers[bufferIndex];
    if (buffer->vertices > 0x400) {
        return Bool(false);
    }
    return Bool(buffer->bones <= 0x400);
}

// @f4 0x141ebbd10  Havok/cloth/internal/cloth/operator/meshbonedeform/hclMeshBoneDeformOperatorCpu.cpp:176
namespace ns_hclMeshBoneDeformOperator_getBufferUsage {
struct hclMeshBoneDeformOperator;

struct hclMeshBoneDeformOperator
{
	char pad00[0x20];
	unsigned int m_inputBufferIdx;
};

void hclBufferUsageTracker_flagTrianglesRead(unsigned __int64, unsigned int);
void hclBufferUsageTracker_flagAllVerticesRead(unsigned __int64, unsigned int, unsigned int);

void hclMeshBoneDeformOperator_getBufferUsage(const hclMeshBoneDeformOperator* apThis, unsigned __int64 tracker)
{
	hclBufferUsageTracker_flagTrianglesRead(tracker, apThis->m_inputBufferIdx);
	hclBufferUsageTracker_flagAllVerticesRead(tracker, apThis->m_inputBufferIdx, 0);
}
}   // namespace ns_hclMeshBoneDeformOperator_getBufferUsage

// @f4 0x141ebbd50  Havok/cloth/internal/cloth/operator/meshbonedeform/hclMeshBoneDeformOperatorCpu.cpp:183
namespace ns_hclMeshBoneDeformOperator_getTransformSetUsage {


struct hclTransformSetUsage
{
    enum Component { COMPONENT_0 };
};

class hclClothData;



class hclMeshBoneDeformOperator : public hclOperator
{
public:
    struct TriangleBonePair { char pad[8]; };

    virtual void getTransformSetUsage(hclTransformSetUsageTracker& tracker) const;

    unsigned int m_inputBufferIdx;              // 0x20
    unsigned int m_outputTransformSetIdx;       // 0x24
    hkArray<TriangleBonePair, hkContainerHeapAllocator> m_triangleBonePairs;    // 0x28
    hkArray<unsigned short, hkContainerHeapAllocator> m_triangleBoneStartForBone; // 0x38
};

// src: PC_PDB_2019 0x141ebbd50
void hclMeshBoneDeformOperator::getTransformSetUsage(hclTransformSetUsageTracker& tracker) const
{
    const unsigned int numBones = m_triangleBoneStartForBone.getSize() - 1;
    for (unsigned int i = 0; i < numBones; i++)
    {
        const int numTriangles = m_triangleBoneStartForBone[i + 1] - m_triangleBoneStartForBone[i];
        if (numTriangles > 0)
            tracker.flagTransformWritten(m_outputTransformSetIdx, i, hclTransformSetUsage::COMPONENT_0);
    }
}
}   // namespace ns_hclMeshBoneDeformOperator_getTransformSetUsage

// @f4 0x141ebc3e0  Havok/cloth/internal/cloth/operator/meshbonedeform/hclMeshBoneDeformOperatorCpu.cpp:74
namespace ns_hclMeshBoneDeformOperator_buildTriangleTransforms {
class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        unsigned int m_time0;
        unsigned int m_time1;

        __forceinline void setTime()
        {
            m_time0 = static_cast<unsigned int>(__rdtsc());
        }
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;

    __forceinline static hkMonitorStream& getInstance();
    __forceinline hkBool memoryAvailable() const { return m_end < m_capacityMinus16; }
    __forceinline char* getEnd() const { return m_end; }
    __forceinline void setEnd(char* e) { m_end = e; }
};

extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

__forceinline hkMonitorStream& hkMonitorStream::getInstance()
{
    return *hkMonitorStream__m_instance.getData();
}

struct hclVectorBuffer
{
    hkVector4f* m_bufferStart;
    unsigned int m_stride;
    unsigned char m_type;
    unsigned int m_numElements;
};

struct hclTriangleBuffer
{
    const unsigned short* m_indices;
    unsigned int m_numTriangles;
    unsigned short m_format;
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

class hclMeshBoneDeformOperator
{
private:
    void _buildTriangleTransforms(
        const hclBuffer& inputMesh,
        hkArray<hkMatrix4f, hkContainerHeapAllocator>& triangleTransforms) const;
};

// src: PC_PDB_2019 0x141ebc3e0
void hclMeshBoneDeformOperator::_buildTriangleTransforms(
    const hclBuffer& inputMesh,
    hkArray<hkMatrix4f, hkContainerHeapAllocator>& triangleTransforms) const
{
    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = "TtBuild Triangle Transforms";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    const hclVectorBuffer& posBuf = inputMesh.m_positions;
    const hclTriangleBuffer& triBuf = inputMesh.m_triangles;
    const unsigned int numTriangles = triBuf.m_numTriangles;
    const hkVector4f* positions = posBuf.m_bufferStart;
    const unsigned short* indices = triBuf.m_indices;
    for (unsigned int i = 0; i < numTriangles; ++i)
    {
        const hkVector4f& v0 = positions[*indices++];
        const hkVector4f& v1 = positions[*indices++];
        const hkVector4f& v2 = positions[*indices++];
        hkMatrix4f& transform = triangleTransforms[i];
        hkVector4f center;
        center.setAdd(v0, v1);
        center.add(v2);
        center.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_3>());
        hkVector4f edge0;
        edge0.setSub(v0, center);
        hkVector4f edge1;
        edge1.setSub(v1, center);
        hkVector4f normal;
        normal.setCross(edge0, edge1);
        transform.setCols(edge0, edge1, normal, center);
        transform.resetFourthRow();
    }

    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = "Et";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
}
}   // namespace ns_hclMeshBoneDeformOperator_buildTriangleTransforms
