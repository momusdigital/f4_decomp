#include <emmintrin.h>
#include "NiTransform.h"

extern __declspec(align(16)) const float DirectX_g_XMIdentityR3[4];
extern const __m128 DirectX_g_XMOne;
extern const __m128 DirectX_g_XMMask3;
extern const __m128 DirectX_g_XMIdentityR0, DirectX_g_XMIdentityR1, DirectX_g_XMIdentityR2;

struct __declspec(align(16)) PackedVector {
    float cells[4];
    PackedVector() {}
    PackedVector(__m128 v) { _mm_store_ps(cells, v); }
    operator __m128() const { return _mm_load_ps(cells); }
};

static inline PackedVector Rotate(const NiMatrix3 &rotation, __m128 v) {
    NiMatrix3 weighted;
    _mm_store_ps(weighted.m_pEntry[0].m_pt,
                 _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[0].m_pt), _mm_shuffle_ps(v, v, 0)));
    _mm_store_ps(weighted.m_pEntry[1].m_pt,
                 _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[1].m_pt), _mm_shuffle_ps(v, v, 0x55)));
    _mm_store_ps(weighted.m_pEntry[2].m_pt,
                 _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[2].m_pt), _mm_shuffle_ps(v, v, 0xaa)));
    return _mm_add_ps(_mm_add_ps(_mm_load_ps(weighted.m_pEntry[0].m_pt), _mm_load_ps(weighted.m_pEntry[1].m_pt)),
                      _mm_load_ps(weighted.m_pEntry[2].m_pt));
}

// The last lane of the translation vector holds the uniform scale.
struct TransposePairs {
    PackedVector abLow;
    PackedVector abHigh;
    PackedVector cdLow;
    PackedVector cdHigh;
    PackedVector translation;
    static TransposePairs Load(const NiTransform &world) {
        TransposePairs pairs;
        const __m128 fourth = _mm_load_ps(DirectX_g_XMIdentityR3);
        __m128 a = _mm_load_ps(world.m_Rotate.m_pEntry[0].m_pt);
        __m128 b = _mm_load_ps(world.m_Rotate.m_pEntry[1].m_pt);
        __m128 c = _mm_load_ps(world.m_Rotate.m_pEntry[2].m_pt);
        pairs.abLow = _mm_shuffle_ps(a, b, 0x44);
        pairs.abHigh = _mm_shuffle_ps(a, b, 0xee);
        pairs.cdLow = _mm_shuffle_ps(c, fourth, 0x44);
        pairs.cdHigh = _mm_shuffle_ps(c, fourth, 0xee);
        pairs.translation = _mm_load_ps(&world.m_Translate.x);
        return pairs;
    }
};

inline void NiTransform::Invert(NiTransform &dest) const {
    const TransposePairs pairs = TransposePairs::Load(*this);
    NiMatrix3 rotation;
    __m128 negative = _mm_sub_ps(_mm_setzero_ps(), pairs.translation);
    _mm_store_ps(rotation.m_pEntry[0].m_pt, _mm_shuffle_ps(pairs.abLow, pairs.cdLow, 0x88));
    _mm_store_ps(rotation.m_pEntry[1].m_pt, _mm_shuffle_ps(pairs.abLow, pairs.cdLow, 0xdd));
    _mm_store_ps(rotation.m_pEntry[2].m_pt, _mm_shuffle_ps(pairs.abHigh, pairs.cdHigh, 0x88));
    __m128 reciprocal = _mm_div_ps(DirectX_g_XMOne, _mm_shuffle_ps(pairs.translation, pairs.translation, 0xff));
    __m128 offset = Rotate(rotation, negative);
    offset = _mm_mul_ps(offset, reciprocal);
    // Exchange x and w to insert the inverse scale in the low lane.
    offset = _mm_shuffle_ps(offset, offset, 0x27);
    offset = _mm_move_ss(offset, reciprocal);
    dest.m_Rotate = rotation;
    _mm_store_ps(&dest.m_Translate.x, _mm_shuffle_ps(offset, offset, 0x27));
}

namespace DirectX {
struct XMMATRIX {
  __m128 row[4];
  XMMATRIX() {}
  XMMATRIX(__m128 x, __m128 y, __m128 z, __m128 w) {
    row[0] = x;
    row[1] = y;
    row[2] = z;
    row[3] = w;
  }
  static XMMATRIX translation(__m128 offset) {
    return XMMATRIX(DirectX_g_XMIdentityR0, DirectX_g_XMIdentityR1, DirectX_g_XMIdentityR2,
                        _mm_castsi128_ps(_mm_or_si128(
                            _mm_castps_si128(_mm_and_ps(offset, DirectX_g_XMMask3)),
                            _mm_castps_si128(_mm_load_ps(DirectX_g_XMIdentityR3)))));
  }
};
}
struct _D3DMATRIX {
  float cell[4][4];
  void store(const DirectX::XMMATRIX &source) {
    _mm_storeu_ps(cell[0], source.row[0]);
    _mm_storeu_ps(cell[1], source.row[1]);
    _mm_storeu_ps(cell[2], source.row[2]);
    _mm_storeu_ps(cell[3], source.row[3]);
  }
  void store(const NiTransform &source) {
    cell[0][0] = source.m_Rotate.m_pEntry[0].m_pt[0] * source.m_fScale;
    cell[0][1] = source.m_Rotate.m_pEntry[0].m_pt[1] * source.m_fScale;
    cell[0][2] = source.m_Rotate.m_pEntry[0].m_pt[2] * source.m_fScale;
    cell[0][3] = 0.0f;
    cell[1][0] = source.m_Rotate.m_pEntry[1].m_pt[0] * source.m_fScale;
    cell[1][1] = source.m_Rotate.m_pEntry[1].m_pt[1] * source.m_fScale;
    cell[1][2] = source.m_Rotate.m_pEntry[1].m_pt[2] * source.m_fScale;
    cell[1][3] = 0.0f;
    cell[2][0] = source.m_Rotate.m_pEntry[2].m_pt[0] * source.m_fScale;
    cell[2][1] = source.m_Rotate.m_pEntry[2].m_pt[1] * source.m_fScale;
    cell[2][2] = source.m_Rotate.m_pEntry[2].m_pt[2] * source.m_fScale;
    cell[2][3] = 0.0f;
    cell[3][0] = source.m_Translate.x;
    cell[3][1] = source.m_Translate.y;
    cell[3][2] = source.m_Translate.z;
    cell[3][3] = 1.0f;
  }
};
struct ShadowState {
  char cameraState[0x6b0];
  __m128 origin;
};
struct Renderer {
  char deviceState[0x1b70];
  ShadowState state;
};
extern __declspec(thread) Renderer *BSGraphics_pCurContext;
extern Renderer *BSGraphics_pDefaultContext;
namespace DirectX {
extern XMMATRIX XMMatrixInverse(__m128 *pDeterminant, const XMMATRIX &M);
}

class BSUtilities {
public:
  static void GetInverseWorldMatrix(const NiTransform &aWorld, bool abSkinned, _D3DMATRIX &aOut);
};

// src: PC_PDB_2019 0x141c94bc0
void BSUtilities::GetInverseWorldMatrix(const NiTransform &aWorld, bool abSkinned, _D3DMATRIX &aOut) {
  if (!abSkinned) {
    NiTransform kinvWorld;
    kinvWorld.m_fScale = 1.0f;
    aWorld.Invert(kinvWorld);
    aOut.store(kinvWorld);
  } else {
    ShadowState &view =
        BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
    DirectX::XMMATRIX m = DirectX::XMMATRIX::translation(view.origin);
    DirectX::XMMATRIX inverse = DirectX::XMMatrixInverse(0, m);
    aOut.store(inverse);
  }
}
