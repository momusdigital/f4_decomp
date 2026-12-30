// Functions of Havok/cloth/cloth/operator/updatevertexframes/hclUpdateSomeVertexFramesOperatorCpu in the original source (src: PDB 1.10.155).
#define HKVOLATILE_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include "shared/hclOperator.h"
#include "types/hclClothInstance.h"
#include "types/hclVectorBuffer.h"

// @f4 0x141e2f830  Havok/cloth/cloth/operator/updatevertexframes/hclUpdateSomeVertexFramesOperatorCpu.cpp:35
namespace ns_hclUpdateSomeVertexFramesOperator_ctor_hclUpdateSomeVertexFramesOperatorCpu {
extern "C" {
extern void* hclOperator_vftable[];
extern void* hclUpdateSomeVertexFramesOperator_vftable[];
}

void hkStringPtr_ctor_char(void*, int);
void hkStringPtr_operator_assign_char(void*, const char*);

struct hclUpdateSomeVertexFramesOperator
{
    void* m0;
    uint32_t m_memSizeAndRefCount;
    uint8_t padc[0x4];
    uint8_t m10;
    uint8_t pad11[0x7];
    int m_type;
    uint8_t pad1c[0x4];
    void* m_involvedTriangles_m_data;
    int m_involvedTriangles_m_size;
    uint32_t m_involvedTriangles_m_capacityAndFlags;
    void* m_involvedVertices_m_data;
    int m_involvedVertices_m_size;
    uint32_t m_involvedVertices_m_capacityAndFlags;
    void* m_selectionVertexToInvolvedVertex_m_data;
    int m_selectionVertexToInvolvedVertex_m_size;
    uint32_t m_selectionVertexToInvolvedVertex_m_capacityAndFlags;
    void* m_involvedVertexToNormalID_m_data;
    int m_involvedVertexToNormalID_m_size;
    uint32_t m_involvedVertexToNormalID_m_capacityAndFlags;
    void* m_triangleFlips_m_data;
    int m_triangleFlips_m_size;
    uint32_t m_triangleFlips_m_capacityAndFlags;
    void* m_referenceVertices_m_data;
    int m_referenceVertices_m_size;
    uint32_t m_referenceVertices_m_capacityAndFlags;
    void* m_tangentEdgeCosAngle_m_data;
    int m_tangentEdgeCosAngle_m_size;
    uint32_t m_tangentEdgeCosAngle_m_capacityAndFlags;
    void* m_tangentEdgeSinAngle_m_data;
    int m_tangentEdgeSinAngle_m_size;
    uint32_t m_tangentEdgeSinAngle_m_capacityAndFlags;
    void* m_biTangentFlip_m_data;
    int m_biTangentFlip_m_size;
    uint32_t m_biTangentFlip_m_capacityAndFlags;
    int m_bufferIdx;
    uint8_t padb4[0x4];
    uint8_t m_updateNormals;
    uint8_t m_updateTangents;
    uint8_t m_updateBiTangents;
};

void* hclUpdateSomeVertexFramesOperator_ctor(hclUpdateSomeVertexFramesOperator* apArg1)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001u;
    apArg1->m0 = hclOperator_vftable;
    hkStringPtr_ctor_char(&apArg1->m10, 0);
    apArg1->m_type = 0xd;
    apArg1->m0 = hclUpdateSomeVertexFramesOperator_vftable;
    (&apArg1->m_involvedTriangles_m_capacityAndFlags)[0] = 0x80000000u;
    apArg1->m_involvedTriangles_m_data = 0;
    apArg1->m_involvedTriangles_m_size = 0;
    apArg1->m_involvedVertices_m_data = 0;
    apArg1->m_involvedVertices_m_size = 0;
    (&apArg1->m_involvedVertices_m_capacityAndFlags)[0] = 0x80000000u;
    apArg1->m_selectionVertexToInvolvedVertex_m_data = 0;
    apArg1->m_selectionVertexToInvolvedVertex_m_size = 0;
    (&apArg1->m_selectionVertexToInvolvedVertex_m_capacityAndFlags)[0] = 0x80000000u;
    apArg1->m_involvedVertexToNormalID_m_data = 0;
    apArg1->m_involvedVertexToNormalID_m_size = 0;
    (&apArg1->m_involvedVertexToNormalID_m_capacityAndFlags)[0] = 0x80000000u;
    apArg1->m_triangleFlips_m_data = 0;
    apArg1->m_triangleFlips_m_size = 0;
    (&apArg1->m_triangleFlips_m_capacityAndFlags)[0] = 0x80000000u;
    apArg1->m_referenceVertices_m_data = 0;
    apArg1->m_referenceVertices_m_size = 0;
    (&apArg1->m_referenceVertices_m_capacityAndFlags)[0] = 0x80000000u;
    apArg1->m_tangentEdgeCosAngle_m_data = 0;
    apArg1->m_tangentEdgeCosAngle_m_size = 0;
    (&apArg1->m_tangentEdgeCosAngle_m_capacityAndFlags)[0] = 0x80000000u;
    apArg1->m_tangentEdgeSinAngle_m_data = 0;
    apArg1->m_tangentEdgeSinAngle_m_size = 0;
    (&apArg1->m_tangentEdgeSinAngle_m_capacityAndFlags)[0] = 0x80000000u;
    apArg1->m_biTangentFlip_m_data = 0;
    apArg1->m_biTangentFlip_m_size = 0;
    (&apArg1->m_biTangentFlip_m_capacityAndFlags)[0] = 0x80000000u;
    apArg1->m_bufferIdx = 0;
    (&apArg1->m_updateNormals)[0] = 1;
    (&apArg1->m_updateTangents)[0] = 1;
    apArg1->m_updateBiTangents = 1;
    hkStringPtr_operator_assign_char(&apArg1->m10, "Update Some Vertex Frames");
    return apArg1;
}
}   // namespace ns_hclUpdateSomeVertexFramesOperator_ctor_hclUpdateSomeVertexFramesOperatorCpu

// @f4 0x141e2f940  Havok/cloth/cloth/operator/updatevertexframes/hclUpdateSomeVertexFramesOperatorCpu.cpp:757
class hclUpdateSomeVertexFramesOperator;

unsigned int hclUpdateSomeVertexFramesOperator_spuElfsSupported(const hclUpdateSomeVertexFramesOperator*)
{
    return 0x1u;
}

// @f4 0x141e2f950  Havok/cloth/cloth/operator/updatevertexframes/hclUpdateSomeVertexFramesOperatorCpu.cpp:763
namespace ns_hclUpdateSomeVertexFramesOperator_spuSupported {
extern const float real_3f8ccccd;
struct hkBool { char m_bool; };

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};



struct hclUpdateSomeVertexFramesOperator : hclOperator
{
    hkArray<char[12]> m_involvedTriangles;
    hkArray<unsigned short> m_involvedVertices;
    hkArray<unsigned short> m_selectionVertexToInvolvedVertex;
    hkArray<unsigned short> m_involvedVertexToNormalID;
    hkArray<unsigned char> m_triangleFlips;
    hkArray<unsigned short> m_referenceVertices;
    hkArray<float> m_tangentEdgeCosAngle;
    hkArray<float> m_tangentEdgeSinAngle;
    hkArray<float> m_biTangentFlip;
    unsigned int m_bufferIdx;
    unsigned int m_numUniqueNormalIDs;
    hkBool m_updateNormals;
    hkBool m_updateTangents;
    hkBool m_updateBiTangents;

    virtual hkBool spuSupported(const hclClothInstance*) const;
};

// src: PC_PDB_2019 0x141e2f950
hkBool hclUpdateSomeVertexFramesOperator::spuSupported(const hclClothInstance*) const
{
    int normalsSize = 0;
    int tangentsSize = 0;
    if (m_updateNormals.m_bool)
    {
        int sz = m_involvedVertexToNormalID.m_size
               + 2 * (m_involvedVertices.m_size + m_selectionVertexToInvolvedVertex.m_size + 4 * (m_numUniqueNormalIDs + 0x540))
               + 3 * m_involvedTriangles.m_size;
        normalsSize = (int)((float)(m_triangleFlips.m_size + 2 * sz) * real_3f8ccccd);
    }
    if (m_updateTangents.m_bool)
    {
        int sz = 4 * (m_tangentEdgeSinAngle.m_size + m_tangentEdgeCosAngle.m_size + m_referenceVertices.m_size
                      + m_selectionVertexToInvolvedVertex.m_size + m_involvedVertices.m_size) + 0x8400;
        if (m_updateBiTangents.m_bool)
            sz += 4 * m_biTangentFlip.m_size + 0x3800;
        tangentsSize = (int)((float)sz * real_3f8ccccd);
    }
    int total = normalsSize > tangentsSize ? normalsSize : tangentsSize;
    hkBool result;
    result.m_bool = (unsigned)total <= 0x1e000;
    return result;
}
}   // namespace ns_hclUpdateSomeVertexFramesOperator_spuSupported

// @f4 0x141e2fa30  Havok/cloth/cloth/operator/updatevertexframes/hclUpdateSomeVertexFramesOperatorCpu.cpp:41
namespace ns_hclUpdateSomeVertexFramesOperator_getBufferUsage {
struct hclUpdateSomeVertexFramesOperator;

struct hclUpdateSomeVertexFramesOperator
{
    uint8_t pad0[0x20];
    void* m_involvedTriangles_m_data;
    int m_involvedTriangles_m_size;
    uint8_t pad2c[0x4];
    void* m_involvedVertices_m_data;
    uint8_t pad38[0x8];
    void* m_selectionVertexToInvolvedVertex_m_data;
    int m_selectionVertexToInvolvedVertex_m_size;
    uint8_t pad4c[0x64];
    int m_bufferIdx;
    uint8_t padb4[0x4];
    unsigned char m_updateNormals;
    unsigned char m_updateTangents;
    unsigned char m_updateBiTangents;
};

void* hclBufferUsageTracker_flagVertexRead(void*, int, int, int);
void* hclBufferUsageTracker_flagVertexWritten(void*, int, int, int);

void hclUpdateSomeVertexFramesOperator_getBufferUsage(const hclUpdateSomeVertexFramesOperator* apArg1, void* tracker)
{
    if (apArg1->m_updateNormals != 0)
    {
        int index = 0;
        if (apArg1->m_involvedTriangles_m_size > 0)
        {
            __int64 cur = 0;
            do
            {
                void* value3 = (uint8_t*)apArg1->m_involvedTriangles_m_data + cur;
                __int64 cur3 = 0;
                do
                {
                    hclBufferUsageTracker_flagVertexRead(tracker, apArg1->m_bufferIdx, ((unsigned short*)value3)[cur3], 0);
                    cur3 = cur3 + 1;
                } while (cur3 < 3);
                cur = cur + 6;
                index = index + 1;
            } while (index < apArg1->m_involvedTriangles_m_size);
        }
    }
    int value18 = 0;
    if (apArg1->m_selectionVertexToInvolvedVertex_m_size > 0)
    {
        int cur4 = 0;
        __int64 cur5 = 0;
        int value11;
        do
        {
            value11 = ((unsigned short*)apArg1->m_involvedVertices_m_data)[(unsigned int)(*(unsigned short*)((uint8_t*)apArg1->m_selectionVertexToInvolvedVertex_m_data + cur5))];
            if (apArg1->m_updateNormals != 0)
            {
                int value9 = ((unsigned short*)apArg1->m_involvedVertices_m_data)[(unsigned int)(*(unsigned short*)((uint8_t*)apArg1->m_selectionVertexToInvolvedVertex_m_data + cur5))];
                hclBufferUsageTracker_flagVertexWritten(tracker, apArg1->m_bufferIdx, ((unsigned short*)apArg1->m_involvedVertices_m_data)[(unsigned int)(*(unsigned short*)((uint8_t*)apArg1->m_selectionVertexToInvolvedVertex_m_data + cur5))], 1);
                value11 = value9;
            }
            if (apArg1->m_updateTangents != 0)
            {
                hclBufferUsageTracker_flagVertexRead(tracker, apArg1->m_bufferIdx, value11, 0);
                hclBufferUsageTracker_flagVertexRead(tracker, apArg1->m_bufferIdx, value11, 1);
                hclBufferUsageTracker_flagVertexWritten(tracker, apArg1->m_bufferIdx, value11, 2);
            }
            if (apArg1->m_updateBiTangents != 0)
            {
                hclBufferUsageTracker_flagVertexRead(tracker, apArg1->m_bufferIdx, value11, 0);
                hclBufferUsageTracker_flagVertexRead(tracker, apArg1->m_bufferIdx, value11, 1);
                hclBufferUsageTracker_flagVertexWritten(tracker, apArg1->m_bufferIdx, value11, 3);
            }
            cur4 = cur4 + 1;
            cur5 = cur5 + 2;
        } while (cur4 < apArg1->m_selectionVertexToInvolvedVertex_m_size);
        value18 = cur4;
    }
}
}   // namespace ns_hclUpdateSomeVertexFramesOperator_getBufferUsage

// @f4 0x141e2fbc0  Havok/cloth/cloth/operator/updatevertexframes/hclUpdateSomeVertexFramesOperatorCpu.cpp:81
class hclUpdateSomeVertexFramesOperator;

// src: RTTI (slot 8 of hclUpdateSomeVertexFramesOperator's vtable); the function's name is not known. It does nothing (an empty virtual function).
void hclUpdateSomeVertexFramesOperator_getTransformSetUsage(hclUpdateSomeVertexFramesOperator* object)
{
}

// @f4 0x141e2fbd0  Havok/cloth/cloth/operator/updatevertexframes/hclUpdateSomeVertexFramesOperatorCpu.cpp:88
namespace ns_hclUpdateSomeVertexFramesOperator_executeCpu {
struct hclBuffer
{
    uint8_t unk00[0x20];
    uint8_t inputAIsSimd;
    uint8_t unk21[0x27];
    uint8_t inputBIsSimd;
    uint8_t unk49[0x7];
    void* m_tangents_m_bufferStart;
    uint8_t unk58[0x8];
    uint8_t outputAIsSimd;
    uint8_t unk61[0x7];
    void* m_biTangents_m_bufferStart;
    uint8_t unk70[0x8];
    uint8_t outputBIsSimd;
};

struct hclUpdateSomeVertexFramesOperator
{
    uint8_t unk00[0xb8];
    uint8_t m_updateNormals;
    uint8_t m_updateTangents;
    uint8_t m_updateBiTangents;
    void executeCpu(hclBuffer& buffer);
};

void hclUpdateSomeVertexFramesOperator_execute_N_SimdVertexFrameUpdateInput(hclUpdateSomeVertexFramesOperator* op, hclBuffer* buffer);
void hclUpdateSomeVertexFramesOperator_execute_N_FloatVertexFrameUpdateInput(hclUpdateSomeVertexFramesOperator* op, hclBuffer* buffer);
void hclUpdateSomeVertexFramesOperator_execute_TB_FloatVertexFrameUpdateInput(hclUpdateSomeVertexFramesOperator* op, hclBuffer* buffer);
void hclUpdateSomeVertexFramesOperator_execute_TB_SimdVertexFrameUpdateInput(hclUpdateSomeVertexFramesOperator* op, hclBuffer* buffer);
void hclUpdateSomeVertexFramesOperator_execute_TB_FloatVertexFrameUpdateInput_SimdVertexFrameUpdateOutput(hclUpdateSomeVertexFramesOperator* op, hclBuffer* buffer);
void hclUpdateSomeVertexFramesOperator_execute_TB_SimdVertexFrameUpdateInput_FloatVertexFrameUpdateOutput(hclUpdateSomeVertexFramesOperator* op, hclBuffer* buffer);
void hclUpdateSomeVertexFramesOperator_execute_TB_SimdVertexFrameUpdateInput_SimdVertexFrameUpdateOutput(hclUpdateSomeVertexFramesOperator* op, hclBuffer* buffer);
void hclUpdateSomeVertexFramesOperator_execute_T_FloatVertexFrameUpdateInput_FloatVertexFrameUpdateOutput(hclUpdateSomeVertexFramesOperator* op, hclBuffer* buffer);
void hclUpdateSomeVertexFramesOperator_execute_T_SimdVertexFrameUpdateInput_FloatVertexFrameUpdateInput(hclUpdateSomeVertexFramesOperator* op, hclBuffer* buffer);
void hclUpdateSomeVertexFramesOperator_execute_T_SimdVertexFrameUpdateInput_FloatVertexFrameUpdateOutput(hclUpdateSomeVertexFramesOperator* op, hclBuffer* buffer);
void hclUpdateSomeVertexFramesOperator_execute_T_SimdVertexFrameUpdateOutput(hclUpdateSomeVertexFramesOperator* op, hclBuffer* buffer);

static inline uint8_t AppendFlag(uint8_t index, uint8_t flag)
{
    return static_cast<uint8_t>(index * 2 + flag);
}

void hclUpdateSomeVertexFramesOperator::executeCpu(hclBuffer& meshInOut)
{
    uint8_t simdA = meshInOut.inputAIsSimd & 1;
    uint8_t simdB = meshInOut.inputBIsSimd & 1;

    if (m_updateNormals)
    {
        uint8_t index = AppendFlag(simdA, simdB);
        switch (index)
        {
        case 0: hclUpdateSomeVertexFramesOperator_execute_N_FloatVertexFrameUpdateInput(this, &meshInOut); break;
        case 1: hclUpdateSomeVertexFramesOperator_execute_N_FloatVertexFrameUpdateInput(this, &meshInOut); break;
        case 2: hclUpdateSomeVertexFramesOperator_execute_N_FloatVertexFrameUpdateInput(this, &meshInOut); break;
        case 3: hclUpdateSomeVertexFramesOperator_execute_N_SimdVertexFrameUpdateInput(this, &meshInOut); break;
        }
    }

    if (!m_updateTangents || !meshInOut.m_tangents_m_bufferStart)
        return;

    uint8_t simdC = meshInOut.outputAIsSimd & 1;

    if (m_updateBiTangents && meshInOut.m_biTangents_m_bufferStart)
    {
        uint8_t index = simdA;
        index = AppendFlag(index, simdB);
        index = AppendFlag(index, simdC);
        index = AppendFlag(index, meshInOut.outputBIsSimd & 1);
        switch (index)
        {
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
            hclUpdateSomeVertexFramesOperator_execute_TB_FloatVertexFrameUpdateInput(this, &meshInOut);
            break;
        case 8: case 9: case 10:
            hclUpdateSomeVertexFramesOperator_execute_TB_SimdVertexFrameUpdateInput(this, &meshInOut);
            break;
        case 11:
            hclUpdateSomeVertexFramesOperator_execute_TB_FloatVertexFrameUpdateInput_SimdVertexFrameUpdateOutput(this, &meshInOut);
            break;
        case 12: case 13: case 14:
            hclUpdateSomeVertexFramesOperator_execute_TB_SimdVertexFrameUpdateInput_FloatVertexFrameUpdateOutput(this, &meshInOut);
            break;
        case 15:
            hclUpdateSomeVertexFramesOperator_execute_TB_SimdVertexFrameUpdateInput_SimdVertexFrameUpdateOutput(this, &meshInOut);
            break;
        }
    }
    else
    {
        uint8_t index = simdA;
        index = AppendFlag(index, simdB);
        index = AppendFlag(index, simdC);
        switch (index)
        {
        case 0: case 1: case 2: case 3:
            hclUpdateSomeVertexFramesOperator_execute_T_FloatVertexFrameUpdateInput_FloatVertexFrameUpdateOutput(this, &meshInOut);
            break;
        case 4: case 5:
            hclUpdateSomeVertexFramesOperator_execute_T_SimdVertexFrameUpdateInput_FloatVertexFrameUpdateInput(this, &meshInOut);
            break;
        case 6:
            hclUpdateSomeVertexFramesOperator_execute_T_SimdVertexFrameUpdateInput_FloatVertexFrameUpdateOutput(this, &meshInOut);
            break;
        case 7:
            hclUpdateSomeVertexFramesOperator_execute_T_SimdVertexFrameUpdateOutput(this, &meshInOut);
            break;
        }
    }
}
}   // namespace ns_hclUpdateSomeVertexFramesOperator_executeCpu

// @f4 0x141e2fe10  Havok/cloth/cloth/operator/updatevertexframes/hclnormalsflipper.inl:215
extern __declspec(align(16)) const hkInt32 xmm_40800000408000004080000040800000[4];

class hclNormalsFlipper {
public:
    static void flip_8_normals(hkUint8 byte_flip, hkVector4f& N0, hkVector4f& N1, hkVector4f& N2, hkVector4f& N3,
                               hkVector4f& N4, hkVector4f& N5, hkVector4f& N6, hkVector4f& N7);
};

// src: PC_PDB_2019 0x141ebf770
void hclNormalsFlipper::flip_8_normals(hkUint8 byte_flip, hkVector4f& N0, hkVector4f& N1, hkVector4f& N2, hkVector4f& N3,
                                       hkVector4f& N4, hkVector4f& N5, hkVector4f& N6, hkVector4f& N7)
{
    const hkVector4f& one = hkVector4f::getConstant<HK_QUADREAL_1>();
    const hkQuadFloat32 twoQuad = *(__m128*)xmm_40800000408000004080000040800000;
    hkVector4f two; two.m_quad = twoQuad;

    hkVector4f f0; f0.setAll(hkFloat32(byte_flip >> 7));
    hkVector4f f1; f1.setAll(hkFloat32((byte_flip >> 6) & 1));
    hkVector4f f2; f2.setAll(hkFloat32((byte_flip >> 5) & 1));
    hkVector4f f3; f3.setAll(hkFloat32((byte_flip >> 4) & 1));
    hkVector4f f4; f4.setAll(hkFloat32((byte_flip >> 3) & 1));
    hkVector4f f5; f5.setAll(hkFloat32((byte_flip >> 2) & 1));
    hkVector4f f6; f6.setAll(hkFloat32((byte_flip >> 1) & 1));
    hkVector4f f7; f7.setAll(hkFloat32(byte_flip & 1));

    f0.mul(two); f0.setSub(one, f0);
    f1.mul(two); f1.setSub(one, f1);
    f2.mul(two); f2.setSub(one, f2);
    f3.mul(two); f3.setSub(one, f3);
    f4.mul(two); f4.setSub(one, f4);
    f5.mul(two); f5.setSub(one, f5);
    f6.mul(two); f6.setSub(one, f6);
    f7.mul(two); f7.setSub(one, f7);

    N0.mul(f0);
    N1.mul(f1);
    N2.mul(f2);
    N3.mul(f3);
    N4.mul(f4);
    N5.mul(f5);
    N6.mul(f6);
    N7.mul(f7);
}

// @f4 0x141e31d90  Havok/cloth/cloth/operator/updatevertexframes/hclUpdateSomeVertexFramesOperatorCpu.cpp:461
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclUpdateSomeVertexFramesOperator_execute_T_FloatVertexFrameUpdateInput_FloatVertexFrameUpdateOutput {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HKVOLATILE_SPECIAL_MEMBERS

class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;

        __forceinline void setTime()
        {
            m_time0 = static_cast<hkUint32>(__rdtsc());
        }
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;

    static __forceinline hkMonitorStream& getInstance();

    __forceinline hkBool memoryAvailable() const
    {
        return m_end < m_capacityMinus16;
    }

    __forceinline void* expandby(int size)
    {
        void* h = m_end;
        m_end = m_end + size;
        return h;
    }
};

extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

__forceinline hkMonitorStream& hkMonitorStream::getInstance()
{
    return *hkMonitorStream__m_instance.getData();
}

static __forceinline void hkTimerBegin(const char* name)
{
    hkMonitorStream& mStream = hkMonitorStream::getInstance();
    if (mStream.memoryAvailable())
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.m_end);
        h->m_commandAndMonitor = name;
        h->setTime();
        mStream.m_end = reinterpret_cast<char*>(h + 1);
    }
}

static __forceinline void hkTimerEnd()
{
    hkMonitorStream& mStream = hkMonitorStream::getInstance();
    if (mStream.memoryAvailable())
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.m_end);
        h->m_commandAndMonitor = "Et";
        h->setTime();
        mStream.m_end = reinterpret_cast<char*>(h + 1);
    }
}

struct hclVectorBuffer
{
    void* m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkUint32 m_flags;
};

struct hclTriangleBuffer
{
    void* m_bufferStart;
    hkUint32 m_numElements;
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
    hkUint32 m_currentShadowIndex;
};
static_assert(sizeof(hclBuffer) == 272, "hclBuffer size");

class FloatVertexFrameUpdateInput
{
public:
    static __forceinline hkVector4f get(const hclVectorBuffer& buf, int idx)
    {
        hkVector4f v;
        v.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkFloat32*>(
            reinterpret_cast<const hkUint8*>(buf.m_bufferStart) + idx * buf.m_stride));
        return v;
    }
};

class FloatVertexFrameUpdateOutput
{
public:
    static __forceinline void set(const hclVectorBuffer& buf, int idx, hkVector4fParameter v)
    {
        v.store<3>(reinterpret_cast<hkFloat32*>(
            reinterpret_cast<hkUint8*>(buf.m_bufferStart) + idx * buf.m_stride));
    }
};

static_assert(sizeof(hclOperator) == 32, "hclOperator size");

class hclUpdateSomeVertexFramesOperator : public hclOperator
{
public:
    struct Triangle
    {
        hkUint16 m_indices[3];
    };

    hkArray<Triangle> m_involvedTriangles;
    hkArray<hkUint16> m_involvedVertices;
    hkArray<hkUint16> m_selectionVertexToInvolvedVertex;
    hkArray<hkUint16> m_involvedVertexToNormalID;
    hkArray<hkUint8> m_triangleFlips;
    hkArray<hkUint16> m_referenceVertices;
    hkArray<hkFloat32> m_tangentEdgeCosAngle;
    hkArray<hkFloat32> m_tangentEdgeSinAngle;
    hkArray<hkFloat32> m_biTangentFlip;
    hkUint32 m_bufferIdx;
    hkUint32 m_numUniqueNormalIDs;
    hkBool m_updateNormals;
    hkBool m_updateTangents;
    hkBool m_updateBiTangents;

protected:
    template <typename PosInput, typename NormInput, typename TanOutput>
    void _execute_T(hclBuffer& meshInOut) const;
};
static_assert(sizeof(hclUpdateSomeVertexFramesOperator) == 0xc0, "hclUpdateSomeVertexFramesOperator size");

// src: PC_PDB_2019 0x141e31d90
template <typename PosInput, typename NormInput, typename TanOutput>
void hclUpdateSomeVertexFramesOperator::_execute_T(hclBuffer& meshInOut) const
{
    hkTimerBegin("TtUpdate Some Vertex Frames (T)");

    hclVectorBuffer positionsPlug = meshInOut.m_positions;
    hclVectorBuffer normalsPlug = meshInOut.m_normals;
    hclVectorBuffer tangentsPlug = meshInOut.m_tangents;

    const int numVertices = m_selectionVertexToInvolvedVertex.getSize();
    const int numGroups = numVertices / 4;
    int currentIdx = 0;
    for (int g = 0; g < numGroups; ++g)
    {
        const int i = currentIdx;
        const hkUint16 v0 = m_involvedVertices[m_selectionVertexToInvolvedVertex[i + 0]];
        const hkUint16 v1 = m_involvedVertices[m_selectionVertexToInvolvedVertex[i + 1]];
        const hkUint16 v2 = m_involvedVertices[m_selectionVertexToInvolvedVertex[i + 2]];
        const hkUint16 v3 = m_involvedVertices[m_selectionVertexToInvolvedVertex[i + 3]];

        const hkVector4f n0 = NormInput::get(normalsPlug, v0);
        const hkVector4f n1 = NormInput::get(normalsPlug, v1);
        const hkVector4f n2 = NormInput::get(normalsPlug, v2);
        const hkVector4f n3 = NormInput::get(normalsPlug, v3);

        const hkVector4f p0 = PosInput::get(positionsPlug, v0);
        const hkVector4f p1 = PosInput::get(positionsPlug, v1);
        const hkVector4f p2 = PosInput::get(positionsPlug, v2);
        const hkVector4f p3 = PosInput::get(positionsPlug, v3);

        const hkUint16 ref0 = m_referenceVertices[currentIdx + 0];
        const hkUint16 ref1 = m_referenceVertices[currentIdx + 1];
        const hkUint16 ref2 = m_referenceVertices[currentIdx + 2];
        const hkUint16 ref3 = m_referenceVertices[currentIdx + 3];

        const hkVector4f r0 = PosInput::get(positionsPlug, ref0);
        const hkVector4f r1 = PosInput::get(positionsPlug, ref1);
        const hkVector4f r2 = PosInput::get(positionsPlug, ref2);
        const hkVector4f r3 = PosInput::get(positionsPlug, ref3);

        hkVector4f e0, e1, e2, e3;
        e0.setSub(r0, p0);
        e1.setSub(r1, p1);
        e2.setSub(r2, p2);
        e3.setSub(r3, p3);

        hkVector4f u0, u1, u2, u3;
        const hkFloat32 f0 = n0.dot<3>(e0); u0.setSubMul(e0, n0, hkSimdFloat32(f0));
        const hkFloat32 f1 = n1.dot<3>(e1); u1.setSubMul(e1, n1, hkSimdFloat32(f1));
        const hkFloat32 f2 = n2.dot<3>(e2); u2.setSubMul(e2, n2, hkSimdFloat32(f2));
        const hkFloat32 f3 = n3.dot<3>(e3); u3.setSubMul(e3, n3, hkSimdFloat32(f3));

        u0.fastNormalize3();
        u1.fastNormalize3();
        u2.fastNormalize3();
        u3.fastNormalize3();

        hkVector4f t0, t1, t2, t3;
        t0.setCross(n0, u0);
        t1.setCross(n1, u1);
        t2.setCross(n2, u2);
        t3.setCross(n3, u3);
        t0.mul(hkSimdFloat32(m_tangentEdgeSinAngle[i + 0]));
        t0.addMul(hkSimdFloat32(m_tangentEdgeCosAngle[currentIdx + 0]), u0);
        t1.mul(hkSimdFloat32(m_tangentEdgeSinAngle[i + 1]));
        t1.addMul(hkSimdFloat32(m_tangentEdgeCosAngle[currentIdx + 1]), u1);
        t2.mul(hkSimdFloat32(m_tangentEdgeSinAngle[i + 2]));
        t2.addMul(hkSimdFloat32(m_tangentEdgeCosAngle[currentIdx + 2]), u2);
        t3.mul(hkSimdFloat32(m_tangentEdgeSinAngle[i + 3]));
        t3.addMul(hkSimdFloat32(m_tangentEdgeCosAngle[currentIdx + 3]), u3);

        TanOutput::set(tangentsPlug, v0, t0);
        TanOutput::set(tangentsPlug, v1, t1);
        TanOutput::set(tangentsPlug, v2, t2);
        TanOutput::set(tangentsPlug, v3, t3);
        currentIdx += 4;
    }

    const hkUint8 numRemainder = static_cast<hkUint8>(static_cast<hkUint8>(m_selectionVertexToInvolvedVertex.getSize()) % 4);
    for (hkUint8 r = 0; r < numRemainder; ++r)
    {
        const int v = m_involvedVertices[m_selectionVertexToInvolvedVertex[currentIdx]];
        const hkVector4f n = NormInput::get(normalsPlug, v);
        const hkUint16 ref = m_referenceVertices[currentIdx];
        const hkVector4f p = PosInput::get(positionsPlug, v);
        const hkVector4f refPos = PosInput::get(positionsPlug, ref);
        hkVector4f e;
        e.setSub(refPos, p);

        hkVector4f u;
        const hkFloat32 f = n.dot<3>(e); u.setSubMul(e, n, hkSimdFloat32(f));
        u.fastNormalize3();

        hkVector4f t;
        t.setCross(n, u);
        t.mul(hkSimdFloat32(m_tangentEdgeSinAngle[currentIdx]));
        t.addMul(hkSimdFloat32(m_tangentEdgeCosAngle[currentIdx]), u);

        TanOutput::set(tangentsPlug, v, t);
        ++currentIdx;
    }

    hkTimerEnd();
}

template void hclUpdateSomeVertexFramesOperator::_execute_T<FloatVertexFrameUpdateInput, FloatVertexFrameUpdateInput, FloatVertexFrameUpdateOutput>(hclBuffer& meshInOut) const;
}   // namespace ns_hclUpdateSomeVertexFramesOperator_execute_T_FloatVertexFrameUpdateInput_FloatVertexFrameUpdateOutput
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e333f0  Havok/cloth/cloth/operator/updatevertexframes/hclUpdateSomeVertexFramesOperatorCpu.cpp:461
namespace ns_hclUpdateSomeVertexFramesOperator_execute_T_SimdVertexFrameUpdateInput_FloatVertexFrameUpdateInput {
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
struct hkMonitorStream {
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->m_commandAndMonitor = name;
            entry->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};
struct hclVectorBuffer {
    void *m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    unsigned m_flags;
    const void *simdAddress(hkUlong vertex) const {
        return static_cast<const char *>(m_bufferStart) + vertex * m_stride;
    }
    void *writeAddress(int vertex) const { return static_cast<char *>(m_bufferStart) + vertex * m_stride; }
};
struct hclTriangleBuffer {
    const void *m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    hkBool m_use16BitsIndices;
};
class hclBuffer : public hkReferencedObject {
  public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals, m_tangents;
};
enum hclOperatorType {};
class SimdVertexFrameUpdateInput {
  public:
    static __forceinline const hkVector4f &read(const hclVectorBuffer &buffer, unsigned vertex) {
        return *reinterpret_cast<const hkVector4f *>(buffer.simdAddress(vertex));
    }
};
class FloatVertexFrameUpdateInput {
  public:
    static __forceinline hkVector4f read(const hclVectorBuffer &buffer, int vertex) {
        const char *start = static_cast<const char *>(buffer.m_bufferStart);
        hkVector4f normal;
        normal.load<4, HK_IO_NATIVE_ALIGNED>(
            reinterpret_cast<const float *>(start + vertex * buffer.m_stride));
        return normal;
    }
};
class FloatVertexFrameUpdateOutput {
  public:
    static __forceinline void write(const hclVectorBuffer &buffer, int vertex, const hkVector4f &tangent) {
        void *dst = buffer.writeAddress(vertex);
        tangent.store<3, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<float *>(dst));
    }
};
class hclUpdateSomeVertexFramesOperator : public hclOperator {
  protected:
    struct Triangle {
        hkUint16 m_indices[3];
    };
    hkArray<Triangle> m_involvedTriangles;
    hkArray<hkUint16> m_involvedVertices, m_selectionVertexToInvolvedVertex, m_involvedVertexToNormalID;
    hkArray<hkUint8> m_triangleFlips;
    hkArray<hkUint16> m_referenceVertices;
    hkArray<float> m_tangentEdgeCosAngle, m_tangentEdgeSinAngle, m_biTangentFlip;
    hkUint32 m_bufferIdx, m_numUniqueNormalIDs;
    hkBool m_updateNormals, m_updateTangents, m_updateBiTangents;
    __forceinline void rotateTangent(hkVector4f &tangent, const hkVector4f &edge, hkLong index) const {
        const hkSimdFloat32 sine = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeSinAngle.begin()[index]));
        const hkSimdFloat32 cosine =
            hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeCosAngle.begin()[index]));
        tangent.mul(sine);
        tangent.addMul(edge, cosine);
    }
    template <class Position, class Normal, class Tangent> void _execute_T(hclBuffer &meshInOut) const;
};

static __forceinline void projectOntoPlane(hkVector4f &edge, const hkVector4f &normal) {
    hkVector4f projection;
    projection.setDot<3>(edge, normal);
    edge.subMul(normal, hkSimdFloat32::fromFloat(projection(0)));
}

// src: PC_PDB_2019 0x141e333f0
template <class Position, class Normal, class Tangent>
void hclUpdateSomeVertexFramesOperator::_execute_T(hclBuffer &meshInOut) const {
    hkMonitorStream::getInstance().timer("TtUpdate Some Vertex Frames (T)");
    const hclVectorBuffer positionsPlug = meshInOut.m_positions;
    const hclVectorBuffer normalsPlug = meshInOut.m_normals;
    const hclVectorBuffer tangentsPlug = meshInOut.m_tangents;
    int i = 0;
    const int count = m_selectionVertexToInvolvedVertex.getSize();
    const int groups = count / 4;
    for (int group = 0; group < groups; ++group, i += 4) {
        const hkUint16 *selectionMap = m_selectionVertexToInvolvedVertex.begin();
        const hkLong start = i;
        const hkLong second = start + 1, third = start + 2, fourth = start + 3;
        hkVector4f edge0, edge1, edge2, edge3, tangent0, tangent1, tangent2, tangent3;
        const hkUint16 vertex0 = m_involvedVertices[selectionMap[start]];
        const hkUint16 vertex1 = m_involvedVertices[selectionMap[second]];
        const hkUint16 vertex2 = m_involvedVertices[selectionMap[third]];
        const hkUint16 vertex3 = m_involvedVertices[selectionMap[fourth]];
        hkVector4f normal0 = Normal::read(normalsPlug, vertex0);
        hkVector4f normal1 = Normal::read(normalsPlug, vertex1);
        hkVector4f normal2 = Normal::read(normalsPlug, vertex2);
        hkVector4f normal3 = Normal::read(normalsPlug, vertex3);
        edge0.setSub(Position::read(positionsPlug, m_referenceVertices.begin()[start]),
                     Position::read(positionsPlug, vertex0));
        edge1.setSub(Position::read(positionsPlug, m_referenceVertices.begin()[second]),
                     Position::read(positionsPlug, vertex1));
        edge2.setSub(Position::read(positionsPlug, m_referenceVertices.begin()[third]),
                     Position::read(positionsPlug, vertex2));
        edge3.setSub(Position::read(positionsPlug, m_referenceVertices.begin()[fourth]),
                     Position::read(positionsPlug, vertex3));
        projectOntoPlane(edge0, normal0);
        projectOntoPlane(edge1, normal1);
        projectOntoPlane(edge2, normal2);
        projectOntoPlane(edge3, normal3);
        edge0.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge1.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge2.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge3.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        tangent0.setPermutation<hkVectorPermutation::YZXW>(edge0);
        tangent0.mul(normal0);
        normal0.setPermutation<hkVectorPermutation::YZXW>(normal0);
        tangent0.subMul(normal0, edge0);
        tangent0.setPermutation<hkVectorPermutation::YZXW>(tangent0);
        tangent1.setPermutation<hkVectorPermutation::YZXW>(edge1);
        tangent1.mul(normal1);
        normal1.setPermutation<hkVectorPermutation::YZXW>(normal1);
        tangent1.subMul(normal1, edge1);
        tangent1.setPermutation<hkVectorPermutation::YZXW>(tangent1);
        tangent2.setPermutation<hkVectorPermutation::YZXW>(edge2);
        tangent2.mul(normal2);
        normal2.setPermutation<hkVectorPermutation::YZXW>(normal2);
        tangent2.subMul(normal2, edge2);
        tangent2.setPermutation<hkVectorPermutation::YZXW>(tangent2);
        tangent3.setPermutation<hkVectorPermutation::YZXW>(edge3);
        tangent3.mul(normal3);
        normal3.setPermutation<hkVectorPermutation::YZXW>(normal3);
        tangent3.subMul(normal3, edge3);
        tangent3.setPermutation<hkVectorPermutation::YZXW>(tangent3);
        rotateTangent(tangent0, edge0, start);
        rotateTangent(tangent1, edge1, second);
        rotateTangent(tangent2, edge2, third);
        rotateTangent(tangent3, edge3, fourth);
        Tangent::write(tangentsPlug, vertex0, tangent0);
        Tangent::write(tangentsPlug, vertex1, tangent1);
        Tangent::write(tangentsPlug, vertex2, tangent2);
        Tangent::write(tangentsPlug, vertex3, tangent3);
    }
    const hkUint8 selectionCountLow = hkUint8(m_selectionVertexToInvolvedVertex.getSize());
    const int remaining = hkUint8(selectionCountLow % 4);
    for (hkUint8 j = 0; j < remaining; ++j, ++i) {
        const hkLong start = i;
        hkUint16 vertex = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[start]];
        hkVector4f normal = Normal::read(normalsPlug, vertex);
        hkVector4f edge, tangent;
        edge.setSub(Position::read(positionsPlug, m_referenceVertices.begin()[start]),
                    Position::read(positionsPlug, vertex));
        projectOntoPlane(edge, normal);
        edge.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        tangent.setPermutation<hkVectorPermutation::YZXW>(edge);
        tangent.mul(normal);
        normal.setPermutation<hkVectorPermutation::YZXW>(normal);
        tangent.subMul(normal, edge);
        tangent.setPermutation<hkVectorPermutation::YZXW>(tangent);
        const hkSimdFloat32 cosine =
            hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeCosAngle.begin()[start]));
        const hkSimdFloat32 sine = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeSinAngle.begin()[start]));
        tangent.mul(sine);
        tangent.addMul(edge, cosine);
        Tangent::write(tangentsPlug, vertex, tangent);
    }
    hkMonitorStream::getInstance().timer(str_Et);
}
template void
hclUpdateSomeVertexFramesOperator::_execute_T<SimdVertexFrameUpdateInput, FloatVertexFrameUpdateInput,
                                              FloatVertexFrameUpdateOutput>(hclBuffer &) const;
}   // namespace ns_hclUpdateSomeVertexFramesOperator_execute_T_SimdVertexFrameUpdateInput_FloatVertexFrameUpdateInput

// @f4 0x141e33b90  Havok/cloth/cloth/operator/updatevertexframes/hclUpdateSomeVertexFramesOperatorCpu.cpp:600
namespace ns_hclUpdateSomeVertexFramesOperator_execute_TB_FloatVertexFrameUpdateInput {
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
struct hkMonitorStream {
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->m_commandAndMonitor = name;
            entry->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};
struct hclVectorBuffer {
    void *m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    unsigned m_flags;
    __forceinline const float *components(int vertex) const {
        const int offset = vertex * m_stride;
        return reinterpret_cast<const float *>(static_cast<const char *>(m_bufferStart) + offset);
    }

};
struct hclTriangleBuffer {
    const void *m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    hkBool m_use16BitsIndices;
};
class hclBuffer : public hkReferencedObject {
  public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals, m_tangents, m_biTangents;
};
enum hclOperatorType {};
class FloatVertexFrameUpdateInput {
  public:
    static __forceinline hkVector4f read(const hclVectorBuffer &buffer, int vertex) {
        hkVector4f value;
        value.load<4, HK_IO_NATIVE_ALIGNED>(buffer.components(vertex));
        return value;
    }
};
class FloatVertexFrameUpdateOutput {
  public:
    static __forceinline void write(const hclVectorBuffer &buffer, int vertex,
                                    const hkVector4f &tangent) {
        const int offset = vertex * buffer.m_stride;
        char *dst = static_cast<char *>(buffer.m_bufferStart) + offset;
        tangent.store<3, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<float *>(dst));
    }
};
class hclUpdateSomeVertexFramesOperator : public hclOperator {
  protected:
    struct Triangle {
        hkUint16 m_indices[3];
    };
    hkArray<Triangle> m_involvedTriangles;
    hkArray<hkUint16> m_involvedVertices, m_selectionVertexToInvolvedVertex, m_involvedVertexToNormalID;
    hkArray<hkUint8> m_triangleFlips;
    hkArray<hkUint16> m_referenceVertices;
    hkArray<float> m_tangentEdgeCosAngle, m_tangentEdgeSinAngle, m_biTangentFlip;
    hkUint32 m_bufferIdx, m_numUniqueNormalIDs;
    hkBool m_updateNormals, m_updateTangents, m_updateBiTangents;
    __forceinline void rotateTangent(hkVector4f &tangent, const hkVector4f &edge, hkLong index) const {
        const hkSimdFloat32 sine = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeSinAngle.begin()[index]));
        const hkSimdFloat32 cosine = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeCosAngle.begin()[index]));
        tangent.mul(sine);
        tangent.addMul(edge, cosine);
    }
    template <class Position, class Normal, class Tangent, class BiTangent> void _execute_TB(hclBuffer &meshInOut) const;
};

static __forceinline void projectOntoPlane(hkVector4f &edge, const hkVector4f &normal) {
    hkVector4f projection;
    projection.setDot<3>(edge, normal);
    edge.subMul(normal, hkSimdFloat32::fromFloat(projection(0)));
}

// src: PC_PDB_2019 0x141e33b90
template <class Position, class Normal, class Tangent, class BiTangent>
void hclUpdateSomeVertexFramesOperator::_execute_TB(hclBuffer &meshInOut) const {
    hkMonitorStream::getInstance().timer("TtUpdate Some Vertex Frames (TB)");
    const hclVectorBuffer positionsPlug = meshInOut.m_positions;
    const hclVectorBuffer normalsPlug = meshInOut.m_normals;
    const hclVectorBuffer tangentsPlug = meshInOut.m_tangents;
    const hclVectorBuffer biTangentsPlug = meshInOut.m_biTangents;
    int i = 0;
    const int groups = m_selectionVertexToInvolvedVertex.getSize() / 4;
    for (int group = 0; group < groups; ++group, i += 4) {
        const hkLong start = i;
        const hkLong second = start + 1, third = start + 2, fourth = start + 3;
        hkVector4f edge0, edge1, edge2, edge3;
        hkVector4f tangent0, tangent1, tangent2, tangent3;

        const hkUint16 vertex0 = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[start]];
        const hkUint16 vertex1 = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[second]];
        const hkUint16 vertex2 = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[third]];
        const hkUint16 vertex3 = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[fourth]];
        const hkVector4f normal0 = Normal::read(normalsPlug, vertex0);
        const hkVector4f normal1 = Normal::read(normalsPlug, vertex1);
        const hkVector4f normal2 = Normal::read(normalsPlug, vertex2);
        const hkVector4f normal3 = Normal::read(normalsPlug, vertex3);

        const hkVector4f position0 = Position::read(positionsPlug, vertex0);
        const hkVector4f position1 = Position::read(positionsPlug, vertex1);
        const hkVector4f position2 = Position::read(positionsPlug, vertex2);
        const hkVector4f position3 = Position::read(positionsPlug, vertex3);
        hkUint16 reference[4];
        reference[0] = m_referenceVertices.begin()[start];
        reference[1] = m_referenceVertices.begin()[second];
        reference[2] = m_referenceVertices.begin()[third];
        reference[3] = m_referenceVertices.begin()[fourth];

        const hkVector4f referencePosition0 = Position::read(positionsPlug, reference[0]);
        const hkVector4f referencePosition1 = Position::read(positionsPlug, reference[1]);
        const hkVector4f referencePosition2 = Position::read(positionsPlug, reference[2]);
        const hkVector4f referencePosition3 = Position::read(positionsPlug, reference[3]);
        edge0.setSub(referencePosition0, position0);
        edge1.setSub(referencePosition1, position1);
        edge2.setSub(referencePosition2, position2);
        edge3.setSub(referencePosition3, position3);
        projectOntoPlane(edge0, normal0);
        projectOntoPlane(edge1, normal1);
        projectOntoPlane(edge2, normal2);
        projectOntoPlane(edge3, normal3);
        edge0.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge1.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge2.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge3.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

        tangent0.setCross(normal0, edge0);
        tangent1.setCross(normal1, edge1);
        tangent2.setCross(normal2, edge2);
        tangent3.setCross(normal3, edge3);

        const hkSimdFloat32 sine0 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeSinAngle.begin()[start]));
        const hkSimdFloat32 cosine0 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeCosAngle.begin()[start]));
        tangent0.mul(sine0);
        tangent0.addMul(edge0, cosine0);
        const hkSimdFloat32 sine1 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeSinAngle.begin()[second]));
        const hkSimdFloat32 cosine1 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeCosAngle.begin()[second]));
        tangent1.mul(sine1);
        tangent1.addMul(edge1, cosine1);
        const hkSimdFloat32 sine2 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeSinAngle.begin()[third]));
        const hkSimdFloat32 cosine2 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeCosAngle.begin()[third]));
        tangent2.mul(sine2);
        tangent2.addMul(edge2, cosine2);
        const hkSimdFloat32 sine3 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeSinAngle.begin()[fourth]));
        const hkSimdFloat32 cosine3 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeCosAngle.begin()[fourth]));
        tangent3.mul(sine3);
        tangent3.addMul(edge3, cosine3);

        Tangent::write(tangentsPlug, vertex0, tangent0);
        Tangent::write(tangentsPlug, vertex1, tangent1);
        Tangent::write(tangentsPlug, vertex2, tangent2);
        Tangent::write(tangentsPlug, vertex3, tangent3);

        hkVector4f biTangent0, biTangent1, biTangent2, biTangent3;
        biTangent0.setCross(normal0, tangent0);
        biTangent1.setCross(normal1, tangent1);
        biTangent2.setCross(normal2, tangent2);
        biTangent3.setCross(normal3, tangent3);

        const hkArray<float> &flips = m_biTangentFlip;
        biTangent0.mul(hkSimdFloat32::convert(_mm_set1_ps(flips.begin()[start])));
        biTangent1.mul(hkSimdFloat32::convert(_mm_set1_ps(flips.begin()[second])));
        biTangent2.mul(hkSimdFloat32::convert(_mm_set1_ps(flips.begin()[third])));
        biTangent3.mul(hkSimdFloat32::convert(_mm_set1_ps(flips.begin()[fourth])));
        BiTangent::write(biTangentsPlug, vertex0, biTangent0);
        BiTangent::write(biTangentsPlug, vertex1, biTangent1);
        BiTangent::write(biTangentsPlug, vertex2, biTangent2);
        BiTangent::write(biTangentsPlug, vertex3, biTangent3);
    }
    const hkUint8 selectionCountLow = hkUint8(m_selectionVertexToInvolvedVertex.getSize());
    const int remaining = hkUint8(selectionCountLow % 4);
    for (hkUint8 j = 0; j < remaining; ++j, ++i) {
        const hkLong start = i;
        hkUint16 vertex = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[start]];
        const hkVector4f normal = Normal::read(normalsPlug, vertex);
        const hkUint16 reference = m_referenceVertices.begin()[start];
        hkVector4f edge, tangent;
        hkVector4f direction;
        edge.setSub(Position::read(positionsPlug, reference), Position::read(positionsPlug, vertex));
        projectOntoPlane(edge, normal);
        hkVector4f normalYZX;
        normalYZX.setPermutation<hkVectorPermutation::YZXW>(normal);
        direction = edge;
        direction.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        tangent.setPermutation<hkVectorPermutation::YZXW>(direction);
        tangent.mul(normal);
        tangent.subMul(normalYZX, direction);
        tangent.setPermutation<hkVectorPermutation::YZXW>(tangent);
        rotateTangent(tangent, direction, start);
        Tangent::write(tangentsPlug, vertex, tangent);
        hkVector4f biTangent;
        biTangent.setPermutation<hkVectorPermutation::YZXW>(tangent);
        biTangent.mul(normal);
        biTangent.subMul(normalYZX, tangent);
        biTangent.setPermutation<hkVectorPermutation::YZXW>(biTangent);
        biTangent.mul(hkSimdFloat32::convert(_mm_set1_ps(m_biTangentFlip.begin()[start])));
        BiTangent::write(biTangentsPlug, vertex, biTangent);
    }
    hkMonitorStream::getInstance().timer(str_Et);
}
template void
hclUpdateSomeVertexFramesOperator::_execute_TB<FloatVertexFrameUpdateInput, FloatVertexFrameUpdateInput,
                                              FloatVertexFrameUpdateOutput, FloatVertexFrameUpdateOutput>(hclBuffer &) const;
}   // namespace ns_hclUpdateSomeVertexFramesOperator_execute_TB_FloatVertexFrameUpdateInput

// @f4 0x141e34500  Havok/cloth/cloth/operator/updatevertexframes/hclUpdateSomeVertexFramesOperatorCpu.cpp:600
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclUpdateSomeVertexFramesOperator_execute_TB_SimdVertexFrameUpdateInput_FloatVertexFrameUpdateOutput {
#define HK_DISABLE_MATH_CONSTRUCTORS
class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;
class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        void setTime()
        {
            hkUint64 ticks = __rdtsc();
            m_time0 = hkUint32(ticks);
        }
    };
    static hkMonitorStream* getInstancePtr() { return hkMonitorStream__m_instance.getData(); }
    hkBool memoryAvailable() { return m_end < m_capacityMinusReserve; }
    char* getEnd() { return m_end; }
    void setEnd(char* ptr) { m_end = ptr; }
    void addTimer(const char* name)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(getEnd());
            h->m_commandAndMonitor = name;
            h->setTime();
            setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinusReserve;
    hkBool m_isBufferAllocatedOnTheHeap;
};

struct hclVectorBuffer
{
    void* m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkUint32 m_flags;
};

struct hclTriangleBuffer
{
    void* m_bufferStart;
    hkUint32 m_numTriangles;
    hkUint8 m_stride;
};

// src: PC_PDB_2019 0x141e34500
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
    hkUint32 m_currentShadowIndex;
};


// Q14: Each input keeps a copy of the stream descriptor and reads four lanes into an output reference.
class SimdVertexFrameUpdateInput
{
public:
    SimdVertexFrameUpdateInput(const hclVectorBuffer& buffer) : m_buffer(buffer) {}
    void getVector(hkUint32 index, hkVector4f& vectorOut) const
    {
        vectorOut = *reinterpret_cast<const hkVector4f*>(static_cast<const hkUint8*>(m_buffer.m_bufferStart) + hkUlong(index) * m_buffer.m_stride);
    }
    hclVectorBuffer m_buffer;
};

// Q14: Only XYZ is written to each output stream.
class FloatVertexFrameUpdateOutput
{
public:
    FloatVertexFrameUpdateOutput(const hclVectorBuffer& buffer) : m_buffer(buffer) {}
    void setVector(int index, hkVector4fParameter vector)
    {
        vector.store<3, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<hkFloat32*>(static_cast<hkUint8*>(m_buffer.m_bufferStart) + index * m_buffer.m_stride));
    }
    hclVectorBuffer m_buffer;
};

class hclUpdateSomeVertexFramesOperator : public hclOperator
{
public:
    struct Triangle;
    hkArray<Triangle, hkContainerHeapAllocator> m_involvedTriangles;
    hkArray<hkUint16, hkContainerHeapAllocator> m_involvedVertices;
    hkArray<hkUint16, hkContainerHeapAllocator> m_selectionVertexToInvolvedVertex;
    hkArray<hkUint16, hkContainerHeapAllocator> m_involvedVertexToNormalID;
    hkArray<hkUint8, hkContainerHeapAllocator> m_triangleFlips;
    hkArray<hkUint16, hkContainerHeapAllocator> m_referenceVertices;
    hkArray<hkReal, hkContainerHeapAllocator> m_tangentEdgeCosAngle;
    hkArray<hkReal, hkContainerHeapAllocator> m_tangentEdgeSinAngle;
    hkArray<hkReal, hkContainerHeapAllocator> m_biTangentFlip;
    hkUint32 m_bufferIdx;
    hkUint32 m_numUniqueNormalIDs;
    hkBool m_updateNormals;
    hkBool m_updateTangents;
    hkBool m_updateBiTangents;

protected:
    template <typename PositionsInput, typename NormalsInput, typename TangentsOutput, typename BiTangentsOutput>
    void _execute_TB(hclBuffer& meshInOut) const;
};

// src: PC_PDB_2019 0x141e34500
template <>
void hclUpdateSomeVertexFramesOperator::_execute_TB<SimdVertexFrameUpdateInput, SimdVertexFrameUpdateInput, FloatVertexFrameUpdateOutput, FloatVertexFrameUpdateOutput>(hclBuffer& meshInOut) const
{
    hkMonitorStream::getInstancePtr()->addTimer("TtUpdate Some Vertex Frames (TB)");
    SimdVertexFrameUpdateInput positionsPlug(meshInOut.m_positions);
    SimdVertexFrameUpdateInput normalsPlug(meshInOut.m_normals);
    FloatVertexFrameUpdateOutput tangentsPlug(meshInOut.m_tangents);
    FloatVertexFrameUpdateOutput biTangentsPlug(meshInOut.m_biTangents);

    const int numVertices = m_selectionVertexToInvolvedVertex.getSize();
    const int numBatches = numVertices / 4;
    int sv = 0;
    for (int b = 0; b < numBatches; b++)
    {
        // Q14: Reuse the four selection indices for both vertex and reference lookups.
        const int sv0 = sv;
        const int sv1 = sv + 1;
        const int sv2 = sv + 2;
        const int sv3 = sv + 3;

        // Q14: Keep the four mesh indices together for the input and output streams.
        hkUint16 vertices[4];
        vertices[0] = m_involvedVertices[m_selectionVertexToInvolvedVertex[sv0]];
        vertices[1] = m_involvedVertices[m_selectionVertexToInvolvedVertex[sv1]];
        vertices[2] = m_involvedVertices[m_selectionVertexToInvolvedVertex[sv2]];
        vertices[3] = m_involvedVertices[m_selectionVertexToInvolvedVertex[sv3]];

        hkVector4f normal0; normalsPlug.getVector(vertices[0], normal0);
        hkVector4f normal1; normalsPlug.getVector(vertices[1], normal1);
        hkVector4f normal2; normalsPlug.getVector(vertices[2], normal2);
        hkVector4f normal3; normalsPlug.getVector(vertices[3], normal3);

        hkVector4f referencePosition0; positionsPlug.getVector(m_referenceVertices[sv0], referencePosition0);
        hkVector4f position0; positionsPlug.getVector(vertices[0], position0);
        hkVector4f edge0; edge0.setSub(referencePosition0, position0);
        hkVector4f referencePosition1; positionsPlug.getVector(m_referenceVertices[sv1], referencePosition1);
        hkVector4f position1; positionsPlug.getVector(vertices[1], position1);
        hkVector4f edge1; edge1.setSub(referencePosition1, position1);
        hkVector4f referencePosition2; positionsPlug.getVector(m_referenceVertices[sv2], referencePosition2);
        hkVector4f position2; positionsPlug.getVector(vertices[2], position2);
        hkVector4f edge2; edge2.setSub(referencePosition2, position2);
        hkVector4f referencePosition3; positionsPlug.getVector(m_referenceVertices[sv3], referencePosition3);
        hkVector4f position3; positionsPlug.getVector(vertices[3], position3);
        hkVector4f edge3; edge3.setSub(referencePosition3, position3);

        // Q14: Broadcast each scalar dot product to remove the edge component along the normal.
        { hkVector4f projection; projection.setAll(edge0.dot<3>(normal0).getReal()); edge0.subMul(normal0, projection); }
        { hkVector4f projection; projection.setAll(edge1.dot<3>(normal1).getReal()); edge1.subMul(normal1, projection); }
        { hkVector4f projection; projection.setAll(edge2.dot<3>(normal2).getReal()); edge2.subMul(normal2, projection); }
        { hkVector4f projection; projection.setAll(edge3.dot<3>(normal3).getReal()); edge3.subMul(normal3, projection); }
        edge0.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge1.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge2.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge3.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

        hkVector4f tangent0; tangent0.setCross(normal0, edge0);
        hkVector4f tangent1; tangent1.setCross(normal1, edge1);
        hkVector4f tangent2; tangent2.setCross(normal2, edge2);
        hkVector4f tangent3; tangent3.setCross(normal3, edge3);
        { hkVector4f sinAngle; sinAngle.setAll(m_tangentEdgeSinAngle[sv]); tangent0.mul(sinAngle); }
        { hkVector4f cosAngle; cosAngle.setAll(m_tangentEdgeCosAngle[sv]); tangent0.addMul(cosAngle, edge0); }
        { hkVector4f sinAngle; sinAngle.setAll(m_tangentEdgeSinAngle[sv + 1]); tangent1.mul(sinAngle); }
        { hkVector4f cosAngle; cosAngle.setAll(m_tangentEdgeCosAngle[sv + 1]); tangent1.addMul(cosAngle, edge1); }
        { hkVector4f sinAngle; sinAngle.setAll(m_tangentEdgeSinAngle[sv + 2]); tangent2.mul(sinAngle); }
        { hkVector4f cosAngle; cosAngle.setAll(m_tangentEdgeCosAngle[sv + 2]); tangent2.addMul(cosAngle, edge2); }
        { hkVector4f sinAngle; sinAngle.setAll(m_tangentEdgeSinAngle[sv + 3]); tangent3.mul(sinAngle); }
        { hkVector4f cosAngle; cosAngle.setAll(m_tangentEdgeCosAngle[sv + 3]); tangent3.addMul(cosAngle, edge3); }
        tangentsPlug.setVector(vertices[0], tangent0);
        tangentsPlug.setVector(vertices[1], tangent1);
        tangentsPlug.setVector(vertices[2], tangent2);
        tangentsPlug.setVector(vertices[3], tangent3);

        hkVector4f biTangent0; biTangent0.setCross(normal0, tangent0);
        hkVector4f biTangent1; biTangent1.setCross(normal1, tangent1);
        hkVector4f biTangent2; biTangent2.setCross(normal2, tangent2);
        hkVector4f biTangent3; biTangent3.setCross(normal3, tangent3);
        { hkVector4f flip; flip.setAll(m_biTangentFlip[sv]); biTangent0.mul(flip); }
        { hkVector4f flip; flip.setAll(m_biTangentFlip[sv + 1]); biTangent1.mul(flip); }
        { hkVector4f flip; flip.setAll(m_biTangentFlip[sv + 2]); biTangent2.mul(flip); }
        { hkVector4f flip; flip.setAll(m_biTangentFlip[sv + 3]); biTangent3.mul(flip); }
        biTangentsPlug.setVector(vertices[0], biTangent0);
        biTangentsPlug.setVector(vertices[1], biTangent1);
        biTangentsPlug.setVector(vertices[2], biTangent2);
        biTangentsPlug.setVector(vertices[3], biTangent3);
        sv += 4;
    }

    // Q14: Read the selection size again and narrow to a byte before taking the remainder.
    const hkUint8 rest = hkUint8(m_selectionVertexToInvolvedVertex.getSize()) % 4;
    for (hkUint8 i = 0; i < rest; i++)
    {
        const hkUint16 vertex = m_involvedVertices[m_selectionVertexToInvolvedVertex[sv]];
        hkVector4f normal; normalsPlug.getVector(vertex, normal);
        hkVector4f referencePosition; positionsPlug.getVector(m_referenceVertices[sv], referencePosition);
        hkVector4f position; positionsPlug.getVector(vertex, position);
        hkVector4f edge; edge.setSub(referencePosition, position);
        { hkVector4f projection; projection.setAll(edge.dot<3>(normal).getReal()); edge.subMul(normal, projection); }
        edge.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        // Q14: Reuse the YZX permutation of the normal in both cross products.
        hkVector4f normalYZX;
        normalYZX.setPermutation<hkVectorPermutation::YZXW>(normal);
        hkVector4f tangent;
        tangent.setPermutation<hkVectorPermutation::YZXW>(edge);
        tangent.mul(normal);
        tangent.subMul(normalYZX, edge);
        tangent.setPermutation<hkVectorPermutation::YZXW>(tangent);
        { hkVector4f sinAngle; sinAngle.setAll(m_tangentEdgeSinAngle[sv]); tangent.mul(sinAngle); }
        { hkVector4f cosAngle; cosAngle.setAll(m_tangentEdgeCosAngle[sv]); tangent.addMul(cosAngle, edge); }
        tangentsPlug.setVector(vertex, tangent);
        hkVector4f biTangent;
        biTangent.setPermutation<hkVectorPermutation::YZXW>(tangent);
        biTangent.mul(normal);
        biTangent.m_quad = _mm_sub_ps(biTangent.m_quad, _mm_mul_ps(normalYZX.m_quad, tangent.m_quad));
        biTangent.setPermutation<hkVectorPermutation::YZXW>(biTangent);
        { hkVector4f flip; flip.setAll(m_biTangentFlip[sv]); biTangent.mul(flip); }
        biTangentsPlug.setVector(vertex, biTangent);
        sv++;
    }
    hkMonitorStream::getInstancePtr()->addTimer("Et");
}
}   // namespace ns_hclUpdateSomeVertexFramesOperator_execute_TB_SimdVertexFrameUpdateInput_FloatVertexFrameUpdateOutput
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e356f0  Havok/cloth/cloth/operator/updatevertexframes/hclUpdateSomeVertexFramesOperatorCpu.cpp:600
namespace ns_hclUpdateSomeVertexFramesOperator_execute_TB_SimdVertexFrameUpdateInput {
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
struct hkMonitorStream {
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->m_commandAndMonitor = name;
            entry->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};
struct hclTriangleBuffer {
    const void *m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    hkBool m_use16BitsIndices;
};
class hclBuffer : public hkReferencedObject {
  public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals, m_tangents, m_biTangents;
};
enum hclOperatorType {};
class SimdVertexFrameUpdateInput {
  public:
    static __forceinline const hkVector4f &read(const hclVectorBuffer &buffer, unsigned vertex) {
        const char *start = static_cast<const char *>(buffer.m_bufferStart);
        const hkUlong offset = hkUlong(vertex) * buffer.m_stride;
        const char *src = start + offset;
        return *reinterpret_cast<const hkVector4f *>(src);
    }
};
class FloatVertexFrameUpdateInput {
  public:
    static __forceinline hkVector4f read(const hclVectorBuffer &buffer, int vertex, int stride) {
        const char *src = static_cast<const char *>(buffer.m_bufferStart) + vertex * stride;
        hkVector4f normal;
        normal.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const float *>(src));
        return normal;
    }
};
class FloatVertexFrameUpdateOutput {
  public:
    static __forceinline void write(const hclVectorBuffer &buffer, int vertex,
                                    const hkVector4f &tangent) {
        const int offset = vertex * buffer.m_stride;
        char *dst = static_cast<char *>(buffer.m_bufferStart) + offset;
        tangent.store<3, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<float *>(dst));
    }
};
class hclUpdateSomeVertexFramesOperator : public hclOperator {
  protected:
    struct Triangle {
        hkUint16 m_indices[3];
    };
    hkArray<Triangle> m_involvedTriangles;
    hkArray<hkUint16> m_involvedVertices, m_selectionVertexToInvolvedVertex, m_involvedVertexToNormalID;
    hkArray<hkUint8> m_triangleFlips;
    hkArray<hkUint16> m_referenceVertices;
    hkArray<float> m_tangentEdgeCosAngle, m_tangentEdgeSinAngle, m_biTangentFlip;
    hkUint32 m_bufferIdx, m_numUniqueNormalIDs;
    hkBool m_updateNormals, m_updateTangents, m_updateBiTangents;
    __forceinline void rotateTangent(hkVector4f &tangent, const hkVector4f &edge, hkLong index) const {
        const hkSimdFloat32 sine = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeSinAngle.begin()[index]));
        const hkSimdFloat32 cosine = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeCosAngle.begin()[index]));
        tangent.mul(sine);
        tangent.addMul(edge, cosine);
    }
    template <class Position, class Normal, class Tangent, class BiTangent> void _execute_TB(hclBuffer &meshInOut) const;
};

static __forceinline void projectOntoPlane(hkVector4f &edge, const hkVector4f &normal) {
    hkVector4f projection;
    projection.setDot<3>(edge, normal);
    edge.subMul(normal, hkSimdFloat32::fromFloat(projection(0)));
}

// src: PC_PDB_2019 0x141e356f0
template <class Position, class Normal, class Tangent, class BiTangent>
void hclUpdateSomeVertexFramesOperator::_execute_TB(hclBuffer &meshInOut) const {
    hkMonitorStream::getInstance().timer("TtUpdate Some Vertex Frames (TB)");
    const hclVectorBuffer positionsPlug = meshInOut.m_positions;
    const hclVectorBuffer normalsPlug = meshInOut.m_normals;
    const hclVectorBuffer tangentsPlug = meshInOut.m_tangents;
    const hclVectorBuffer biTangentsPlug = meshInOut.m_biTangents;
    int i = 0;
    const int groups = m_selectionVertexToInvolvedVertex.getSize() / 4;
    for (int group = 0; group < groups; ++group, i += 4) {
        const hkLong start = i;
        const hkLong second = start + 1, third = start + 2, fourth = start + 3;
        hkUint16 vertex[4];
        hkVector4f edge0, edge1, edge2, edge3;
        hkVector4f tangent0, tangent1, tangent2, tangent3;

        vertex[0] = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[start]];
        vertex[1] = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[second]];
        vertex[2] = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[third]];
        vertex[3] = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[fourth]];
        const hkUint8 normalStride = normalsPlug.m_stride;
        const hkVector4f normal0 = Normal::read(normalsPlug, vertex[0], normalStride);
        const hkVector4f normal1 = Normal::read(normalsPlug, vertex[1], normalStride);
        const hkVector4f normal2 = Normal::read(normalsPlug, vertex[2], normalStride);
        const hkVector4f normal3 = Normal::read(normalsPlug, vertex[3], normalStride);

        const hkUint16 reference0 = m_referenceVertices.begin()[start];
        edge0.setSub(Position::read(positionsPlug, reference0),
                     Position::read(positionsPlug, vertex[0]));
        const hkUint16 reference1 = m_referenceVertices.begin()[second];
        edge1.setSub(Position::read(positionsPlug, reference1),
                     Position::read(positionsPlug, vertex[1]));
        const hkUint16 reference2 = m_referenceVertices.begin()[third];
        edge2.setSub(Position::read(positionsPlug, reference2),
                     Position::read(positionsPlug, vertex[2]));
        const hkUint16 reference3 = m_referenceVertices.begin()[fourth];
        edge3.setSub(Position::read(positionsPlug, reference3),
                     Position::read(positionsPlug, vertex[3]));

        projectOntoPlane(edge0, normal0);
        projectOntoPlane(edge1, normal1);
        projectOntoPlane(edge2, normal2);
        projectOntoPlane(edge3, normal3);
        edge0.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge1.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge2.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        edge3.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

        tangent0.setCross(normal0, edge0);
        tangent1.setCross(normal1, edge1);
        tangent2.setCross(normal2, edge2);
        tangent3.setCross(normal3, edge3);

        const hkSimdFloat32 sine0 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeSinAngle.begin()[start]));
        const hkSimdFloat32 cosine0 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeCosAngle.begin()[start]));
        tangent0.mul(sine0);
        tangent0.addMul(edge0, cosine0);
        const hkSimdFloat32 sine1 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeSinAngle.begin()[second]));
        const hkSimdFloat32 cosine1 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeCosAngle.begin()[second]));
        tangent1.mul(sine1);
        tangent1.addMul(edge1, cosine1);
        const hkSimdFloat32 sine2 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeSinAngle.begin()[third]));
        const hkSimdFloat32 cosine2 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeCosAngle.begin()[third]));
        tangent2.mul(sine2);
        tangent2.addMul(edge2, cosine2);
        const hkSimdFloat32 sine3 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeSinAngle.begin()[fourth]));
        const hkSimdFloat32 cosine3 = hkSimdFloat32::convert(_mm_set1_ps(m_tangentEdgeCosAngle.begin()[fourth]));
        tangent3.mul(sine3);
        tangent3.addMul(edge3, cosine3);

        Tangent::write(tangentsPlug, vertex[0], tangent0);
        Tangent::write(tangentsPlug, vertex[1], tangent1);
        Tangent::write(tangentsPlug, vertex[2], tangent2);
        Tangent::write(tangentsPlug, vertex[3], tangent3);

        hkVector4f biTangent0, biTangent1, biTangent2, biTangent3;
        biTangent0.setCross(normal0, tangent0);
        biTangent1.setCross(normal1, tangent1);
        biTangent2.setCross(normal2, tangent2);
        biTangent3.setCross(normal3, tangent3);

        const hkArray<float> &flips = m_biTangentFlip;
        biTangent0.mul(hkSimdFloat32::convert(_mm_set1_ps(flips.begin()[start])));
        biTangent1.mul(hkSimdFloat32::convert(_mm_set1_ps(flips.begin()[second])));
        biTangent2.mul(hkSimdFloat32::convert(_mm_set1_ps(flips.begin()[third])));
        biTangent3.mul(hkSimdFloat32::convert(_mm_set1_ps(flips.begin()[fourth])));
        BiTangent::write(biTangentsPlug, vertex[0], biTangent0);
        BiTangent::write(biTangentsPlug, vertex[1], biTangent1);
        BiTangent::write(biTangentsPlug, vertex[2], biTangent2);
        BiTangent::write(biTangentsPlug, vertex[3], biTangent3);
    }
    const hkUint8 selectionCountLow = hkUint8(m_selectionVertexToInvolvedVertex.getSize());
    const int remaining = hkUint8(selectionCountLow % 4);
    for (hkUint8 j = 0; j < remaining; ++j, ++i) {
        const hkLong start = i;
        hkUint16 vertex = m_involvedVertices[m_selectionVertexToInvolvedVertex.begin()[start]];
        const hkVector4f normal = Normal::read(normalsPlug, vertex, normalsPlug.m_stride);
        hkVector4f edge, tangent;
        edge.setSub(Position::read(positionsPlug, m_referenceVertices.begin()[start]),
                    Position::read(positionsPlug, vertex));
        projectOntoPlane(edge, normal);
        edge.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        tangent.setCross(normal, edge);
        rotateTangent(tangent, edge, start);
        Tangent::write(tangentsPlug, vertex, tangent);
        hkVector4f biTangent;
        biTangent.setCross(normal, tangent);
        biTangent.mul(hkSimdFloat32::convert(_mm_set1_ps(m_biTangentFlip.begin()[start])));
        BiTangent::write(biTangentsPlug, vertex, biTangent);
    }
    hkMonitorStream::getInstance().timer(str_Et);
}
template void
hclUpdateSomeVertexFramesOperator::_execute_TB<SimdVertexFrameUpdateInput, FloatVertexFrameUpdateInput,
                                              FloatVertexFrameUpdateOutput, FloatVertexFrameUpdateOutput>(hclBuffer &) const;
}   // namespace ns_hclUpdateSomeVertexFramesOperator_execute_TB_SimdVertexFrameUpdateInput

// @f4 0x141e36050  Havok/cloth/cloth/operator/updatevertexframes/hclUpdateSomeVertexFramesOperatorCpu.cpp:600
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclUpdateSomeVertexFramesOperator_execute_TB_FloatVertexFrameUpdateInput_SimdVertexFrameUpdateOutput {
#define HK_DISABLE_MATH_CONSTRUCTORS
// The monitor stores paired timer commands in its thread-local buffer.
class hkMonitorStream
{
  public:
    struct TimerCommand
    {
        const char *m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };
    bool memoryAvailable() const
    {
        return m_end < m_capacityMinus16;
    }
    void timerCommand(const char *name)
    {
        if (memoryAvailable())
        {
            TimerCommand *h = (TimerCommand *)m_end;
            h->m_commandAndMonitor = name;
            h->m_time0 = (hkUint32)__rdtsc();
            m_end = (char *)(h + 1);
        }
    }
    char *m_start;
    char *m_end;
    char *m_capacity;
    char *m_capacityMinus16;
};
extern hkThreadLocalData<hkMonitorStream *> hkMonitorStream__m_instance;

struct hclTriangleBuffer
{
    void *m_bufferStart;
    hkUint32 m_numTriangles;
    hkUint8 m_stride;
    hkUint8 m_unk0d;
    hkUint16 m_unk0e;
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
    hkUint32 m_currentShadowIndex;
};


// reads a four-lane vertex vector of a buffer
class SimdVertexFrameUpdateInput
{
  public:
    SimdVertexFrameUpdateInput(hclVectorBuffer buffer) : m_buffer(buffer)
    {
    }

    void getVector(const hkUint32 &index, hkVector4f &vectorOut) const
    {
        vectorOut = *reinterpret_cast<const hkVector4f *>(static_cast<const hkUint8 *>(m_buffer.m_bufferStart) +
                                                          hkUlong(index) * m_buffer.m_stride);
    }

    hclVectorBuffer m_buffer;
};

// reads the float components of a vertex vector of a buffer
class FloatVertexFrameUpdateInput
{
  public:
    FloatVertexFrameUpdateInput(hclVectorBuffer buffer) : m_buffer(buffer)
    {
    }

    void getVector(const int &index, hkVector4f &vectorOut) const
    {
        vectorOut.load<4, HK_IO_BYTE_ALIGNED>(reinterpret_cast<const hkFloat32 *>(
            static_cast<const hkUint8 *>(m_buffer.m_bufferStart) + index * m_buffer.m_stride));
    }

    hclVectorBuffer m_buffer;
};

// writes a four-lane vertex vector of a buffer
class SimdVertexFrameUpdateOutput
{
  public:
    SimdVertexFrameUpdateOutput(hclVectorBuffer buffer) : m_buffer(buffer)
    {
    }

    hkVector4f &at(int index) const
    {
        const hkUint8 stride = m_buffer.m_stride;
        return *reinterpret_cast<hkVector4f *>(
            &static_cast<hkUint8 *>(m_buffer.m_bufferStart)[hkUlong(index) * stride]);
    }

    void setVector(const hkUint32 &index, hkVector4fParameter vector)
    {
        *reinterpret_cast<hkVector4f *>(static_cast<hkUint8 *>(m_buffer.m_bufferStart) +
                                        hkUlong(index) * m_buffer.m_stride) = vector;
    }

    hclVectorBuffer m_buffer;
};

// Reuse the YZX permutation for both cross products in the scalar tail.
static __forceinline hkVector4f crossNormal(const hkVector4f &direction, const hkVector4f &ny,
                                            const hkVector4f &normal)
{
    hkVector4f n;
    n.setMul(direction, ny);
    hkVector4f dy;
    dy.setPermutation<hkVectorPermutation::YZXW>(direction);
    hkVector4f p;
    p.setMul(normal, dy);
    p.sub(n);
    hkVector4f d;
    d.setPermutation<hkVectorPermutation::YZXW>(p);
    return d;
}

class hclUpdateSomeVertexFramesOperator : public hclOperator
{
  public:
    struct Triangle
    {
        hkUint16 m_indices[3];
    };

    hkArray<Triangle, hkContainerHeapAllocator> m_involvedTriangles;
    hkArray<hkUint16, hkContainerHeapAllocator> m_involvedVertices;
    hkArray<hkUint16, hkContainerHeapAllocator> m_selectionVertexToInvolvedVertex;
    hkArray<hkUint16, hkContainerHeapAllocator> m_involvedVertexToNormalID;
    hkArray<hkUint8, hkContainerHeapAllocator> m_triangleFlips;
    hkArray<hkUint16, hkContainerHeapAllocator> m_referenceVertices;
    hkArray<hkReal, hkContainerHeapAllocator> m_tangentEdgeCosAngle;
    hkArray<hkReal, hkContainerHeapAllocator> m_tangentEdgeSinAngle;
    hkArray<hkReal, hkContainerHeapAllocator> m_biTangentFlip;
    hkUint32 m_bufferIdx;
    hkUint32 m_numUniqueNormalIDs;
    hkBool m_updateNormals;
    hkBool m_updateTangents;
    hkBool m_updateBiTangents;

  protected:
    template <typename PositionsInput, typename NormalsInput, typename TangentsOutput, typename BiTangentsOutput>
    void _execute_TB(hclBuffer &meshInOut) const;
};

// src: PC_PDB_2019 0x141e36050
template <>
void hclUpdateSomeVertexFramesOperator::_execute_TB<SimdVertexFrameUpdateInput, FloatVertexFrameUpdateInput,
                                                    SimdVertexFrameUpdateOutput, SimdVertexFrameUpdateOutput>(
    hclBuffer &meshInOut) const
{
    hkMonitorStream__m_instance.getData()->timerCommand("TtUpdate Some Vertex Frames (TB)");

    SimdVertexFrameUpdateInput positionsPlug(meshInOut.m_positions);
    FloatVertexFrameUpdateInput normalsPlug(meshInOut.m_normals);
    SimdVertexFrameUpdateOutput tangentsPlug(meshInOut.m_tangents);
    SimdVertexFrameUpdateOutput biTangentsPlug(meshInOut.m_biTangents);

    // Project four reference edges into their tangent planes, then rotate them
    // by the stored signed angles and apply the handedness of each bitangent.
    hkUint32 done = 0;
    const int numQuads = m_selectionVertexToInvolvedVertex.getSize() / 4;
    if (numQuads > 0)
    {
        int angle = 0;
        for (hkUint32 q = 0; q != hkUint32(numQuads); ++q)
        {
            const hkArray<hkReal, hkContainerHeapAllocator> &biTangentFlip = m_biTangentFlip;
            const hkUint16 i0 = m_involvedVertices.begin()[m_selectionVertexToInvolvedVertex[done]];
            const hkUint16 i1 = m_involvedVertices.begin()[m_selectionVertexToInvolvedVertex[done + 1]];
            const hkUint16 i2 = m_involvedVertices.begin()[m_selectionVertexToInvolvedVertex[done + 2]];
            const hkUint16 i3 = m_involvedVertices.begin()[m_selectionVertexToInvolvedVertex[done + 3]];

            hkVector4f n0;
            normalsPlug.getVector(i0, n0);
            hkVector4f n1;
            normalsPlug.getVector(i1, n1);
            hkVector4f n2;
            normalsPlug.getVector(i2, n2);
            hkVector4f n3;
            normalsPlug.getVector(i3, n3);

            hkVector4f edge0;
            positionsPlug.getVector(m_referenceVertices[done], edge0);
            hkVector4f pos0;
            positionsPlug.getVector(i0, pos0);
            edge0.sub(pos0);
            hkVector4f edge1;
            positionsPlug.getVector(m_referenceVertices[done + 1], edge1);
            hkVector4f pos1;
            positionsPlug.getVector(i1, pos1);
            edge1.sub(pos1);
            hkVector4f edge2;
            positionsPlug.getVector(m_referenceVertices[done + 2], edge2);
            hkVector4f pos2;
            positionsPlug.getVector(i2, pos2);
            edge2.sub(pos2);
            hkVector4f edge3;
            positionsPlug.getVector(m_referenceVertices[done + 3], edge3);
            hkVector4f pos3;
            positionsPlug.getVector(i3, pos3);
            edge3.sub(pos3);

            const hkReal proj0 = (edge0.dot<3>(n0)).getReal();
            const hkSimdFloat32 scalar0(proj0);
            hkVector4f t0;
            t0.setMul(n0, scalar0);
            t0.setSub(edge0, t0);
            const hkReal proj1 = (edge1.dot<3>(n1)).getReal();
            const hkSimdFloat32 scalar1(proj1);
            hkVector4f t1;
            t1.setMul(n1, scalar1);
            t1.setSub(edge1, t1);
            const hkReal proj2 = (edge2.dot<3>(n2)).getReal();
            const hkSimdFloat32 scalar2(proj2);
            hkVector4f t2;
            t2.setMul(n2, scalar2);
            t2.setSub(edge2, t2);
            const hkReal proj3 = (edge3.dot<3>(n3)).getReal();
            const hkSimdFloat32 scalar3(proj3);
            hkVector4f t3;
            t3.setMul(n3, scalar3);
            t3.setSub(edge3, t3);
            t0.mul(t0.lengthInverse<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>());
            t1.mul(t1.lengthInverse<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>());
            t2.mul(t2.lengthInverse<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>());
            t3.mul(t3.lengthInverse<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>());

            hkVector4f b0;
            b0.setCross(n0, t0);
            hkVector4f b1;
            b1.setCross(n1, t1);
            hkVector4f b2;
            b2.setCross(n2, t2);
            hkVector4f b3;
            b3.setCross(n3, t3);
            hkVector4f out0;
            out0.setMul(b0, hkSimdFloat32(m_tangentEdgeSinAngle.begin()[angle]));
            out0.addMul(t0, hkSimdFloat32(m_tangentEdgeCosAngle.begin()[angle]));
            hkVector4f out1;
            out1.setMul(b1, hkSimdFloat32(m_tangentEdgeSinAngle.begin()[angle + 1]));
            out1.addMul(t1, hkSimdFloat32(m_tangentEdgeCosAngle.begin()[angle + 1]));
            hkVector4f out2;
            out2.setMul(b2, hkSimdFloat32(m_tangentEdgeSinAngle.begin()[angle + 2]));
            out2.addMul(t2, hkSimdFloat32(m_tangentEdgeCosAngle.begin()[angle + 2]));
            hkVector4f out3;
            out3.setMul(b3, hkSimdFloat32(m_tangentEdgeSinAngle.begin()[angle + 3]));
            out3.addMul(t3, hkSimdFloat32(m_tangentEdgeCosAngle.begin()[angle + 3]));
            tangentsPlug.setVector(i0, out0);
            tangentsPlug.setVector(i1, out1);
            tangentsPlug.setVector(i2, out2);
            tangentsPlug.setVector(i3, out3);
            hkVector4f bt0;
            bt0.setCross(n0, out0);
            hkVector4f bt1;
            bt1.setCross(n1, out1);
            hkVector4f bt2;
            bt2.setCross(n2, out2);
            hkVector4f bt3;
            bt3.setCross(n3, out3);
            bt0.mul(hkSimdFloat32(biTangentFlip.begin()[angle]));
            bt1.mul(hkSimdFloat32(biTangentFlip.begin()[angle + 1]));
            bt2.mul(hkSimdFloat32(biTangentFlip.begin()[angle + 2]));
            bt3.mul(hkSimdFloat32(biTangentFlip.begin()[angle + 3]));
            biTangentsPlug.setVector(i0, bt0);
            biTangentsPlug.setVector(i1, bt1);
            biTangentsPlug.setVector(i2, bt2);
            biTangentsPlug.setVector(i3, bt3);

            angle += 4;
            done += 4;
        }
    }

    // Process any remaining selected vertices one at a time.
    const hkUint8 numRest = hkUint8(m_selectionVertexToInvolvedVertex.getSize()) % 4;
    int index = done;
    for (hkUint8 r = 0; r < numRest; r++, index++)
    {
        const hkArray<hkReal, hkContainerHeapAllocator> &tangentEdgeSinAngle = m_tangentEdgeSinAngle;
        const hkUint16 i0 = m_involvedVertices.begin()[m_selectionVertexToInvolvedVertex.begin()[index]];
        hkVector4f n0;
        normalsPlug.getVector(i0, n0);
        hkVector4f edge0;
        positionsPlug.getVector(m_referenceVertices.begin()[index], edge0);
        hkVector4f pos0;
        positionsPlug.getVector(i0, pos0);
        edge0.sub(pos0);
        const hkReal proj0 = (n0.dot<3>(edge0)).getReal();
        const hkSimdFloat32 scalar0(proj0);
        hkVector4f t0;
        t0.setMul(n0, scalar0);
        t0.setSub(edge0, t0);
        hkVector4f normalYzx;
        normalYzx.setPermutation<hkVectorPermutation::YZXW>(n0);
        t0.mul(t0.lengthInverse<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>());
        hkVector4f b0 = crossNormal(t0, normalYzx, n0);
        b0.mul(hkSimdFloat32(tangentEdgeSinAngle[index]));
        t0.mul(hkSimdFloat32(m_tangentEdgeCosAngle.begin()[index]));
        b0.add(t0);
        tangentsPlug.at(i0) = b0;
        const hkVector4f &tangent = tangentsPlug.at(i0);
        // The two shuffle inputs refer to the tangent just written to the buffer.
        hkVector4f negative;
        negative.setMul(normalYzx, tangentsPlug.at(i0));
        hkVector4f bt0;
        bt0.m_quad = _mm_shuffle_ps(tangent.m_quad, tangentsPlug.at(i0).m_quad, _MM_SHUFFLE(3, 0, 2, 1));
        bt0.mul(n0);
        bt0.sub(negative);
        bt0.setPermutation<hkVectorPermutation::YZXW>(bt0);
        bt0.mul(hkSimdFloat32(m_biTangentFlip.begin()[index]));
        biTangentsPlug.at(i0) = bt0;
    }

    hkMonitorStream__m_instance.getData()->timerCommand("Et");
}
}   // namespace ns_hclUpdateSomeVertexFramesOperator_execute_TB_FloatVertexFrameUpdateInput_SimdVertexFrameUpdateOutput
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
