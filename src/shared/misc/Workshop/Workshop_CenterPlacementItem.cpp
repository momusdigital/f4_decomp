#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiTransform.h"
#include "Workshop_ContextData.h"
#include <xmmintrin.h>
namespace DirectX {
struct __declspec(align(16)) XMVECTORI32 {
    union {
        int i[4];
        __m128 v;
    };
    operator __m128() const { return v; }
};
extern const XMVECTORI32 g_XMMask3;
extern const XMVECTORI32 g_XMMaskW;
} // namespace DirectX

struct PackedRotation {
    __m128 row[3];

    __m128 rotate(__m128 v) const {
        // Q14: Broadcast the lanes and weight the basis in XYZ order.
        PackedRotation lanes;
        lanes.row[0] = _mm_shuffle_ps(v, v, 0x0);
        lanes.row[1] = _mm_shuffle_ps(v, v, 0x55);
        lanes.row[2] = _mm_shuffle_ps(v, v, 0xaa);
        PackedRotation weighted;
        weighted.row[0] = _mm_mul_ps(lanes.row[0], row[0]);
        weighted.row[1] = _mm_mul_ps(lanes.row[1], row[1]);
        weighted.row[2] = _mm_mul_ps(lanes.row[2], row[2]);
        return _mm_add_ps(_mm_add_ps(weighted.row[1], weighted.row[0]), weighted.row[2]);
    }
};

struct AffineMatrix {
    PackedRotation rotation;
    __m128 origin;
    __m128 vector() const { return origin; }
    void setVector(__m128 v) { origin = v; }
};

static inline __m128 Rotate(const NiMatrix3 &rotation, __m128 v) {
    __m128 y = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[1].m_pt), _mm_shuffle_ps(v, v, 0x55));
    __m128 x = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[0].m_pt), _mm_shuffle_ps(v, v, 0));
    __m128 z = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[2].m_pt), _mm_shuffle_ps(v, v, 0xaa));
    return _mm_add_ps(_mm_add_ps(x, y), z);
}

static inline AffineMatrix loadTransform(const NiTransform &src) {
    AffineMatrix value;
    value.rotation.row[0] = _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt);
    value.rotation.row[1] = _mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt);
    value.rotation.row[2] = _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt);
    value.setVector(_mm_load_ps(&src.m_Translate.x));
    return value;
}

static inline void storeTransform(NiTransform &dest, const AffineMatrix &src) {
    _mm_store_ps(dest.m_Rotate.m_pEntry[0].m_pt, src.rotation.row[0]);
    _mm_store_ps(dest.m_Rotate.m_pEntry[1].m_pt, src.rotation.row[1]);
    _mm_store_ps(dest.m_Rotate.m_pEntry[2].m_pt, src.rotation.row[2]);
    _mm_store_ps(&dest.m_Translate.x, src.vector());
}

static inline NiTransform Compose(const NiTransform &left, const NiTransform &right) {
    AffineMatrix product;
    __m128 origin = _mm_load_ps(&left.m_Translate.x);
    PackedRotation basis = loadTransform(left).rotation;
    PackedRotation input;
    input.row[0] = _mm_load_ps(right.m_Rotate.m_pEntry[0].m_pt);
    input.row[1] = _mm_load_ps(right.m_Rotate.m_pEntry[1].m_pt);
    product.rotation.row[0] = basis.rotate(input.row[0]);
    product.rotation.row[1] = basis.rotate(input.row[1]);
    input.row[2] = _mm_load_ps(right.m_Rotate.m_pEntry[2].m_pt);
    product.rotation.row[2] = basis.rotate(input.row[2]);
    __m128 position = _mm_load_ps(&right.m_Translate.x);
    __m128 rotated = Rotate(left.m_Rotate, position);
    __m128 factor = _mm_shuffle_ps(origin, origin, 0xff);
    __m128 translation = _mm_and_ps(origin, DirectX::g_XMMask3);
    __m128 w = _mm_and_ps(position, DirectX::g_XMMaskW);
    __m128 xyz = _mm_and_ps(rotated, DirectX::g_XMMask3);
    __m128 composed = _mm_or_ps(w, xyz);
    product.setVector(_mm_add_ps(_mm_mul_ps(composed, factor), translation));
    NiTransform result;
    result.m_fScale = 1.0f;
    storeTransform(result, product);
    return result;
}
static __forceinline void SetRow(NiPoint4 &row, float x, float y, float z, float w) {
    row.v.x = x;
    row.v.y = y;
    row.v.z = z;
    row.v.w = w;
}
static __forceinline void AssignTransform(NiTransform &dest, const AffineMatrix &src) {
    {
        const float *row = src.rotation.row[0].m128_f32;
        SetRow(dest.m_Rotate.m_pEntry[0], row[0], row[1], row[2], row[3]);
    }
    {
        const float *row = src.rotation.row[1].m128_f32;
        SetRow(dest.m_Rotate.m_pEntry[1], row[0], row[1], row[2], row[3]);
    }
    {
        const float *row = src.rotation.row[2].m128_f32;
        SetRow(dest.m_Rotate.m_pEntry[2], row[0], row[1], row[2], row[3]);
    }
    dest.m_Translate = NiPoint3(src.origin.m128_f32[0], src.origin.m128_f32[1], src.origin.m128_f32[2]);
    dest.m_fScale = src.origin.m128_f32[3];
}

extern NiPoint3 Workshop_ItemBoundOffset;
namespace Workshop {
// src: PC_PDB_2019 0x14020aae0
void CenterPlacementItem(const ContextData &arContext, NiPoint3 &arItemLoc, float &arfItemZRot,
                         float afRotationDelta) {
    float relativeAngle = arfItemZRot - arContext.fZAngle;
    NiMatrix3 boundRotation;
    boundRotation.FromEulerAnglesZXY(arfItemZRot, 0, 0);
    NiPoint3 offset = boundRotation * Workshop_ItemBoundOffset;
    NiTransform offsetTransf, offsetTransfInv;
    offsetTransf.m_fScale = 1.0f;
    offsetTransfInv.m_fScale = 1.0f;
    offsetTransf.MakeIdentity();
    offsetTransfInv.MakeIdentity();
    NiPoint3 inverted;
    inverted.x = -offset.x;
    offsetTransfInv.m_Translate.x = offset.x;
    inverted.y = -offset.y;
    offsetTransfInv.m_Translate.y = offset.y;
    inverted.z = -offset.z;
    offsetTransfInv.m_Translate.z = offset.z;
    offsetTransf.m_Translate.x = inverted.x;
    offsetTransf.m_Translate.y = inverted.y;
    offsetTransf.m_Translate.z = inverted.z;
    NiTransform rotTransf;
    rotTransf.m_fScale = 1.0f;
    rotTransf.MakeIdentity();
    rotTransf.m_Rotate.FromEulerAnglesZXY(afRotationDelta, 0, 0);
    NiTransform finalTransf;
    finalTransf.m_fScale = 1.0f;
    finalTransf.m_Translate.x = NiPoint3::ZERO.x;
    finalTransf.m_Translate.y = NiPoint3::ZERO.y;
    finalTransf.m_Translate.z = NiPoint3::ZERO.z;
    finalTransf.m_Rotate.FromEulerAnglesZXY(relativeAngle, 0, 0);
    finalTransf.m_fScale = 1.0f;
    AssignTransform(finalTransf, loadTransform(Compose(Compose(Compose(offsetTransfInv, rotTransf), offsetTransf),
                                                       finalTransf)));
    NiPoint3 finalRotEuler;
    finalTransf.m_Rotate.ToEulerAnglesZXY(finalRotEuler.z, finalRotEuler.x, finalRotEuler.y);
    arItemLoc.x += finalTransf.m_Translate.x;
    arItemLoc.y += finalTransf.m_Translate.y;
    arItemLoc.z += finalTransf.m_Translate.z;
    arfItemZRot = finalRotEuler.z + arContext.fZAngle;
}
} // namespace Workshop
