#include "NiTransform.h"
#include <xmmintrin.h>

extern __declspec(align(16)) const float DirectX_g_XMIdentityR3[4];

// Q14: Weight the first row in X, Y order and the remaining rows in Y, X order.
template <int first, int second>
static inline __m128 rotateRow(const NiMatrix3 &world, __m128 row) {
    NiMatrix3 weighted;
    _mm_store_ps(weighted.m_pEntry[first].m_pt,
                 _mm_mul_ps(_mm_load_ps(world.m_pEntry[first].m_pt), _mm_shuffle_ps(row, row, 0x55 * first)));
    _mm_store_ps(weighted.m_pEntry[second].m_pt,
                 _mm_mul_ps(_mm_load_ps(world.m_pEntry[second].m_pt), _mm_shuffle_ps(row, row, 0x55 * second)));
    _mm_store_ps(weighted.m_pEntry[2].m_pt,
                 _mm_mul_ps(_mm_load_ps(world.m_pEntry[2].m_pt), _mm_shuffle_ps(row, row, 0xaa)));
    return _mm_add_ps(_mm_add_ps(_mm_load_ps(weighted.m_pEntry[0].m_pt),
                                 _mm_load_ps(weighted.m_pEntry[1].m_pt)),
                      _mm_load_ps(weighted.m_pEntry[2].m_pt));
}

inline NiMatrix3 NiMatrix3::operator*(const NiMatrix3 &rhs) const {
    NiMatrix3 product;
    _mm_store_ps(product.m_pEntry[0].m_pt, rotateRow<0, 1>(*this, _mm_load_ps(rhs.m_pEntry[0].m_pt)));
    _mm_store_ps(product.m_pEntry[1].m_pt, rotateRow<1, 0>(*this, _mm_load_ps(rhs.m_pEntry[1].m_pt)));
    _mm_store_ps(product.m_pEntry[2].m_pt, rotateRow<1, 0>(*this, _mm_load_ps(rhs.m_pEntry[2].m_pt)));
    return product;
}

inline NiMatrix3 &NiMatrix3::Transpose(NiMatrix3 &result) const {
    __m128 x = _mm_load_ps(m_pEntry[0].m_pt);
    __m128 y = _mm_load_ps(m_pEntry[1].m_pt);
    __m128 z = _mm_load_ps(m_pEntry[2].m_pt);
    __m128 w = _mm_load_ps(DirectX_g_XMIdentityR3);
    __m128 zwLow = _mm_shuffle_ps(z, w, 0x44);
    __m128 xyLow = _mm_shuffle_ps(x, y, 0x44);
    __m128 zwHigh = _mm_shuffle_ps(z, w, 0xee);
    __m128 xyHigh = _mm_shuffle_ps(x, y, 0xee);
    _mm_store_ps(result.m_pEntry[0].m_pt, _mm_shuffle_ps(xyLow, zwLow, 0x88));
    _mm_store_ps(result.m_pEntry[1].m_pt, _mm_shuffle_ps(xyLow, zwLow, 0xdd));
    _mm_store_ps(result.m_pEntry[2].m_pt, _mm_shuffle_ps(xyHigh, zwHigh, 0x88));
    return result;
}

static inline void copyRow(NiPoint4 &dest, const NiPoint4 &src) {
    dest.m_pt[0] = src.m_pt[0];
    dest.m_pt[1] = src.m_pt[1];
    dest.m_pt[2] = src.m_pt[2];
    dest.m_pt[3] = src.m_pt[3];
}

static inline void copyRotation(NiMatrix3 &dest, const NiMatrix3 &src) {
    for (int i = 0; i < 3; ++i)
        copyRow(dest.m_pEntry[i], src.m_pEntry[i]);
}

struct NiUpdateData {
    float fTime;
    class NiCamera *pCamera;
    unsigned Flags, RenderObjects, FadeNodeDepth;
    NiUpdateData() : fTime(0), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
};
class NiAVObject;
struct NiAVObjectMethods {
    void *beforeCull[45];
    void (*SetAppCulled)(NiAVObject *, bool);
    void *updateMethods[6];
    void (*UpdateWorldData)(NiAVObject *, NiUpdateData *);
};
class NiAVObject {
public:
    NiAVObjectMethods *methods;
    char objectState[0x28];
    NiTransform m_kLocal, m_kWorld;
};
class Projectile;
struct ProjectileMethods {
    void *referenceMethods[140];
    NiAVObject *(*Get3D)(const Projectile *);
};
class Projectile {
protected:
    ProjectileMethods *methods;
    char referenceAndImpacts[0x128];
    NiTransform kFollowOffset;
    void GetRotation(NiMatrix3 &arRotation, NiAVObject *apFireNode);
};
class BeamProjectile : public Projectile {
public:
    void Process3D();
};

// src: 0x140fa4fe0 BeamProjectile virtual method symbol
void BeamProjectile::Process3D() {
    NiAVObject *node = methods->Get3D(this);
    if (node) {
        NiMatrix3 rotate;
        GetRotation(rotate, 0);
        NiUpdateData UpdateData;
        node->methods->UpdateWorldData(node, &UpdateData);

        NiMatrix3 relative;
        rotate.Transpose(relative);
        NiMatrix3 world = methods->Get3D(this)->m_kWorld.m_Rotate;
        copyRotation(kFollowOffset.m_Rotate, world * relative);
        node->methods->SetAppCulled(node, true);
    }
}
