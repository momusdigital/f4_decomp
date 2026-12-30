#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include <emmintrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiPointer.h"
#include "NiObjectNET.h"
#include "shared/NiTFlags.h"
#include "NiAVObject.h"
#include "types/NiCollisionObject.h"
#include "types/BSGeometry.h"
#include "types/BSTriShape.h"
#include "types/NiTimeController.h"
#include "types/NiProperty.h"
#include "types/NiNode.h"

class NiExtraDataContainer;
namespace BSSkin { class Instance; }
namespace BSTextureArray { class StaticTexture; }
namespace BSGraphics { class StructuredBuffer; class Texture; }
namespace BSCombinedTriShapeUtil { class CombineObjectsMaterialHandle; }
template<class T0> struct BSTSmartPointerIntrusiveRefCount;


template<class T0, template<class> class T1> class BSTSmartPointer
{
public:
    T0* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int uiIndex) { return static_cast<T*>(Allocator::QBuffer())[uiIndex]; }
};








class BSCombinedTriShape : public BSTriShape
{
public:
    class TextureFileNameArray;

    class WorldData
    {
    public:
        NiTransform NiLocalTransform;
        NiTransform CachedParentWorldTransform;
        NiTransform CachedParentPreviousWorldTransform;
        NiBound WorldBound;
        NiBound ModelBound;
        const NiNode* pParentNode;
    };

    class CombinedData
    {
    public:
        float WorldData[24];
        float CubeMapIndex;
    };

    void UpdateCPUWorldBuffer();

    BSTSmartPointer<TextureFileNameArray, BSTSmartPointerIntrusiveRefCount> pTextureFileNames[5];
    NiPointer<BSTextureArray::StaticTexture> pStaticTextures[5];
    BSTArray<WorldData, BSTArrayHeapAllocator> WorldDatas;
    CombinedData* pCombinedData;
    BSGraphics::StructuredBuffer* pDynamicData;
    BSGraphics::StructuredBuffer* pMaterialData;
    BSCombinedTriShapeUtil::CombineObjectsMaterialHandle* pLocalMaterialData;
    unsigned int uiNumObjects;
    unsigned int uiMaterialSize;
    BSTArray<BSGraphics::Texture*, BSTArrayHeapAllocator> EnvMapArray;
};

// Q14: the engine's NiPoint4 row copy forwards to its by-value Set; the shared NiPoint4 does not declare either yet
inline void SetRow(NiPoint4& kRow, float fX, float fY, float fZ, float fW)
{
    kRow.v.x = fX;
    kRow.v.y = fY;
    kRow.v.z = fZ;
    kRow.v.w = fW;
}

// Q14: the engine's NiPoint4 assignment: a by-value Set of the source's four components
inline void AssignRow(NiPoint4& kDest, const NiPoint4& kSrc)
{
    SetRow(kDest, kSrc.v.x, kSrc.v.y, kSrc.v.z, kSrc.v.w);
}
// Q14: NiTransform's member-wise assignment through the row copy
inline void AssignTransform(NiTransform& kDest, const NiTransform& kSrc)
{
    for (int r = 0; r < 3; ++r)
        AssignRow(kDest.m_Rotate.m_pEntry[r], kSrc.m_Rotate.m_pEntry[r]);
    kDest.m_Translate = kSrc.m_Translate;
    kDest.m_fScale = kSrc.m_fScale;
}
// Q14: stand-in body for NiTransform::operator* (0x1401a0d00), written with SSE rows as the game's copy is: each row of
// the result is the matching row of the argument applied to this transform's rows; the translation is this rotation
// applied to the argument's translation, scaled by this scale, plus this translation
NiTransform NiTransform::operator*(const NiTransform& xform) const
{
    NiTransform kRes;
    __m128 kRow0 = _mm_load_ps(m_Rotate.m_pEntry[0].m_pt);
    __m128 kRow1 = _mm_load_ps(m_Rotate.m_pEntry[1].m_pt);
    __m128 kRow2 = _mm_load_ps(m_Rotate.m_pEntry[2].m_pt);
    __m128 kThisTS = _mm_load_ps(&m_Translate.x);
    __m128 kIn0 = _mm_load_ps(xform.m_Rotate.m_pEntry[0].m_pt);
    __m128 kIn1 = _mm_load_ps(xform.m_Rotate.m_pEntry[1].m_pt);
    __m128 kIn2 = _mm_load_ps(xform.m_Rotate.m_pEntry[2].m_pt);
    __m128 kInTS = _mm_load_ps(&xform.m_Translate.x);
    __m128 kOut0 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(kIn0, kIn0, 0x00), kRow0), _mm_mul_ps(_mm_shuffle_ps(kIn0, kIn0, 0x55), kRow1)), _mm_mul_ps(_mm_shuffle_ps(kIn0, kIn0, 0xaa), kRow2));
    __m128 kOut1 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(kIn1, kIn1, 0x00), kRow0), _mm_mul_ps(_mm_shuffle_ps(kIn1, kIn1, 0x55), kRow1)), _mm_mul_ps(_mm_shuffle_ps(kIn1, kIn1, 0xaa), kRow2));
    __m128 kOut2 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(kIn2, kIn2, 0x00), kRow0), _mm_mul_ps(_mm_shuffle_ps(kIn2, kIn2, 0x55), kRow1)), _mm_mul_ps(_mm_shuffle_ps(kIn2, kIn2, 0xaa), kRow2));
    __m128 kOut3 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(kInTS, kInTS, 0x00), kRow0), _mm_mul_ps(_mm_shuffle_ps(kInTS, kInTS, 0x55), kRow1)), _mm_mul_ps(_mm_shuffle_ps(kInTS, kInTS, 0xaa), kRow2));
    __m128 kScale = _mm_shuffle_ps(kThisTS, kThisTS, 0xff);
    kOut3 = _mm_add_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(kOut3, _mm_castsi128_ps(_mm_set_epi32(0, -1, -1, -1))), _mm_and_ps(kInTS, _mm_castsi128_ps(_mm_set_epi32(-1, 0, 0, 0)))), kScale), _mm_and_ps(kThisTS, _mm_castsi128_ps(_mm_set_epi32(0, -1, -1, -1))));
    _mm_store_ps(kRes.m_Rotate.m_pEntry[0].m_pt, kOut0);
    _mm_store_ps(kRes.m_Rotate.m_pEntry[1].m_pt, kOut1);
    _mm_store_ps(kRes.m_Rotate.m_pEntry[2].m_pt, kOut2);
    _mm_store_ps(&kRes.m_Translate.x, kOut3);
    return kRes;
}
// Q14: one row of the combined data, written from its four values; the row pointer advances past the row
inline void SetDataRow(float*& pRow, float fX, float fY, float fZ, float fW)
{
    *pRow++ = fX;
    *pRow++ = fY;
    *pRow++ = fZ;
    *pRow++ = fW;
}
// src: PC_PDB_2019 0x141d008c0
void BSCombinedTriShape::UpdateCPUWorldBuffer()
{
    for (unsigned int i = 0; i < uiNumObjects; ++i)
    {
        const NiNode* pParent = WorldDatas[i].pParentNode;
        NiTransform worldTransform = pParent->m_kWorld * WorldDatas[i].NiLocalTransform;
        NiTransform previousWorldTransform = WorldDatas[i].CachedParentWorldTransform * WorldDatas[i].NiLocalTransform;
        AssignTransform(WorldDatas[i].CachedParentWorldTransform, pParent->m_kWorld);
        AssignTransform(WorldDatas[i].CachedParentPreviousWorldTransform, previousWorldTransform);

        // Q14: the current transform's rows go through the advancing row writer, the previous transform's rows are
        // indexed from where it stops
        float* pOut = pCombinedData[i].WorldData;
        SetDataRow(pOut, worldTransform.m_Rotate.m_pEntry[0].v.x * worldTransform.m_fScale, worldTransform.m_Rotate.m_pEntry[1].v.x * worldTransform.m_fScale, worldTransform.m_Rotate.m_pEntry[2].v.x * worldTransform.m_fScale, worldTransform.m_Translate.x);
        SetDataRow(pOut, worldTransform.m_Rotate.m_pEntry[0].v.y * worldTransform.m_fScale, worldTransform.m_Rotate.m_pEntry[1].v.y * worldTransform.m_fScale, worldTransform.m_Rotate.m_pEntry[2].v.y * worldTransform.m_fScale, worldTransform.m_Translate.y);
        SetDataRow(pOut, worldTransform.m_Rotate.m_pEntry[0].v.z * worldTransform.m_fScale, worldTransform.m_Rotate.m_pEntry[1].v.z * worldTransform.m_fScale, worldTransform.m_Rotate.m_pEntry[2].v.z * worldTransform.m_fScale, worldTransform.m_Translate.z);
        pOut[0] = previousWorldTransform.m_Rotate.m_pEntry[0].v.x * previousWorldTransform.m_fScale;
        pOut[1] = previousWorldTransform.m_Rotate.m_pEntry[1].v.x * previousWorldTransform.m_fScale;
        pOut[2] = previousWorldTransform.m_Rotate.m_pEntry[2].v.x * previousWorldTransform.m_fScale;
        pOut[3] = previousWorldTransform.m_Translate.x;
        pOut[4] = previousWorldTransform.m_Rotate.m_pEntry[0].v.y * previousWorldTransform.m_fScale;
        pOut[5] = previousWorldTransform.m_Rotate.m_pEntry[1].v.y * previousWorldTransform.m_fScale;
        pOut[6] = previousWorldTransform.m_Rotate.m_pEntry[2].v.y * previousWorldTransform.m_fScale;
        pOut[7] = previousWorldTransform.m_Translate.y;
        pOut[8] = previousWorldTransform.m_Rotate.m_pEntry[0].v.z * previousWorldTransform.m_fScale;
        pOut[9] = previousWorldTransform.m_Rotate.m_pEntry[1].v.z * previousWorldTransform.m_fScale;
        pOut[10] = previousWorldTransform.m_Rotate.m_pEntry[2].v.z * previousWorldTransform.m_fScale;
        pOut[11] = previousWorldTransform.m_Translate.z;
    }
}
