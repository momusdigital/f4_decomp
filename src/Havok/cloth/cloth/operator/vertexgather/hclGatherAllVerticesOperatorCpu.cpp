// Functions of Havok/cloth/cloth/operator/vertexgather/hclGatherAllVerticesOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <limits.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/Member10_Object.h"
#include "shared/hclOperator.h"
#include "types/hclVectorBuffer.h"

// @f4 0x141e25d50  Havok/cloth/cloth/operator/vertexgather/hclGatherAllVerticesOperatorCpu.cpp:20
namespace ns_hclGatherAllVerticesOperator_ctor_hclGatherAllVerticesOperatorCpu {
struct hclGatherAllVerticesOperator;

struct hclGatherAllVerticesOperator
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    int m_type; // +0x18
    uint8_t pad1c[0x4];
    void* m_vertexInputFromVertexOutput_m_data; // +0x20
    int m_vertexInputFromVertexOutput_m_size; // +0x28
    unsigned int m_vertexInputFromVertexOutput_m_capacityAndFlags; // +0x2c
    uint8_t pad30[0x8];
    unsigned char m_gatherNormals; // +0x38
};

extern unsigned char hclOperator_vftable[];
extern unsigned char hclGatherAllVerticesOperator_vftable[];
void hkStringPtr_ctor_char(void*, int);
void hkStringPtr_operator_assign_char(void*, const char*);

void* hclGatherAllVerticesOperator_ctor(hclGatherAllVerticesOperator* apArg1)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->m0 = hclOperator_vftable;
    hkStringPtr_ctor_char(&apArg1->m10, 0);
    (&apArg1->m_type)[0] = 2;
    apArg1->m0 = hclGatherAllVerticesOperator_vftable;
    apArg1->m_vertexInputFromVertexOutput_m_capacityAndFlags = 0x80000000;
    apArg1->m_vertexInputFromVertexOutput_m_data = 0;
    apArg1->m_vertexInputFromVertexOutput_m_size = 0;
    hkStringPtr_operator_assign_char(&apArg1->m10, "Gather All Vertices");
    apArg1->m_gatherNormals = 0;
    return apArg1;
}
}   // namespace ns_hclGatherAllVerticesOperator_ctor_hclGatherAllVerticesOperatorCpu

// @f4 0x141e25dd0  Havok/cloth/cloth/operator/vertexgather/hclGatherAllVerticesOperatorCpu.cpp:288
class hclGatherAllVerticesOperator;

unsigned int hclGatherAllVerticesOperator_spuElfsSupported(const hclGatherAllVerticesOperator*)
{
    return 0x1u;
}

// @f4 0x141e25de0  Havok/cloth/cloth/operator/vertexgather/hclGatherAllVerticesOperatorCpu.cpp:56
namespace ns_hclGatherAllVerticesOperator_spuSupported {
// A one-byte result returned through memory.
struct Result
{
    Result(uint8_t value) : value(value) {}

    uint8_t value;
};

struct hclGatherAllVerticesOperator
{
    Result hclGatherAllVerticesOperator_spuSupported();
};

// Always returns 1.
Result hclGatherAllVerticesOperator::hclGatherAllVerticesOperator_spuSupported()
{
    return Result(1);
}
}   // namespace ns_hclGatherAllVerticesOperator_spuSupported

// @f4 0x141e25df0  Havok/cloth/cloth/operator/vertexgather/hclGatherAllVerticesOperatorCpu.cpp:254
extern "C" void hclBufferUsageTracker_flagVertexRead(void* self, int a, int b, int c);
extern "C" void hclBufferUsageTracker_flagVertexWritten(void* self, int a, int b, int c);

struct Cls {
    uint8_t unk00[0x20];
    int16_t* unk20;
    int32_t unk28;
    uint8_t unk2c[4];
    int32_t unk30;
    int32_t unk34;
    uint8_t unk38;
};

extern "C" void hclGatherAllVerticesOperator_getBufferUsage(Cls* self, void* arg)
{
    int32_t i = 0;
    if (self->unk28 <= 0) {
        return;
    }
    int32_t off = 0;
    do {
        int32_t val = self->unk20[off];
        if (val >= 0) {
            hclBufferUsageTracker_flagVertexRead(arg, self->unk30, val, 0);
            hclBufferUsageTracker_flagVertexWritten(arg, self->unk34, i, 0);
            if (self->unk38 != 0) {
                hclBufferUsageTracker_flagVertexRead(arg, self->unk30, val, 1);
                hclBufferUsageTracker_flagVertexWritten(arg, self->unk34, i, 1);
            }
        }
        ++i;
        off += 1;
    } while (i < self->unk28);
}

// @f4 0x141e25eb0  Havok/cloth/cloth/operator/vertexgather/hclGatherAllVerticesOperatorCpu.cpp:283
class hclGatherAllVerticesOperator;

// src: RTTI (slot 8 of hclGatherAllVerticesOperator's vtable); the function's name is not known. It does nothing (an empty virtual function).
void hclGatherAllVerticesOperator_getTransformSetUsage(hclGatherAllVerticesOperator* object)
{
}

// @f4 0x141e25ec0  Havok/cloth/cloth/operator/vertexgather/hclGatherAllVerticesOperatorCpu.cpp:26
namespace ns_hclGatherAllVerticesOperator_executeCpu {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];

struct hkMonitorStreamTimerEvent
{
    const char* m_commandAndMonitor;
    uint32_t m_time;

    void setTime() { m_time = static_cast<uint32_t>(__rdtsc()); }
};

struct hkMonitorStream
{
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;

    bool memoryAvailable() const { return m_end < m_capacityMinus16; }
    char* getEnd() const { return m_end; }
    void setEnd(char* pos) { m_end = pos; }

    static hkMonitorStream* getInstance()
    {
        return static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }

    void mark(const char* command)
    {
        if (memoryAvailable())
        {
            hkMonitorStreamTimerEvent* event = reinterpret_cast<hkMonitorStreamTimerEvent*>(getEnd());
            event->m_commandAndMonitor = command;
            event->setTime();
            setEnd(reinterpret_cast<char*>(event + 1));
        }
    }
};

struct hclVectorBuffer
{
    void* m_data;
    uint32_t m_numVectors;
    uint32_t m_stride;
    uint32_t m_flags;
    uint32_t m_pad14;
};

struct hclTriangleBuffer
{
    void* m_data;
    uint32_t m_numTriangles;
    uint32_t m_stride;
};

class hclBuffer
{
public:
    void* m_vtable;
    uint64_t m_refCountAndSize;
    hclVectorBuffer m_positions;   // 0x10
    hclTriangleBuffer m_triangles; // 0x28
    hclVectorBuffer m_normals;     // 0x38
};

class hclGatherAllVerticesOperator
{
public:
    void* m_vtable;
    uint64_t m_refCountAndSize;
    uint64_t m_operatorName;
    uint64_t m_operatorId;
    void* m_vertexInputData;
    uint32_t m_vertexInputSize;
    uint32_t m_vertexInputCapacity;
    uint32_t m_inputBufferIdx;
    uint32_t m_outputBufferIdx;
    bool m_gatherNormals;          // 0x38
    bool m_partialGather;          // 0x39

    void executeCpu(hclBuffer const& meshIn, hclBuffer const& meshOut) const;

protected:
    void _execute_simd_P(hclBuffer const& meshIn, hclBuffer const& meshOut) const;
    void _execute_simd_PN(hclBuffer const& meshIn, hclBuffer const& meshOut) const;
    void _execute_float_P(hclBuffer const& meshIn, hclBuffer const& meshOut) const;
    void _execute_float_PN(hclBuffer const& meshIn, hclBuffer const& meshOut) const;
};

// src: PC_PDB_2019 0x141e25ec0
void hclGatherAllVerticesOperator::executeCpu(hclBuffer const& meshIn, hclBuffer const& meshOut) const
{
    hkMonitorStream* monitor = hkMonitorStream::getInstance();
    monitor->mark("TtGather All Vertices");

    if (m_gatherNormals && meshIn.m_normals.m_data && meshOut.m_normals.m_data)
    {
        if ((meshIn.m_positions.m_flags & 1) && (meshIn.m_normals.m_flags & 1) &&
            (meshOut.m_positions.m_flags & 1) && (meshOut.m_normals.m_flags & 1))
        {
            _execute_simd_PN(meshIn, meshOut);
        }
        else
        {
            _execute_float_PN(meshIn, meshOut);
        }
    }
    else
    {
        if ((meshIn.m_positions.m_flags & 1) && (meshOut.m_positions.m_flags & 1))
        {
            _execute_simd_P(meshIn, meshOut);
        }
        else
        {
            _execute_float_P(meshIn, meshOut);
        }
    }

    monitor->mark(str_Et);
}
}   // namespace ns_hclGatherAllVerticesOperator_executeCpu

// @f4 0x141e25fd0  Havok/cloth/cloth/operator/vertexgather/hclGatherAllVerticesOperatorCpu.cpp:215
namespace ns_hclGatherAllVerticesOperator_execute_simd_P {
class hclVectorBuffer
{
public:
    hkVector4f* m_data;
    uint32_t m_numElements;
    uint8_t m_stride;
    uint8_t m_flags;
    uint16_t m_offset;
    uint64_t m_bufferUsage;
};

class hclTriangleBuffer
{
public:
    void* m_triangles;
    uint64_t m_numTriangles;
};

class hclBuffer
{
public:
    virtual ~hclBuffer();

    uint64_t m_memSizeAndRefCount;
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    uint32_t m_currentShadowIndex;
};


class hclGatherAllVerticesOperator : public hclOperator
{
public:
    hkArray<short, hkContainerHeapAllocator> m_vertexInputFromVertexOutput;
    uint32_t m_inputBufferIdx;
    uint32_t m_outputBufferIdx;
    hkBool m_gatherNormals;
    hkBool m_partialGather;

    void _execute_simd_P(const hclBuffer& meshIn, const hclBuffer& meshOut) const;
};

// src: PC_PDB_2019 0x141e25fd0
void hclGatherAllVerticesOperator::_execute_simd_P(const hclBuffer& meshIn, const hclBuffer& meshOut) const
{
    const uint8_t* src = reinterpret_cast<const uint8_t*>(meshIn.m_positions.m_data);
    const uint8_t srcStride = meshIn.m_positions.m_stride;
    uint8_t* dst = reinterpret_cast<uint8_t*>(meshOut.m_positions.m_data);
    const uint8_t dstStride = meshOut.m_positions.m_stride;
    const unsigned int numVertices = m_vertexInputFromVertexOutput.getSize();

    hkMatrix4f transform;
    transform.setMulAffine(meshOut.m_meshFromWorld, meshIn.m_worldFromMesh);
    for (unsigned int i = 0; i < numVertices; i++)
    {
        const int idx = m_vertexInputFromVertexOutput[i];
        if (idx >= 0)
        {
            const hkVector4f& vIn = *reinterpret_cast<const hkVector4f*>(src + idx * srcStride);
            transform.transformPosition(vIn, *reinterpret_cast<hkVector4f*>(dst));
        }
        dst += dstStride;
    }
}
}   // namespace ns_hclGatherAllVerticesOperator_execute_simd_P

// @f4 0x141e26140  Havok/cloth/cloth/operator/vertexgather/hclGatherAllVerticesOperatorCpu.cpp:165
namespace ns_hclGatherAllVerticesOperator_execute_simd_PN {
struct hclVectorBuffer
{
    hkVector4f* uiUnknown00; // meaning unknown
    hkUint32 uiUnknown08; // meaning unknown
    hkUint8 uiUnknown0C; // meaning unknown
    hkUint32 uiUnknown10; // meaning unknown
};

struct hclTriangleBuffer
{
    void* uiUnknown00; // meaning unknown
    hkUint32 uiUnknown08; // meaning unknown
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
};


class hclGatherAllVerticesOperator : public hclOperator
{
    hkArray<short, hkContainerHeapAllocator> m_vertexInputFromVertexOutput;

protected:
    void _execute_simd_PN(const hclBuffer& meshIn, const hclBuffer& meshOut) const;
};

// src: PC_PDB_2019 0x141e26140
void hclGatherAllVerticesOperator::_execute_simd_PN(const hclBuffer& meshIn, const hclBuffer& meshOut) const
{
    const unsigned int count = m_vertexInputFromVertexOutput.getSize();
    const hkVector4f* positions = meshIn.m_positions.uiUnknown00;
    const hkVector4f* normals = meshIn.m_normals.uiUnknown00;
    const hkUint8 positionStride = meshIn.m_positions.uiUnknown0C;
    const hkUint8 normalStride = meshIn.m_normals.uiUnknown0C;
    hkVector4f* outPositions = meshOut.m_positions.uiUnknown00;
    hkVector4f* outNormals = meshOut.m_normals.uiUnknown00;

    hkMatrix4f transform;
    transform.setMulAffine(meshOut.m_meshFromWorld, meshIn.m_worldFromMesh);

    const hkUint8 outPositionStride = meshOut.m_positions.uiUnknown0C;
    const hkUint8 outNormalStride = meshOut.m_normals.uiUnknown0C;
    for (unsigned int i = 0; i < count; ++i)
    {
        const int vertex = m_vertexInputFromVertexOutput[i];
        if (vertex >= 0)
        {
            const hkVector4f* position = hkAddByteOffset(positions, vertex * positionStride);
            transform.transformPosition(*position, *outPositions);
            const hkVector4f* normal = hkAddByteOffset(normals, vertex * normalStride);
            transform.transformDirection(*normal, *outNormals);
        }
        outPositions = hkAddByteOffset(outPositions, outPositionStride);
        outNormals = hkAddByteOffset(outNormals, outNormalStride);
    }
}
}   // namespace ns_hclGatherAllVerticesOperator_execute_simd_PN

// @f4 0x141e26340  Havok/cloth/cloth/operator/vertexgather/hclGatherAllVerticesOperatorCpu.cpp:121
namespace ns_hclGatherAllVerticesOperator_execute_float_P {
// Buffer member names below are inferred from setup and use.
struct hclVectorBuffer
{
    hkVector4f* vectors;
    hkUint32 numVectors;
    hkUint8 strideBytes;
    hkUint32 bufferFlags;
};

struct hclTriangleBuffer
{
    void* triangles;
    hkUint32 numTriangles;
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
};


class hclGatherAllVerticesOperator : public hclOperator
{
    hkArray<short, hkContainerHeapAllocator> m_vertexInputFromVertexOutput;
    hkUint32 m_inputBufferIdx;
    hkUint32 m_outputBufferIdx;
    hkBool m_gatherNormals;
    hkBool m_partialGather;

protected:
    void _execute_float_P(const hclBuffer& meshIn, const hclBuffer& meshOut) const;
};

// src: PC_PDB_2019 0x141e26340
void hclGatherAllVerticesOperator::_execute_float_P(const hclBuffer& meshIn, const hclBuffer& meshOut) const
{
    const unsigned int count = m_vertexInputFromVertexOutput.getSize();
    const hkUint8* inPositions = reinterpret_cast<const hkUint8*>(meshIn.m_positions.vectors);
    const hkUint8 inStride = meshIn.m_positions.strideBytes;
    hkUint8* outPositions = reinterpret_cast<hkUint8*>(meshOut.m_positions.vectors);
    const hkUint8 outStride = meshOut.m_positions.strideBytes;

    hkMatrix4f transform;
    transform.setMulAffine(meshOut.m_meshFromWorld, meshIn.m_worldFromMesh);

    for (unsigned int i = 0; i < count; ++i)
    {
        const int input = m_vertexInputFromVertexOutput[i];
        if (input >= 0)
        {
            const float* source = reinterpret_cast<const float*>(inPositions + input * inStride);
            hkVector4f position;
            position.set(source[0], source[1], source[2], 0.0f);
            transform.transformPosition(position, position);
            float* target = reinterpret_cast<float*>(outPositions);
            target[0] = position(0);
            target[1] = position(1);
            target[2] = position(2);
        }
        outPositions += outStride;
    }
}
}   // namespace ns_hclGatherAllVerticesOperator_execute_float_P

// @f4 0x141e264f0  Havok/cloth/cloth/operator/vertexgather/hclGatherAllVerticesOperatorCpu.cpp:61
namespace ns_hclGatherAllVerticesOperator_execute_float_PN {
struct hclTriangleBuffer {
  const void *m_bufferStart;
  unsigned m_numElements;
  hkUint8 m_stride;
  hkBool m_use16BitsIndices;
};
class hclBuffer : public hkReferencedObject {
public:
  hclVectorBuffer m_positions;
  hclTriangleBuffer m_triangles;
  hclVectorBuffer m_normals, m_tangents, m_biTangents;
  hkMatrix4f m_worldFromMesh, m_meshFromWorld;
};
enum hclOperatorType {};
class hclGatherAllVerticesOperator : public hclOperator {
protected:
  hkArray<short> m_vertexInputFromVertexOutput;
  void _execute_float_PN(const hclBuffer &, const hclBuffer &) const;
};

// src: PC_PDB_2019 0x141e264f0
void hclGatherAllVerticesOperator::_execute_float_PN(const hclBuffer &meshIn,
                                                     const hclBuffer &meshOut) const {
  const char *positions = static_cast<const char *>(meshIn.m_positions.m_bufferStart);
  const char *normals = static_cast<const char *>(meshIn.m_normals.m_bufferStart);
  hkUint8 positionStride = meshIn.m_positions.m_stride, normalStride = meshIn.m_normals.m_stride;
  char *outPosition = static_cast<char *>(meshOut.m_positions.m_bufferStart);
  char *outNormal = static_cast<char *>(meshOut.m_normals.m_bufferStart);
  hkUint8 outPositionStride = meshOut.m_positions.m_stride, outNormalStride = meshOut.m_normals.m_stride;
  hkMatrix4f outputFromInput;
  outputFromInput.setMulAffine(meshOut.m_meshFromWorld, meshIn.m_worldFromMesh);
  unsigned count = m_vertexInputFromVertexOutput.getSize();
  for (unsigned i = 0; i < count; ++i) {
    int input = m_vertexInputFromVertexOutput[i];
    if (input >= 0) {
      const float *p = reinterpret_cast<const float *>(positions + input * positionStride);
      hkVector4f position, transformed;
      position.set(p[0], p[1], p[2], 0.0f);
      outputFromInput.transformPosition(position, transformed);
      float *destPosition = reinterpret_cast<float *>(outPosition);
      destPosition[0] = transformed(0);
      destPosition[1] = transformed(1);
      destPosition[2] = transformed(2);

      const float *n = reinterpret_cast<const float *>(normals + input * normalStride);
      hkVector4f normal;
      normal.set(n[0], n[1], n[2], 0.0f);
      outputFromInput.transformDirection(normal, transformed);
      float *destNormal = reinterpret_cast<float *>(outNormal);
      destNormal[0] = transformed(0);
      destNormal[1] = transformed(1);
      destNormal[2] = transformed(2);
    }
    outPosition += outPositionStride;
    outNormal += outNormalStride;
  }
}
}   // namespace ns_hclGatherAllVerticesOperator_execute_float_PN

// @f4 0x141e26760  Havok/cloth/cloth/operator/hclOperator.h:35
namespace ns_hclOperator_ctor_hclOperatorType {
struct hclOperator;

struct hclOperator
{
	void** pVtable;
	unsigned int m_memSizeAndRefCount;
	char pad0c[0x4];
	Member10_Object k10;
	unsigned int m_type;
};

extern void* hclOperator_vftable[];
void hkStringPtr_ctor_char(void*, unsigned int);

hclOperator* hclOperator_ctor_hclOperatorType(hclOperator* apThis, unsigned int type)
{
	apThis->m_memSizeAndRefCount = 0xffff0001;
	apThis->pVtable = hclOperator_vftable;
	hkStringPtr_ctor_char(&apThis->k10, 0);
	apThis->m_type = (unsigned int)type;
	return apThis;
}
}   // namespace ns_hclOperator_ctor_hclOperatorType
