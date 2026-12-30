#include <emmintrin.h>

extern "C" {
extern __declspec(align(16)) const float xmm_3f8000003f8000003f8000003f800000[4];
extern const __m128i xmm_80000000800000008000000080000000, xmm_0000000000000000ffffffffffffffff;
}
namespace Umbra {
class Vector4i {
public:
  __m128i lanes;
};
class Transformer {
  __m128 matrix[4];
  __declspec(align(16)) float clipColumns[4][4];
  char frustumState[0x4f0];
  Vector4i scissor;

public:
  void transformBox(Vector4i &rect, __m128 boxMin, __m128 boxMax, bool clipNear,
                    __m128i bounds, float &area) const;
  void transformBox(Vector4i &rect, __m128 boxMin, __m128 boxMax, bool clipNear,
                    float &area) const;
};
static __forceinline __m128 select(__m128 condition, __m128 yes, __m128 no) {
  return _mm_or_ps(_mm_and_ps(condition, yes), _mm_andnot_ps(condition, no));
}
static __forceinline __m128 safeReciprocal(const __m128 &w) {
  return _mm_rcp_ps(
      select(_mm_cmpeq_ps(_mm_setzero_ps(), w), _mm_load_ps(xmm_3f8000003f8000003f8000003f800000), w));
}
static __forceinline __m128 minimumXY(__m128 x, __m128 y) {
  return _mm_min_ps(_mm_unpacklo_ps(x, y), _mm_unpackhi_ps(x, y));
}
static __forceinline __m128 maximumXY(__m128 x, __m128 y) {
  return _mm_max_ps(_mm_unpacklo_ps(x, y), _mm_unpackhi_ps(x, y));
}
__forceinline void Transformer::transformBox(Vector4i &rect, __m128 boxMin,
                                             __m128 boxMax, bool clipNear,
                                             __m128i bounds,
                                             float &area) const {
  const __m128 extent = _mm_sub_ps(boxMax, boxMin);
  const __m128 dx = _mm_mul_ps(_mm_shuffle_ps(extent, extent, 0),
                               _mm_load_ps(clipColumns[0]));
  const __m128 dy = _mm_mul_ps(_mm_shuffle_ps(extent, extent, 0x55),
                               _mm_load_ps(clipColumns[1]));
  const __m128 dz = _mm_mul_ps(_mm_shuffle_ps(extent, extent, 0xaa),
                               _mm_load_ps(clipColumns[2]));
  __m128 origin = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(boxMin, boxMin, 0xaa),
                                        _mm_load_ps(clipColumns[2])),
                             _mm_load_ps(clipColumns[3]));
  origin = _mm_add_ps(origin, _mm_mul_ps(_mm_shuffle_ps(boxMin, boxMin, 0x55),
                                         _mm_load_ps(clipColumns[1])));
  origin = _mm_add_ps(origin, _mm_mul_ps(_mm_shuffle_ps(boxMin, boxMin, 0),
                                         _mm_load_ps(clipColumns[0])));
  const __m128 right = _mm_add_ps(dx, origin);
  const __m128 diagonal = _mm_add_ps(right, dy);
  const __m128 top = _mm_add_ps(origin, dy);
  const __m128 lowA = _mm_unpacklo_ps(origin, diagonal);
  const __m128 lowB = _mm_unpacklo_ps(right, top);
  const __m128 highA = _mm_unpackhi_ps(origin, diagonal);
  const __m128 highB = _mm_unpackhi_ps(right, top);
  const __m128 x = _mm_unpacklo_ps(lowA, lowB);
  const __m128 y = _mm_unpackhi_ps(lowA, lowB);
  const __m128 w = _mm_unpackhi_ps(highA, highB);
  const __m128 farX = _mm_add_ps(_mm_shuffle_ps(dz, dz, 0), x);
  const __m128 farY = _mm_add_ps(_mm_shuffle_ps(dz, dz, 0x55), y);
  const __m128 farW = _mm_add_ps(_mm_shuffle_ps(dz, dz, 0xff), w);
  const __m128 invW = safeReciprocal(w);
  const __m128 invFarW = safeReciprocal(farW);
  const __m128 px = _mm_mul_ps(invW, x);
  const __m128 py = _mm_mul_ps(invW, y);
  const __m128 fx = _mm_mul_ps(invFarW, farX);
  const __m128 fy = _mm_mul_ps(invFarW, farY);
  __m128 lower, upper;
  if (clipNear &&
      _mm_movemask_ps(_mm_cmplt_ps(_mm_min_ps(w, farW), _mm_setzero_ps()))) {
    const __m128 &nxAbove = _mm_cmplt_ps(
        _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&xmm_80000000800000008000000080000000)), w), x);
    const __m128 nxBelow = _mm_cmplt_ps(x, w);
    const __m128 &nyAbove = _mm_cmplt_ps(
        _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&xmm_80000000800000008000000080000000)), w), y);
    const __m128 nyBelow = _mm_cmplt_ps(y, w);
    const __m128 &fxAbove = _mm_cmplt_ps(
        _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&xmm_80000000800000008000000080000000)), farW),
        farX);
    const __m128 fxBelow = _mm_cmplt_ps(farX, farW);
    const __m128 &fyAbove = _mm_cmplt_ps(
        _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&xmm_80000000800000008000000080000000)), farW),
        farY);
    const __m128 fyBelow = _mm_cmplt_ps(farY, farW);
    const __m128 nxInside = _mm_and_ps(
        _mm_cmplt_ps(
            _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&xmm_80000000800000008000000080000000)), w), x),
        nxBelow);
    const __m128 nyInside = _mm_and_ps(
        _mm_cmplt_ps(
            _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&xmm_80000000800000008000000080000000)), w), y),
        nyBelow);
    const __m128 fxInside = _mm_and_ps(
        _mm_cmplt_ps(
            _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&xmm_80000000800000008000000080000000)), farW),
            farX),
        fxBelow);
    const __m128 fyInside = _mm_and_ps(
        _mm_cmplt_ps(
            _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&xmm_80000000800000008000000080000000)), farW),
            farY),
        fyBelow);
    const __m128 nxLo =
        select(nxAbove, select(nxInside, px, _mm_load_ps(xmm_3f8000003f8000003f8000003f800000)),
               _mm_set1_ps(-1.0f));
    const __m128 nyLo =
        select(nyAbove, select(nyInside, py, _mm_load_ps(xmm_3f8000003f8000003f8000003f800000)),
               _mm_set1_ps(-1.0f));
    const __m128 fxLo =
        select(fxAbove, select(fxInside, fx, _mm_load_ps(xmm_3f8000003f8000003f8000003f800000)),
               _mm_set1_ps(-1.0f));
    const __m128 fyLo =
        select(fyAbove, select(fyInside, fy, _mm_load_ps(xmm_3f8000003f8000003f8000003f800000)),
               _mm_set1_ps(-1.0f));
    lower = minimumXY(_mm_min_ps(nxLo, fxLo), _mm_min_ps(nyLo, fyLo));
    const __m128 nxHi =
        select(nxBelow, select(nxInside, px, _mm_set1_ps(-1.0f)),
               _mm_load_ps(xmm_3f8000003f8000003f8000003f800000));
    const __m128 nyHi =
        select(nyBelow, select(nyInside, py, _mm_set1_ps(-1.0f)),
               _mm_load_ps(xmm_3f8000003f8000003f8000003f800000));
    const __m128 fxHi =
        select(fxBelow, select(fxInside, fx, _mm_set1_ps(-1.0f)),
               _mm_load_ps(xmm_3f8000003f8000003f8000003f800000));
    const __m128 fyHi =
        select(fyBelow, select(fyInside, fy, _mm_set1_ps(-1.0f)),
               _mm_load_ps(xmm_3f8000003f8000003f8000003f800000));
    upper = maximumXY(_mm_max_ps(nxHi, fxHi), _mm_max_ps(nyHi, fyHi));
  } else {
    lower = minimumXY(_mm_min_ps(px, fx), _mm_min_ps(py, fy));
    upper = maximumXY(_mm_max_ps(px, fx), _mm_max_ps(py, fy));
  }
  lower = _mm_min_ps(lower, _mm_movehl_ps(lower, lower));
  upper = _mm_max_ps(upper, _mm_movehl_ps(upper, upper));
  const __m128 limits = _mm_movelh_ps(lower, upper);
  const __m128 normalized = _mm_max_ps(
      _mm_min_ps(limits, _mm_load_ps(xmm_3f8000003f8000003f8000003f800000)), _mm_set1_ps(-1.0f));
  const __m128 size =
      _mm_sub_ps(_mm_movehl_ps(normalized, normalized), normalized);
  _mm_store_ss(&area, _mm_mul_ps(_mm_shuffle_ps(size, size, 0x55), size));
  area *= 0.25f;
  const __m128i screen = _mm_cvttps_epi32(_mm_add_ps(
      _mm_mul_ps(_mm_set1_ps(32.f), limits),
      _mm_set_ps(32.999996185302734f, 32.999996185302734f, 32.f, 32.f)));
  const __m128i &leftTop = _mm_set_epi32(0, 0, -1, -1);
  const __m128i greater = _mm_cmpgt_epi32(screen, bounds);
  const __m128i smaller = _mm_or_si128(_mm_and_si128(greater, bounds),
                                       _mm_andnot_si128(greater, screen));
  const __m128i larger = _mm_or_si128(_mm_and_si128(greater, screen),
                                      _mm_andnot_si128(greater, bounds));
  _mm_store_si128(&rect.lanes, _mm_castps_si128(_mm_or_ps(
                                   _mm_andnot_ps(_mm_castsi128_ps(leftTop),
                                                 _mm_castsi128_ps(smaller)),
                                   _mm_and_ps(_mm_castsi128_ps(xmm_0000000000000000ffffffffffffffff),
                                              _mm_castsi128_ps(larger)))));
}
// src: PDB 1.10.155 0x142901370
void Transformer::transformBox(Vector4i &rect, __m128 boxMin, __m128 boxMax,
                               bool clipNear, float &area) const {
  transformBox(rect, boxMin, boxMax, clipNear, scissor.lanes, area);
}
} // namespace Umbra
