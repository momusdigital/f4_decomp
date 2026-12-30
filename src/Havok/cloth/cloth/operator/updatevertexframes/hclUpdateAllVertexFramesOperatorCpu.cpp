// Functions of Havok/cloth/cloth/operator/updatevertexframes/hclUpdateAllVertexFramesOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include "shared/hclOperator.h"
#include "types/hclVectorBuffer.h"

// @f4 0x141e27de0  Havok/cloth/cloth/operator/updatevertexframes/hclUpdateAllVertexFramesOperatorCpu.cpp:34
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
    int m28; // +0x28
    unsigned int m2c; // +0x2c
    void* m30; // +0x30
    int m38; // +0x38
    unsigned int m3c; // +0x3c
    void* m40; // +0x40
    int m48; // +0x48
    uint32_t m4c; // +0x4c
    void* m50; // +0x50
    int m58; // +0x58
    unsigned int m5c; // +0x5c
    void* m60; // +0x60
    int m68; // +0x68
    unsigned int m6c; // +0x6c
    void* m70; // +0x70
    int m78; // +0x78
    unsigned int m7c; // +0x7c
    int m80; // +0x80
    uint8_t pad84[0x4];
    uint8_t m88;
    uint8_t m88_hi; // +0x88
    unsigned char m8a; // +0x8a
};

extern unsigned char hclOperator_vftable[];
extern unsigned char hclUpdateAllVertexFramesOperator_vftable[];
void hkStringPtr_ctor_char(void*, int);
void hkStringPtr_operator_assign_char(void*, const char*);

void* hclUpdateAllVertexFramesOperator_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hclOperator_vftable;
    hkStringPtr_ctor_char(&apArg1->m10, 0);
    apArg1->m18 = 0xc;
    apArg1->m0 = hclUpdateAllVertexFramesOperator_vftable;
    (&apArg1->m2c)[0] = 0x80000000;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    (&apArg1->m3c)[0] = 0x80000000;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m4c = 0x80000000;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    apArg1->m5c = 0x80000000;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m6c = 0x80000000;
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    apArg1->m7c = 0x80000000;
    (&apArg1->m80)[0] = 0;
    (&apArg1->m88)[0] = 0x1; apArg1->m88_hi = 0x1;
    apArg1->m8a = 1;
    hkStringPtr_operator_assign_char(&apArg1->m10, "Update All Vertex Frames");
    return apArg1;
}

// @f4 0x141e27eb0  Havok/cloth/cloth/operator/updatevertexframes/hclUpdateAllVertexFramesOperatorCpu.cpp:797
class hclUpdateAllVertexFramesOperator;

unsigned int hclUpdateAllVertexFramesOperator_spuElfsSupported(const hclUpdateAllVertexFramesOperator*)
{
    return 0x1u;
}

// @f4 0x141e27ec0  Havok/cloth/cloth/operator/updatevertexframes/hclUpdateAllVertexFramesOperatorCpu.cpp:802
extern "C" float real_3f8ccccd;

struct Cls {
    uint8_t unk00[0x28];
    int32_t unk28;
    uint8_t unk2c[0xc];
    int32_t unk38;
    uint8_t unk3c[0xc];
    int32_t unk48;
    uint8_t unk4c[0xc];
    int32_t unk58;
    uint8_t unk5c[0xc];
    int32_t unk68;
    uint8_t unk6c[0xc];
    int32_t unk78;
    uint8_t unk7c[8];
    int32_t unk84;
    uint8_t unk88;
    uint8_t unk89;
    uint8_t unk8a;
};

extern "C" uint8_t* hclUpdateAllVertexFramesOperator_spuSupported(Cls* self, uint8_t* out)
{
    float scale = real_3f8ccccd;
    uint32_t r8d = 0;
    uint32_t r10d = 0;
    if (self->unk88 != 0) {
        int32_t eax = self->unk28;
        int32_t r8v = self->unk84 + 0x500;
        int32_t r9d = eax + r8v * 8;
        int32_t eax2 = self->unk38;
        int32_t r8w = eax2 + r9d * 2;
        r8d = static_cast<uint32_t>(static_cast<int32_t>(static_cast<float>(r8w) * scale));
    }
    if (self->unk89 != 0) {
        int32_t eax = self->unk68 + self->unk58 + self->unk48;
        int32_t edx = eax * 4 + 0x7400;
        if (self->unk8a != 0) {
            int32_t eax2 = self->unk78;
            edx = edx + eax2 * 4;
            edx += 0x2800;
        }
        r10d = static_cast<uint32_t>(static_cast<int32_t>(static_cast<float>(edx) * scale));
    }
    if (static_cast<int32_t>(r8d) > static_cast<int32_t>(r10d)) {
        r10d = r8d;
    }
    *out = (r10d <= 0x1e000U) ? 1 : 0;
    return out;
}

// @f4 0x141e27f70  Havok/cloth/cloth/operator/updatevertexframes/hclUpdateAllVertexFramesOperatorCpu.cpp:40
namespace ns_hclUpdateAllVertexFramesOperator_getBufferUsage {
struct hclBufferUsage;

void hclBufferUsageTracker_flagTrianglesRead(hclBufferUsage* usage, uint32_t bufferIndex);
void hclBufferUsageTracker_flagAllVerticesRead(hclBufferUsage* usage, uint32_t bufferIndex, uint32_t component);
void hclBufferUsageTracker_flagAllVerticesWritten(hclBufferUsage* usage, uint32_t bufferIndex, uint32_t component);

// src: RTTI (class name)
class hclUpdateAllVertexFramesOperator {
public:
    void registerBufferUsage(hclBufferUsage* usage) const;

    char base[0x80];
    uint32_t bufferIdx;
    uint32_t pad84;
    bool updateNormals;
    bool updateTangents;
    bool updateBiTangents;
};

// src: reasoned name (virtual slot 7: declares which buffer components the operator reads and writes)
void hclUpdateAllVertexFramesOperator::registerBufferUsage(hclBufferUsage* tracker) const
{
    if (updateNormals) {
        hclBufferUsageTracker_flagTrianglesRead(tracker, bufferIdx);
        hclBufferUsageTracker_flagAllVerticesRead(tracker, bufferIdx, 0);
        hclBufferUsageTracker_flagAllVerticesWritten(tracker, bufferIdx, 1);
    }
    if (updateTangents) {
        hclBufferUsageTracker_flagAllVerticesRead(tracker, bufferIdx, 0);
        hclBufferUsageTracker_flagAllVerticesRead(tracker, bufferIdx, 1);
        hclBufferUsageTracker_flagAllVerticesWritten(tracker, bufferIdx, 2);
    }
    if (updateBiTangents) {
        hclBufferUsageTracker_flagAllVerticesRead(tracker, bufferIdx, 0);
        hclBufferUsageTracker_flagAllVerticesRead(tracker, bufferIdx, 1);
        hclBufferUsageTracker_flagAllVerticesWritten(tracker, bufferIdx, 3);
    }
}
}   // namespace ns_hclUpdateAllVertexFramesOperator_getBufferUsage

// @f4 0x141e28060  Havok/cloth/cloth/operator/updatevertexframes/hclUpdateAllVertexFramesOperatorCpu.cpp:64
class hclUpdateAllVertexFramesOperator;

// src: RTTI (slot 8 of hclUpdateAllVertexFramesOperator's vtable); the function's name is not known. It does nothing (an empty virtual function).
void hclUpdateAllVertexFramesOperator_getTransformSetUsage(hclUpdateAllVertexFramesOperator* object)
{
}

// @f4 0x141e28070  Havok/cloth/cloth/operator/updatevertexframes/hclUpdateAllVertexFramesOperatorCpu.cpp:71
struct Operator
{
    uint8_t unk00[0x88];
    uint8_t enableN;
    uint8_t enableT;
    uint8_t enableTB;
};

struct Buffer
{
    uint8_t unk00[0x20];
    uint8_t input0Simd;
    uint8_t unk21[0x27];
    uint8_t input1Simd;
    uint8_t unk49[0x07];
    void* firstBuffer;
    uint8_t unk58[0x08];
    uint8_t output0Simd;
    uint8_t unk61[0x07];
    void* secondBuffer;
    uint8_t unk70[0x08];
    uint8_t output1Simd;
};

extern "C" void hclUpdateAllVertexFramesOperator_execute_N_FloatVertexFrameUpdateInput(const Operator* oper, Buffer* buffer);
extern "C" void hclUpdateAllVertexFramesOperator_execute_N_SimdVertexFrameUpdateInput(const Operator* oper, Buffer* buffer);
extern "C" void hclUpdateAllVertexFramesOperator_execute_T_FloatVertexFrameUpdateInput_FloatVertexFrameUpdateOutput(const Operator* oper, Buffer* buffer);
extern "C" void hclUpdateAllVertexFramesOperator_execute_T_SimdVertexFrameUpdateInput_FloatVertexFrameUpdateOutput(const Operator* oper, Buffer* buffer);
extern "C" void hclUpdateAllVertexFramesOperator_execute_T_SimdVertexFrameUpdateOutput(const Operator* oper, Buffer* buffer);
extern "C" void hclUpdateAllVertexFramesOperator_execute_T_SimdVertexFrameUpdateInput_FloatVertexFrameUpdateInput(const Operator* oper, Buffer* buffer);
extern "C" void hclUpdateAllVertexFramesOperator_execute_TB_FloatVertexFrameUpdateInput(const Operator* oper, Buffer* buffer);
extern "C" void hclUpdateAllVertexFramesOperator_execute_TB_SimdVertexFrameUpdateInput_FloatVertexFrameUpdateOutput(const Operator* oper, Buffer* buffer);
extern "C" void hclUpdateAllVertexFramesOperator_execute_TB_SimdVertexFrameUpdateInput_SimdVertexFrameUpdateOutput(const Operator* oper, Buffer* buffer);
extern "C" void hclUpdateAllVertexFramesOperator_execute_TB_SimdVertexFrameUpdateInput(const Operator* oper, Buffer* buffer);
extern "C" void hclUpdateAllVertexFramesOperator_execute_TB_FloatVertexFrameUpdateInput_SimdVertexFrameUpdateOutput(const Operator* oper, Buffer* buffer);

void hclUpdateAllVertexFramesOperator_executeCpu(const Operator* oper, Buffer* buffer)
{
    uint8_t a = buffer->input0Simd & 1;
    uint8_t b = buffer->input1Simd & 1;

    if (oper->enableN != 0)
    {
        uint8_t mode = (uint8_t)(a + a + b);
        switch (mode)
        {
        case 0:
            hclUpdateAllVertexFramesOperator_execute_N_FloatVertexFrameUpdateInput(oper, buffer);
            break;
        case 1:
            hclUpdateAllVertexFramesOperator_execute_N_FloatVertexFrameUpdateInput(oper, buffer);
            break;
        case 2:
            hclUpdateAllVertexFramesOperator_execute_N_FloatVertexFrameUpdateInput(oper, buffer);
            break;
        case 3:
            hclUpdateAllVertexFramesOperator_execute_N_SimdVertexFrameUpdateInput(oper, buffer);
            break;
        }
    }

    if (oper->enableT != 0 && buffer->firstBuffer != 0)
    {
        uint8_t c = buffer->output0Simd & 1;
        if (oper->enableTB != 0 && buffer->secondBuffer != 0)
        {
            uint8_t d = buffer->output1Simd & 1;
            uint8_t index = (uint8_t)(a + a + b);
            index = (uint8_t)((uint8_t)(index << 1) + c);
            index = (uint8_t)((uint8_t)(index << 1) + d);
            switch (index)
            {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
                hclUpdateAllVertexFramesOperator_execute_TB_FloatVertexFrameUpdateInput(oper, buffer);
                break;
            case 8:
            case 9:
            case 10:
                hclUpdateAllVertexFramesOperator_execute_TB_SimdVertexFrameUpdateInput(oper, buffer);
                break;
            case 11:
                hclUpdateAllVertexFramesOperator_execute_TB_FloatVertexFrameUpdateInput_SimdVertexFrameUpdateOutput(oper, buffer);
                break;
            case 12:
            case 13:
            case 14:
                hclUpdateAllVertexFramesOperator_execute_TB_SimdVertexFrameUpdateInput_FloatVertexFrameUpdateOutput(oper, buffer);
                break;
            case 15:
                hclUpdateAllVertexFramesOperator_execute_TB_SimdVertexFrameUpdateInput_SimdVertexFrameUpdateOutput(oper, buffer);
                break;
            }
        }
        else
        {
            uint8_t index = (uint8_t)(a + a + b);
            index = (uint8_t)((uint8_t)(index << 1) + c);
            switch (index)
            {
            case 0:
            case 1:
            case 2:
            case 3:
                hclUpdateAllVertexFramesOperator_execute_T_FloatVertexFrameUpdateInput_FloatVertexFrameUpdateOutput(oper, buffer);
                break;
            case 4:
            case 5:
                hclUpdateAllVertexFramesOperator_execute_T_SimdVertexFrameUpdateInput_FloatVertexFrameUpdateInput(oper, buffer);
                break;
            case 6:
                hclUpdateAllVertexFramesOperator_execute_T_SimdVertexFrameUpdateInput_FloatVertexFrameUpdateOutput(oper, buffer);
                break;
            case 7:
                hclUpdateAllVertexFramesOperator_execute_T_SimdVertexFrameUpdateOutput(oper, buffer);
                break;
            }
        }
    }
}

// @f4 0x141e282b0  Havok/cloth/cloth/operator/updatevertexframes/hclnormalsflipper.inl:215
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

// @f4 0x141e2a680  Havok/cloth/cloth/operator/updatevertexframes/hclUpdateAllVertexFramesOperatorCpu.cpp:414
namespace ns_hclUpdateAllVertexFramesOperator_execute_T_FloatVertexFrameUpdateInput_FloatVertexFrameUpdateOutput {
// src: PC_PDB_2019 0x141e2a680

extern "C" unsigned long hkMonitorStream_m_instance;
extern const char str_TtUpdate_All_Vertex_Frames_T[];   // "TtUpdate All Vertex Frames (T)"
extern const char str_Et[];   // "Et"

class hkMonitorStream
{
public:
	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		unsigned int m_time0;
		unsigned int m_time1;

		__forceinline void setTime()
		{
			m_time0 = static_cast<unsigned int>(__rdtsc());
		}
	};

	static __forceinline hkMonitorStream& __cdecl getInstance()
	{
		return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
	}

	__forceinline hkBool memoryAvailable() const
	{
		return m_end.val() < m_capacityMinus16.val();
	}

	__forceinline char* getEnd() const { return m_end.val(); }
	__forceinline void setEnd(char* p) { m_end = p; }

public:
	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;
};


struct hclTriangleBuffer
{
	void* m_bufferStart;
	hkUint32 m_numElements;
	hkUint8 m_stride;
	hkBool m_use16BitsIndices;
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


class SimdVertexFrameUpdateInput
{
public:
	__forceinline SimdVertexFrameUpdateInput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	__forceinline const hkVector4& getVertex(int index) const
	{
		const hkVector4* vertices = static_cast<const hkVector4*>(m_buffer.m_bufferStart);
		return *hkAddByteOffsetConst(vertices, index * m_buffer.m_stride);
	}

	hclVectorBuffer m_buffer;
};

class FloatVertexFrameUpdateInput
{
public:
	__forceinline FloatVertexFrameUpdateInput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	__forceinline const hkVector4 getVertex(int index) const
	{
		hkVector4 v;
		v.load<4, HK_IO_NATIVE_ALIGNED>(hkAddByteOffsetConst(static_cast<const hkReal*>(m_buffer.m_bufferStart), index * m_buffer.m_stride));
		return v;
	}

	hclVectorBuffer m_buffer;
};

class FloatVertexFrameUpdateOutput
{
public:
	__forceinline FloatVertexFrameUpdateOutput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	static __forceinline void store(hkUint8* p, const hkVector4& v)
	{
		v.store<3, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<hkReal*>(p));
	}

	static __forceinline void store1(hkUint8*& data, hkUint32 stride, const hkVector4& v)
	{
		store(data, v);
		data += stride;
	}

	static __forceinline void store4(hkUint8*& data, hkUint32 stride, hkUint32 stride2, hkUint32 stride3, hkUint32 stride4, const hkVector4& v0, const hkVector4& v1, const hkVector4& v2, const hkVector4& v3)
	{
		hkUint8* next = data + stride4;
		hkMath::prefetch128(next + stride4);
		store(data, v0);
		store(data + stride, v1);
		store(data + stride2, v2);
		store(data + stride3, v3);
		data = next;
	}

	hclVectorBuffer m_buffer;
};

class SimdVertexFrameUpdateOutput
{
public:
	__forceinline SimdVertexFrameUpdateOutput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	static __forceinline void store(hkUint8* p, const hkVector4& v)
	{
		*reinterpret_cast<hkVector4*>(p) = v;
	}

	static __forceinline void store1(hkUint8*& data, hkUint32 stride, const hkVector4& v)
	{
		store(data, v);
		data += stride;
	}

	static __forceinline void store4(hkUint8*& data, hkUint32 stride, hkUint32 stride2, hkUint32 stride3, hkUint32 stride4, const hkVector4& v0, const hkVector4& v1, const hkVector4& v2, const hkVector4& v3)
	{
		hkUint8* next = data + stride4;
		hkMath::prefetch128(next + stride4);
		store(data, v0);
		store(data + stride, v1);
		store(data + stride2, v2);
		store(data + stride3, v3);
		data = next;
	}

	hclVectorBuffer m_buffer;
};

class hclUpdateAllVertexFramesOperator : public hclOperator
{
public:
	hkArray<hkUint16> m_vertToNormalID;
	hkArray<hkUint8> m_triangleFlips;
	hkArray<hkUint16> m_referenceVertices;
	hkArray<hkReal> m_tangentEdgeCosAngle;
	hkArray<hkReal> m_tangentEdgeSinAngle;
	hkArray<hkReal> m_biTangentFlip;
	hkUint32 m_bufferIdx;
	hkUint32 m_numUniqueNormalIDs;
	hkBool m_updateNormals;
	hkBool m_updateTangents;
	hkBool m_updateBiTangents;

protected:
	template <typename POSITIONS_INPUT, typename NORMALS_INPUT, typename TANGENTS_OUTPUT>
	void _execute_T(hclBuffer& meshInOut) const;
};

template <typename POSITIONS_INPUT, typename NORMALS_INPUT, typename TANGENTS_OUTPUT>
void hclUpdateAllVertexFramesOperator::_execute_T(hclBuffer& meshInOut) const
{
	{
		hkMonitorStream& mStream = hkMonitorStream::getInstance();
		if (mStream.memoryAvailable())
		{
			hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
			h->m_commandAndMonitor = str_TtUpdate_All_Vertex_Frames_T;
			h->setTime();
			mStream.setEnd(reinterpret_cast<char*>(h + 1));
		}
	}

	const int numVertices = meshInOut.m_positions.m_numElements;
	POSITIONS_INPUT positionsPlug(meshInOut.m_positions);
	NORMALS_INPUT normalsPlug(meshInOut.m_normals);
	const hkUint8* __restrict normals = static_cast<const hkUint8*>(normalsPlug.m_buffer.m_bufferStart);
	const hkUint8 normalsStride = normalsPlug.m_buffer.m_stride;
	const hkUint8 normalsStride2 = normalsStride * 2;
	const hkUint8 normalsStride3 = normalsStride * 3;
	const hkUint8 normalsStride4 = normalsStride * 4;
	TANGENTS_OUTPUT tangentsPlug(meshInOut.m_tangents);
	hkUint8* __restrict tangents = static_cast<hkUint8*>(tangentsPlug.m_buffer.m_bufferStart);
	const hkUint8 tangentsStride = tangentsPlug.m_buffer.m_stride;
	const hkUint32 tangentsStride2 = tangentsStride * 2;
	const hkUint32 tangentsStride3 = tangentsStride * 3;
	const hkUint32 tangentsStride4 = tangentsStride * 4;

	const hkReal* cosAngles = m_tangentEdgeCosAngle.begin();
	const hkReal* sinAngles = m_tangentEdgeSinAngle.begin();

	hkUint16 vertexIndex = 0;

	const int numBatches = numVertices >> 2;
	for (int b = 0; b < numBatches; ++b)
	{
		const hkUint8* nextNormals = normals + normalsStride4;
		hkMath::prefetch128(nextNormals + normalsStride4);
		hkVector4 normal0; normal0.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals));
		hkVector4 normal1; normal1.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals + normalsStride));
		hkVector4 normal2; normal2.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals + normalsStride2));
		hkVector4 normal3; normal3.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals + normalsStride3));

		const hkVector4& position0 = positionsPlug.getVertex(vertexIndex);
		const hkVector4& referencePosition0 = positionsPlug.getVertex(m_referenceVertices[vertexIndex]);
		vertexIndex++;
		const hkVector4& position1 = positionsPlug.getVertex(vertexIndex);
		const hkVector4& referencePosition1 = positionsPlug.getVertex(m_referenceVertices[vertexIndex]);
		vertexIndex++;
		const hkVector4& position2 = positionsPlug.getVertex(vertexIndex);
		const hkVector4& referencePosition2 = positionsPlug.getVertex(m_referenceVertices[vertexIndex]);
		vertexIndex++;
		const hkVector4& position3 = positionsPlug.getVertex(vertexIndex);
		const hkVector4& referencePosition3 = positionsPlug.getVertex(m_referenceVertices[vertexIndex]);
		vertexIndex++;
		hkVector4 edge0; edge0.setSub(referencePosition0, position0);
		hkVector4 edge1; edge1.setSub(referencePosition1, position1);
		hkVector4 edge2; edge2.setSub(referencePosition2, position2);
		hkVector4 edge3; edge3.setSub(referencePosition3, position3);

		const hkReal dot0 = normal0.dot3(edge0);
		hkVector4 proj0; proj0.setMul4(dot0, normal0);
		hkVector4 tangent0; tangent0.setSub(edge0, proj0);
		const hkReal dot1 = normal1.dot3(edge1);
		hkVector4 proj1; proj1.setMul4(dot1, normal1);
		hkVector4 tangent1; tangent1.setSub(edge1, proj1);
		const hkReal dot2 = normal2.dot3(edge2);
		hkVector4 proj2; proj2.setMul4(dot2, normal2);
		hkVector4 tangent2; tangent2.setSub(edge2, proj2);
		const hkReal dot3 = normal3.dot3(edge3);
		hkVector4 proj3; proj3.setMul4(dot3, normal3);
		hkVector4 tangent3; tangent3.setSub(edge3, proj3);

		tangent0.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
		tangent1.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
		tangent2.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
		tangent3.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

		hkVector4 cross0; cross0.setCross(normal0, tangent0);
		hkVector4 cross1; cross1.setCross(normal1, tangent1);
		hkVector4 cross2; cross2.setCross(normal2, tangent2);
		hkVector4 cross3; cross3.setCross(normal3, tangent3);

		const hkReal* nextCosAngles = cosAngles + 4;
		const hkReal* nextSinAngles = sinAngles + 4;
		hkMath::prefetch128(nextCosAngles + 4);
		hkMath::prefetch128(nextSinAngles + 4);
		hkUint8* nextTangents = tangents + tangentsStride4;

		const hkReal sinAngle0 = sinAngles[0];
		const hkReal cosAngle0 = cosAngles[0];
		cross0.mul4(sinAngle0); cross0.addMul4(cosAngle0, tangent0);
		const hkReal sinAngle1 = sinAngles[1];
		const hkReal cosAngle1 = cosAngles[1];
		cross1.mul4(sinAngle1); cross1.addMul4(cosAngle1, tangent1);
		const hkReal sinAngle2 = sinAngles[2];
		const hkReal cosAngle2 = cosAngles[2];
		cross2.mul4(sinAngle2); cross2.addMul4(cosAngle2, tangent2);
		const hkReal sinAngle3 = sinAngles[3];
		const hkReal cosAngle3 = cosAngles[3];
		cross3.mul4(sinAngle3); cross3.addMul4(cosAngle3, tangent3);

		hkMath::prefetch128(nextTangents + tangentsStride4);
		hkUint8* __restrict output1 = tangents + tangentsStride;
		hkUint8* __restrict output2 = tangents + tangentsStride2;
		hkUint8* __restrict output3 = tangents + tangentsStride3;
		TANGENTS_OUTPUT::store(tangents, cross0);
		TANGENTS_OUTPUT::store(output1, cross1);
		TANGENTS_OUTPUT::store(output2, cross2);
		TANGENTS_OUTPUT::store(output3, cross3);
		normals = nextNormals;
		cosAngles = nextCosAngles;
		sinAngles = nextSinAngles;
		tangents = nextTangents;
	}

	const hkUint8 numLeft = hkUint8(numVertices) % 4;
	for (hkUint8 i = 0; i < numLeft; ++i)
	{
		const hkVector4& position = positionsPlug.getVertex(vertexIndex);
		const hkVector4& referencePosition = positionsPlug.getVertex(m_referenceVertices[vertexIndex]);
		vertexIndex++;
		hkVector4 edge; edge.setSub(referencePosition, position);
		hkVector4 normal; normal.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals));
		const hkReal dot = normal.dot3(edge);
		hkVector4 proj; proj.setMul4(dot, normal);
		hkVector4 tangent; tangent.setSub(edge, proj);
		tangent.normalizeIfNotZero<3>();

		hkVector4 cross; cross.setCross(normal, tangent);
		const hkReal sinAngle = *sinAngles;
		const hkReal cosAngle = *cosAngles;
		cross.mul4(sinAngle); cross.addMul4(cosAngle, tangent);
		TANGENTS_OUTPUT::store(tangents, cross);
		normals += normalsStride;
		cosAngles++;
		sinAngles++;
		tangents += tangentsStride;
	}

	{
		hkMonitorStream& mStream = hkMonitorStream::getInstance();
		if (mStream.memoryAvailable())
		{
			hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
			h->m_commandAndMonitor = str_Et;
			h->setTime();
			mStream.setEnd(reinterpret_cast<char*>(h + 1));
		}
	}
}

template void hclUpdateAllVertexFramesOperator::_execute_T<FloatVertexFrameUpdateInput, FloatVertexFrameUpdateInput, FloatVertexFrameUpdateOutput>(hclBuffer& meshInOut) const;
}   // namespace ns_hclUpdateAllVertexFramesOperator_execute_T_FloatVertexFrameUpdateInput_FloatVertexFrameUpdateOutput

// @f4 0x141e2ae20  Havok/cloth/cloth/operator/updatevertexframes/hclUpdateAllVertexFramesOperatorCpu.cpp:414
namespace ns_hclUpdateAllVertexFramesOperator_execute_T_SimdVertexFrameUpdateInput_FloatVertexFrameUpdateOutput {
// src: PC_PDB_2019 0x141e2ae20

extern "C" unsigned long hkMonitorStream_m_instance;
extern const char str_TtUpdate_All_Vertex_Frames_T[];   // "TtUpdate All Vertex Frames (T)"
extern const char str_Et[];   // "Et"

class hkMonitorStream
{
public:
	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		unsigned int m_time0;
		unsigned int m_time1;

		__forceinline void setTime()
		{
			m_time0 = static_cast<unsigned int>(__rdtsc());
		}
	};

	static __forceinline hkMonitorStream& __cdecl getInstance()
	{
		return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
	}

	__forceinline hkBool memoryAvailable() const
	{
		return m_end.val() < m_capacityMinus16.val();
	}

	__forceinline char* getEnd() const { return m_end.val(); }
	__forceinline void setEnd(char* p) { m_end = p; }

public:
	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;
};


struct hclTriangleBuffer
{
	void* m_bufferStart;
	hkUint32 m_numElements;
	hkUint8 m_stride;
	hkBool m_use16BitsIndices;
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


class SimdVertexFrameUpdateInput
{
public:
	__forceinline SimdVertexFrameUpdateInput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	__forceinline const hkVector4& getVertex(int index) const
	{
		const hkVector4* vertices = static_cast<const hkVector4*>(m_buffer.m_bufferStart);
		return *hkAddByteOffsetConst(vertices, index * m_buffer.m_stride);
	}

	hclVectorBuffer m_buffer;
};

class FloatVertexFrameUpdateInput
{
public:
	__forceinline FloatVertexFrameUpdateInput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	__forceinline const hkVector4 getVertex(int index) const
	{
		hkVector4 v;
		v.load<4, HK_IO_NATIVE_ALIGNED>(hkAddByteOffsetConst(static_cast<const hkReal*>(m_buffer.m_bufferStart), index * m_buffer.m_stride));
		return v;
	}

	hclVectorBuffer m_buffer;
};

class FloatVertexFrameUpdateOutput
{
public:
	__forceinline FloatVertexFrameUpdateOutput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	static __forceinline void store(hkUint8* p, const hkVector4& v)
	{
		hkReal* ptr = reinterpret_cast<hkReal*>(p);
		v.store<3, HK_IO_NATIVE_ALIGNED>(ptr);
	}

	static __forceinline void store1(hkUint8*& data, hkUint32 stride, const hkVector4& v)
	{
		store(data, v);
		data += stride;
	}

	static __forceinline void store4(hkUint8*& data, hkUint32 stride, hkUint32 stride2, hkUint32 stride3, hkUint32 stride4, const hkVector4& v0, const hkVector4& v1, const hkVector4& v2, const hkVector4& v3)
	{
		hkUint8* next = data + stride4;
		hkMath::prefetch128(next + stride4);
		store(data, v0);
		store(data + stride, v1);
		store(data + stride2, v2);
		store(data + stride3, v3);
		data = next;
	}

	hclVectorBuffer m_buffer;
};

class SimdVertexFrameUpdateOutput
{
public:
	__forceinline SimdVertexFrameUpdateOutput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	static __forceinline void store(hkUint8* p, const hkVector4& v)
	{
		*reinterpret_cast<hkVector4*>(p) = v;
	}

	static __forceinline void store1(hkUint8*& data, hkUint32 stride, const hkVector4& v)
	{
		store(data, v);
		data += stride;
	}

	static __forceinline void store4(hkUint8*& data, hkUint32 stride, hkUint32 stride2, hkUint32 stride3, hkUint32 stride4, const hkVector4& v0, const hkVector4& v1, const hkVector4& v2, const hkVector4& v3)
	{
		hkUint8* next = data + stride4;
		hkMath::prefetch128(next + stride4);
		store(data, v0);
		store(data + stride, v1);
		store(data + stride2, v2);
		store(data + stride3, v3);
		data = next;
	}

	hclVectorBuffer m_buffer;
};

class hclUpdateAllVertexFramesOperator : public hclOperator
{
public:
	hkArray<hkUint16> m_vertToNormalID;
	hkArray<hkUint8> m_triangleFlips;
	hkArray<hkUint16> m_referenceVertices;
	hkArray<hkReal> m_tangentEdgeCosAngle;
	hkArray<hkReal> m_tangentEdgeSinAngle;
	hkArray<hkReal> m_biTangentFlip;
	hkUint32 m_bufferIdx;
	hkUint32 m_numUniqueNormalIDs;
	hkBool m_updateNormals;
	hkBool m_updateTangents;
	hkBool m_updateBiTangents;

protected:
	template <typename POSITIONS_INPUT, typename NORMALS_INPUT, typename TANGENTS_OUTPUT>
	void _execute_T(hclBuffer& meshInOut) const;
};

template <typename POSITIONS_INPUT, typename NORMALS_INPUT, typename TANGENTS_OUTPUT>
void hclUpdateAllVertexFramesOperator::_execute_T(hclBuffer& meshInOut) const
{
	{
		hkMonitorStream& mStream = hkMonitorStream::getInstance();
		if (mStream.memoryAvailable())
		{
			hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
			h->m_commandAndMonitor = str_TtUpdate_All_Vertex_Frames_T;
			h->setTime();
			mStream.setEnd(reinterpret_cast<char*>(h + 1));
		}
	}

	const int numVertices = meshInOut.m_positions.m_numElements;
	POSITIONS_INPUT positionsPlug(meshInOut.m_positions);
	NORMALS_INPUT normalsPlug(meshInOut.m_normals);
	const hkUint8* __restrict normals = static_cast<const hkUint8*>(normalsPlug.m_buffer.m_bufferStart);
	const hkUint8 normalsStride = normalsPlug.m_buffer.m_stride;
	const hkUint8 normalsStride2 = normalsStride * 2;
	const hkUint8 normalsStride3 = normalsStride * 3;
	const hkUint8 normalsStride4 = normalsStride * 4;
	TANGENTS_OUTPUT tangentsPlug(meshInOut.m_tangents);
	hkUint8* __restrict tangents = static_cast<hkUint8*>(tangentsPlug.m_buffer.m_bufferStart);
	const hkUint8 tangentsStride = tangentsPlug.m_buffer.m_stride;
	const hkUint32 tangentsStride2 = tangentsStride * 2;
	const hkUint32 tangentsStride3 = tangentsStride * 3;
	const hkUint32 tangentsStride4 = tangentsStride * 4;

	const hkReal* cosAngles = m_tangentEdgeCosAngle.begin();
	const hkReal* sinAngles = m_tangentEdgeSinAngle.begin();

	hkUint16 vertexIndex = 0;

	const int numBatches = numVertices >> 2;
	for (int b = 0; b < numBatches; ++b)
	{
		const hkUint8* nextNormals = normals + normalsStride4;
		hkMath::prefetch128(nextNormals + normalsStride4);
		hkVector4 normal0; normal0.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals));
		hkVector4 normal1; normal1.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals + normalsStride));
		hkVector4 normal2; normal2.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals + normalsStride2));
		hkVector4 normal3; normal3.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals + normalsStride3));

		const hkVector4 position0 = positionsPlug.getVertex(vertexIndex);
		const hkVector4 referencePosition0 = positionsPlug.getVertex(m_referenceVertices[vertexIndex]);
		vertexIndex++;
		const hkVector4 position1 = positionsPlug.getVertex(vertexIndex);
		const hkVector4 referencePosition1 = positionsPlug.getVertex(m_referenceVertices[vertexIndex]);
		vertexIndex++;
		const hkVector4 position2 = positionsPlug.getVertex(vertexIndex);
		const hkVector4 referencePosition2 = positionsPlug.getVertex(m_referenceVertices[vertexIndex]);
		vertexIndex++;
		const hkVector4 position3 = positionsPlug.getVertex(vertexIndex);
		const hkVector4 referencePosition3 = positionsPlug.getVertex(m_referenceVertices[vertexIndex]);
		vertexIndex++;
		hkVector4 edge0; edge0.setSub(referencePosition0, position0);
		hkVector4 edge1; edge1.setSub(referencePosition1, position1);
		hkVector4 edge2; edge2.setSub(referencePosition2, position2);
		hkVector4 edge3; edge3.setSub(referencePosition3, position3);

		const hkReal dot0 = normal0.dot3(edge0);
		hkVector4 proj0; proj0.setMul4(dot0, normal0);
		hkVector4 tangent0; tangent0.setSub(edge0, proj0);
		const hkReal dot1 = normal1.dot3(edge1);
		hkVector4 proj1; proj1.setMul4(dot1, normal1);
		hkVector4 tangent1; tangent1.setSub(edge1, proj1);
		const hkReal dot2 = normal2.dot3(edge2);
		hkVector4 proj2; proj2.setMul4(dot2, normal2);
		hkVector4 tangent2; tangent2.setSub(edge2, proj2);
		const hkReal dot3 = normal3.dot3(edge3);
		hkVector4 proj3; proj3.setMul4(dot3, normal3);
		hkVector4 tangent3; tangent3.setSub(edge3, proj3);

		tangent0.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
		tangent1.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
		tangent2.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
		tangent3.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

		hkVector4 cross0; cross0.setCross(normal0, tangent0);
		hkVector4 cross1; cross1.setCross(normal1, tangent1);
		hkVector4 cross2; cross2.setCross(normal2, tangent2);
		hkVector4 cross3; cross3.setCross(normal3, tangent3);

		const hkReal* nextCosAngles = cosAngles + 4;
		const hkReal* nextSinAngles = sinAngles + 4;
		hkMath::prefetch128(nextCosAngles + 4);
		hkMath::prefetch128(nextSinAngles + 4);
		hkUint8* nextTangents = tangents + tangentsStride4;
		hkUint8* __restrict output2 = tangents + tangentsStride2;
		hkUint8* __restrict output3 = tangents + tangentsStride3;

		hkSimdReal sinAngle0; sinAngle0.load<1>(sinAngles + 0);
		const hkReal cosAngle0 = cosAngles[0];
		cross0.mul4(sinAngle0); cross0.addMul4(cosAngle0, tangent0);
		hkSimdReal sinAngle1; sinAngle1.load<1>(sinAngles + 1);
		const hkReal cosAngle1 = cosAngles[1];
		cross1.mul4(sinAngle1); cross1.addMul4(cosAngle1, tangent1);
		hkSimdReal sinAngle2; sinAngle2.load<1>(sinAngles + 2);
		const hkReal cosAngle2 = cosAngles[2];
		cross2.mul4(sinAngle2); cross2.addMul4(cosAngle2, tangent2);
		hkSimdReal sinAngle3; sinAngle3.load<1>(sinAngles + 3);
		const hkReal cosAngle3 = cosAngles[3];
		cross3.mul4(sinAngle3); cross3.addMul4(cosAngle3, tangent3);

		hkMath::prefetch128(nextTangents + tangentsStride4);
		hkUint8* __restrict output1 = tangents + tangentsStride;
		TANGENTS_OUTPUT::store(tangents, cross0);
		TANGENTS_OUTPUT::store(output1, cross1);
		TANGENTS_OUTPUT::store(output2, cross2);
		TANGENTS_OUTPUT::store(output3, cross3);
		normals = nextNormals;
		cosAngles = nextCosAngles;
		sinAngles = nextSinAngles;
		tangents = nextTangents;
	}

	const hkUint8 numLeft = hkUint8(numVertices) % 4;
	for (hkUint8 i = 0; i < numLeft; ++i)
	{
		const hkVector4 position = positionsPlug.getVertex(vertexIndex);
		const hkVector4 referencePosition = positionsPlug.getVertex(m_referenceVertices[vertexIndex]);
		vertexIndex++;
		hkVector4 edge; edge.setSub(referencePosition, position);
		hkVector4 normal; normal.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals));
		const hkReal dot = normal.dot3(edge);
		hkVector4 proj; proj.setMul4(dot, normal);
		hkVector4 tangent; tangent.setSub(edge, proj);
		tangent.normalizeIfNotZero<3>();

		hkVector4 cross; cross.setCross(normal, tangent);
		const hkReal sinAngle = *sinAngles;
		const hkReal cosAngle = *cosAngles;
		cross.mul4(sinAngle); cross.addMul4(cosAngle, tangent);
		TANGENTS_OUTPUT::store(tangents, cross);
		normals += normalsStride;
		cosAngles++;
		sinAngles++;
		tangents += tangentsStride;
	}

	{
		hkMonitorStream& mStream = hkMonitorStream::getInstance();
		if (mStream.memoryAvailable())
		{
			hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
			h->m_commandAndMonitor = str_Et;
			h->setTime();
			mStream.setEnd(reinterpret_cast<char*>(h + 1));
		}
	}
}

template void hclUpdateAllVertexFramesOperator::_execute_T<SimdVertexFrameUpdateInput, SimdVertexFrameUpdateInput, FloatVertexFrameUpdateOutput>(hclBuffer& meshInOut) const;
}   // namespace ns_hclUpdateAllVertexFramesOperator_execute_T_SimdVertexFrameUpdateInput_FloatVertexFrameUpdateOutput

// @f4 0x141e2b600  Havok/cloth/cloth/operator/updatevertexframes/hclUpdateAllVertexFramesOperatorCpu.cpp:414
namespace ns_hclUpdateAllVertexFramesOperator_execute_T_SimdVertexFrameUpdateOutput {
// src: PC_PDB_2019 0x141e2b600

extern "C" unsigned long hkMonitorStream_m_instance;
extern const char str_TtUpdate_All_Vertex_Frames_T[];   // "TtUpdate All Vertex Frames (T)"
extern const char str_Et[];   // "Et"

class hkMonitorStream
{
public:
	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		unsigned int m_time0;
		unsigned int m_time1;

		__forceinline void setTime()
		{
			m_time0 = static_cast<unsigned int>(__rdtsc());
		}
	};

	static __forceinline hkMonitorStream& __cdecl getInstance()
	{
		return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
	}

	__forceinline hkBool memoryAvailable() const
	{
		return m_end.val() < m_capacityMinus16.val();
	}

	__forceinline char* getEnd() const { return m_end.val(); }
	__forceinline void setEnd(char* p) { m_end = p; }

public:
	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;
};


struct hclTriangleBuffer
{
	void* m_bufferStart;
	hkUint32 m_numElements;
	hkUint8 m_stride;
	hkBool m_use16BitsIndices;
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


class SimdVertexFrameUpdateInput
{
public:
	__forceinline SimdVertexFrameUpdateInput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	__forceinline const hkVector4& getVertex(int index) const
	{
		const hkVector4* vertices = static_cast<const hkVector4*>(m_buffer.m_bufferStart);
		return *hkAddByteOffsetConst(vertices, index * m_buffer.m_stride);
	}

	hclVectorBuffer m_buffer;
};

class FloatVertexFrameUpdateInput
{
public:
	__forceinline FloatVertexFrameUpdateInput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	__forceinline const hkVector4 getVertex(int index) const
	{
		hkVector4 v;
		v.load<4, HK_IO_NATIVE_ALIGNED>(hkAddByteOffsetConst(static_cast<const hkReal*>(m_buffer.m_bufferStart), index * m_buffer.m_stride));
		return v;
	}

	hclVectorBuffer m_buffer;
};

class FloatVertexFrameUpdateOutput
{
public:
	__forceinline FloatVertexFrameUpdateOutput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	static __forceinline void store(hkUint8* p, const hkVector4& v)
	{
		v.store<3, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<hkReal*>(p));
	}

	static __forceinline void store1(hkUint8*& data, hkUint32 stride, const hkVector4& v)
	{
		store(data, v);
		data += stride;
	}

	static __forceinline void store4(hkUint8*& data, hkUint32 stride, hkUint32 stride2, hkUint32 stride3, hkUint32 stride4, const hkVector4& v0, const hkVector4& v1, const hkVector4& v2, const hkVector4& v3)
	{
		hkUint8* next = data + stride4;
		hkMath::prefetch128(next + stride4);
		store(data, v0);
		store(data + stride, v1);
		store(data + stride2, v2);
		store(data + stride3, v3);
		data = next;
	}

	hclVectorBuffer m_buffer;
};

class SimdVertexFrameUpdateOutput
{
public:
	__forceinline SimdVertexFrameUpdateOutput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	static __forceinline void store(hkUint8* p, const hkVector4& v)
	{
		_mm_store_ps(reinterpret_cast<hkReal*>(p), v.m_quad);
	}

	static __forceinline void store1(hkUint8*& data, hkUint32 stride, const hkVector4& v)
	{
		store(data, v);
		data += stride;
	}

	static __forceinline void store4(hkUint8*& data, hkUint32 stride, hkUint32 stride2, hkUint32 stride3, hkUint32 stride4, const hkVector4& v0, const hkVector4& v1, const hkVector4& v2, const hkVector4& v3)
	{
		hkUint8* next = data + stride4;
		hkMath::prefetch128(next + stride4);
		store(data, v0);
		store(data + stride, v1);
		store(data + stride2, v2);
		store(data + stride3, v3);
		data = next;
	}

	hclVectorBuffer m_buffer;
};

class hclUpdateAllVertexFramesOperator : public hclOperator
{
public:
	hkArray<hkUint16> m_vertToNormalID;
	hkArray<hkUint8> m_triangleFlips;
	hkArray<hkUint16> m_referenceVertices;
	hkArray<hkReal> m_tangentEdgeCosAngle;
	hkArray<hkReal> m_tangentEdgeSinAngle;
	hkArray<hkReal> m_biTangentFlip;
	hkUint32 m_bufferIdx;
	hkUint32 m_numUniqueNormalIDs;
	hkBool m_updateNormals;
	hkBool m_updateTangents;
	hkBool m_updateBiTangents;

protected:
	template <typename POSITIONS_INPUT, typename NORMALS_INPUT, typename TANGENTS_OUTPUT>
	void _execute_T(hclBuffer& meshInOut) const;
};

template <typename POSITIONS_INPUT, typename NORMALS_INPUT, typename TANGENTS_OUTPUT>
void hclUpdateAllVertexFramesOperator::_execute_T(hclBuffer& meshInOut) const
{
	{
		hkMonitorStream& mStream = hkMonitorStream::getInstance();
		if (mStream.memoryAvailable())
		{
			hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
			h->m_commandAndMonitor = str_TtUpdate_All_Vertex_Frames_T;
			h->setTime();
			mStream.setEnd(reinterpret_cast<char*>(h + 1));
		}
	}

	const int numVertices = meshInOut.m_positions.m_numElements;
	POSITIONS_INPUT positionsPlug(meshInOut.m_positions);
	NORMALS_INPUT normalsPlug(meshInOut.m_normals);
	const hkUint8* __restrict normals = static_cast<const hkUint8*>(normalsPlug.m_buffer.m_bufferStart);
	const hkUint8 normalsStride = normalsPlug.m_buffer.m_stride;
	const hkUint8 normalsStride2 = normalsStride * 2;
	const hkUint8 normalsStride3 = normalsStride * 3;
	const hkUint8 normalsStride4 = normalsStride * 4;
	TANGENTS_OUTPUT tangentsPlug(meshInOut.m_tangents);
	hkUint8* __restrict tangents = static_cast<hkUint8*>(tangentsPlug.m_buffer.m_bufferStart);
	const hkUint8 tangentsStride = tangentsPlug.m_buffer.m_stride;
	const hkUint32 tangentsStride2 = tangentsStride * 2;
	const hkUint32 tangentsStride3 = tangentsStride * 3;
	const hkUint32 tangentsStride4 = tangentsStride * 4;

	const hkReal* cosAngles = m_tangentEdgeCosAngle.begin();
	const hkReal* sinAngles = m_tangentEdgeSinAngle.begin();

	hkUint16 vertexIndex = 0;

	const int numBatches = numVertices >> 2;
	for (int b = 0; b < numBatches; ++b)
	{
		const hkUint8* nextNormals = normals + normalsStride4;
		hkMath::prefetch128(nextNormals + normalsStride4);
		hkVector4 normal0; normal0.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals));
		hkVector4 normal1; normal1.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals + normalsStride));
		hkVector4 normal2; normal2.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals + normalsStride2));
		hkVector4 normal3; normal3.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals + normalsStride3));

		const hkVector4 position0 = positionsPlug.getVertex(vertexIndex);
		const hkVector4 referencePosition0 = positionsPlug.getVertex(m_referenceVertices[vertexIndex]);
		vertexIndex++;
		const hkVector4 position1 = positionsPlug.getVertex(vertexIndex);
		const hkVector4 referencePosition1 = positionsPlug.getVertex(m_referenceVertices[vertexIndex]);
		vertexIndex++;
		const hkVector4 position2 = positionsPlug.getVertex(vertexIndex);
		const hkVector4 referencePosition2 = positionsPlug.getVertex(m_referenceVertices[vertexIndex]);
		vertexIndex++;
		const hkVector4 position3 = positionsPlug.getVertex(vertexIndex);
		const hkVector4 referencePosition3 = positionsPlug.getVertex(m_referenceVertices[vertexIndex]);
		vertexIndex++;
		hkVector4 edge0; edge0.setSub(referencePosition0, position0);
		hkVector4 edge1; edge1.setSub(referencePosition1, position1);
		hkVector4 edge2; edge2.setSub(referencePosition2, position2);
		hkVector4 edge3; edge3.setSub(referencePosition3, position3);

		const hkReal dot0 = normal0.dot3(edge0);
		hkVector4 proj0; proj0.setMul4(dot0, normal0);
		hkVector4 tangent0; tangent0.setSub(edge0, proj0);
		const hkReal dot1 = normal1.dot3(edge1);
		hkVector4 proj1; proj1.setMul4(dot1, normal1);
		hkVector4 tangent1; tangent1.setSub(edge1, proj1);
		const hkReal dot2 = normal2.dot3(edge2);
		hkVector4 proj2; proj2.setMul4(dot2, normal2);
		hkVector4 tangent2; tangent2.setSub(edge2, proj2);
		const hkReal dot3 = normal3.dot3(edge3);
		hkVector4 proj3; proj3.setMul4(dot3, normal3);
		hkVector4 tangent3; tangent3.setSub(edge3, proj3);

		tangent0.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
		tangent1.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
		tangent2.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
		tangent3.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

		hkVector4 cross0; cross0.setCross(normal0, tangent0);
		hkVector4 cross1; cross1.setCross(normal1, tangent1);
		hkVector4 cross2; cross2.setCross(normal2, tangent2);
		hkVector4 cross3; cross3.setCross(normal3, tangent3);

		const hkReal* nextCosAngles = cosAngles + 4;
		const hkReal* nextSinAngles = sinAngles + 4;
		hkMath::prefetch128(nextCosAngles + 4);
		hkMath::prefetch128(nextSinAngles + 4);
		hkUint8* nextTangents = tangents + tangentsStride4;

		hkSimdReal sinAngle0; sinAngle0.load<1>(sinAngles + 0);
		const hkReal cosAngle0 = cosAngles[0];
		cross0.mul4(sinAngle0); cross0.addMul4(cosAngle0, tangent0);
		hkSimdReal sinAngle1; sinAngle1.load<1>(sinAngles + 1);
		const hkReal cosAngle1 = cosAngles[1];
		cross1.mul4(sinAngle1); cross1.addMul4(cosAngle1, tangent1);
		hkSimdReal sinAngle2; sinAngle2.load<1>(sinAngles + 2);
		const hkReal cosAngle2 = cosAngles[2];
		cross2.mul4(sinAngle2); cross2.addMul4(cosAngle2, tangent2);
		hkSimdReal sinAngle3; sinAngle3.load<1>(sinAngles + 3);
		const hkReal cosAngle3 = cosAngles[3];
		cross3.mul4(sinAngle3); cross3.addMul4(cosAngle3, tangent3);

		hkMath::prefetch128(nextTangents + tangentsStride4);
		hkUint8* __restrict output1 = tangents + tangentsStride;
		hkUint8* __restrict output2 = tangents + tangentsStride2;
		hkUint8* __restrict output3 = tangents + tangentsStride3;
		TANGENTS_OUTPUT::store(tangents, cross0);
		TANGENTS_OUTPUT::store(output1, cross1);
		TANGENTS_OUTPUT::store(output2, cross2);
		TANGENTS_OUTPUT::store(output3, cross3);
		normals = nextNormals;
		cosAngles = nextCosAngles;
		sinAngles = nextSinAngles;
		tangents = nextTangents;
	}

	const hkUint8 numLeft = hkUint8(numVertices) % 4;
	for (hkUint8 i = 0; i < numLeft; ++i)
	{
		const hkVector4 position = positionsPlug.getVertex(vertexIndex);
		const hkVector4 referencePosition = positionsPlug.getVertex(m_referenceVertices[vertexIndex]);
		vertexIndex++;
		hkVector4 edge; edge.setSub(referencePosition, position);
		hkVector4 normal; normal.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals));
		const hkReal dot = normal.dot3(edge);
		hkVector4 proj; proj.setMul4(dot, normal);
		hkVector4 tangent; tangent.setSub(edge, proj);
		tangent.normalizeIfNotZero<3>();

		hkVector4 cross; cross.setCross(normal, tangent);
		const hkReal sinAngle = *sinAngles;
		const hkReal cosAngle = *cosAngles;
		cross.mul4(sinAngle); cross.addMul4(cosAngle, tangent);
		TANGENTS_OUTPUT::store(tangents, cross);
		normals += normalsStride;
		cosAngles++;
		sinAngles++;
		tangents += tangentsStride;
	}

	{
		hkMonitorStream& mStream = hkMonitorStream::getInstance();
		if (mStream.memoryAvailable())
		{
			hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
			h->m_commandAndMonitor = str_Et;
			h->setTime();
			mStream.setEnd(reinterpret_cast<char*>(h + 1));
		}
	}
}

template void hclUpdateAllVertexFramesOperator::_execute_T<SimdVertexFrameUpdateInput, SimdVertexFrameUpdateInput, SimdVertexFrameUpdateOutput>(hclBuffer& meshInOut) const;
}   // namespace ns_hclUpdateAllVertexFramesOperator_execute_T_SimdVertexFrameUpdateOutput

// @f4 0x141e2bd60  Havok/cloth/cloth/operator/updatevertexframes/hclUpdateAllVertexFramesOperatorCpu.cpp:414
namespace ns_hclUpdateAllVertexFramesOperator_execute_T_SimdVertexFrameUpdateInput_FloatVertexFrameUpdateInput {
// src: PC_PDB_2019 0x141e2bd60

extern "C" unsigned long hkMonitorStream_m_instance;
extern const char str_TtUpdate_All_Vertex_Frames_T[];   // "TtUpdate All Vertex Frames (T)"
extern const char str_Et[];   // "Et"

class hkMonitorStream
{
public:
	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		unsigned int m_time0;
		unsigned int m_time1;

		__forceinline void setTime()
		{
			m_time0 = static_cast<unsigned int>(__rdtsc());
		}
	};

	static __forceinline hkMonitorStream& __cdecl getInstance()
	{
		return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
	}

	__forceinline hkBool memoryAvailable() const
	{
		return m_end.val() < m_capacityMinus16.val();
	}

	__forceinline char* getEnd() const { return m_end.val(); }
	__forceinline void setEnd(char* p) { m_end = p; }

public:
	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;
};


struct hclTriangleBuffer
{
	void* m_bufferStart;
	hkUint32 m_numElements;
	hkUint8 m_stride;
	hkBool m_use16BitsIndices;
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


class SimdVertexFrameUpdateInput
{
public:
	__forceinline SimdVertexFrameUpdateInput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	__forceinline const hkVector4& getVertex(int index) const
	{
		const hkVector4* vertices = static_cast<const hkVector4*>(m_buffer.m_bufferStart);
		return *hkAddByteOffsetConst(vertices, index * m_buffer.m_stride);
	}

	hclVectorBuffer m_buffer;
};

class FloatVertexFrameUpdateInput
{
public:
	__forceinline FloatVertexFrameUpdateInput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	__forceinline const hkVector4 getVertex(int index) const
	{
		hkVector4 v;
		v.load<4, HK_IO_NATIVE_ALIGNED>(hkAddByteOffsetConst(static_cast<const hkReal*>(m_buffer.m_bufferStart), index * m_buffer.m_stride));
		return v;
	}

	hclVectorBuffer m_buffer;
};

class FloatVertexFrameUpdateOutput
{
public:
	__forceinline FloatVertexFrameUpdateOutput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	static __forceinline void store(hkUint8* p, const hkVector4& v)
	{
		hkReal* ptr = reinterpret_cast<hkReal*>(p);
		v.store<3, HK_IO_NATIVE_ALIGNED>(ptr);
	}

	static __forceinline void store1(hkUint8*& data, hkUint32 stride, const hkVector4& v)
	{
		store(data, v);
		data += stride;
	}

	static __forceinline void store4(hkUint8*& data, hkUint32 stride, hkUint32 stride2, hkUint32 stride3, hkUint32 stride4, const hkVector4& v0, const hkVector4& v1, const hkVector4& v2, const hkVector4& v3)
	{
		hkUint8* next = data + stride4;
		hkMath::prefetch128(next + stride4);
		store(data, v0);
		store(data + stride, v1);
		store(data + stride2, v2);
		store(data + stride3, v3);
		data = next;
	}

	hclVectorBuffer m_buffer;
};

class SimdVertexFrameUpdateOutput
{
public:
	__forceinline SimdVertexFrameUpdateOutput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	static __forceinline void store(hkUint8* p, const hkVector4& v)
	{
		*reinterpret_cast<hkVector4*>(p) = v;
	}

	static __forceinline void store1(hkUint8*& data, hkUint32 stride, const hkVector4& v)
	{
		store(data, v);
		data += stride;
	}

	static __forceinline void store4(hkUint8*& data, hkUint32 stride, hkUint32 stride2, hkUint32 stride3, hkUint32 stride4, const hkVector4& v0, const hkVector4& v1, const hkVector4& v2, const hkVector4& v3)
	{
		hkUint8* next = data + stride4;
		hkMath::prefetch128(next + stride4);
		store(data, v0);
		store(data + stride, v1);
		store(data + stride2, v2);
		store(data + stride3, v3);
		data = next;
	}

	hclVectorBuffer m_buffer;
};

class hclUpdateAllVertexFramesOperator : public hclOperator
{
public:
	hkArray<hkUint16> m_vertToNormalID;
	hkArray<hkUint8> m_triangleFlips;
	hkArray<hkUint16> m_referenceVertices;
	hkArray<hkReal> m_tangentEdgeCosAngle;
	hkArray<hkReal> m_tangentEdgeSinAngle;
	hkArray<hkReal> m_biTangentFlip;
	hkUint32 m_bufferIdx;
	hkUint32 m_numUniqueNormalIDs;
	hkBool m_updateNormals;
	hkBool m_updateTangents;
	hkBool m_updateBiTangents;

protected:
	template <typename POSITIONS_INPUT, typename NORMALS_INPUT, typename TANGENTS_OUTPUT>
	void _execute_T(hclBuffer& meshInOut) const;
};

template <typename POSITIONS_INPUT, typename NORMALS_INPUT, typename TANGENTS_OUTPUT>
void hclUpdateAllVertexFramesOperator::_execute_T(hclBuffer& meshInOut) const
{
	{
		hkMonitorStream& mStream = hkMonitorStream::getInstance();
		if (mStream.memoryAvailable())
		{
			hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
			h->m_commandAndMonitor = str_TtUpdate_All_Vertex_Frames_T;
			h->setTime();
			mStream.setEnd(reinterpret_cast<char*>(h + 1));
		}
	}

	const int numVertices = meshInOut.m_positions.m_numElements;
	POSITIONS_INPUT positionsPlug(meshInOut.m_positions);
	NORMALS_INPUT normalsPlug(meshInOut.m_normals);
	const hkUint8* __restrict normals = static_cast<const hkUint8*>(normalsPlug.m_buffer.m_bufferStart);
	const hkUint8 normalsStride = normalsPlug.m_buffer.m_stride;
	const hkUint8 normalsStride2 = normalsStride * 2;
	const hkUint8 normalsStride3 = normalsStride * 3;
	const hkUint8 normalsStride4 = normalsStride * 4;
	TANGENTS_OUTPUT tangentsPlug(meshInOut.m_tangents);
	hkUint8* __restrict tangents = static_cast<hkUint8*>(tangentsPlug.m_buffer.m_bufferStart);
	const hkUint8 tangentsStride = tangentsPlug.m_buffer.m_stride;
	const hkUint32 tangentsStride2 = tangentsStride * 2;
	const hkUint32 tangentsStride3 = tangentsStride * 3;
	const hkUint32 tangentsStride4 = tangentsStride * 4;

	const hkReal* cosAngles = m_tangentEdgeCosAngle.begin();
	const hkReal* sinAngles = m_tangentEdgeSinAngle.begin();

	hkUint16 vertexIndex = 0;

	const int numBatches = numVertices >> 2;
	for (int b = 0; b < numBatches; ++b)
	{
		const hkUint8* nextNormals = normals + normalsStride4;
		hkMath::prefetch128(nextNormals + normalsStride4);
		hkVector4 normal0; normal0.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals));
		hkVector4 normal1; normal1.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals + normalsStride));
		hkVector4 normal2; normal2.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals + normalsStride2));
		hkVector4 normal3; normal3.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals + normalsStride3));

		const hkVector4 position0 = positionsPlug.getVertex(vertexIndex);
		const hkVector4 referencePosition0 = positionsPlug.getVertex(m_referenceVertices[vertexIndex]);
		vertexIndex++;
		const hkVector4 position1 = positionsPlug.getVertex(vertexIndex);
		const hkVector4 referencePosition1 = positionsPlug.getVertex(m_referenceVertices[vertexIndex]);
		vertexIndex++;
		const hkVector4 position2 = positionsPlug.getVertex(vertexIndex);
		const hkVector4 referencePosition2 = positionsPlug.getVertex(m_referenceVertices[vertexIndex]);
		vertexIndex++;
		const hkVector4 position3 = positionsPlug.getVertex(vertexIndex);
		const hkVector4 referencePosition3 = positionsPlug.getVertex(m_referenceVertices[vertexIndex]);
		vertexIndex++;
		hkVector4 edge0; edge0.setSub(referencePosition0, position0);
		hkVector4 edge1; edge1.setSub(referencePosition1, position1);
		hkVector4 edge2; edge2.setSub(referencePosition2, position2);
		hkVector4 edge3; edge3.setSub(referencePosition3, position3);

		const hkReal dot0 = normal0.dot3(edge0);
		hkVector4 proj0; proj0.setMul4(dot0, normal0);
		hkVector4 tangent0; tangent0.setSub(edge0, proj0);
		const hkReal dot1 = normal1.dot3(edge1);
		hkVector4 proj1; proj1.setMul4(dot1, normal1);
		hkVector4 tangent1; tangent1.setSub(edge1, proj1);
		const hkReal dot2 = normal2.dot3(edge2);
		hkVector4 proj2; proj2.setMul4(dot2, normal2);
		hkVector4 tangent2; tangent2.setSub(edge2, proj2);
		const hkReal dot3 = normal3.dot3(edge3);
		hkVector4 proj3; proj3.setMul4(dot3, normal3);
		hkVector4 tangent3; tangent3.setSub(edge3, proj3);

		tangent0.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
		tangent1.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
		tangent2.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
		tangent3.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

		hkVector4 cross0; cross0.setCross(normal0, tangent0);
		hkVector4 cross1; cross1.setCross(normal1, tangent1);
		hkVector4 cross2; cross2.setCross(normal2, tangent2);
		hkVector4 cross3; cross3.setCross(normal3, tangent3);

		const hkReal* nextCosAngles = cosAngles + 4;
		const hkReal* nextSinAngles = sinAngles + 4;
		hkMath::prefetch128(nextCosAngles + 4);
		hkMath::prefetch128(nextSinAngles + 4);
		hkUint8* nextTangents = tangents + tangentsStride4;
		hkUint8* __restrict output2 = tangents + tangentsStride2;
		hkUint8* __restrict output3 = tangents + tangentsStride3;

		hkSimdReal sinAngle0; sinAngle0.load<1>(sinAngles + 0);
		const hkReal cosAngle0 = cosAngles[0];
		cross0.mul4(sinAngle0); cross0.addMul4(cosAngle0, tangent0);
		hkSimdReal sinAngle1; sinAngle1.load<1>(sinAngles + 1);
		const hkReal cosAngle1 = cosAngles[1];
		cross1.mul4(sinAngle1); cross1.addMul4(cosAngle1, tangent1);
		hkSimdReal sinAngle2; sinAngle2.load<1>(sinAngles + 2);
		const hkReal cosAngle2 = cosAngles[2];
		cross2.mul4(sinAngle2); cross2.addMul4(cosAngle2, tangent2);
		hkSimdReal sinAngle3; sinAngle3.load<1>(sinAngles + 3);
		const hkReal cosAngle3 = cosAngles[3];
		cross3.mul4(sinAngle3); cross3.addMul4(cosAngle3, tangent3);

		hkMath::prefetch128(nextTangents + tangentsStride4);
		hkUint8* __restrict output1 = tangents + tangentsStride;
		TANGENTS_OUTPUT::store(tangents, cross0);
		TANGENTS_OUTPUT::store(output1, cross1);
		TANGENTS_OUTPUT::store(output2, cross2);
		TANGENTS_OUTPUT::store(output3, cross3);
		normals = nextNormals;
		cosAngles = nextCosAngles;
		sinAngles = nextSinAngles;
		tangents = nextTangents;
	}

	const hkUint8 numLeft = hkUint8(numVertices) % 4;
	for (hkUint8 i = 0; i < numLeft; ++i)
	{
		const hkVector4 position = positionsPlug.getVertex(vertexIndex);
		const hkVector4 referencePosition = positionsPlug.getVertex(m_referenceVertices[vertexIndex]);
		vertexIndex++;
		hkVector4 edge; edge.setSub(referencePosition, position);
		hkVector4 normal; normal.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals));
		const hkReal dot = normal.dot3(edge);
		hkVector4 proj; proj.setMul4(dot, normal);
		hkVector4 tangent; tangent.setSub(edge, proj);
		tangent.normalizeIfNotZero<3>();

		hkVector4 cross; cross.setCross(normal, tangent);
		const hkReal sinAngle = *sinAngles;
		const hkReal cosAngle = *cosAngles;
		cross.mul4(sinAngle); cross.addMul4(cosAngle, tangent);
		TANGENTS_OUTPUT::store(tangents, cross);
		normals += normalsStride;
		cosAngles++;
		sinAngles++;
		tangents += tangentsStride;
	}

	{
		hkMonitorStream& mStream = hkMonitorStream::getInstance();
		if (mStream.memoryAvailable())
		{
			hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
			h->m_commandAndMonitor = str_Et;
			h->setTime();
			mStream.setEnd(reinterpret_cast<char*>(h + 1));
		}
	}
}

template void hclUpdateAllVertexFramesOperator::_execute_T<SimdVertexFrameUpdateInput, FloatVertexFrameUpdateInput, FloatVertexFrameUpdateOutput>(hclBuffer& meshInOut) const;
}   // namespace ns_hclUpdateAllVertexFramesOperator_execute_T_SimdVertexFrameUpdateInput_FloatVertexFrameUpdateInput

// @f4 0x141e2c540  Havok/cloth/cloth/operator/updatevertexframes/hclUpdateAllVertexFramesOperatorCpu.cpp:580
namespace ns_hclUpdateAllVertexFramesOperator_execute_TB_FloatVertexFrameUpdateInput {
// src: PC_PDB_2019 0x141e2c540

extern "C" unsigned long hkMonitorStream_m_instance;
extern const char str_TtUpdate_All_Vertex_Frames_TB[];   // "TtUpdate All Vertex Frames (TB)"
extern const char str_Et[];   // "Et"

class hkMonitorStream
{
public:
	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		unsigned int m_time0;
		unsigned int m_time1;

		__forceinline void setTime()
		{
			m_time0 = static_cast<unsigned int>(__rdtsc());
		}
	};

	static __forceinline hkMonitorStream& __cdecl getInstance()
	{
		return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
	}

	__forceinline hkBool memoryAvailable() const
	{
		return m_end.val() < m_capacityMinus16.val();
	}

	__forceinline char* getEnd() const { return m_end.val(); }
	__forceinline void setEnd(char* p) { m_end = p; }

public:
	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;
};


struct hclTriangleBuffer
{
	void* m_bufferStart;
	hkUint32 m_numElements;
	hkUint8 m_stride;
	hkBool m_use16BitsIndices;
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


class SimdVertexFrameUpdateInput
{
public:
	__forceinline SimdVertexFrameUpdateInput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	__forceinline const hkVector4& getVertex(int index) const
	{
		const hkVector4* vertices = static_cast<const hkVector4*>(m_buffer.m_bufferStart);
		return *hkAddByteOffsetConst(vertices, index * m_buffer.m_stride);
	}

	hclVectorBuffer m_buffer;
};

class FloatVertexFrameUpdateInput
{
public:
	__forceinline FloatVertexFrameUpdateInput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	__forceinline const hkVector4 getVertex(int index) const
	{
		hkVector4 v;
		v.load<4, HK_IO_NATIVE_ALIGNED>(hkAddByteOffsetConst(static_cast<const hkReal*>(m_buffer.m_bufferStart), index * m_buffer.m_stride));
		return v;
	}

	hclVectorBuffer m_buffer;
};

class FloatVertexFrameUpdateOutput
{
public:
	__forceinline FloatVertexFrameUpdateOutput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	static __forceinline void store(hkUint8* p, const hkVector4& v)
	{
		v.store<3>(reinterpret_cast<hkReal*>(p));
	}

	hclVectorBuffer m_buffer;
};

class SimdVertexFrameUpdateOutput
{
public:
	__forceinline SimdVertexFrameUpdateOutput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	static __forceinline void store(hkUint8* p, const hkVector4& v)
	{
		*reinterpret_cast<hkVector4*>(p) = v;
	}

	hclVectorBuffer m_buffer;
};

class hclUpdateAllVertexFramesOperator : public hclOperator
{
public:
	hkArray<hkUint16> m_vertToNormalID;
	hkArray<hkUint8> m_triangleFlips;
	hkArray<hkUint16> m_referenceVertices;
	hkArray<hkReal> m_tangentEdgeCosAngle;
	hkArray<hkReal> m_tangentEdgeSinAngle;
	hkArray<hkReal> m_biTangentFlip;
	hkUint32 m_bufferIdx;
	hkUint32 m_numUniqueNormalIDs;
	hkBool m_updateNormals;
	hkBool m_updateTangents;
	hkBool m_updateBiTangents;

protected:
	template <typename POSITIONS_INPUT, typename NORMALS_INPUT, typename TANGENTS_OUTPUT, typename BITANGENTS_OUTPUT>
	void _execute_TB(hclBuffer& meshInOut) const;
};

template <typename POSITIONS_INPUT, typename NORMALS_INPUT, typename TANGENTS_OUTPUT, typename BITANGENTS_OUTPUT>
void hclUpdateAllVertexFramesOperator::_execute_TB(hclBuffer& meshInOut) const
{
	{
		hkMonitorStream& mStream = hkMonitorStream::getInstance();
		if (mStream.memoryAvailable())
		{
			hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
			h->m_commandAndMonitor = str_TtUpdate_All_Vertex_Frames_TB;
			h->setTime();
			mStream.setEnd(reinterpret_cast<char*>(h + 1));
		}
	}

	const int numVertices = meshInOut.m_positions.m_numElements;
	POSITIONS_INPUT positionsPlug(meshInOut.m_positions);
	NORMALS_INPUT normalsPlug(meshInOut.m_normals);
	const hkUint8* __restrict normals = static_cast<const hkUint8*>(normalsPlug.m_buffer.m_bufferStart);
	const hkUint8 normalsStride = normalsPlug.m_buffer.m_stride;
	const hkUint8 normalsStride2 = normalsStride * 2;
	const hkUint8 normalsStride3 = normalsStride * 3;
	const hkUint8 normalsStride4 = normalsStride * 4;
	TANGENTS_OUTPUT tangentsPlug(meshInOut.m_tangents);
	hkUint8* __restrict tangents = static_cast<hkUint8*>(tangentsPlug.m_buffer.m_bufferStart);
	const hkUint8 tangentsStride = tangentsPlug.m_buffer.m_stride;
	const hkUint32 tangentsStride2 = tangentsStride * 2;
	const hkUint32 tangentsStride3 = tangentsStride * 3;
	const hkUint32 tangentsStride4 = tangentsStride * 4;
	BITANGENTS_OUTPUT biTangentsPlug(meshInOut.m_biTangents);
	hkUint8* __restrict biTangents = static_cast<hkUint8*>(biTangentsPlug.m_buffer.m_bufferStart);
	const hkUint8 biTangentsStride = biTangentsPlug.m_buffer.m_stride;
	const hkUint32 biTangentsStride2 = biTangentsStride * 2;
	const hkUint32 biTangentsStride3 = biTangentsStride * 3;
	const hkUint32 biTangentsStride4 = biTangentsStride * 4;

	const hkReal* cosAngles = m_tangentEdgeCosAngle.begin();
	const hkReal* sinAngles = m_tangentEdgeSinAngle.begin();
	const hkReal* biTangentFlips = m_biTangentFlip.begin();

	hkUint16 vertexIndex = 0;

	const int numBatches = numVertices >> 2;
	for (int b = 0; b < numBatches; ++b)
	{
		const hkUint8* nextNormals = normals + normalsStride4;
		hkMath::prefetch128(nextNormals + normalsStride4);
		hkVector4 normal0; normal0.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals));
		hkVector4 normal1; normal1.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals + normalsStride));
		hkVector4 normal2; normal2.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals + normalsStride2));
		hkVector4 normal3; normal3.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals + normalsStride3));

		const hkVector4& position0 = positionsPlug.getVertex(vertexIndex);
		const hkVector4& referencePosition0 = positionsPlug.getVertex(m_referenceVertices[vertexIndex++]);
		const hkVector4& position1 = positionsPlug.getVertex(vertexIndex);
		const hkVector4& referencePosition1 = positionsPlug.getVertex(m_referenceVertices[vertexIndex++]);
		const hkVector4& position2 = positionsPlug.getVertex(vertexIndex);
		const hkVector4& referencePosition2 = positionsPlug.getVertex(m_referenceVertices[vertexIndex++]);
		const hkVector4& position3 = positionsPlug.getVertex(vertexIndex);
		const hkVector4& referencePosition3 = positionsPlug.getVertex(m_referenceVertices[vertexIndex++]);
		hkVector4 edge0; edge0.setSub(referencePosition0, position0);
		hkVector4 edge1; edge1.setSub(referencePosition1, position1);
		hkVector4 edge2; edge2.setSub(referencePosition2, position2);
		hkVector4 edge3; edge3.setSub(referencePosition3, position3);

		const hkReal dot0 = normal0.dot3(edge0);
		hkVector4 proj0; proj0.setMul4(dot0, normal0);
		hkVector4 tangent0; tangent0.setSub(edge0, proj0);
		const hkReal dot1 = normal1.dot3(edge1);
		hkVector4 proj1; proj1.setMul4(dot1, normal1);
		hkVector4 tangent1; tangent1.setSub(edge1, proj1);
		const hkReal dot2 = normal2.dot3(edge2);
		hkVector4 proj2; proj2.setMul4(dot2, normal2);
		hkVector4 tangent2; tangent2.setSub(edge2, proj2);
		const hkReal dot3 = normal3.dot3(edge3);
		hkVector4 proj3; proj3.setMul4(dot3, normal3);
		hkVector4 tangent3; tangent3.setSub(edge3, proj3);

		tangent0.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
		tangent1.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
		tangent2.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
		tangent3.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

		hkVector4 cross0; cross0.setCross(normal0, tangent0);
		hkVector4 cross1; cross1.setCross(normal1, tangent1);
		hkVector4 cross2; cross2.setCross(normal2, tangent2);
		hkVector4 cross3; cross3.setCross(normal3, tangent3);

		const hkReal* nextCosAngles = cosAngles + 4;
		const hkReal* nextSinAngles = sinAngles + 4;
		hkMath::prefetch128(nextCosAngles + 4);
		hkMath::prefetch128(nextSinAngles + 4);
		hkUint8* nextTangents = tangents + tangentsStride4;

		const hkReal sinAngle0 = sinAngles[0];
		const hkReal cosAngle0 = cosAngles[0];
		cross0.mul4(sinAngle0); cross0.addMul4(cosAngle0, tangent0);
		const hkReal sinAngle1 = sinAngles[1];
		const hkReal cosAngle1 = cosAngles[1];
		cross1.mul4(sinAngle1); cross1.addMul4(cosAngle1, tangent1);
		const hkReal sinAngle2 = sinAngles[2];
		const hkReal cosAngle2 = cosAngles[2];
		cross2.mul4(sinAngle2); cross2.addMul4(cosAngle2, tangent2);
		const hkReal sinAngle3 = sinAngles[3];
		const hkReal cosAngle3 = cosAngles[3];
		cross3.mul4(sinAngle3); cross3.addMul4(cosAngle3, tangent3);

		hkMath::prefetch128(nextTangents + tangentsStride4);
		hkUint8* __restrict output1 = tangents + tangentsStride;
		hkUint8* __restrict output2 = tangents + tangentsStride2;
		hkUint8* __restrict output3 = tangents + tangentsStride3;
		TANGENTS_OUTPUT::store(tangents, cross0);
		TANGENTS_OUTPUT::store(output1, cross1);
		TANGENTS_OUTPUT::store(output2, cross2);
		TANGENTS_OUTPUT::store(output3, cross3);

		hkVector4 biTangent0; biTangent0.setCross(normal0, cross0);
		hkVector4 biTangent1; biTangent1.setCross(normal1, cross1);
		hkVector4 biTangent2; biTangent2.setCross(normal2, cross2);
		hkVector4 biTangent3; biTangent3.setCross(normal3, cross3);

		hkUint8* nextBiTangents = biTangents + biTangentsStride4;
		hkMath::prefetch128(nextBiTangents + biTangentsStride4);
		const hkReal* nextBiTangentFlips = biTangentFlips + 4;
		hkMath::prefetch128(nextBiTangentFlips + 4);

		biTangent0.mul4(biTangentFlips[0]);
		biTangent1.mul4(biTangentFlips[1]);
		biTangent2.mul4(biTangentFlips[2]);
		biTangent3.mul4(biTangentFlips[3]);

		hkUint8* __restrict biOutput1 = biTangents + biTangentsStride;
		hkUint8* __restrict biOutput2 = biTangents + biTangentsStride2;
		hkUint8* __restrict biOutput3 = biTangents + biTangentsStride3;
		BITANGENTS_OUTPUT::store(biTangents, biTangent0);
		BITANGENTS_OUTPUT::store(biOutput1, biTangent1);
		BITANGENTS_OUTPUT::store(biOutput2, biTangent2);
		BITANGENTS_OUTPUT::store(biOutput3, biTangent3);

		normals = nextNormals;
		cosAngles = nextCosAngles;
		sinAngles = nextSinAngles;
		tangents = nextTangents;
		biTangentFlips = nextBiTangentFlips;
		biTangents = nextBiTangents;
	}

	const hkUint8 numLeft = hkUint8(numVertices) % 4;
	for (hkUint8 i = 0; i < numLeft; ++i)
	{
		const hkVector4& position = positionsPlug.getVertex(vertexIndex);
		const hkVector4& referencePosition = positionsPlug.getVertex(m_referenceVertices[vertexIndex]);
		vertexIndex++;
		hkVector4 edge; edge.setSub(referencePosition, position);
		hkVector4 normal; normal.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals));
		const hkReal dot = normal.dot3(edge);
		hkVector4 proj; proj.setMul4(dot, normal);
		hkVector4 tangent; tangent.setSub(edge, proj);
		tangent.normalizeIfNotZero<3>();

		hkVector4 cross; cross.setCross(normal, tangent);
		const hkReal sinAngle = *sinAngles;
		const hkReal cosAngle = *cosAngles;
		cross.mul4(sinAngle); cross.addMul4(cosAngle, tangent);
		TANGENTS_OUTPUT::store(tangents, cross);

		hkVector4 biTangent; biTangent.setCross(normal, cross);
		biTangent.mul4(*biTangentFlips);
		BITANGENTS_OUTPUT::store(biTangents, biTangent);

		normals += normalsStride;
		tangents += tangentsStride;
		cosAngles++;
		sinAngles++;
		biTangents += biTangentsStride;
		biTangentFlips++;
	}

	{
		hkMonitorStream& mStream = hkMonitorStream::getInstance();
		if (mStream.memoryAvailable())
		{
			hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
			h->m_commandAndMonitor = str_Et;
			h->setTime();
			mStream.setEnd(reinterpret_cast<char*>(h + 1));
		}
	}
}

template void hclUpdateAllVertexFramesOperator::_execute_TB<FloatVertexFrameUpdateInput, FloatVertexFrameUpdateInput, FloatVertexFrameUpdateOutput, FloatVertexFrameUpdateOutput>(hclBuffer& meshInOut) const;
}   // namespace ns_hclUpdateAllVertexFramesOperator_execute_TB_FloatVertexFrameUpdateInput

// @f4 0x141e2cee0  Havok/cloth/cloth/operator/updatevertexframes/hclUpdateAllVertexFramesOperatorCpu.cpp:580
namespace ns_hclUpdateAllVertexFramesOperator_execute_TB_SimdVertexFrameUpdateInput_FloatVertexFrameUpdateOutput {
// src: PC_PDB_2019 0x141e2cee0

extern "C" unsigned long hkMonitorStream_m_instance;
extern const char str_TtUpdate_All_Vertex_Frames_TB[];   // "TtUpdate All Vertex Frames (TB)"
extern const char str_Et[];   // "Et"

class hkMonitorStream
{
public:
	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		unsigned int m_time0;
		unsigned int m_time1;

		__forceinline void setTime()
		{
			m_time0 = static_cast<unsigned int>(__rdtsc());
		}
	};

	static __forceinline hkMonitorStream& __cdecl getInstance()
	{
		return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
	}

	__forceinline hkBool memoryAvailable() const
	{
		return m_end.val() < m_capacityMinus16.val();
	}

	__forceinline char* getEnd() const { return m_end.val(); }
	__forceinline void setEnd(char* p) { m_end = p; }

public:
	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;
};


struct hclTriangleBuffer
{
	void* m_bufferStart;
	hkUint32 m_numElements;
	hkUint8 m_stride;
	hkBool m_use16BitsIndices;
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


class SimdVertexFrameUpdateInput
{
public:
	__forceinline SimdVertexFrameUpdateInput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	__forceinline const hkVector4& getVertex(int index) const
	{
		const hkVector4* vertices = static_cast<const hkVector4*>(m_buffer.m_bufferStart);
		return *hkAddByteOffsetConst(vertices, index * m_buffer.m_stride);
	}

	hclVectorBuffer m_buffer;
};

class FloatVertexFrameUpdateInput
{
public:
	__forceinline FloatVertexFrameUpdateInput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	__forceinline const hkVector4 getVertex(int index) const
	{
		hkVector4 v;
		v.load<4, HK_IO_NATIVE_ALIGNED>(hkAddByteOffsetConst(static_cast<const hkReal*>(m_buffer.m_bufferStart), index * m_buffer.m_stride));
		return v;
	}

	hclVectorBuffer m_buffer;
};

class FloatVertexFrameUpdateOutput
{
public:
	__forceinline FloatVertexFrameUpdateOutput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	static __forceinline void store(hkUint8* p, const hkVector4& v)
	{
		v.store<3>(reinterpret_cast<hkReal*>(p));
	}

	hclVectorBuffer m_buffer;
};

class SimdVertexFrameUpdateOutput
{
public:
	__forceinline SimdVertexFrameUpdateOutput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	static __forceinline void store(hkUint8* p, const hkVector4& v)
	{
		*reinterpret_cast<hkVector4*>(p) = v;
	}

	hclVectorBuffer m_buffer;
};

class hclUpdateAllVertexFramesOperator : public hclOperator
{
public:
	hkArray<hkUint16> m_vertToNormalID;
	hkArray<hkUint8> m_triangleFlips;
	hkArray<hkUint16> m_referenceVertices;
	hkArray<hkReal> m_tangentEdgeCosAngle;
	hkArray<hkReal> m_tangentEdgeSinAngle;
	hkArray<hkReal> m_biTangentFlip;
	hkUint32 m_bufferIdx;
	hkUint32 m_numUniqueNormalIDs;
	hkBool m_updateNormals;
	hkBool m_updateTangents;
	hkBool m_updateBiTangents;

protected:
	template <typename POSITIONS_INPUT, typename NORMALS_INPUT, typename TANGENTS_OUTPUT, typename BITANGENTS_OUTPUT>
	void _execute_TB(hclBuffer& meshInOut) const;
};

template <typename POSITIONS_INPUT, typename NORMALS_INPUT, typename TANGENTS_OUTPUT, typename BITANGENTS_OUTPUT>
void hclUpdateAllVertexFramesOperator::_execute_TB(hclBuffer& meshInOut) const
{
	{
		hkMonitorStream& mStream = hkMonitorStream::getInstance();
		if (mStream.memoryAvailable())
		{
			hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
			h->m_commandAndMonitor = str_TtUpdate_All_Vertex_Frames_TB;
			h->setTime();
			mStream.setEnd(reinterpret_cast<char*>(h + 1));
		}
	}

	const int numVertices = meshInOut.m_positions.m_numElements;
	POSITIONS_INPUT positionsPlug(meshInOut.m_positions);
	NORMALS_INPUT normalsPlug(meshInOut.m_normals);
	const hkUint8* __restrict normals = static_cast<const hkUint8*>(normalsPlug.m_buffer.m_bufferStart);
	const hkUint8 normalsStride = normalsPlug.m_buffer.m_stride;
	const hkUint8 normalsStride2 = normalsStride * 2;
	const hkUint8 normalsStride3 = normalsStride * 3;
	const hkUint8 normalsStride4 = normalsStride * 4;
	TANGENTS_OUTPUT tangentsPlug(meshInOut.m_tangents);
	hkUint8* __restrict tangents = static_cast<hkUint8*>(tangentsPlug.m_buffer.m_bufferStart);
	const hkUint8 tangentsStride = tangentsPlug.m_buffer.m_stride;
	const hkUint32 tangentsStride2 = tangentsStride * 2;
	const hkUint32 tangentsStride3 = tangentsStride * 3;
	const hkUint32 tangentsStride4 = tangentsStride * 4;
	BITANGENTS_OUTPUT biTangentsPlug(meshInOut.m_biTangents);
	hkUint8* __restrict biTangents = static_cast<hkUint8*>(biTangentsPlug.m_buffer.m_bufferStart);
	const hkUint8 biTangentsStride = biTangentsPlug.m_buffer.m_stride;
	const hkUint32 biTangentsStride2 = biTangentsStride * 2;
	const hkUint32 biTangentsStride3 = biTangentsStride * 3;
	const hkUint32 biTangentsStride4 = biTangentsStride * 4;

	const hkReal* cosAngles = m_tangentEdgeCosAngle.begin();
	const hkReal* sinAngles = m_tangentEdgeSinAngle.begin();
	const hkReal* biTangentFlips = m_biTangentFlip.begin();

	hkUint16 vertexIndex = 0;

	const int numBatches = numVertices >> 2;
	for (int b = 0; b < numBatches; ++b)
	{
		const hkUint8* nextNormals = normals + normalsStride4;
		hkMath::prefetch128(nextNormals + normalsStride4);
		hkVector4 normal0; normal0.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals));
		hkVector4 normal1; normal1.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals + normalsStride));
		hkVector4 normal2; normal2.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals + normalsStride2));
		hkVector4 normal3; normal3.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals + normalsStride3));

		const hkVector4& position0 = positionsPlug.getVertex(vertexIndex);
		const int index0 = vertexIndex++;
		const hkVector4& position1 = positionsPlug.getVertex(vertexIndex);
		const int index1 = vertexIndex++;
		const hkVector4& position2 = positionsPlug.getVertex(vertexIndex);
		const int index2 = vertexIndex++;
		const hkVector4& position3 = positionsPlug.getVertex(vertexIndex);
		const int index3 = vertexIndex++;
		const hkVector4& referencePosition0 = *hkAddByteOffsetConst(static_cast<const hkVector4*>(positionsPlug.m_buffer.m_bufferStart), hk_size_t(m_referenceVertices[index0]) * positionsPlug.m_buffer.m_stride);
		const hkVector4& referencePosition1 = *hkAddByteOffsetConst(static_cast<const hkVector4*>(positionsPlug.m_buffer.m_bufferStart), hk_size_t(m_referenceVertices[index1]) * positionsPlug.m_buffer.m_stride);
		const hkVector4& referencePosition2 = *hkAddByteOffsetConst(static_cast<const hkVector4*>(positionsPlug.m_buffer.m_bufferStart), hk_size_t(m_referenceVertices[index2]) * positionsPlug.m_buffer.m_stride);
		const hkVector4& referencePosition3 = *hkAddByteOffsetConst(static_cast<const hkVector4*>(positionsPlug.m_buffer.m_bufferStart), hk_size_t(m_referenceVertices[index3]) * positionsPlug.m_buffer.m_stride);
		hkVector4 edge0; edge0.setSub(referencePosition0, position0);
		hkVector4 edge1; edge1.setSub(referencePosition1, position1);
		hkVector4 edge2; edge2.setSub(referencePosition2, position2);
		hkVector4 edge3; edge3.setSub(referencePosition3, position3);

		const hkReal dot0 = normal0.dot3(edge0);
		hkVector4 proj0; proj0.setMul4(dot0, normal0);
		hkVector4 tangent0; tangent0.setSub(edge0, proj0);
		const hkReal dot1 = normal1.dot3(edge1);
		hkVector4 proj1; proj1.setMul4(dot1, normal1);
		hkVector4 tangent1; tangent1.setSub(edge1, proj1);
		const hkReal dot2 = normal2.dot3(edge2);
		hkVector4 proj2; proj2.setMul4(dot2, normal2);
		hkVector4 tangent2; tangent2.setSub(edge2, proj2);
		const hkReal dot3 = normal3.dot3(edge3);
		hkVector4 proj3; proj3.setMul4(dot3, normal3);
		hkVector4 tangent3; tangent3.setSub(edge3, proj3);

		tangent0.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
		tangent1.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
		tangent2.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
		tangent3.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

		hkVector4 cross0; cross0.setCross(normal0, tangent0);
		hkVector4 cross1; cross1.setCross(normal1, tangent1);
		hkVector4 cross2; cross2.setCross(normal2, tangent2);
		hkVector4 cross3; cross3.setCross(normal3, tangent3);

		const hkReal* nextCosAngles = cosAngles + 4;
		const hkReal* nextSinAngles = sinAngles + 4;
		hkMath::prefetch128(nextCosAngles + 4);
		hkMath::prefetch128(nextSinAngles + 4);

		const hkReal sinAngle0 = sinAngles[0];
		const hkReal cosAngle0 = cosAngles[0];
		cross0.mul4(sinAngle0); cross0.addMul4(cosAngle0, tangent0);
		const hkReal sinAngle1 = sinAngles[1];
		const hkReal cosAngle1 = cosAngles[1];
		cross1.mul4(sinAngle1); cross1.addMul4(cosAngle1, tangent1);
		const hkReal sinAngle2 = sinAngles[2];
		const hkReal cosAngle2 = cosAngles[2];
		cross2.mul4(sinAngle2); cross2.addMul4(cosAngle2, tangent2);
		const hkReal sinAngle3 = sinAngles[3];
		const hkReal cosAngle3 = cosAngles[3];
		cross3.mul4(sinAngle3); cross3.addMul4(cosAngle3, tangent3);

		hkUint8* nextTangents = tangents + tangentsStride4;
		hkMath::prefetch128(nextTangents + tangentsStride4);
		hkUint8* __restrict output1 = tangents + tangentsStride;
		hkUint8* __restrict output2 = tangents + tangentsStride2;
		hkUint8* __restrict output3 = tangents + tangentsStride3;
		TANGENTS_OUTPUT::store(tangents, cross0);
		TANGENTS_OUTPUT::store(output1, cross1);
		TANGENTS_OUTPUT::store(output2, cross2);
		TANGENTS_OUTPUT::store(output3, cross3);

		hkVector4 biTangent0; biTangent0.setCross(normal0, cross0);
		hkVector4 biTangent1; biTangent1.setCross(normal1, cross1);
		hkVector4 biTangent2; biTangent2.setCross(normal2, cross2);
		hkVector4 biTangent3; biTangent3.setCross(normal3, cross3);

		const hk_size_t biTangentsStride4Bytes = biTangentsStride4;
		hkUint8* nextBiTangents = biTangents + biTangentsStride4Bytes;
		hkMath::prefetch128(nextBiTangents + biTangentsStride4Bytes);
		const hkReal* nextBiTangentFlips = biTangentFlips + 4;
		hkMath::prefetch128(nextBiTangentFlips + 4);

		biTangent0.mul4(biTangentFlips[0]);
		biTangent1.mul4(biTangentFlips[1]);
		biTangent2.mul4(biTangentFlips[2]);
		biTangent3.mul4(biTangentFlips[3]);

		hkUint8* __restrict biOutput1 = biTangents + biTangentsStride;
		hkUint8* __restrict biOutput2 = biTangents + biTangentsStride2;
		hkUint8* __restrict biOutput3 = biTangents + biTangentsStride3;
		BITANGENTS_OUTPUT::store(biTangents, biTangent0);
		BITANGENTS_OUTPUT::store(biOutput1, biTangent1);
		BITANGENTS_OUTPUT::store(biOutput2, biTangent2);
		BITANGENTS_OUTPUT::store(biOutput3, biTangent3);

		normals = nextNormals;
		cosAngles = nextCosAngles;
		sinAngles = nextSinAngles;
		biTangentFlips = nextBiTangentFlips;
		tangents = nextTangents;
		biTangents = nextBiTangents;
	}

	const hkUint8 numLeft = hkUint8(numVertices) % 4;
	for (hkUint8 i = 0; i < numLeft; ++i)
	{
		const hkVector4& position = positionsPlug.getVertex(vertexIndex);
		const hkVector4& referencePosition = positionsPlug.getVertex(m_referenceVertices[vertexIndex]);
		vertexIndex++;
		hkVector4 edge; edge.setSub(referencePosition, position);
		hkVector4 normal; normal.m_quad = _mm_loadu_ps(reinterpret_cast<const hkReal*>(normals));
		const hkReal dot = normal.dot3(edge);
		hkVector4 proj; proj.setMul4(dot, normal);
		hkVector4 tangent; tangent.setSub(edge, proj);
		tangent.normalizeIfNotZero<3>();

		hkVector4 cross; cross.setCross(normal, tangent);
		const hkReal sinAngle = *sinAngles;
		const hkReal cosAngle = *cosAngles;
		cross.mul4(sinAngle); cross.addMul4(cosAngle, tangent);
		TANGENTS_OUTPUT::store(tangents, cross);

		hkVector4 biTangent; biTangent.setCross(normal, cross);
		biTangent.mul4(*biTangentFlips);
		BITANGENTS_OUTPUT::store(biTangents, biTangent);

		normals += normalsStride;
		tangents += tangentsStride;
		cosAngles++;
		sinAngles++;
		biTangents += biTangentsStride;
		biTangentFlips++;
	}

	{
		hkMonitorStream& mStream = hkMonitorStream::getInstance();
		if (mStream.memoryAvailable())
		{
			hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
			h->m_commandAndMonitor = str_Et;
			h->setTime();
			mStream.setEnd(reinterpret_cast<char*>(h + 1));
		}
	}
}

template void hclUpdateAllVertexFramesOperator::_execute_TB<SimdVertexFrameUpdateInput, SimdVertexFrameUpdateInput, FloatVertexFrameUpdateOutput, FloatVertexFrameUpdateOutput>(hclBuffer& meshInOut) const;
}   // namespace ns_hclUpdateAllVertexFramesOperator_execute_TB_SimdVertexFrameUpdateInput_FloatVertexFrameUpdateOutput

// @f4 0x141e2d8f0  Havok/cloth/cloth/operator/updatevertexframes/hclUpdateAllVertexFramesOperatorCpu.cpp:580
namespace ns_hclUpdateAllVertexFramesOperator_execute_TB_SimdVertexFrameUpdateInput_SimdVertexFrameUpdateOutput {
// src: PC_PDB_2019 0x141e2d8f0

extern "C" unsigned long hkMonitorStream_m_instance;
extern const char str_TtUpdate_All_Vertex_Frames_TB[];   // "TtUpdate All Vertex Frames (TB)"
extern const char str_Et[];   // "Et"

class hkMonitorStream
{
public:
	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		unsigned int m_time0;
		unsigned int m_time1;

		__forceinline void setTime()
		{
			m_time0 = static_cast<unsigned int>(__rdtsc());
		}
	};

	static __forceinline hkMonitorStream& __cdecl getInstance()
	{
		return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
	}

	__forceinline hkBool memoryAvailable() const
	{
		return m_end.val() < m_capacityMinus16.val();
	}

	__forceinline char* getEnd() const { return m_end.val(); }
	__forceinline void setEnd(char* p) { m_end = p; }

public:
	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;
};


struct hclTriangleBuffer
{
	void* m_bufferStart;
	hkUint32 m_numElements;
	hkUint8 m_stride;
	hkBool m_use16BitsIndices;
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


class SimdVertexFrameUpdateInput
{
public:
	__forceinline SimdVertexFrameUpdateInput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	__forceinline const hkVector4& getVertex(int index) const
	{
		const hkVector4* vertices = static_cast<const hkVector4*>(m_buffer.m_bufferStart);
		return *hkAddByteOffsetConst(vertices, index * m_buffer.m_stride);
	}

	hclVectorBuffer m_buffer;
};

class FloatVertexFrameUpdateInput
{
public:
	__forceinline FloatVertexFrameUpdateInput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	__forceinline const hkVector4 getVertex(int index) const
	{
		hkVector4 v;
		v.load<4, HK_IO_NATIVE_ALIGNED>(hkAddByteOffsetConst(static_cast<const hkReal*>(m_buffer.m_bufferStart), index * m_buffer.m_stride));
		return v;
	}

	hclVectorBuffer m_buffer;
};

class FloatVertexFrameUpdateOutput
{
public:
	__forceinline FloatVertexFrameUpdateOutput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	static __forceinline void store(hkUint8* p, const hkVector4& v)
	{
		v.store<3>(reinterpret_cast<hkReal*>(p));
	}

	hclVectorBuffer m_buffer;
};

class SimdVertexFrameUpdateOutput
{
public:
	__forceinline SimdVertexFrameUpdateOutput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	static __forceinline void store(hkUint8* p, const hkVector4& v)
	{
		*reinterpret_cast<hkVector4*>(p) = v;
	}

	hclVectorBuffer m_buffer;
};

class hclUpdateAllVertexFramesOperator : public hclOperator
{
public:
	hkArray<hkUint16> m_vertToNormalID;
	hkArray<hkUint8> m_triangleFlips;
	hkArray<hkUint16> m_referenceVertices;
	hkArray<hkReal> m_tangentEdgeCosAngle;
	hkArray<hkReal> m_tangentEdgeSinAngle;
	hkArray<hkReal> m_biTangentFlip;
	hkUint32 m_bufferIdx;
	hkUint32 m_numUniqueNormalIDs;
	hkBool m_updateNormals;
	hkBool m_updateTangents;
	hkBool m_updateBiTangents;

protected:
	template <typename POSITIONS_INPUT, typename NORMALS_INPUT, typename TANGENTS_OUTPUT, typename BITANGENTS_OUTPUT>
	void _execute_TB(hclBuffer& meshInOut) const;
};

template <typename POSITIONS_INPUT, typename NORMALS_INPUT, typename TANGENTS_OUTPUT, typename BITANGENTS_OUTPUT>
void hclUpdateAllVertexFramesOperator::_execute_TB(hclBuffer& meshInOut) const
{
	{
		hkMonitorStream& mStream = hkMonitorStream::getInstance();
		if (mStream.memoryAvailable())
		{
			hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
			h->m_commandAndMonitor = str_TtUpdate_All_Vertex_Frames_TB;
			h->setTime();
			mStream.setEnd(reinterpret_cast<char*>(h + 1));
		}
	}

	const int numVertices = meshInOut.m_positions.m_numElements;
	POSITIONS_INPUT positionsPlug(meshInOut.m_positions);
	NORMALS_INPUT normalsPlug(meshInOut.m_normals);
	const hkUint8* __restrict normals = static_cast<const hkUint8*>(normalsPlug.m_buffer.m_bufferStart);
	const hkUint8 normalsStride = normalsPlug.m_buffer.m_stride;
	const hkUint8 normalsStride2 = normalsStride * 2;
	const hkUint8 normalsStride3 = normalsStride * 3;
	const hkUint8 normalsStride4 = normalsStride * 4;
	TANGENTS_OUTPUT tangentsPlug(meshInOut.m_tangents);
	hkUint8* __restrict tangents = static_cast<hkUint8*>(tangentsPlug.m_buffer.m_bufferStart);
	const hkUint8 tangentsStride = tangentsPlug.m_buffer.m_stride;
	const hkUint32 tangentsStride2 = tangentsStride * 2;
	const hkUint32 tangentsStride3 = tangentsStride * 3;
	const hkUint32 tangentsStride4 = tangentsStride * 4;
	BITANGENTS_OUTPUT biTangentsPlug(meshInOut.m_biTangents);
	hkUint8* __restrict biTangents = static_cast<hkUint8*>(biTangentsPlug.m_buffer.m_bufferStart);
	const hkUint8 biTangentsStride = biTangentsPlug.m_buffer.m_stride;
	const hkUint32 biTangentsStride2 = biTangentsStride * 2;
	const hkUint32 biTangentsStride3 = biTangentsStride * 3;
	const hkUint32 biTangentsStride4 = biTangentsStride * 4;

	const hkReal* cosAngles = m_tangentEdgeCosAngle.begin();
	const hkReal* sinAngles = m_tangentEdgeSinAngle.begin();
	const hkReal* biTangentFlips = m_biTangentFlip.begin();

	hkUint16 vertexIndex = 0;

	const int numBatches = numVertices >> 2;
	for (int b = 0; b < numBatches; ++b)
	{
		const hkUint8* nextNormals = normals + normalsStride4;
		hkMath::prefetch128(nextNormals + normalsStride4);
		hkVector4 normal0; normal0.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals));
		hkVector4 normal1; normal1.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals + normalsStride));
		hkVector4 normal2; normal2.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals + normalsStride2));
		hkVector4 normal3; normal3.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals + normalsStride3));

		const hkVector4& position0 = positionsPlug.getVertex(vertexIndex);
		const int index0 = vertexIndex++;
		const hkVector4& position1 = positionsPlug.getVertex(vertexIndex);
		const int index1 = vertexIndex++;
		const hkVector4& position2 = positionsPlug.getVertex(vertexIndex);
		const int index2 = vertexIndex++;
		const hkVector4& position3 = positionsPlug.getVertex(vertexIndex);
		const int index3 = vertexIndex++;
		const hkVector4& referencePosition0 = *hkAddByteOffsetConst(static_cast<const hkVector4*>(positionsPlug.m_buffer.m_bufferStart), hk_size_t(m_referenceVertices[index0]) * positionsPlug.m_buffer.m_stride);
		const hkVector4& referencePosition1 = *hkAddByteOffsetConst(static_cast<const hkVector4*>(positionsPlug.m_buffer.m_bufferStart), hk_size_t(m_referenceVertices[index1]) * positionsPlug.m_buffer.m_stride);
		const hkVector4& referencePosition2 = *hkAddByteOffsetConst(static_cast<const hkVector4*>(positionsPlug.m_buffer.m_bufferStart), hk_size_t(m_referenceVertices[index2]) * positionsPlug.m_buffer.m_stride);
		const hkVector4& referencePosition3 = *hkAddByteOffsetConst(static_cast<const hkVector4*>(positionsPlug.m_buffer.m_bufferStart), hk_size_t(m_referenceVertices[index3]) * positionsPlug.m_buffer.m_stride);
		hkVector4 edge0; edge0.setSub(referencePosition0, position0);
		hkVector4 edge1; edge1.setSub(referencePosition1, position1);
		hkVector4 edge2; edge2.setSub(referencePosition2, position2);
		hkVector4 edge3; edge3.setSub(referencePosition3, position3);

		const hkReal dot0 = normal0.dot3(edge0);
		hkVector4 proj0; proj0.setMul4(dot0, normal0);
		hkVector4 tangent0; tangent0.setSub(edge0, proj0);
		const hkReal dot1 = normal1.dot3(edge1);
		hkVector4 proj1; proj1.setMul4(dot1, normal1);
		hkVector4 tangent1; tangent1.setSub(edge1, proj1);
		const hkReal dot2 = normal2.dot3(edge2);
		hkVector4 proj2; proj2.setMul4(dot2, normal2);
		hkVector4 tangent2; tangent2.setSub(edge2, proj2);
		const hkReal dot3 = normal3.dot3(edge3);
		hkVector4 proj3; proj3.setMul4(dot3, normal3);
		hkVector4 tangent3; tangent3.setSub(edge3, proj3);

		tangent0.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
		tangent1.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
		tangent2.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
		tangent3.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

		hkVector4 cross0; cross0.setCross(normal0, tangent0);
		hkVector4 cross1; cross1.setCross(normal1, tangent1);
		hkVector4 cross2; cross2.setCross(normal2, tangent2);
		hkVector4 cross3; cross3.setCross(normal3, tangent3);

		const hkReal* nextCosAngles = cosAngles + 4;
		const hkReal* nextSinAngles = sinAngles + 4;
		hkMath::prefetch128(nextCosAngles + 4);
		hkMath::prefetch128(nextSinAngles + 4);

		const hkReal sinAngle0 = sinAngles[0];
		const hkReal cosAngle0 = cosAngles[0];
		cross0.mul4(sinAngle0); cross0.addMul4(cosAngle0, tangent0);
		const hkReal sinAngle1 = sinAngles[1];
		const hkReal cosAngle1 = cosAngles[1];
		cross1.mul4(sinAngle1); cross1.addMul4(cosAngle1, tangent1);
		const hkReal sinAngle2 = sinAngles[2];
		const hkReal cosAngle2 = cosAngles[2];
		cross2.mul4(sinAngle2); cross2.addMul4(cosAngle2, tangent2);
		const hkReal sinAngle3 = sinAngles[3];
		const hkReal cosAngle3 = cosAngles[3];
		cross3.mul4(sinAngle3); cross3.addMul4(cosAngle3, tangent3);

		hkUint8* nextTangents = tangents + tangentsStride4;
		hkMath::prefetch128(nextTangents + tangentsStride4);
		hkUint8* __restrict output1 = tangents + tangentsStride;
		hkUint8* __restrict output2 = tangents + tangentsStride2;
		hkUint8* __restrict output3 = tangents + tangentsStride3;
		TANGENTS_OUTPUT::store(tangents, cross0);
		TANGENTS_OUTPUT::store(output1, cross1);
		TANGENTS_OUTPUT::store(output2, cross2);
		TANGENTS_OUTPUT::store(output3, cross3);

		hkVector4 biTangent0; biTangent0.setCross(normal0, cross0);
		hkVector4 biTangent1; biTangent1.setCross(normal1, cross1);
		hkVector4 biTangent2; biTangent2.setCross(normal2, cross2);
		hkVector4 biTangent3; biTangent3.setCross(normal3, cross3);

		hkUint8* nextBiTangents = biTangents + biTangentsStride4;
		hkMath::prefetch128(nextBiTangents + biTangentsStride4);
		const hkReal* nextBiTangentFlips = biTangentFlips + 4;
		hkMath::prefetch128(nextBiTangentFlips + 4);

		biTangent0.mul4(biTangentFlips[0]);
		biTangent1.mul4(biTangentFlips[1]);
		biTangent2.mul4(biTangentFlips[2]);
		biTangent3.mul4(biTangentFlips[3]);

		hkUint8* __restrict biOutput1 = biTangents + biTangentsStride;
		hkUint8* __restrict biOutput2 = biTangents + biTangentsStride2;
		hkUint8* __restrict biOutput3 = biTangents + biTangentsStride3;
		BITANGENTS_OUTPUT::store(biTangents, biTangent0);
		BITANGENTS_OUTPUT::store(biOutput1, biTangent1);
		BITANGENTS_OUTPUT::store(biOutput2, biTangent2);
		BITANGENTS_OUTPUT::store(biOutput3, biTangent3);

		normals = nextNormals;
		cosAngles = nextCosAngles;
		sinAngles = nextSinAngles;
		biTangentFlips = nextBiTangentFlips;
		tangents = nextTangents;
		biTangents = nextBiTangents;
	}

	const hkUint8 numLeft = hkUint8(numVertices) % 4;
	for (hkUint8 i = 0; i < numLeft; ++i)
	{
		const hkVector4& position = positionsPlug.getVertex(vertexIndex);
		const hkVector4& referencePosition = positionsPlug.getVertex(m_referenceVertices[vertexIndex]);
		vertexIndex++;
		hkVector4 edge; edge.setSub(referencePosition, position);
		hkVector4 normal; normal.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals));
		const hkReal dot = normal.dot3(edge);
		hkVector4 proj; proj.setMul4(dot, normal);
		hkVector4 tangent; tangent.setSub(edge, proj);
		tangent.normalizeIfNotZero<3>();

		hkVector4 cross; cross.setCross(normal, tangent);
		const hkReal sinAngle = *sinAngles;
		const hkReal cosAngle = *cosAngles;
		cross.mul4(sinAngle); cross.addMul4(cosAngle, tangent);
		TANGENTS_OUTPUT::store(tangents, cross);

		hkVector4 biTangent; biTangent.setCross(normal, cross);
		biTangent.mul4(*biTangentFlips);
		BITANGENTS_OUTPUT::store(biTangents, biTangent);

		normals += normalsStride;
		tangents += tangentsStride;
		cosAngles++;
		sinAngles++;
		biTangents += biTangentsStride;
		biTangentFlips++;
	}

	{
		hkMonitorStream& mStream = hkMonitorStream::getInstance();
		if (mStream.memoryAvailable())
		{
			hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
			h->m_commandAndMonitor = str_Et;
			h->setTime();
			mStream.setEnd(reinterpret_cast<char*>(h + 1));
		}
	}
}

template void hclUpdateAllVertexFramesOperator::_execute_TB<SimdVertexFrameUpdateInput, SimdVertexFrameUpdateInput, SimdVertexFrameUpdateOutput, SimdVertexFrameUpdateOutput>(hclBuffer& meshInOut) const;
}   // namespace ns_hclUpdateAllVertexFramesOperator_execute_TB_SimdVertexFrameUpdateInput_SimdVertexFrameUpdateOutput

// @f4 0x141e2e2a0  Havok/cloth/cloth/operator/updatevertexframes/hclUpdateAllVertexFramesOperatorCpu.cpp:580
namespace ns_hclUpdateAllVertexFramesOperator_execute_TB_SimdVertexFrameUpdateInput {
// src: PC_PDB_2019 0x141e2e2a0

extern "C" unsigned long hkMonitorStream_m_instance;
extern const char str_TtUpdate_All_Vertex_Frames_TB[];   // "TtUpdate All Vertex Frames (TB)"
extern const char str_Et[];   // "Et"

class hkMonitorStream
{
public:
	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		unsigned int m_time0;
		unsigned int m_time1;

		__forceinline void setTime()
		{
			m_time0 = static_cast<unsigned int>(__rdtsc());
		}
	};

	static __forceinline hkMonitorStream& __cdecl getInstance()
	{
		return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
	}

	__forceinline hkBool memoryAvailable() const
	{
		return m_end.val() < m_capacityMinus16.val();
	}

	__forceinline char* getEnd() const { return m_end.val(); }
	__forceinline void setEnd(char* p) { m_end = p; }

public:
	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;
};


struct hclTriangleBuffer
{
	void* m_bufferStart;
	hkUint32 m_numElements;
	hkUint8 m_stride;
	hkBool m_use16BitsIndices;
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


class SimdVertexFrameUpdateInput
{
public:
	__forceinline SimdVertexFrameUpdateInput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	__forceinline const hkVector4& getVertex(int index) const
	{
		const hkVector4* vertices = static_cast<const hkVector4*>(m_buffer.m_bufferStart);
		return *hkAddByteOffsetConst(vertices, index * m_buffer.m_stride);
	}

	hclVectorBuffer m_buffer;
};

class FloatVertexFrameUpdateInput
{
public:
	__forceinline FloatVertexFrameUpdateInput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	__forceinline const hkVector4 getVertex(int index) const
	{
		hkVector4 v;
		v.load<4, HK_IO_NATIVE_ALIGNED>(hkAddByteOffsetConst(static_cast<const hkReal*>(m_buffer.m_bufferStart), index * m_buffer.m_stride));
		return v;
	}

	hclVectorBuffer m_buffer;
};

class FloatVertexFrameUpdateOutput
{
public:
	__forceinline FloatVertexFrameUpdateOutput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	static __forceinline void store(hkUint8* p, const hkVector4& v)
	{
		v.store<3>(reinterpret_cast<hkReal*>(p));
	}

	hclVectorBuffer m_buffer;
};

class SimdVertexFrameUpdateOutput
{
public:
	__forceinline SimdVertexFrameUpdateOutput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	static __forceinline void store(hkUint8* p, const hkVector4& v)
	{
		*reinterpret_cast<hkVector4*>(p) = v;
	}

	hclVectorBuffer m_buffer;
};

class hclUpdateAllVertexFramesOperator : public hclOperator
{
public:
	hkArray<hkUint16> m_vertToNormalID;
	hkArray<hkUint8> m_triangleFlips;
	hkArray<hkUint16> m_referenceVertices;
	hkArray<hkReal> m_tangentEdgeCosAngle;
	hkArray<hkReal> m_tangentEdgeSinAngle;
	hkArray<hkReal> m_biTangentFlip;
	hkUint32 m_bufferIdx;
	hkUint32 m_numUniqueNormalIDs;
	hkBool m_updateNormals;
	hkBool m_updateTangents;
	hkBool m_updateBiTangents;

protected:
	template <typename POSITIONS_INPUT, typename NORMALS_INPUT, typename TANGENTS_OUTPUT, typename BITANGENTS_OUTPUT>
	void _execute_TB(hclBuffer& meshInOut) const;
};

template <typename POSITIONS_INPUT, typename NORMALS_INPUT, typename TANGENTS_OUTPUT, typename BITANGENTS_OUTPUT>
void hclUpdateAllVertexFramesOperator::_execute_TB(hclBuffer& meshInOut) const
{
	{
		hkMonitorStream& mStream = hkMonitorStream::getInstance();
		if (mStream.memoryAvailable())
		{
			hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
			h->m_commandAndMonitor = str_TtUpdate_All_Vertex_Frames_TB;
			h->setTime();
			mStream.setEnd(reinterpret_cast<char*>(h + 1));
		}
	}

	const int numVertices = meshInOut.m_positions.m_numElements;
	POSITIONS_INPUT positionsPlug(meshInOut.m_positions);
	NORMALS_INPUT normalsPlug(meshInOut.m_normals);
	const hkUint8* __restrict normals = static_cast<const hkUint8*>(normalsPlug.m_buffer.m_bufferStart);
	const hkUint8 normalsStride = normalsPlug.m_buffer.m_stride;
	const hkUint8 normalsStride2 = normalsStride * 2;
	const hkUint8 normalsStride3 = normalsStride * 3;
	const hkUint8 normalsStride4 = normalsStride * 4;
	TANGENTS_OUTPUT tangentsPlug(meshInOut.m_tangents);
	hkUint8* __restrict tangents = static_cast<hkUint8*>(tangentsPlug.m_buffer.m_bufferStart);
	const hkUint8 tangentsStride = tangentsPlug.m_buffer.m_stride;
	const hkUint32 tangentsStride2 = tangentsStride * 2;
	const hkUint32 tangentsStride3 = tangentsStride * 3;
	const hkUint32 tangentsStride4 = tangentsStride * 4;
	BITANGENTS_OUTPUT biTangentsPlug(meshInOut.m_biTangents);
	hkUint8* __restrict biTangents = static_cast<hkUint8*>(biTangentsPlug.m_buffer.m_bufferStart);
	const hkUint8 biTangentsStride = biTangentsPlug.m_buffer.m_stride;
	const hkUint32 biTangentsStride2 = biTangentsStride * 2;
	const hkUint32 biTangentsStride3 = biTangentsStride * 3;
	const hkUint32 biTangentsStride4 = biTangentsStride * 4;

	const hkReal* cosAngles = m_tangentEdgeCosAngle.begin();
	const hkReal* sinAngles = m_tangentEdgeSinAngle.begin();
	const hkReal* biTangentFlips = m_biTangentFlip.begin();

	hkUint16 vertexIndex = 0;

	const int numBatches = numVertices >> 2;
	for (int b = 0; b < numBatches; ++b)
	{
		const hkUint8* nextNormals = normals + normalsStride4;
		hkMath::prefetch128(nextNormals + normalsStride4);
		hkVector4 normal0; normal0.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals));
		hkVector4 normal1; normal1.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals + normalsStride));
		hkVector4 normal2; normal2.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals + normalsStride2));
		hkVector4 normal3; normal3.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals + normalsStride3));

		const hkVector4& position0 = positionsPlug.getVertex(vertexIndex);
		const int index0 = vertexIndex++;
		const hkVector4& position1 = positionsPlug.getVertex(vertexIndex);
		const int index1 = vertexIndex++;
		const hkVector4& position2 = positionsPlug.getVertex(vertexIndex);
		const int index2 = vertexIndex++;
		const hkVector4& position3 = positionsPlug.getVertex(vertexIndex);
		const int index3 = vertexIndex++;
		const hkVector4& referencePosition0 = *hkAddByteOffsetConst(static_cast<const hkVector4*>(positionsPlug.m_buffer.m_bufferStart), hk_size_t(m_referenceVertices[index0]) * positionsPlug.m_buffer.m_stride);
		const hkVector4& referencePosition1 = *hkAddByteOffsetConst(static_cast<const hkVector4*>(positionsPlug.m_buffer.m_bufferStart), hk_size_t(m_referenceVertices[index1]) * positionsPlug.m_buffer.m_stride);
		const hkVector4& referencePosition2 = *hkAddByteOffsetConst(static_cast<const hkVector4*>(positionsPlug.m_buffer.m_bufferStart), hk_size_t(m_referenceVertices[index2]) * positionsPlug.m_buffer.m_stride);
		const hkVector4& referencePosition3 = *hkAddByteOffsetConst(static_cast<const hkVector4*>(positionsPlug.m_buffer.m_bufferStart), hk_size_t(m_referenceVertices[index3]) * positionsPlug.m_buffer.m_stride);
		hkVector4 edge0; edge0.setSub(referencePosition0, position0);
		hkVector4 edge1; edge1.setSub(referencePosition1, position1);
		hkVector4 edge2; edge2.setSub(referencePosition2, position2);
		hkVector4 edge3; edge3.setSub(referencePosition3, position3);

		const hkReal dot0 = normal0.dot3(edge0);
		hkVector4 proj0; proj0.setMul4(dot0, normal0);
		hkVector4 tangent0; tangent0.setSub(edge0, proj0);
		const hkReal dot1 = normal1.dot3(edge1);
		hkVector4 proj1; proj1.setMul4(dot1, normal1);
		hkVector4 tangent1; tangent1.setSub(edge1, proj1);
		const hkReal dot2 = normal2.dot3(edge2);
		hkVector4 proj2; proj2.setMul4(dot2, normal2);
		hkVector4 tangent2; tangent2.setSub(edge2, proj2);
		const hkReal dot3 = normal3.dot3(edge3);
		hkVector4 proj3; proj3.setMul4(dot3, normal3);
		hkVector4 tangent3; tangent3.setSub(edge3, proj3);

		tangent0.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
		tangent1.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
		tangent2.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
		tangent3.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

		hkVector4 cross0; cross0.setCross(normal0, tangent0);
		hkVector4 cross1; cross1.setCross(normal1, tangent1);
		hkVector4 cross2; cross2.setCross(normal2, tangent2);
		hkVector4 cross3; cross3.setCross(normal3, tangent3);

		const hkReal* nextCosAngles = cosAngles + 4;
		const hkReal* nextSinAngles = sinAngles + 4;
		hkMath::prefetch128(nextCosAngles + 4);
		hkMath::prefetch128(nextSinAngles + 4);

		const hkReal sinAngle0 = sinAngles[0];
		const hkReal cosAngle0 = cosAngles[0];
		cross0.mul4(sinAngle0); cross0.addMul4(cosAngle0, tangent0);
		const hkReal sinAngle1 = sinAngles[1];
		const hkReal cosAngle1 = cosAngles[1];
		cross1.mul4(sinAngle1); cross1.addMul4(cosAngle1, tangent1);
		const hkReal sinAngle2 = sinAngles[2];
		const hkReal cosAngle2 = cosAngles[2];
		cross2.mul4(sinAngle2); cross2.addMul4(cosAngle2, tangent2);
		const hkReal sinAngle3 = sinAngles[3];
		const hkReal cosAngle3 = cosAngles[3];
		cross3.mul4(sinAngle3); cross3.addMul4(cosAngle3, tangent3);

		hkUint8* nextTangents = tangents + tangentsStride4;
		hkMath::prefetch128(nextTangents + tangentsStride4);
		hkUint8* __restrict output1 = tangents + tangentsStride;
		hkUint8* __restrict output2 = tangents + tangentsStride2;
		hkUint8* __restrict output3 = tangents + tangentsStride3;
		TANGENTS_OUTPUT::store(tangents, cross0);
		TANGENTS_OUTPUT::store(output1, cross1);
		TANGENTS_OUTPUT::store(output2, cross2);
		TANGENTS_OUTPUT::store(output3, cross3);

		hkVector4 biTangent0; biTangent0.setCross(normal0, cross0);
		hkVector4 biTangent1; biTangent1.setCross(normal1, cross1);
		hkVector4 biTangent2; biTangent2.setCross(normal2, cross2);
		hkVector4 biTangent3; biTangent3.setCross(normal3, cross3);

		const hk_size_t biTangentsStride4Bytes = biTangentsStride4;
		hkUint8* nextBiTangents = biTangents + biTangentsStride4Bytes;
		hkMath::prefetch128(nextBiTangents + biTangentsStride4Bytes);
		const hkReal* nextBiTangentFlips = biTangentFlips + 4;
		hkMath::prefetch128(nextBiTangentFlips + 4);

		biTangent0.mul4(biTangentFlips[0]);
		biTangent1.mul4(biTangentFlips[1]);
		biTangent2.mul4(biTangentFlips[2]);
		biTangent3.mul4(biTangentFlips[3]);

		hkUint8* __restrict biOutput1 = biTangents + biTangentsStride;
		hkUint8* __restrict biOutput2 = biTangents + biTangentsStride2;
		hkUint8* __restrict biOutput3 = biTangents + biTangentsStride3;
		BITANGENTS_OUTPUT::store(biTangents, biTangent0);
		BITANGENTS_OUTPUT::store(biOutput1, biTangent1);
		BITANGENTS_OUTPUT::store(biOutput2, biTangent2);
		BITANGENTS_OUTPUT::store(biOutput3, biTangent3);

		normals = nextNormals;
		cosAngles = nextCosAngles;
		sinAngles = nextSinAngles;
		biTangentFlips = nextBiTangentFlips;
		tangents = nextTangents;
		biTangents = nextBiTangents;
	}

	const hkUint8 numLeft = hkUint8(numVertices) % 4;
	for (hkUint8 i = 0; i < numLeft; ++i)
	{
		const hkVector4& position = positionsPlug.getVertex(vertexIndex);
		const hkVector4& referencePosition = positionsPlug.getVertex(m_referenceVertices[vertexIndex]);
		vertexIndex++;
		hkVector4 edge; edge.setSub(referencePosition, position);
		hkVector4 normal; normal.m_quad = _mm_loadu_ps(reinterpret_cast<const hkReal*>(normals));
		const hkReal dot = normal.dot3(edge);
		hkVector4 proj; proj.setMul4(dot, normal);
		hkVector4 tangent; tangent.setSub(edge, proj);
		tangent.normalizeIfNotZero<3>();

		hkVector4 cross; cross.setCross(normal, tangent);
		const hkReal sinAngle = *sinAngles;
		const hkReal cosAngle = *cosAngles;
		cross.mul4(sinAngle); cross.addMul4(cosAngle, tangent);
		TANGENTS_OUTPUT::store(tangents, cross);

		hkVector4 biTangent; biTangent.setCross(normal, cross);
		biTangent.mul4(*biTangentFlips);
		BITANGENTS_OUTPUT::store(biTangents, biTangent);

		normals += normalsStride;
		tangents += tangentsStride;
		cosAngles++;
		sinAngles++;
		biTangents += biTangentsStride;
		biTangentFlips++;
	}

	{
		hkMonitorStream& mStream = hkMonitorStream::getInstance();
		if (mStream.memoryAvailable())
		{
			hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
			h->m_commandAndMonitor = str_Et;
			h->setTime();
			mStream.setEnd(reinterpret_cast<char*>(h + 1));
		}
	}
}

template void hclUpdateAllVertexFramesOperator::_execute_TB<SimdVertexFrameUpdateInput, FloatVertexFrameUpdateInput, FloatVertexFrameUpdateOutput, FloatVertexFrameUpdateOutput>(hclBuffer& meshInOut) const;
}   // namespace ns_hclUpdateAllVertexFramesOperator_execute_TB_SimdVertexFrameUpdateInput

// @f4 0x141e2ecb0  Havok/cloth/cloth/operator/updatevertexframes/hclUpdateAllVertexFramesOperatorCpu.cpp:580
namespace ns_hclUpdateAllVertexFramesOperator_execute_TB_FloatVertexFrameUpdateInput_SimdVertexFrameUpdateOutput {
// src: PC_PDB_2019 0x141e2ecb0

extern "C" unsigned long hkMonitorStream_m_instance;
extern const char str_TtUpdate_All_Vertex_Frames_TB[];   // "TtUpdate All Vertex Frames (TB)"
extern const char str_Et[];   // "Et"

class hkMonitorStream
{
public:
	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		unsigned int m_time0;
		unsigned int m_time1;

		__forceinline void setTime()
		{
			m_time0 = static_cast<unsigned int>(__rdtsc());
		}
	};

	static __forceinline hkMonitorStream& __cdecl getInstance()
	{
		return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
	}

	__forceinline hkBool memoryAvailable() const
	{
		return m_end.val() < m_capacityMinus16.val();
	}

	__forceinline char* getEnd() const { return m_end.val(); }
	__forceinline void setEnd(char* p) { m_end = p; }

public:
	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;
};


struct hclTriangleBuffer
{
	void* m_bufferStart;
	hkUint32 m_numElements;
	hkUint8 m_stride;
	hkBool m_use16BitsIndices;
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


class SimdVertexFrameUpdateInput
{
public:
	__forceinline SimdVertexFrameUpdateInput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	__forceinline const hkVector4& getVertex(int index) const
	{
		const hkVector4* vertices = static_cast<const hkVector4*>(m_buffer.m_bufferStart);
		return *hkAddByteOffsetConst(vertices, index * m_buffer.m_stride);
	}

	hclVectorBuffer m_buffer;
};

class FloatVertexFrameUpdateInput
{
public:
	__forceinline FloatVertexFrameUpdateInput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	__forceinline const hkVector4 getVertex(int index) const
	{
		hkVector4 v;
		v.load<4, HK_IO_NATIVE_ALIGNED>(hkAddByteOffsetConst(static_cast<const hkReal*>(m_buffer.m_bufferStart), index * m_buffer.m_stride));
		return v;
	}

	hclVectorBuffer m_buffer;
};

class FloatVertexFrameUpdateOutput
{
public:
	__forceinline FloatVertexFrameUpdateOutput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	static __forceinline void store(hkUint8* p, const hkVector4& v)
	{
		v.store<3>(reinterpret_cast<hkReal*>(p));
	}

	hclVectorBuffer m_buffer;
};

class SimdVertexFrameUpdateOutput
{
public:
	__forceinline SimdVertexFrameUpdateOutput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	static __forceinline void store(hkUint8* p, const hkVector4& v)
	{
		*reinterpret_cast<hkVector4*>(p) = v;
	}

	hclVectorBuffer m_buffer;
};

class hclUpdateAllVertexFramesOperator : public hclOperator
{
public:
	hkArray<hkUint16> m_vertToNormalID;
	hkArray<hkUint8> m_triangleFlips;
	hkArray<hkUint16> m_referenceVertices;
	hkArray<hkReal> m_tangentEdgeCosAngle;
	hkArray<hkReal> m_tangentEdgeSinAngle;
	hkArray<hkReal> m_biTangentFlip;
	hkUint32 m_bufferIdx;
	hkUint32 m_numUniqueNormalIDs;
	hkBool m_updateNormals;
	hkBool m_updateTangents;
	hkBool m_updateBiTangents;

protected:
	template <typename POSITIONS_INPUT, typename NORMALS_INPUT, typename TANGENTS_OUTPUT, typename BITANGENTS_OUTPUT>
	void _execute_TB(hclBuffer& meshInOut) const;
};

template <typename POSITIONS_INPUT, typename NORMALS_INPUT, typename TANGENTS_OUTPUT, typename BITANGENTS_OUTPUT>
void hclUpdateAllVertexFramesOperator::_execute_TB(hclBuffer& meshInOut) const
{
	{
		hkMonitorStream& mStream = hkMonitorStream::getInstance();
		if (mStream.memoryAvailable())
		{
			hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
			h->m_commandAndMonitor = str_TtUpdate_All_Vertex_Frames_TB;
			h->setTime();
			mStream.setEnd(reinterpret_cast<char*>(h + 1));
		}
	}

	const int numVertices = meshInOut.m_positions.m_numElements;
	POSITIONS_INPUT positionsPlug(meshInOut.m_positions);
	NORMALS_INPUT normalsPlug(meshInOut.m_normals);
	const hkUint8* __restrict normals = static_cast<const hkUint8*>(normalsPlug.m_buffer.m_bufferStart);
	const hkUint8 normalsStride = normalsPlug.m_buffer.m_stride;
	const hkUint8 normalsStride2 = normalsStride * 2;
	const hkUint8 normalsStride3 = normalsStride * 3;
	const hkUint8 normalsStride4 = normalsStride * 4;
	TANGENTS_OUTPUT tangentsPlug(meshInOut.m_tangents);
	hkUint8* __restrict tangents = static_cast<hkUint8*>(tangentsPlug.m_buffer.m_bufferStart);
	const hkUint8 tangentsStride = tangentsPlug.m_buffer.m_stride;
	const hkUint32 tangentsStride2 = tangentsStride * 2;
	const hkUint32 tangentsStride3 = tangentsStride * 3;
	const hkUint32 tangentsStride4 = tangentsStride * 4;
	BITANGENTS_OUTPUT biTangentsPlug(meshInOut.m_biTangents);
	hkUint8* __restrict biTangents = static_cast<hkUint8*>(biTangentsPlug.m_buffer.m_bufferStart);
	const hkUint8 biTangentsStride = biTangentsPlug.m_buffer.m_stride;
	const hkUint32 biTangentsStride2 = biTangentsStride * 2;
	const hkUint32 biTangentsStride3 = biTangentsStride * 3;
	const hkUint32 biTangentsStride4 = biTangentsStride * 4;

	const hkReal* cosAngles = m_tangentEdgeCosAngle.begin();
	const hkReal* sinAngles = m_tangentEdgeSinAngle.begin();
	const hkReal* biTangentFlips = m_biTangentFlip.begin();

	hkUint16 vertexIndex = 0;

	const int numBatches = numVertices >> 2;
	for (int b = 0; b < numBatches; ++b)
	{
		const hkUint8* nextNormals = normals + normalsStride4;
		hkMath::prefetch128(nextNormals + normalsStride4);
		hkVector4 normal0; normal0.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals));
		hkVector4 normal1; normal1.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals + normalsStride));
		hkVector4 normal2; normal2.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals + normalsStride2));
		hkVector4 normal3; normal3.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals + normalsStride3));

		const hkVector4& position0 = positionsPlug.getVertex(vertexIndex);
		const int index0 = vertexIndex++;
		const hkVector4& position1 = positionsPlug.getVertex(vertexIndex);
		const int index1 = vertexIndex++;
		const hkVector4& position2 = positionsPlug.getVertex(vertexIndex);
		const int index2 = vertexIndex++;
		const hkVector4& position3 = positionsPlug.getVertex(vertexIndex);
		const int index3 = vertexIndex++;
		const hkVector4& referencePosition0 = *hkAddByteOffsetConst(static_cast<const hkVector4*>(positionsPlug.m_buffer.m_bufferStart), hk_size_t(m_referenceVertices[index0]) * positionsPlug.m_buffer.m_stride);
		const hkVector4& referencePosition1 = *hkAddByteOffsetConst(static_cast<const hkVector4*>(positionsPlug.m_buffer.m_bufferStart), hk_size_t(m_referenceVertices[index1]) * positionsPlug.m_buffer.m_stride);
		const hkVector4& referencePosition2 = *hkAddByteOffsetConst(static_cast<const hkVector4*>(positionsPlug.m_buffer.m_bufferStart), hk_size_t(m_referenceVertices[index2]) * positionsPlug.m_buffer.m_stride);
		const hkVector4& referencePosition3 = *hkAddByteOffsetConst(static_cast<const hkVector4*>(positionsPlug.m_buffer.m_bufferStart), hk_size_t(m_referenceVertices[index3]) * positionsPlug.m_buffer.m_stride);
		hkVector4 edge0; edge0.setSub(referencePosition0, position0);
		hkVector4 edge1; edge1.setSub(referencePosition1, position1);
		hkVector4 edge2; edge2.setSub(referencePosition2, position2);
		hkVector4 edge3; edge3.setSub(referencePosition3, position3);

		const hkReal dot0 = normal0.dot3(edge0);
		hkVector4 proj0; proj0.setMul4(dot0, normal0);
		hkVector4 tangent0; tangent0.setSub(edge0, proj0);
		const hkReal dot1 = normal1.dot3(edge1);
		hkVector4 proj1; proj1.setMul4(dot1, normal1);
		hkVector4 tangent1; tangent1.setSub(edge1, proj1);
		const hkReal dot2 = normal2.dot3(edge2);
		hkVector4 proj2; proj2.setMul4(dot2, normal2);
		hkVector4 tangent2; tangent2.setSub(edge2, proj2);
		const hkReal dot3 = normal3.dot3(edge3);
		hkVector4 proj3; proj3.setMul4(dot3, normal3);
		hkVector4 tangent3; tangent3.setSub(edge3, proj3);

		tangent0.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
		tangent1.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
		tangent2.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
		tangent3.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

		hkVector4 cross0; cross0.setCross(normal0, tangent0);
		hkVector4 cross1; cross1.setCross(normal1, tangent1);
		hkVector4 cross2; cross2.setCross(normal2, tangent2);
		hkVector4 cross3; cross3.setCross(normal3, tangent3);

		const hkReal* nextCosAngles = cosAngles + 4;
		const hkReal* nextSinAngles = sinAngles + 4;
		hkMath::prefetch128(nextCosAngles + 4);
		hkMath::prefetch128(nextSinAngles + 4);

		const hkReal sinAngle0 = sinAngles[0];
		const hkReal cosAngle0 = cosAngles[0];
		cross0.mul4(sinAngle0); cross0.addMul4(cosAngle0, tangent0);
		const hkReal sinAngle1 = sinAngles[1];
		const hkReal cosAngle1 = cosAngles[1];
		cross1.mul4(sinAngle1); cross1.addMul4(cosAngle1, tangent1);
		const hkReal sinAngle2 = sinAngles[2];
		const hkReal cosAngle2 = cosAngles[2];
		cross2.mul4(sinAngle2); cross2.addMul4(cosAngle2, tangent2);
		const hkReal sinAngle3 = sinAngles[3];
		const hkReal cosAngle3 = cosAngles[3];
		cross3.mul4(sinAngle3); cross3.addMul4(cosAngle3, tangent3);

		hkUint8* nextTangents = tangents + tangentsStride4;
		hkMath::prefetch128(nextTangents + tangentsStride4);
		hkUint8* __restrict output1 = tangents + tangentsStride;
		hkUint8* __restrict output2 = tangents + tangentsStride2;
		hkUint8* __restrict output3 = tangents + tangentsStride3;
		TANGENTS_OUTPUT::store(tangents, cross0);
		TANGENTS_OUTPUT::store(output1, cross1);
		TANGENTS_OUTPUT::store(output2, cross2);
		TANGENTS_OUTPUT::store(output3, cross3);

		hkVector4 biTangent0; biTangent0.setCross(normal0, cross0);
		hkVector4 biTangent1; biTangent1.setCross(normal1, cross1);
		hkVector4 biTangent2; biTangent2.setCross(normal2, cross2);
		hkVector4 biTangent3; biTangent3.setCross(normal3, cross3);

		hkUint8* nextBiTangents = biTangents + biTangentsStride4;
		hkMath::prefetch128(nextBiTangents + biTangentsStride4);
		const hkReal* nextBiTangentFlips = biTangentFlips + 4;
		hkMath::prefetch128(nextBiTangentFlips + 4);

		biTangent0.mul4(biTangentFlips[0]);
		biTangent1.mul4(biTangentFlips[1]);
		biTangent2.mul4(biTangentFlips[2]);
		biTangent3.mul4(biTangentFlips[3]);

		hkUint8* __restrict biOutput1 = biTangents + biTangentsStride;
		hkUint8* __restrict biOutput2 = biTangents + biTangentsStride2;
		hkUint8* __restrict biOutput3 = biTangents + biTangentsStride3;
		BITANGENTS_OUTPUT::store(biTangents, biTangent0);
		BITANGENTS_OUTPUT::store(biOutput1, biTangent1);
		BITANGENTS_OUTPUT::store(biOutput2, biTangent2);
		BITANGENTS_OUTPUT::store(biOutput3, biTangent3);

		normals = nextNormals;
		cosAngles = nextCosAngles;
		sinAngles = nextSinAngles;
		biTangentFlips = nextBiTangentFlips;
		tangents = nextTangents;
		biTangents = nextBiTangents;
	}

	const hkUint8 numLeft = hkUint8(numVertices) % 4;
	for (hkUint8 i = 0; i < numLeft; ++i)
	{
		const hkVector4& position = positionsPlug.getVertex(vertexIndex);
		const hkVector4& referencePosition = positionsPlug.getVertex(m_referenceVertices[vertexIndex]);
		vertexIndex++;
		hkVector4 edge; edge.setSub(referencePosition, position);
		hkVector4 normal; normal.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals));
		const hkReal dot = normal.dot3(edge);
		hkVector4 proj; proj.setMul4(dot, normal);
		hkVector4 tangent; tangent.setSub(edge, proj);
		tangent.normalizeIfNotZero<3>();

		hkVector4 cross; cross.setCross(normal, tangent);
		const hkReal sinAngle = *sinAngles;
		const hkReal cosAngle = *cosAngles;
		cross.mul4(sinAngle); cross.addMul4(cosAngle, tangent);
		TANGENTS_OUTPUT::store(tangents, cross);

		hkVector4 biTangent; biTangent.setCross(normal, cross);
		biTangent.mul4(*biTangentFlips);
		BITANGENTS_OUTPUT::store(biTangents, biTangent);

		normals += normalsStride;
		tangents += tangentsStride;
		cosAngles++;
		sinAngles++;
		biTangents += biTangentsStride;
		biTangentFlips++;
	}

	{
		hkMonitorStream& mStream = hkMonitorStream::getInstance();
		if (mStream.memoryAvailable())
		{
			hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
			h->m_commandAndMonitor = str_Et;
			h->setTime();
			mStream.setEnd(reinterpret_cast<char*>(h + 1));
		}
	}
}

template void hclUpdateAllVertexFramesOperator::_execute_TB<SimdVertexFrameUpdateInput, FloatVertexFrameUpdateInput, SimdVertexFrameUpdateOutput, SimdVertexFrameUpdateOutput>(hclBuffer& meshInOut) const;
}   // namespace ns_hclUpdateAllVertexFramesOperator_execute_TB_FloatVertexFrameUpdateInput_SimdVertexFrameUpdateOutput
