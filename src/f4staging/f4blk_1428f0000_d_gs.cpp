// src/f4staging/f4blk_1428f0000_d_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x1428fd4b0
namespace f4m_1428fd4b0 {
void UmbraMatrix4x4SetIdentity(float* matrix);
void FUN_1428f77a0(float* out, const float* a, const float* b);

float* FUN_1428fd4b0(float* out, const float* inMatrix, float offsetX, float offsetY, float scaleX, float scaleY) {
    float subMatrix[16];
    UmbraMatrix4x4SetIdentity(subMatrix);
    subMatrix[0] = scaleX;
    subMatrix[5] = scaleY;
    subMatrix[3] = (scaleX - 1.0f) - (offsetX * 2.0f) * scaleX;
    subMatrix[7] = (scaleY - 1.0f) - (offsetY * 2.0f) * scaleY;
    FUN_1428f77a0(out, inMatrix, subMatrix);
    return out;
}
}   // namespace f4m_1428fd4b0

// @f4 0x1428fd930
namespace f4m_1428fd930 {
namespace Umbra {
class Vector2i {
public:
  int x, y;
};
template <class T> inline const T &maximum(const T &a, const T &b) {
  return a > b ? a : b;
}
template <class T> inline const T &minimum(const T &a, const T &b) {
  return a < b ? a : b;
}
extern const unsigned DAT_1430a0e08[4], DAT_1430a0e18[4], DAT_1430a0e28[4],
    DAT_1430a0e38[4];
extern const unsigned DAT_1430a0dc8[4], DAT_1430a0dd8[4], DAT_1430a0de8[4],
    DAT_1430a0df8[4];
typedef void (*IndexCallback)(void *);
extern void FUN_1428fe4b0(void *);
extern void FUN_1428fea10(void *);
extern void FUN_142937244(void *, size_t, int, IndexCallback, IndexCallback);
extern void FUN_1429372a8(void *, size_t, int, IndexCallback);

namespace DAT_1428fe4b0 {
struct Base {
  void *buffer;
  struct Entry {
    int depth, index;
  } *entry;
  int previous;
  Base();
};
} // namespace DAT_1428fe4b0
namespace DAT_1428fea10 {
struct SavedIndex : public DAT_1428fe4b0::Base {
  using DAT_1428fe4b0::Base::Base;
  ~SavedIndex();
};
} // namespace DAT_1428fea10
struct DepthBufferAccess {
  typedef DAT_1428fea10::SavedIndex SavedIndex;
  const void *context;
  const __m128 *buffer;
  float maxDepth;
  bool writable;
  SavedIndex entries[2];
  DepthBufferAccess() : context(0), buffer(0), maxDepth(1.0f) {
    // Q14: Keep the constructor cleanup path explicit without changing the normal body.
    if (false)
      FUN_142937244(entries, sizeof(SavedIndex), 2, FUN_1428fe4b0,
                    FUN_1428fea10);
    entries[0].buffer = 0;
  }
  void bind(const __m128 *data) {
    buffer = data;
    writable = false;
  }
  ~DepthBufferAccess() {
    // Q14: Keep the destructor cleanup path explicit without changing the normal body.
    if (false)
      FUN_1429372a8(entries, sizeof(SavedIndex), 2, FUN_1428fea10);
  }
};
struct DepthIterator {
  const char *row;
  const char *endRow;
  const __m128 *tile;
  int offset;
  int tilesMinusOne, left;
  DepthIterator(const DepthBufferAccess &access, int x, int y, int right,
                int bottom) {
    bottom -= y;
    row = reinterpret_cast<const char *>(access.buffer) + y * 1024;
    endRow = row + bottom * 1024;
    offset = x * 64;
    tilesMinusOne = right - x;
    left = --tilesMinusOne;
  }
  const __m128 *first(ptrdiff_t firstTile) const {
    return reinterpret_cast<const __m128 *>(row + firstTile);
  }
  bool done() const { return left == 0 && row >= endRow; }
  void advance(ptrdiff_t firstTile) {
    if (!left) {
      row += 1024;
      if (row < endRow) {
        tile = first(firstTile);
        left = tilesMinusOne;
      }
    } else {
      tile += 4;
      --left;
    }
  }
};
class ImpOcclusionBuffer {
public:
  char cameraAndBounds[0x5a0];
  __m128 m_depth[16 * 16 * 4];

private:
  template <int All>
  bool isPixelAARectVisible(const Vector2i &, const Vector2i &, float) const;
};
// src: reasoned from the four-row depth test and the mask tables
template <int All>
bool ImpOcclusionBuffer::isPixelAARectVisible(const Vector2i &minimumPixel,
                                              const Vector2i &maximumPixel,
                                              float depth) const {
  int x0 = maximum(minimumPixel.x, 0), x1 = minimum(maximumPixel.x, 64);
  int y0 = maximum(minimumPixel.y, 0), y1 = minimum(maximumPixel.y, 64);
  if (x0 >= x1 || y0 >= y1)
    return false;
  int bx = x0 >> 2, ex = (x1 + 3) >> 2, by = y0 >> 2, ey = (y1 + 3) >> 2;

  const size_t leftIndex = x0 & 3;
  const unsigned leftBits = (All ? DAT_1430a0e08 : DAT_1430a0dc8)[leftIndex];
  __m128i left = _mm_set1_epi32(leftBits);
  const size_t rightIndex = x1 & 3;
  const unsigned rightBits = (All ? DAT_1430a0e18 : DAT_1430a0dd8)[rightIndex];
  __m128i right = _mm_set1_epi32(rightBits);

  const size_t topIndex = y0 & 3;
  __m128i top = _mm_set1_epi32((All ? DAT_1430a0e28 : DAT_1430a0de8)[topIndex]);
  const size_t bottomIndex = y1 & 3;
  __m128i bottom =
      _mm_set1_epi32((All ? DAT_1430a0e38 : DAT_1430a0df8)[bottomIndex]);

  DepthBufferAccess reader;
  reader.bind(m_depth);
  DepthIterator it(reader, bx, by, ex, ey);
  const ptrdiff_t firstTile = it.offset;
  it.tile = it.first(firstTile);
  int rowsRemaining = ey - by - 1;
  if (!rowsRemaining)
    top = _mm_and_si128(bottom, top);
  if (!it.tilesMinusOne)
    left = _mm_and_si128(right, left);
  __m128 target = _mm_set1_ps(depth);
  __m128i mask = _mm_and_si128(top, left);
  __m128 visible, occluded;
  occluded = visible = _mm_setzero_ps();
  // A single failing pixel settles the all-pixels test. The other mode
  // succeeds as soon as one covered pixel passes.
  while (!it.done()) {
    const __m128 *tile = it.tile;
    __m128i next = top;
    if (!it.left) {
      if (_mm_movemask_ps(_mm_or_ps(visible, occluded)))
        return !All;
      mask = _mm_and_si128(mask, right);
      top = --rowsRemaining == 0 ? bottom : _mm_set1_epi32(-1);
      next = _mm_and_si128(top, left);
    }
    const __m128i bits = _mm_set_epi32(8, 4, 2, 1);
    __m128i inactive0 = _mm_cmpeq_epi32(
        _mm_and_si128(_mm_slli_epi32(bits, 0), mask), _mm_setzero_si128());
    __m128 row0 = _mm_andnot_ps(_mm_castsi128_ps(inactive0),
                                All ? _mm_cmplt_ps(tile[0], target)
                                    : _mm_cmple_ps(target, tile[0]));
    __m128i inactive1 = _mm_cmpeq_epi32(
        _mm_and_si128(_mm_slli_epi32(bits, 4), mask), _mm_setzero_si128());
    __m128 row1 = _mm_andnot_ps(_mm_castsi128_ps(inactive1),
                                All ? _mm_cmplt_ps(tile[1], target)
                                    : _mm_cmple_ps(target, tile[1]));
    __m128i inactive2 = _mm_cmpeq_epi32(
        _mm_and_si128(_mm_slli_epi32(bits, 8), mask), _mm_setzero_si128());
    __m128 row2 = _mm_andnot_ps(_mm_castsi128_ps(inactive2),
                                All ? _mm_cmplt_ps(tile[2], target)
                                    : _mm_cmple_ps(target, tile[2]));
    __m128i inactive3 = _mm_cmpeq_epi32(
        _mm_and_si128(_mm_slli_epi32(bits, 12), mask), _mm_setzero_si128());
    __m128 row3 = _mm_andnot_ps(_mm_castsi128_ps(inactive3),
                                All ? _mm_cmplt_ps(tile[3], target)
                                    : _mm_cmple_ps(target, tile[3]));
    __m128 hits = _mm_or_ps(_mm_or_ps(_mm_or_ps(row0, row1), row2), row3);
    if (All)
      occluded = _mm_or_ps(occluded, hits);
    else
      visible = _mm_or_ps(visible, hits);
    mask = next;
    it.advance(firstTile);
  }
  if (_mm_movemask_ps(_mm_or_ps(visible, occluded)))
    return !All;
  return All != 0;
}
template bool ImpOcclusionBuffer::isPixelAARectVisible<1>(const Vector2i &,
                                                          const Vector2i &,
                                                          float) const;
} // namespace Umbra
}   // namespace f4m_1428fd930
