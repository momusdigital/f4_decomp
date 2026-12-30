#define NDEBUG
#define BS_USE_DIRECTX_MATH
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include "NiExtraData.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"

#include "NiPointer.h"
#include <DirectXMath.h>
#include <DirectXPackedVector.h>
#include "shared/NiTFlags.h"
#include "shared/NiColorA.h"
#include "shared/NiTNewInterface.h"
#include "shared/NiTArray.h"
#include "shared/NiTObjectArray.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiBinaryExtraData.h"
#include "NiObjectNET.h"
#include "types/NiNode.h"
#include "types/NiCollisionObject.h"
#include "NiAVObject.h"
#include "types/NiProperty.h"
#include "types/BSGeometry.h"
#include "types/BSTriShape.h"
#include "types/NiParticleSystem.h"
#include "types/NiPSysModifier.h"
#include "types/NiPSysEmitter.h"
#include "types/NiGeometry.h"


namespace BSSkin { class Instance; }
class NiPSysMeshEmitter : public NiPSysEmitter
{
protected:
    void RecomputeCDFs();
public:
    // PDB names and32-bit field storage; exact underlying signedness inferred.
    enum InitialVelocityType : int;
    enum MeshEmissionType : int;
    BSTArray<float, BSTArrayHeapAllocator> GeomAreaCDF;
    BSTArray<BSTArray<float, BSTArrayHeapAllocator>, BSTArrayHeapAllocator> TriangleAreaCDF;
    bool bGeomListChanged;
    float fSurfaceArea;
    bool bUseEmitterSizeAdjustments;
    NiTObjectArray<NiPointer<BSTriShape> > m_kGeomEmitterArray;
    NiTObjectArray<NiPointer<NiGeometry> > m_kNiGeomEmitterArray;
    InitialVelocityType m_eInitVelocityType;
    MeshEmissionType m_eEmissionType;
    // The owning layout places this real aligned point at 0xf0.
    __declspec(align(16)) NiPoint3A m_kEmitAxis;
};

extern BSFixedString BSPositionData_TagS;
extern const __m128 DirectX_g_XMInfinity;
extern const char str_NiPSysMeshEmitter_RecomputeCDFs_Geometry[];
namespace BSCoreMessage { void Assert(const char* apMessage, ...); }

// Existing member ABIs whose declarations are not in the generic shared array header.
bool BSTArray_float_BSTArrayHeapAllocator_SetSize(BSTArray<float, BSTArrayHeapAllocator>*, unsigned int);
bool BSTArray_SetSize_float(BSTArray<BSTArray<float, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>*, unsigned int);

namespace {
// Q14: the three half-float components of a position written into a 16-byte aligned point
void ConvertHALFToVector(DirectX::XMFLOAT4A& aPoint, const unsigned short* apHalfs)
{
    using DirectX::PackedVector::XMConvertHalfToFloat;
    aPoint.x = XMConvertHalfToFloat(apHalfs[0]);
    aPoint.y = XMConvertHalfToFloat(apHalfs[1]);
    aPoint.z = XMConvertHalfToFloat(apHalfs[2]);
}

// Q14: the length of a SIMD point, zero when infinite
inline float LengthXM(const __m128& aXM)
{
    __m128 length = DirectX::XMVector3Length(aXM);
    return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(length, DirectX_g_XMInfinity), length));
}

// Q14: the float array's inline SetSize (clear when empty, grow through the heap allocator)
void ResizeTriangleCDF(BSTArray<float, BSTArrayHeapAllocator>& array, unsigned int count)
{
    if (count == 0)
    {
        if (array.QBuffer()) array.size = 0;
    }
    else if (count != array.size && count > array.capacity)
    {
        bool allocated;
        if (array.capacity == 0)
            allocated = array.Allocate(count, sizeof(float));
        else
            allocated = array.Reallocate(count, array.size, 0, 0, sizeof(float));
        if (!allocated) return;
    }
    array.size = count;
}
// Q14: the float array's element access through its buffer
float& CDFItem(BSTArray<float, BSTArrayHeapAllocator>& array, unsigned int index)
{
    return static_cast<float*>(array.QBuffer())[index];
}
}

static_assert(sizeof(NiObjectNET) == 40 && sizeof(NiAVObject) == 288
              && sizeof(BSGeometry) == 352 && sizeof(BSTriShape) == 368, "PDB scene layouts");
static_assert(sizeof(NiPSysModifier) == 48 && sizeof(NiPSysEmitter) == 112
              && sizeof(NiPSysMeshEmitter) == 256, "PDB emitter layouts");

// src: PC_PDB_2019 0x141c5a0e0
void NiPSysMeshEmitter::RecomputeCDFs()
{
    using namespace DirectX;
    unsigned int geometryCount = m_kGeomEmitterArray.m_usSize;
    if (TriangleAreaCDF.size < geometryCount)
        BSTArray_SetSize_float(&TriangleAreaCDF, geometryCount);
    for (unsigned int i = 0; i < geometryCount; ++i)
    {
        BSTriShape* shape = m_kGeomEmitterArray.m_pBase[i];
        const unsigned int triangleCount = shape->TriangleCount;
        BSTArray<float, BSTArrayHeapAllocator>& cdf =
            static_cast<BSTArray<float, BSTArrayHeapAllocator>*>(TriangleAreaCDF.QBuffer())[i];
        ResizeTriangleCDF(cdf, triangleCount);
        const unsigned int vertexCount = shape->VertexCount;
        const NiBinaryExtraData* extra = static_cast<const NiBinaryExtraData*>(
            shape->GetExtraData(BSPositionData_TagS));
        if (!extra)
        {
            BSCoreMessage::Assert(str_NiPSysMeshEmitter_RecomputeCDFs_Geometry, shape, shape->m_kName.QString());
            memset(cdf.QBuffer(), 0, cdf.size * sizeof(float));
        }
        else
        {
            const unsigned short* positions = reinterpret_cast<const unsigned short*>(extra->m_pcBinaryData);
            const float scale = shape->m_kWorld.m_fScale;
            const unsigned short* normals = positions + vertexCount * 3;
            for (unsigned int j = 0; j < triangleCount; ++j)
            {
                const unsigned short* indices = normals + vertexCount * 3;
                // Q14: the triangle's first index as a 64-bit offset
                const size_t k = j * 3;
                const unsigned int i0 = indices[k];
                const unsigned int i1 = indices[k + 1];
                const unsigned int i2 = indices[k + 2];
                XMFLOAT4A vertex0, vertex1, vertex2;
                ConvertHALFToVector(vertex0, positions + i0 * 3u);
                ConvertHALFToVector(vertex1, positions + i1 * 3u);
                ConvertHALFToVector(vertex2, positions + i2 * 3u);
                XMVECTOR normal = XMVector3Cross(XMVectorSubtract(XMLoadFloat4A(&vertex1), XMLoadFloat4A(&vertex0)), XMVectorSubtract(XMLoadFloat4A(&vertex2), XMLoadFloat4A(&vertex0)));
                static_cast<float*>(cdf.QBuffer())[j] = LengthXM(normal) * scale;


            }
            for (unsigned int j = 1; j < triangleCount; ++j)
                CDFItem(cdf, j) += CDFItem(cdf, j - 1);
        }
    }
    geometryCount = m_kGeomEmitterArray.m_usSize;
    if (GeomAreaCDF.size < geometryCount)
        BSTArray_float_BSTArrayHeapAllocator_SetSize(&GeomAreaCDF, geometryCount);
    fSurfaceArea = 0.0f;
    for (unsigned int i = 0; i < geometryCount; ++i)
    {
        BSTArray<float, BSTArrayHeapAllocator>& cdf =
            static_cast<BSTArray<float, BSTArrayHeapAllocator>*>(TriangleAreaCDF.QBuffer())[i];
        const float area = CDFItem(cdf, cdf.size - 1);
        fSurfaceArea += area;
        CDFItem(GeomAreaCDF, i) = area;
    }
    for (unsigned int i = 1; i < geometryCount; ++i)
        CDFItem(GeomAreaCDF, i) += CDFItem(GeomAreaCDF, i - 1);
    for (unsigned int i = 0; i < geometryCount; ++i)
        CDFItem(GeomAreaCDF, i) = CDFItem(GeomAreaCDF, i) / fSurfaceArea;
    for (unsigned int i = 0; i < geometryCount; ++i)
    {
        const BSTriShape* shape = m_kGeomEmitterArray.m_pBase[i];
        const unsigned int triangleCount = shape->TriangleCount;
        BSTArray<float, BSTArrayHeapAllocator>& cdf =
            static_cast<BSTArray<float, BSTArrayHeapAllocator>*>(TriangleAreaCDF.QBuffer())[i];
        const float area = CDFItem(cdf, cdf.size - 1);
        for (unsigned int j = 0; j < triangleCount; ++j)

            CDFItem(cdf, j) *= (1.0f / area);


    }
}
