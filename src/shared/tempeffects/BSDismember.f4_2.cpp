// Functions of shared/tempeffects/BSDismember in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stddef.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "types/BSGeometrySegmentData.h"

// @f4 0x1402accb0  shared/tempeffects/BSDismember.cpp:543
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
#define NIPOINT4_SPECIAL_MEMBERS

extern __declspec(align(16)) const float DirectX_g_XMIdentityR3[4];
extern const __m128 DirectX_g_XMOne;

#define NIPOINT3A_SPECIAL_MEMBERS

static __forceinline void Invert(const NiTransform &source, NiTransform &dest) {
    __m128 x = _mm_load_ps(source.m_Rotate.m_pEntry[0].m_pt);
    __m128 y = _mm_load_ps(source.m_Rotate.m_pEntry[1].m_pt);
    __m128 z = _mm_load_ps(source.m_Rotate.m_pEntry[2].m_pt);
    __m128 w = _mm_load_ps(DirectX_g_XMIdentityR3);
    const __m128 xy = _mm_shuffle_ps(x, y, 0x44);
    const __m128 xyHigh = _mm_shuffle_ps(x, y, 0xee);
    const __m128 zw = _mm_shuffle_ps(z, w, 0x44);
    __m128 translation = _mm_load_ps(&source.m_Translate.x);
    x = _mm_shuffle_ps(xy, zw, 0x88);
    y = _mm_shuffle_ps(xy, zw, 0xdd);
    const __m128 zwHigh = _mm_shuffle_ps(z, w, 0xee);
    z = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
    __m128 scale = _mm_div_ps(DirectX_g_XMOne, _mm_shuffle_ps(translation, translation, 0xff));
    translation = _mm_sub_ps(_mm_setzero_ps(), translation);
    translation =
        _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(translation, translation, 0xaa), z),
                   _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(translation, translation, 0), x),
                              _mm_mul_ps(_mm_shuffle_ps(translation, translation, 0x55), y)));
    __m128 inv = _mm_mul_ps(translation, scale);
    // Store the reciprocal scale in the W component.
    inv = _mm_shuffle_ps(inv, inv, 0x27);
    inv = _mm_move_ss(inv, scale);
    inv = _mm_shuffle_ps(inv, inv, 0x27);
    _mm_store_ps(dest.m_Rotate.m_pEntry[0].m_pt, x);
    _mm_store_ps(dest.m_Rotate.m_pEntry[1].m_pt, y);
    _mm_store_ps(dest.m_Rotate.m_pEntry[2].m_pt, z);
    _mm_store_ps(&dest.m_Translate.x, inv);
}

static inline void CopyRotation(NiMatrix3& dst, const NiMatrix3& src) {
    _mm_store_ps(dst.m_pEntry[0].m_pt, _mm_load_ps(src.m_pEntry[0].m_pt));
    _mm_store_ps(dst.m_pEntry[1].m_pt, _mm_load_ps(src.m_pEntry[1].m_pt));
    _mm_store_ps(dst.m_pEntry[2].m_pt, _mm_load_ps(src.m_pEntry[2].m_pt));
}

static inline __m128 Rotate(const NiTransform &transform, __m128 p) {
    __m128 x = _mm_mul_ps(_mm_load_ps(transform.m_Rotate.m_pEntry[0].m_pt), _mm_shuffle_ps(p, p, 0));
    __m128 y = _mm_mul_ps(_mm_load_ps(transform.m_Rotate.m_pEntry[1].m_pt), _mm_shuffle_ps(p, p, 0x55));
    __m128 z = _mm_mul_ps(_mm_load_ps(transform.m_Rotate.m_pEntry[2].m_pt), _mm_shuffle_ps(p, p, 0xaa));
    return _mm_add_ps(_mm_add_ps(x, y), z);
}

static inline __m128 TransformPosition(const NiTransform &transform, __m128 p) {
    const __m128 *axis = reinterpret_cast<const __m128*>(transform.m_Rotate.m_pEntry);
    __m128 x = _mm_mul_ps(axis[0], _mm_shuffle_ps(p, p, 0));
    __m128 y = _mm_mul_ps(axis[1], _mm_shuffle_ps(p, p, 0x55));
    __m128 z = _mm_mul_ps(axis[2], _mm_shuffle_ps(p, p, 0xaa));
    __m128 r = _mm_add_ps(_mm_add_ps(x, y), z);
    __m128 origin = _mm_load_ps(&transform.m_Translate.x);
    __m128 factor = _mm_shuffle_ps(origin, origin, 0xff);
    return _mm_add_ps(_mm_mul_ps(r, factor), origin);
}


namespace BSGraphics {
class VertexBuffer;
class StructuredBuffer;
class IndexBuffer;
class Renderer {
public:
    VertexBuffer *CreateVertexBuffer(unsigned &, void *, unsigned, unsigned __int64);
    StructuredBuffer *CreateStructuredBuffer(unsigned, unsigned, bool, bool, const void *, bool, bool);
    IndexBuffer *CreateIndexBuffer(unsigned, const unsigned short *);
};
bool EnableBypassHeap(bool);
} // namespace BSGraphics
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern "C" void *memset(void *, int, size_t);

namespace BSSkin {
class Instance {
public:
    char bonesAndLock[0x60];
    NiTransform kPivotOriginOffset;
};
}

class BSGeometry : public NiRefObject {
public:
    char sceneObjectBoundsAndProperties[0x140 - sizeof(NiRefObject)];
    BSSkin::Instance *spSkinInstance;
    void *pRendererData;
    unsigned __int64 uiVertexDesc;
    unsigned char ucType;
    bool Registered;
    unsigned __int64 GetVertexDesc() const;
};

class BSSubIndexTriShape : public BSGeometry {
public:
    unsigned TriangleCount;
    unsigned short VertexCount;
    char triangleData[10];
    BSGeometrySegmentData *spSegmentData;
    BSGraphics::IndexBuffer *pCustomIndexBuffer;
    unsigned uiNumCustomIndices;

    // These two virtual queries bracket one other shape operation.
    struct Operations {
        void (*baseOperations[59])();
        BSGeometrySegmentData *(*getSegmentData)(BSSubIndexTriShape *);
        void (*segmentOperation)();
        BSGraphics::IndexBuffer *(*getCustomIndexBuffer)(BSSubIndexTriShape *);
    };

    const Operations& operations() const {
        return **reinterpret_cast<const Operations* const*>(this);
    }
    BSGeometrySegmentData *GetSegmentData() {
        return operations().getSegmentData(this);
    }
    BSGraphics::IndexBuffer *GetCustomIndexBuffer() {
        return operations().getCustomIndexBuffer(this);
    }
};

namespace BSDismember {

struct __declspec(align(16)) DismemberOutput {
    NiPoint3A MinExtents;
    NiPoint3A MaxExtents;
    unsigned IndexBufferSize[4];
    unsigned IndexBufferSize2[4];
    unsigned BoneUsage[8];
    unsigned VertexBufferSize;
    void init() {
        MinExtents.x = 3.402823466e+38f;
        MinExtents.y = 3.402823466e+38f;
        MinExtents.z = 3.402823466e+38f;
        MaxExtents.x = -3.402823466e+38f;
        MaxExtents.y = -3.402823466e+38f;
        MaxExtents.z = -3.402823466e+38f;
        BoneUsage[7] = 0;
        VertexBufferSize = 0;
        IndexBufferSize[0] = 0;
        IndexBufferSize[1] = 0;
        IndexBufferSize[2] = 0;
        IndexBufferSize[3] = 0;
        IndexBufferSize2[0] = 0;
        IndexBufferSize2[1] = 0;
        IndexBufferSize2[2] = 0;
        IndexBufferSize2[3] = 0xff;
        BoneUsage[0] = 0;
        BoneUsage[1] = 0;
        BoneUsage[2] = 0;
        BoneUsage[3] = 0;
        BoneUsage[4] = 0;
        BoneUsage[5] = 0;
        BoneUsage[6] = 0;
    }
};

struct DismemberCSData {
    NiPoint3A RefPoseBinormal;
    NiPoint3A RefPoseTangent;
    NiTransform RefPose;
    DismemberOutput DismembermentComputeOutput;
    unsigned OriginalStride;
    unsigned NewStride;
    unsigned __int64 OriginalVertexDesc;
    unsigned __int64 NewVertexDesc;
    unsigned CreatedVertexBufferSize;
    BSGraphics::VertexBuffer *pNewVertexBuffer;
    unsigned NewVertexBufferSize;
    BSGraphics::StructuredBuffer *pOutputStructuredBuffer;
    BSGraphics::IndexBuffer *pNewBodyIndexBuffer;
    unsigned NewBodyIndexBufferSize;
    BSGraphics::IndexBuffer *pNewLimbIndexBuffer;
    unsigned NewLimbIndexBufferSize;
    unsigned NewSubsegmentBufferSize;
    BSGraphics::IndexBuffer *pNewStumpIndexBuffer;
    BSGraphics::IndexBuffer *pNewLimbStumpIndexBuffer;
    BSGraphics::IndexBuffer *pNewBodyMeatCuffIndexBuffer;
    BSGraphics::IndexBuffer *pNewLimbMeatCuffIndexBuffer;
    NiTransform SharedXForm;
    NiTransform OriginOffset;
    __m128 CutPos;
    __m128 CutNormal;
    // Expand the intrusive pointer here. Its store precedes the translation copy,
    // and its reference count increases after the origin scale is set.
    BSSubIndexTriShape *pOriginalTri;
    unsigned SegmentId;

    DismemberCSData(BSSubIndexTriShape *apTri, const __m128 &arCutPos, const __m128 &arCutNormal,
                    const NiTransform &arSharedXForm, const NiTransform &arReferencePose,
                    unsigned aSegmentId);
};

// src: PC_PDB_2019 0x1402accb0
DismemberCSData::DismemberCSData(BSSubIndexTriShape *apTri, const __m128 &arCutPos,
                                 const __m128 &arCutNormal, const NiTransform &arSharedXForm,
                                 const NiTransform &arReferencePose, unsigned aSegmentId) {
    CopyRotation(RefPose.m_Rotate, arReferencePose.m_Rotate);
    RefPose.m_fScale = 1.0f;
    _mm_store_ps(&RefPose.m_Translate.x, _mm_load_ps(&arReferencePose.m_Translate.x));
    DismembermentComputeOutput.init();
    CopyRotation(SharedXForm.m_Rotate, arSharedXForm.m_Rotate);
    SharedXForm.m_fScale = 1.0f;
    __m128 sharedVector = _mm_load_ps(&arSharedXForm.m_Translate.x);
    pOriginalTri = apTri;
    _mm_store_ps(&SharedXForm.m_Translate.x, sharedVector);
    OriginOffset.m_fScale = 1.0f;
    if (apTri)
        apTri->IncRefCount();
    SegmentId = aSegmentId;

    NiTransform invOriginOffset;
    invOriginOffset.m_fScale = 1.0f;
    const NiTransform &src = pOriginalTri->spSkinInstance->kPivotOriginOffset;
    OriginOffset.m_Rotate = src.m_Rotate;
    OriginOffset.m_Translate = src.m_Translate;
    OriginOffset.m_fScale = src.m_fScale;
    Invert(OriginOffset, invOriginOffset);
    _mm_store_ps(CutPos.m128_f32, TransformPosition(invOriginOffset, _mm_load_ps(arCutPos.m128_f32)));
    _mm_store_ps(CutNormal.m128_f32, Rotate(invOriginOffset, _mm_load_ps(arCutNormal.m128_f32)));

    RefPoseBinormal.x = RefPose.m_Rotate.m_pEntry[0].m_pt[1];
    RefPoseBinormal.y = RefPose.m_Rotate.m_pEntry[1].m_pt[1];
    RefPoseBinormal.z = RefPose.m_Rotate.m_pEntry[2].m_pt[1];
    RefPoseTangent.x = RefPose.m_Rotate.m_pEntry[0].m_pt[2];
    RefPoseTangent.y = RefPose.m_Rotate.m_pEntry[1].m_pt[2];
    RefPoseTangent.z = RefPose.m_Rotate.m_pEntry[2].m_pt[2];
    _mm_store_ps(&RefPoseBinormal.x, Rotate(invOriginOffset, _mm_load_ps(&RefPoseBinormal.x)));
    _mm_store_ps(&RefPoseTangent.x, Rotate(invOriginOffset, _mm_load_ps(&RefPoseTangent.x)));

    OriginalVertexDesc = pOriginalTri->GetVertexDesc();
    OriginalStride = static_cast<unsigned>(OriginalVertexDesc << 2) & 0x3c;
    NewStride = OriginalStride + 4;
    NewVertexDesc = (OriginalVertexDesc & 0xffffff0ffffffff0ull) |
                    ((static_cast<unsigned __int64>(NewStride) | 0x40000000000000ull) >> 2) |
                    (static_cast<unsigned __int64>(OriginalStride) << 34);

    BSGeometrySegmentData *segData = pOriginalTri->GetSegmentData();
    NewLimbIndexBufferSize = 0;
    NewSubsegmentBufferSize = 0;
    bool prevBypass = BSGraphics::EnableBypassHeap(true);
    if (segData->GetSubSegmentCount(SegmentId) != 0) {
        for (unsigned i = 0; i < segData->GetSubSegmentCount(SegmentId); ++i)
            NewLimbIndexBufferSize += segData->GetNumPrimitives(SegmentId, i) * 3;
    } else {
        NewLimbIndexBufferSize = segData->GetNumPrimitives(SegmentId, 0xff) * 3;
    }
    CreatedVertexBufferSize = NewLimbIndexBufferSize * 2;
    NewSubsegmentBufferSize = NewLimbIndexBufferSize * 4;
    NewLimbIndexBufferSize = NewLimbIndexBufferSize * 2;
    unsigned vertexBufferDataSize = CreatedVertexBufferSize * NewStride;
    pNewVertexBuffer =
        BSGraphics_gRenderer.CreateVertexBuffer(vertexBufferDataSize, 0, NewStride, NewVertexDesc);
    pOutputStructuredBuffer = BSGraphics_gRenderer.CreateStructuredBuffer(
        0x70, 1, true, true, &DismembermentComputeOutput, false, false);

    if (pOriginalTri->GetCustomIndexBuffer())
        NewBodyIndexBufferSize = pOriginalTri->uiNumCustomIndices;
    else
        NewBodyIndexBufferSize = pOriginalTri->TriangleCount * 3;

    unsigned bodySize = (NewBodyIndexBufferSize * 2 + 3) & ~3u;
    MemoryManager::AutoScrapBuffer tmpBodyBuffer(bodySize, 16);
    memset(tmpBodyBuffer.pPtr, 0, bodySize);
    pNewBodyIndexBuffer = BSGraphics_gRenderer.CreateIndexBuffer(
        NewBodyIndexBufferSize, reinterpret_cast<const unsigned short *>(tmpBodyBuffer.pPtr));

    unsigned limbSize = (NewLimbIndexBufferSize * 2 + 3) & ~3u;
    MemoryManager::AutoScrapBuffer tmpLimbBuffer(limbSize, 16);
    memset(tmpLimbBuffer.pPtr, 0, limbSize);
    pNewLimbIndexBuffer = BSGraphics_gRenderer.CreateIndexBuffer(
        NewLimbIndexBufferSize, reinterpret_cast<const unsigned short *>(tmpLimbBuffer.pPtr));

    unsigned subsegmentSize = (NewSubsegmentBufferSize * 2 + 3) & ~3u;
    MemoryManager::AutoScrapBuffer tmpSubsegmentBuffer(subsegmentSize, 16);
    memset(tmpSubsegmentBuffer.pPtr, 0, subsegmentSize);
    pNewBodyMeatCuffIndexBuffer = BSGraphics_gRenderer.CreateIndexBuffer(NewSubsegmentBufferSize,
        reinterpret_cast<const unsigned short *>(tmpSubsegmentBuffer.pPtr));
    pNewLimbMeatCuffIndexBuffer = BSGraphics_gRenderer.CreateIndexBuffer(NewSubsegmentBufferSize,
        reinterpret_cast<const unsigned short *>(tmpSubsegmentBuffer.pPtr));
    pNewLimbStumpIndexBuffer = BSGraphics_gRenderer.CreateIndexBuffer(NewSubsegmentBufferSize,
        reinterpret_cast<const unsigned short *>(tmpSubsegmentBuffer.pPtr));
    pNewStumpIndexBuffer = BSGraphics_gRenderer.CreateIndexBuffer(NewSubsegmentBufferSize,
        reinterpret_cast<const unsigned short *>(tmpSubsegmentBuffer.pPtr));
    BSGraphics::EnableBypassHeap(prevBypass);
}

} // namespace BSDismember
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
