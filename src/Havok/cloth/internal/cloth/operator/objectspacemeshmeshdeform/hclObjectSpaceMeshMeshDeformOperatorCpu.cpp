// Functions of Havok/cloth/internal/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformOperatorCpu in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "shared/MethodIGNORE.h"
#include "shared/MethodINVERT.h"
#include "shared/hclOperator.h"
#include "types/hclVectorBuffer.h"

// @f4 0x141f88350  Havok/cloth/internal/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformOperatorCpu.cpp:16
namespace ns_hclObjectSpaceMeshMeshDeformOperator_ctor_hclOperatorType {

// hkStringPtr constructors and assignment
hkStringPtr *__fastcall hkStringPtr_ctor_char(hkStringPtr *thisPtr, const char *str);
hkStringPtr *__fastcall hkStringPtr_operator_assign_char(hkStringPtr *thisPtr, const char *str);

// Vtables
extern const void *const hclOperator_vftable[];
extern const void *const hclObjectSpaceMeshMeshDeformOperator_vftable[];

// String data
extern const char str_Mesh_Mesh_Deform_Operator[];

// hkArray template base (data, size, capacityAndFlags) // src: reasoned
struct hkArrayBase
{
    void *m_data;
    unsigned int m_size;
    unsigned int m_capacityAndFlags;

    void Init()
    {
        m_data = nullptr;
        m_size = 0;
        m_capacityAndFlags = (int)0x80000000;
    }
};

// hclObjectSpaceDeformer blend entry arrays // src: PDB 1.10.155
struct hclObjectSpaceDeformer
{
    hkArrayBase m_fourBlendEntries;
    hkArrayBase m_threeBlendEntries;
    hkArrayBase m_twoBlendEntries;
    hkArrayBase m_oneBlendEntries;
    hkArrayBase m_controlBytes;
};

// hclObjectSpaceMeshMeshDeformOperator // src: PDB 1.10.155
struct hclObjectSpaceMeshMeshDeformOperator
{
    const void **__vftable;          // +0x00
    unsigned int m_memSizeAndRefCount; // +0x08
    char pad0C[4];                    // +0x0C
    hkStringPtr m_name;               // +0x10 (8 bytes)
    unsigned int m_type;              // +0x18
    unsigned int m_inputBufferIdx;    // +0x1C
    unsigned int m_outputBufferIdx;   // +0x20
    unsigned int m_scaleNormalBehaviour; // +0x24
    char pad28[4];                    // +0x28
    hkArrayBase m_inputTrianglesSubset; // +0x30
    hkArrayBase m_triangleFromMeshTransforms; // +0x40
    hclObjectSpaceDeformer m_objectSpaceDeformer; // +0x50
};

// Constructor // src: PDB 1.10.155
void *__fastcall hclObjectSpaceMeshMeshDeformOperator_ctor(hclObjectSpaceMeshMeshDeformOperator *thisPtr, unsigned int type)
{
    thisPtr->__vftable = (const void **)&hclOperator_vftable;
    thisPtr->m_memSizeAndRefCount = 0xFFFF0001;
    hkStringPtr_ctor_char(&thisPtr->m_name, nullptr);
    thisPtr->m_type = type;
    thisPtr->__vftable = (const void **)&hclObjectSpaceMeshMeshDeformOperator_vftable;
    thisPtr->m_inputTrianglesSubset.Init();
    thisPtr->m_triangleFromMeshTransforms.Init();
    thisPtr->m_objectSpaceDeformer.m_fourBlendEntries.Init();
    thisPtr->m_objectSpaceDeformer.m_threeBlendEntries.Init();
    thisPtr->m_objectSpaceDeformer.m_twoBlendEntries.Init();
    thisPtr->m_objectSpaceDeformer.m_oneBlendEntries.Init();
    thisPtr->m_objectSpaceDeformer.m_controlBytes.Init();
    hkStringPtr_operator_assign_char(&thisPtr->m_name, str_Mesh_Mesh_Deform_Operator);
    return thisPtr;
}
}   // namespace ns_hclObjectSpaceMeshMeshDeformOperator_ctor_hclOperatorType

// @f4 0x141f88430  Havok/cloth/internal/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformOperatorCpu.cpp:21
namespace ns_hclObjectSpaceMeshMeshDeformOperator_dtor {
struct hkMemoryAllocator
{
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* block, uint32_t size) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct OperatorName;
struct hclObjectSpaceDeformer
{
    uint64_t m_fourBlendEntries_m_data;
    uint64_t unk08;
};
void hkStringPtr_dtor(OperatorName* name) throw();
void hclObjectSpaceDeformer_dtor(hclObjectSpaceDeformer* buffer) throw();

template <class T>
struct hkArray
{
    T* data;
    int32_t size;
    int32_t capacityAndFlags;

    void Clear()
    {
        int32_t capacity = capacityAndFlags;
        size = 0;
        if (capacity >= 0)
        {
            hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
            allocator->Free(data, (capacity & 0x3fffffff) * sizeof(T));
        }
        data = 0;
        capacityAndFlags = INT32_MIN;
    }
};

struct DeformVertex
{
    uint8_t bytes[64];
};


class hclOperator : public hkBaseObject
{
public:
    uint64_t unk08;
    uint64_t name10;
    uint64_t name18;
    uint64_t unk20;
    uint64_t unk28;

    virtual ~hclOperator() throw()
    {
        hkStringPtr_dtor(reinterpret_cast<OperatorName*>(&name10));
    }
};

class hclObjectSpaceMeshMeshDeformOperator : public hclOperator
{
public:
    hkArray<uint16_t> triangleIndices;
    hkArray<DeformVertex> vertices;
    hclObjectSpaceDeformer buffer;

    __forceinline virtual ~hclObjectSpaceMeshMeshDeformOperator() throw()
    {
        hclObjectSpaceDeformer_dtor(&buffer);
        vertices.Clear();
        triangleIndices.Clear();
    }
};

void hclObjectSpaceMeshMeshDeformOperator_dtor(hclObjectSpaceMeshMeshDeformOperator* op)
{
    op->hclObjectSpaceMeshMeshDeformOperator::~hclObjectSpaceMeshMeshDeformOperator();
}
}   // namespace ns_hclObjectSpaceMeshMeshDeformOperator_dtor

// @f4 0x141f884f0  Havok/cloth/internal/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformOperatorCpu.cpp:31
namespace ns_hclObjectSpaceMeshMeshDeformOperator_spuSupported {

struct hclBuffer
{
    char pad00[0x18];
    uint32_t m_positions_m_numElements;                 // 0x18
    char pad1c[0x30 - 0x1c];
    uint32_t m_triangles_m_numElements;                 // 0x30
};

struct hclClothInstance
{
    char pad00[0x30];
    hclBuffer** m_buffers_m_data;     // 0x30
};

class hclObjectSpaceMeshMeshDeformOperator
{
public:
    virtual void v0();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void v4();

    hkBool spuSupported(const hclClothInstance& table);

    char pad08[0x20 - 0x8];
    int index;                  // 0x20
    char pad24[0x38 - 0x24];
    int count;                  // 0x38
};

hkBool hclObjectSpaceMeshMeshDeformOperator::spuSupported(const hclClothInstance& clothInstance)
{
    if (count > 0x400)
        return false;
    const hclBuffer* item = clothInstance.m_buffers_m_data[index];
    if (item->m_positions_m_numElements > 0x400)
        return false;
    if (count == 0)
        return item->m_triangles_m_numElements <= 0x400;
    return true;
}
}   // namespace ns_hclObjectSpaceMeshMeshDeformOperator_spuSupported

// @f4 0x141f88540  Havok/cloth/internal/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformOperatorCpu.cpp:26
class hclObjectSpaceMeshMeshDeformOperator;

// src: RTTI (slot 8 of hclObjectSpaceMeshMeshDeformOperator's vtable, shared with 4 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void hclObjectSpaceMeshMeshDeformOperator_getTransformSetUsage(hclObjectSpaceMeshMeshDeformOperator* object)
{
}

// @f4 0x141f88550  Havok/cloth/internal/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformOperatorCpu.cpp:175
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms_hclObjectSpaceMeshMeshDeformOperatorCpu {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream *> hkMonitorStream_m_instance;
extern const char str_Et[];
struct hkMonitorStream {
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
        void setTime() { m_time0 = static_cast<unsigned>(__rdtsc()); }
    };
    hkPadSpu<char *> m_start, m_end, m_capacity, m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
    void timer(const char *name) {
        if (m_end.val() < m_capacityMinus16.val()) {
            TimerCommand *__restrict entry = reinterpret_cast<TimerCommand *>(m_end.val());
            entry->m_commandAndMonitor = name;
            entry->setTime();
            m_end = reinterpret_cast<char *>(entry + 1);
        }
    }
    static hkMonitorStream &getInstance() { return *hkMonitorStream_m_instance.getData(); }
};
struct hclVectorBuffer {
    void *m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    unsigned m_flags;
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
    hkMatrix4f m_worldFromMesh;
};
enum hclOperatorType {};

class hclObjectSpaceDeformer {
  public:
    static void _buildCompositeMatricesCpu(const hkMatrix4f &, const hkMatrix4f *__restrict,
                                           const hkMatrix4f *__restrict, unsigned, hkMatrix4f *__restrict);
};

struct MethodAPPLY {};

class hclObjectSpaceMeshMeshDeformOperator : public hclOperator {
    enum ScaleNormalBehaviour { IGNORE, APPLY, INVERT };
    unsigned m_inputBufferIdx, m_outputBufferIdx;
    hkEnum<ScaleNormalBehaviour, unsigned> m_scaleNormalBehaviour;
    hkArray<unsigned short> m_inputTrianglesSubset;
    hkArray<hkMatrix4f> m_triangleFromMeshTransforms;
    template <class Method> void _buildTriangleTransforms(const hclBuffer &, hkArray<hkMatrix4f> &) const;

  protected:
    void buildTriangleTransforms(const hclBuffer &, const hkMatrix4f &, hkArray<hkMatrix4f> &) const;
};

// src: PC_PDB_2019 0x141f88550
void hclObjectSpaceMeshMeshDeformOperator::buildTriangleTransforms(
    const hclBuffer &inputMesh, const hkMatrix4f &ouputMeshFromWorld,
    hkArray<hkMatrix4f> &triangleTransforms) const {
    switch (m_scaleNormalBehaviour) {
    case IGNORE:
        _buildTriangleTransforms<MethodIGNORE>(inputMesh, triangleTransforms);
        break;
    case INVERT:
        _buildTriangleTransforms<MethodINVERT>(inputMesh, triangleTransforms);
        break;
    default:
        _buildTriangleTransforms<MethodAPPLY>(inputMesh, triangleTransforms);
        break;
    }

    hkMonitorStream &monitor = hkMonitorStream::getInstance();
    monitor.timer("TtBuild Composite Matrices");
    hkVector4f x, y, z, position;
    inputMesh.m_worldFromMesh.getCols(x, y, z, position);
    hkMatrix4f inputTransform;
    inputTransform.setCols(x, y, z, position);
    hkMatrix4f outputMeshFromInputMesh;
    outputMeshFromInputMesh.setMulAffine(ouputMeshFromWorld, inputTransform);
    hclObjectSpaceDeformer::_buildCompositeMatricesCpu(
        outputMeshFromInputMesh, triangleTransforms.begin(), m_triangleFromMeshTransforms.begin(),
        triangleTransforms.getSize(), triangleTransforms.begin());
    monitor.timer(str_Et);
}
}   // namespace ns_hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms_hclObjectSpaceMeshMeshDeformOperatorCpu
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f88720  Havok/cloth/internal/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformOperatorCpu.cpp:93
namespace ns_hclObjectSpaceMeshMeshDeformOperator_calculateTriangleTransform {
class hclObjectSpaceMeshMeshDeformOperator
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

// src: PC_PDB_2019 0x141f88720
void hclObjectSpaceMeshMeshDeformOperator::_calculateTriangleTransform(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c,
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
}   // namespace ns_hclObjectSpaceMeshMeshDeformOperator_calculateTriangleTransform

// @f4 0x141f88920  Havok/cloth/internal/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformOperatorCpu.cpp:74
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// twin propagate: copied from matched 0x141f7f4f0 (byte-identical normalised body), references renamed positionally
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141f7f4f0
// Havok hclBoneSpaceMeshMeshDeformOperatorCpu.cpp, __calculateTriangleTransform<MethodIGNORE>.
void calculateTriangleTransform_MethodIGNORE_hclObjectSpaceMeshMeshDeformOperatorCpu(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c, hkMatrix4f& matrixOut)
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

// @f4 0x141f88a10  Havok/cloth/internal/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformOperatorCpu.cpp:74
namespace ns_calculateTriangleTransform_MethodINVERT_hclObjectSpaceMeshMeshDeformOperatorCpu {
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
void calculateTriangleTransform_MethodINVERT_hclObjectSpaceMeshMeshDeformOperatorCpu(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, hkMatrix4f& matrixOut)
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
}   // namespace ns_calculateTriangleTransform_MethodINVERT_hclObjectSpaceMeshMeshDeformOperatorCpu

// @f4 0x141f88b90  Havok/cloth/internal/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformOperatorCpu.cpp:122
namespace ns_hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms_MethodAPPLY {
// src: PC_PDB_2019 0x141f88b90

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

class hclObjectSpaceMeshMeshDeformOperator : public hclOperator
{
public:
	enum ScaleNormalBehaviour
	{
		SCALE_NORMAL_IGNORE = 0,
		SCALE_NORMAL_APPLY = 1,
		SCALE_NORMAL_INVERT = 2
	};

	hkUint32 m_inputBufferIdx;
	hkUint32 m_outputBufferIdx;
	hkEnum<ScaleNormalBehaviour, hkUint32> m_scaleNormalBehaviour;
	hkArray<hkUint16> m_inputTrianglesSubset;

private:
	template <typename METHOD>
	void _buildTriangleTransforms(const hclBuffer& inputMesh, hkArray<hkMatrix4f>& triangleTransforms) const;
};

template <typename METHOD>
void hclObjectSpaceMeshMeshDeformOperator::_buildTriangleTransforms(const hclBuffer& inputMesh, hkArray<hkMatrix4f>& triangleTransforms) const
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

template void hclObjectSpaceMeshMeshDeformOperator::_buildTriangleTransforms<MethodAPPLY>(const hclBuffer& inputMesh, hkArray<hkMatrix4f>& triangleTransforms) const;
}   // namespace ns_hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms_MethodAPPLY

// @f4 0x141f88e80  Havok/cloth/internal/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformOperatorCpu.cpp:122
#pragma push_macro("g_vectorfConstants")
namespace ns_hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms_MethodIGNORE {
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
class hclObjectSpaceMeshMeshDeformOperator : public hclOperator {
    unsigned m_inputBufferIdx, m_outputBufferIdx, m_scaleNormalBehaviour;
    hkArray<unsigned short> m_inputTrianglesSubset;
    template <class Method>
    void _buildTriangleTransforms(const hclBuffer &inputMesh, hkArray<hkMatrix4f> &triangleTransforms) const;
};

// src: PC_PDB_2019 0x141f88e80
template <>
void hclObjectSpaceMeshMeshDeformOperator::_buildTriangleTransforms<MethodIGNORE>(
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
}   // namespace ns_hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms_MethodIGNORE
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141f891f0  Havok/cloth/internal/cloth/operator/objectspacemeshmeshdeform/hclObjectSpaceMeshMeshDeformOperatorCpu.cpp:122
#pragma push_macro("g_vectorfConstants")
namespace ns_hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms_MethodINVERT {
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
class hclObjectSpaceMeshMeshDeformOperator : public hclOperator {
    unsigned m_inputBufferIdx, m_outputBufferIdx, m_scaleNormalBehaviour;
    hkArray<unsigned short> m_inputTrianglesSubset;
    template <class Method>
    void _buildTriangleTransforms(const hclBuffer &inputMesh, hkArray<hkMatrix4f> &triangleTransforms) const;
};

// src: PC_PDB_2019 0x141f891f0
template <>
void hclObjectSpaceMeshMeshDeformOperator::_buildTriangleTransforms<MethodINVERT>(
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
}   // namespace ns_hclObjectSpaceMeshMeshDeformOperator_buildTriangleTransforms_MethodINVERT
#pragma pop_macro("g_vectorfConstants")
