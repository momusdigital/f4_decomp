// Functions of Havok/cloth/internal/cloth/operator/meshmeshdeform/hclMeshMeshDeformOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/MethodIGNORE.h"
#include "shared/MethodINVERT.h"
#include "shared/hclOperator.h"
#include "types/hclVectorBuffer.h"

// @f4 0x141eb20a0  Havok/cloth/internal/cloth/operator/meshmeshdeform/hclMeshMeshDeformOperatorCpu.cpp:24
namespace ns_hclMeshMeshDeformOperator_ctor_hclMeshMeshDeformOperatorCpu {
void hkStringPtr_ctor_char(void* str, const char* text) throw(); // hkStringPtr constructor
void hkStringPtr_operator_assign_char(void* str, const char* text) throw(); // hkStringPtr assignment




// src: RTTI
class hclOperator : public hkReferencedObject
{
public:
    hclOperator(uint32_t t)
    {
        hkStringPtr_ctor_char(name, NULL);
        type = t;
    }
    virtual ~hclOperator();

    uint8_t  name[8]; // 0x10, hkStringPtr
    uint32_t type;    // 0x18
};

// src: RTTI
class hclMeshMeshDeformOperator : public hclOperator
{
public:
    hclMeshMeshDeformOperator();
    hclMeshMeshDeformOperator(int copyTag);
    virtual ~hclMeshMeshDeformOperator();

    hkArray<uint16_t> inputTriangleIndices;  // 0x20
    hkArray<uint16_t> inputVertexIndices;    // 0x30
    hkArray<uint16_t> outputVertexIndices;   // 0x40
    uint8_t           unk50[0x10];
    bool              deformNormals;         // 0x60
};

// A second copy of the default constructor (the bound one is at 0x141dfc7b0); the unused tag only gives this copy a
// name of its own.
hclMeshMeshDeformOperator::hclMeshMeshDeformOperator(int copyTag) : hclOperator(5)
{
    hkStringPtr_operator_assign_char(name, "Mesh Mesh Deform");
    deformNormals = false;
}
}   // namespace ns_hclMeshMeshDeformOperator_ctor_hclMeshMeshDeformOperatorCpu

// @f4 0x141eb2130  Havok/cloth/internal/cloth/operator/meshmeshdeform/hclMeshMeshDeformOperatorCpu.cpp:30
class hclMeshMeshDeformOperator;

unsigned int hclMeshMeshDeformOperator_spuElfsSupported(const hclMeshMeshDeformOperator*)
{
    return 0x1u;
}

// @f4 0x141eb2140  Havok/cloth/internal/cloth/operator/meshmeshdeform/hclMeshMeshDeformOperatorCpu.cpp:35
struct Entry
{
    uint8_t unk00[0x18];
    uint32_t unk18;
    uint8_t unk1C[0x30 - 0x1C];
    uint32_t unk30;
};

struct Table
{
    uint8_t unk00[0x30];
    Entry** entries;
};

struct Source
{
    uint8_t unk00[0x28];
    int32_t count28;
    uint8_t unk2C[0x50 - 0x2C];
    int32_t index50;
};

bool* hclMeshMeshDeformOperator_spuSupported(Source* source, bool* result, Table* table)
{
    int32_t count = source->count28;
    if (count > 0x400)
    {
        *result = false;
        return result;
    }

    Entry* entry = table->entries[source->index50];
    if (entry->unk18 > 0x400)
    {
        *result = false;
        return result;
    }

    if (count == 0)
    {
        *result = entry->unk30 <= 0x400;
        return result;
    }

    *result = true;
    return result;
}

// @f4 0x141eb2190  Havok/cloth/internal/cloth/operator/meshmeshdeform/hclMeshMeshDeformOperatorCpu.cpp:284
namespace ns_hclMeshMeshDeformOperator_getBufferUsage {
struct Context;

void hclBufferUsageTracker_flagTrianglesRead(Context* context, int index);
void hclBufferUsageTracker_flagAllVerticesRead(Context* context, int index, int mode);
void hclBufferUsageTracker_flagVertexWritten(Context* context, int index, uint32_t item, int pass);

// src: RTTI
class hclMeshMeshDeformOperator {
public:
    uint64_t unk00, unk08, unk10, unk18;
    uint64_t unk20, unk28, unk30, unk38;
    uint16_t* ranges;
    uint64_t unk48;
    int firstIndex;
    int secondIndex;
    uint16_t rangeStart;
    uint16_t rangeEnd;
    uint32_t m_scaleNormalBehaviour_m_storage;
    uint8_t secondPass;

    void getBufferUsage(Context* context);
};

void hclMeshMeshDeformOperator::getBufferUsage(Context* tracker)
{
    hclBufferUsageTracker_flagTrianglesRead(tracker, firstIndex);
    hclBufferUsageTracker_flagAllVerticesRead(tracker, firstIndex, 0);
    uint32_t count = rangeEnd - rangeStart + 1;
    for (uint32_t i = 0; i < count; i++) {
        int index = (int)i;
        if (ranges[index + 1] - ranges[index] > 0) {
            hclBufferUsageTracker_flagVertexWritten(tracker, secondIndex, index, 0);
            if (secondPass)
                hclBufferUsageTracker_flagVertexWritten(tracker, secondIndex, index, 1);
        }
    }
}
}   // namespace ns_hclMeshMeshDeformOperator_getBufferUsage

// @f4 0x141eb2260  Havok/cloth/internal/cloth/operator/meshmeshdeform/hclMeshMeshDeformOperatorCpu.cpp:318
class hclMeshMeshDeformOperator;

// src: RTTI (slot 8 of hclMeshMeshDeformOperator's vtable); the function's name is not known. It does nothing (an empty virtual function).
void hclMeshMeshDeformOperator_getTransformSetUsage(hclMeshMeshDeformOperator* object)
{
}

// @f4 0x141eb2840  Havok/cloth/internal/cloth/operator/meshmeshdeform/hclMeshMeshDeformOperatorCpu.cpp:106
namespace ns_hclMeshMeshDeformOperator_calculateTriangleTransform {
class hclMeshMeshDeformOperator
{
public:
    enum ScaleNormalBehaviour
    {
        SCALE_NORMAL_IGNORE,
        SCALE_NORMAL_APPLY,
        SCALE_NORMAL_INVERT
    };

    static void _calculateTriangleTransform(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c,
                                            ScaleNormalBehaviour scaleNormalBehaviour, hkMatrix4f& matrixOut);
};

// src: PC_PDB_2019 0x141eb2840
void hclMeshMeshDeformOperator::_calculateTriangleTransform(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c,
                                                                     ScaleNormalBehaviour scaleNormalBehaviour, hkMatrix4f& matrixOut)
{
    switch (scaleNormalBehaviour)
    {
    case SCALE_NORMAL_IGNORE:
    {
        hkVector4f centroid;
        centroid.setAdd(b, a);
        centroid.add(c);
        centroid.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_3>());
        hkVector4f edge0;
        edge0.setSub(a, centroid);
        hkVector4f edge1;
        edge1.setSub(b, centroid);
        hkVector4f normal;
        normal.setCross(edge0, edge1);
        normal.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        matrixOut.setCols(edge0, edge1, normal, centroid);
        matrixOut.resetFourthRow();
        break;
    }
    case SCALE_NORMAL_APPLY:
    {
        hkVector4f centroid;
        centroid.setAdd(b, a);
        centroid.add(c);
        centroid.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_3>());
        hkVector4f edge0;
        edge0.setSub(a, centroid);
        hkVector4f edge1;
        edge1.setSub(b, centroid);
        hkVector4f normal;
        normal.setCross(edge0, edge1);
        matrixOut.setCols(edge0, edge1, normal, centroid);
        matrixOut.resetFourthRow();
        break;
    }
    case SCALE_NORMAL_INVERT:
    {
        hkVector4f centroid;
        centroid.setAdd(b, a);
        centroid.add(c);
        centroid.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_3>());
        hkVector4f edge0;
        edge0.setSub(a, centroid);
        hkVector4f edge1;
        edge1.setSub(b, centroid);
        hkVector4f normal;
        normal.setCross(edge0, edge1);
        hkSimdFloat32 invLengthSquared;
        invLengthSquared.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(normal.lengthSquared<3>());
        normal.mul(invLengthSquared);
        matrixOut.setCols(edge0, edge1, normal, centroid);
        matrixOut.resetFourthRow();
        break;
    }
    }
}
}   // namespace ns_hclMeshMeshDeformOperator_calculateTriangleTransform

// @f4 0x141eb2a40  Havok/cloth/internal/cloth/operator/meshmeshdeform/hclMeshMeshDeformOperatorCpu.cpp:87
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// twin propagate: copied from matched 0x141f7f4f0 (byte-identical normalised body), references renamed positionally
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141f7f4f0
// Havok hclBoneSpaceMeshMeshDeformOperatorCpu.cpp, __calculateTriangleTransform<MethodIGNORE>.
void calculateTriangleTransform_MethodIGNORE_hclMeshMeshDeformOperatorCpu(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c, hkMatrix4f& matrixOut)
{
    hkVector4f center;
    center.setAdd(b, a);
    center.add(c);
    center.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_3>());

    hkVector4f edgeA;
    edgeA.setSub(a, center);
    hkVector4f edgeB;
    edgeB.setSub(b, center);

    hkVector4f normal;
    normal.setCross(edgeA, edgeB);
    normal.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

    hkTransformf t;
    t.setColumn<0>(edgeA);
    t.setColumn<1>(edgeB);
    t.setColumn<2>(normal);
    t.setColumn<3>(center);

    matrixOut.set(t);
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141eb2b30  Havok/cloth/internal/cloth/operator/meshmeshdeform/hclMeshMeshDeformOperatorCpu.cpp:87
namespace ns_calculateTriangleTransform_MethodINVERT_hclMeshMeshDeformOperatorCpu {
// Scales the triangle's normal by one over its squared length.
struct MethodINVERT {
    static void scaleNormal(hkVector4f& normal)
    {
        hkSimdFloat32 invLengthSquared;
        invLengthSquared.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(normal.lengthSquared<3>());
        normal.mul(invLengthSquared);
    }
};

// Builds the frame of a triangle: two edges from the centroid, the scaled normal, and the centroid as translation.
// src: PC_PDB_2019 0x141f7f5e0
void calculateTriangleTransform_MethodINVERT_hclMeshMeshDeformOperatorCpu(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, hkMatrix4f& matrixOut)
{
    hkVector4f centroid;
    centroid.setAdd(b, a);
    centroid.add(c);
    centroid.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_3>());

    hkVector4f e0;
    e0.setSub(a, centroid);
    hkVector4f e1;
    e1.setSub(b, centroid);

    hkVector4f normal;
    normal.setCross(e0, e1);
    MethodINVERT::scaleNormal(normal);

    matrixOut.setCols(e0, e1, normal, centroid);
    matrixOut.resetFourthRow();
}
}   // namespace ns_calculateTriangleTransform_MethodINVERT_hclMeshMeshDeformOperatorCpu

// @f4 0x141eb2cb0  Havok/cloth/internal/cloth/operator/meshmeshdeform/hclMeshMeshDeformOperatorCpu.cpp:135
namespace ns_hclMeshMeshDeformOperator_buildTriangleTransforms_MethodAPPLY {
// src: PC_PDB_2019 0x141eb2cb0

extern "C" unsigned long hkMonitorStream_m_instance;
extern const char str_TtBuild_Triangle_Transforms[];   // "TtBuild Triangle Transforms"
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



struct MethodAPPLY
{
	static __forceinline void scaleNormal(hkVector4f& normal)
	{
	}
};


template <typename METHOD>
__forceinline void __calculateTriangleTransform(const hkVector4f& v0, const hkVector4f& v1, const hkVector4f& v2, hkMatrix4f& triangleTransform)
{
	hkVector4f centroid;
	centroid.setAdd(v0, v1);
	centroid.add(v2);
	centroid.mul(hkSimdReal::getConstant<HK_QUADREAL_INV_3>());

	hkVector4f edge0; edge0.setSub(v0, centroid);
	hkVector4f edge1; edge1.setSub(v1, centroid);
	hkVector4f normal; normal.setCross(edge0, edge1);
	METHOD::scaleNormal(normal);
	triangleTransform.setCols(edge0, edge1, normal, centroid);
	triangleTransform.resetFourthRow();
}

class hclMeshMeshDeformOperator : public hclOperator
{
public:
	hkArray<hkUint16> m_inputTrianglesSubset;

private:
	template <typename METHOD>
	void _buildTriangleTransforms(const hclBuffer& inputMesh, hkArray<hkMatrix4f>& triangleTransforms) const;
};

template <typename METHOD>
void hclMeshMeshDeformOperator::_buildTriangleTransforms(const hclBuffer& inputMesh, hkArray<hkMatrix4f>& triangleTransforms) const
{
	{
		hkMonitorStream& mStream = hkMonitorStream::getInstance();
		if (mStream.memoryAvailable())
		{
			hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
			h->m_commandAndMonitor = str_TtBuild_Triangle_Transforms;
			h->setTime();
			mStream.setEnd(reinterpret_cast<char*>(h + 1));
		}
	}

	const hkUint32 numSubsetTriangles = m_inputTrianglesSubset.getSize();
	const hkUint16* triangles = static_cast<const hkUint16*>(inputMesh.m_triangles.m_bufferStart);
	const hkVector4f* positions = static_cast<const hkVector4f*>(inputMesh.m_positions.m_bufferStart);

	if (numSubsetTriangles)
	{
		const hkUint16* triangle = triangles + 3 * m_inputTrianglesSubset[0];
		for (hkUint32 i = 0; i < numSubsetTriangles; i++)
		{
			const hkUint16 index0 = triangle[0];
			const hkUint16 index1 = triangle[1];
			const hkUint16 index2 = triangle[2];
			const hkVector4f& v0 = positions[index0];
			const hkVector4f& v1 = positions[index1];
			const hkVector4f& v2 = positions[index2];
			__calculateTriangleTransform<METHOD>(v0, v1, v2, triangleTransforms[i]);
			triangle = (i < numSubsetTriangles - 1) ? triangles + 3 * m_inputTrianglesSubset[i + 1] : 0;
		}
	}
	else
	{
		const hkUint32 numTriangles = inputMesh.m_triangles.m_numElements;
		const hkUint16* triangle = triangles;
		for (hkUint32 i = 0; i < numTriangles; i++)
		{
			const hkVector4f& v0 = positions[*triangle++];
			const hkVector4f& v1 = positions[*triangle++];
			const hkVector4f& v2 = positions[*triangle++];
			__calculateTriangleTransform<METHOD>(v0, v1, v2, triangleTransforms[i]);
		}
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

template void hclMeshMeshDeformOperator::_buildTriangleTransforms<MethodAPPLY>(const hclBuffer& inputMesh, hkArray<hkMatrix4f>& triangleTransforms) const;
}   // namespace ns_hclMeshMeshDeformOperator_buildTriangleTransforms_MethodAPPLY

// @f4 0x141eb2fa0  Havok/cloth/internal/cloth/operator/meshmeshdeform/hclMeshMeshDeformOperatorCpu.cpp:135
#pragma push_macro("g_vectorfConstants")
namespace ns_hclMeshMeshDeformOperator_buildTriangleTransforms_MethodIGNORE {
#define g_vectorfConstants g_vectorfConstants_2

extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
struct hkMonitorStream {
    struct TimerCommand {
        const char *name;
        unsigned ticks;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->name = name;
            entry->ticks = static_cast<unsigned>(__rdtsc());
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
};
class hclMeshMeshDeformOperator : public hclOperator {
    hkArray<unsigned short> m_inputTrianglesSubset;
    template <class Method>
    void _buildTriangleTransforms(const hclBuffer &inputMesh, hkArray<hkMatrix4f> &triangleTransforms) const;
};

// src: PC_PDB_2019 0x141eb2fa0
template <>
void hclMeshMeshDeformOperator::_buildTriangleTransforms<MethodIGNORE>(
    const hclBuffer &inputMesh, hkArray<hkMatrix4f> &triangleTransforms) const {
    hkMonitorStream::getInstance().timer("TtBuild Triangle Transforms");
    const unsigned short *indices = static_cast<const unsigned short *>(inputMesh.m_triangles.m_bufferStart);
    const hkVector4f *positions = static_cast<const hkVector4f *>(inputMesh.m_positions.m_bufferStart);
    auto buildTransform = [](hkMatrix4f &frame, const hkVector4f &a, const hkVector4f &b,
                             const hkVector4f &c) {
        hkVector4f center;
        center.setAdd(a, b);
        center.add(c);
        center.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_3>());
        hkVector4f first, second;
        first.setSub(a, center);
        second.setSub(b, center);
        hkVector4f normal;
        normal.setCross(first, second);
        normal.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        frame.setCols(first, second, normal, center);
        frame.resetFourthRow();
    };
    const unsigned count = m_inputTrianglesSubset.getSize();
    if (count) {
        const unsigned short *triangle = indices + 3 * m_inputTrianglesSubset[0];
        for (unsigned i = 0; i < count; ++i) {
            const hkVector4f &a = positions[triangle[0]];
            const hkVector4f &c = positions[triangle[2]];
            buildTransform(triangleTransforms[i], a, positions[triangle[1]], c);
            triangle = i < count - 1 ? indices + 3 * m_inputTrianglesSubset[i + 1] : 0;
        }
    } else {
        const unsigned numTriangles = inputMesh.m_triangles.m_numElements;
        const unsigned short *triangle = indices;
        for (unsigned i = 0; i < numTriangles; ++i) {
            const hkVector4f &a = positions[*triangle++];
            const hkVector4f &b = positions[*triangle++];
            const hkVector4f &c = positions[*triangle++];
            buildTransform(triangleTransforms[i], a, b, c);
        }
    }
    hkMonitorStream::getInstance().timer(str_Et);
}
}   // namespace ns_hclMeshMeshDeformOperator_buildTriangleTransforms_MethodIGNORE
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141eb3310  Havok/cloth/internal/cloth/operator/meshmeshdeform/hclMeshMeshDeformOperatorCpu.cpp:135
#pragma push_macro("g_vectorfConstants")
namespace ns_hclMeshMeshDeformOperator_buildTriangleTransforms_MethodINVERT {
#define g_vectorfConstants g_vectorfConstants_2

extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
struct hkMonitorStream {
    struct TimerCommand {
        const char *name;
        unsigned ticks;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->name = name;
            entry->ticks = static_cast<unsigned>(__rdtsc());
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
};
class hclMeshMeshDeformOperator : public hclOperator {
    hkArray<unsigned short> m_inputTrianglesSubset;
    template <class Method>
    void _buildTriangleTransforms(const hclBuffer &inputMesh, hkArray<hkMatrix4f> &triangleTransforms) const;
};

// src: PC_PDB_2019 0x141eb3310
template <>
void hclMeshMeshDeformOperator::_buildTriangleTransforms<MethodINVERT>(
    const hclBuffer &inputMesh, hkArray<hkMatrix4f> &triangleTransforms) const {
    hkMonitorStream::getInstance().timer("TtBuild Triangle Transforms");
    const unsigned short *indices = static_cast<const unsigned short *>(inputMesh.m_triangles.m_bufferStart);
    const hkVector4f *positions = static_cast<const hkVector4f *>(inputMesh.m_positions.m_bufferStart);
    auto buildTransform = [](hkMatrix4f &frame, const hkVector4f &a, const hkVector4f &b,
                             const hkVector4f &c) {
        hkVector4f center;
        center.setAdd(a, b);
        center.add(c);
        center.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_3>());
        hkVector4f first, second;
        first.setSub(a, center);
        second.setSub(b, center);
        hkVector4f normal;
        normal.setCross(first, second);
        hkSimdFloat32 inverse;
        inverse.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(normal.lengthSquared<3>());
        normal.mul(inverse);
        frame.setCols(first, second, normal, center);
        frame.resetFourthRow();
    };
    const hkArray<unsigned short> &subset = m_inputTrianglesSubset;
    const unsigned count = subset.getSize();
    if (count) {
        const unsigned short *triangle = indices + 3 * subset[0];
        for (unsigned i = 0; i < count; ++i) {
            const hkVector4f &a = positions[triangle[0]];
            const hkVector4f &c = positions[triangle[2]];
            buildTransform(triangleTransforms[i], a, positions[triangle[1]], c);
            triangle = i < count - 1 ? indices + 3 * subset[i + 1] : 0;
        }
    } else {
        const unsigned numTriangles = inputMesh.m_triangles.m_numElements;
        const unsigned short *triangle = indices;
        for (unsigned i = 0; i < numTriangles; ++i) {
            const hkVector4f &a = positions[*triangle++];
            const hkVector4f &b = positions[*triangle++];
            const hkVector4f &c = positions[*triangle++];
            buildTransform(triangleTransforms[i], a, b, c);
        }
    }
    hkMonitorStream::getInstance().timer(str_Et);
}
}   // namespace ns_hclMeshMeshDeformOperator_buildTriangleTransforms_MethodINVERT
#pragma pop_macro("g_vectorfConstants")
