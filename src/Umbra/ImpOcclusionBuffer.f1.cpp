// Functions of Umbra/ImpOcclusionBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <algorithm>
#include <math.h>
#include <string.h>
#include <xmmintrin.h>
#include <stddef.h>

// @f4 0x1428fd930
namespace ns_Umbra_ImpOcclusionBuffer_isPixelAARectVisible_1 {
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
extern const unsigned Umbra_ImpOcclusionBuffer_isPixelAARectVisible_1_s_x0Masks[4], Umbra_ImpOcclusionBuffer_isPixelAARectVisible_1_s_x1Masks[4], Umbra_ImpOcclusionBuffer_isPixelAARectVisible_1_s_y0Masks[4],
    Umbra_ImpOcclusionBuffer_isPixelAARectVisible_1_s_y1Masks[4];
extern const unsigned Umbra_ImpOcclusionBuffer_isPixelAARectVisible_0_s_x0Masks[4], Umbra_ImpOcclusionBuffer_isPixelAARectVisible_0_s_x1Masks[4], Umbra_ImpOcclusionBuffer_isPixelAARectVisible_0_s_y0Masks[4],
    Umbra_ImpOcclusionBuffer_isPixelAARectVisible_0_s_y1Masks[4];
typedef void (*IndexCallback)(void *);
extern void Umbra_DepthBuffer_CachedBlockRow_ctor(void *);
extern void Umbra_DepthBuffer_CachedBlockRow_dtor(void *);
extern void eh_vector_constructor_iterator(void *, size_t, int, IndexCallback, IndexCallback);
extern void eh_vector_destructor_iterator(void *, size_t, int, IndexCallback);

namespace Umbra_DepthBuffer_CachedBlockRow_ctor_address {
struct Base {
  void *buffer;
  struct Entry {
    int depth, index;
  } *entry;
  int previous;
  Base();
};
} // namespace Umbra_DepthBuffer_CachedBlockRow_ctor_address
namespace Umbra_DepthBuffer_CachedBlockRow_dtor_address {
struct SavedIndex : public Umbra_DepthBuffer_CachedBlockRow_ctor_address::Base {
  using Umbra_DepthBuffer_CachedBlockRow_ctor_address::Base::Base;
  ~SavedIndex();
};
} // namespace Umbra_DepthBuffer_CachedBlockRow_dtor_address
struct DepthBufferAccess {
  typedef Umbra_DepthBuffer_CachedBlockRow_dtor_address::SavedIndex SavedIndex;
  const void *context;
  const __m128 *buffer;
  float maxDepth;
  bool writable;
  SavedIndex entries[2];
  DepthBufferAccess() : context(0), buffer(0), maxDepth(1.0f) {
    // Q14: Keep the constructor cleanup path explicit without changing the normal body.
    if (false)
      eh_vector_constructor_iterator(entries, sizeof(SavedIndex), 2, Umbra_DepthBuffer_CachedBlockRow_ctor,
                    Umbra_DepthBuffer_CachedBlockRow_dtor);
    entries[0].buffer = 0;
  }
  void bind(const __m128 *data) {
    buffer = data;
    writable = false;
  }
  ~DepthBufferAccess() {
    // Q14: Keep the destructor cleanup path explicit without changing the normal body.
    if (false)
      eh_vector_destructor_iterator(entries, sizeof(SavedIndex), 2, Umbra_DepthBuffer_CachedBlockRow_dtor);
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
  const unsigned leftBits = (All ? Umbra_ImpOcclusionBuffer_isPixelAARectVisible_1_s_x0Masks : Umbra_ImpOcclusionBuffer_isPixelAARectVisible_0_s_x0Masks)[leftIndex];
  __m128i left = _mm_set1_epi32(leftBits);
  const size_t rightIndex = x1 & 3;
  const unsigned rightBits = (All ? Umbra_ImpOcclusionBuffer_isPixelAARectVisible_1_s_x1Masks : Umbra_ImpOcclusionBuffer_isPixelAARectVisible_0_s_x1Masks)[rightIndex];
  __m128i right = _mm_set1_epi32(rightBits);

  const size_t topIndex = y0 & 3;
  __m128i top = _mm_set1_epi32((All ? Umbra_ImpOcclusionBuffer_isPixelAARectVisible_1_s_y0Masks : Umbra_ImpOcclusionBuffer_isPixelAARectVisible_0_s_y0Masks)[topIndex]);
  const size_t bottomIndex = y1 & 3;
  __m128i bottom =
      _mm_set1_epi32((All ? Umbra_ImpOcclusionBuffer_isPixelAARectVisible_1_s_y1Masks : Umbra_ImpOcclusionBuffer_isPixelAARectVisible_0_s_y1Masks)[bottomIndex]);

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
}   // namespace ns_Umbra_ImpOcclusionBuffer_isPixelAARectVisible_1

// @f4 0x1428fee30
namespace ns_Umbra_ImpOcclusionBuffer_combine {
namespace Umbra {
template <class T> inline const T &maximum(const T &a, const T &b) {
  return a >= b ? a : b;
}
template <class T> inline const T &minimum(const T &a, const T &b) {
  return a <= b ? a : b;
}
typedef void (*IndexCallback)(void *);
extern void Umbra_DepthBuffer_CachedBlockRow_ctor(void *);
extern void Umbra_DepthBuffer_CachedBlockRow_dtor(void *);
extern void eh_vector_constructor_iterator(void *, size_t, int, IndexCallback, IndexCallback);
extern void eh_vector_destructor_iterator(void *, size_t, int, IndexCallback);

namespace Umbra_DepthBuffer_CachedBlockRow_ctor_address {
struct Base {
  void *buffer;
  struct Entry {
    int depth, index;
  } *entry;
  int previous;
  Base();
};
} // namespace Umbra_DepthBuffer_CachedBlockRow_ctor_address
namespace Umbra_DepthBuffer_CachedBlockRow_dtor_address {
struct SavedIndex : public Umbra_DepthBuffer_CachedBlockRow_ctor_address::Base {
  using Umbra_DepthBuffer_CachedBlockRow_ctor_address::Base::Base;
  ~SavedIndex();
};
} // namespace Umbra_DepthBuffer_CachedBlockRow_dtor_address
struct DepthBufferAccess {
  typedef Umbra_DepthBuffer_CachedBlockRow_dtor_address::SavedIndex SavedIndex;
  const void *context;
  const __m128 *buffer;
  float maxDepth;
  bool writable;
  SavedIndex entries[2];
  DepthBufferAccess() : context(0), buffer(0), maxDepth(1.0f) {
    // Q14: Keep the constructor cleanup path explicit without changing the normal body.
    if (false)
      eh_vector_constructor_iterator(entries, sizeof(SavedIndex), 2, Umbra_DepthBuffer_CachedBlockRow_ctor,
                    Umbra_DepthBuffer_CachedBlockRow_dtor);
  }
  void reset() { entries[0].buffer = 0; }
  void bind(const __m128 *data) {
    buffer = data;
    writable = false;
  }
  ~DepthBufferAccess() {
    // Q14: Keep the cleanup path explicit without changing the normal body.
    if (false)
      eh_vector_destructor_iterator(entries, sizeof(SavedIndex), 2, Umbra_DepthBuffer_CachedBlockRow_dtor);
  }
};
struct Rect {
  int left, top, right, bottom;
  Rect(const Rect &r)
      : left(r.left), top(r.top), right(r.right), bottom(r.bottom) {}
  void include(const Rect &other) {
    left = minimum(left, other.left);
    top = minimum(top, other.top);
    right = maximum(right, other.right);
    bottom = maximum(bottom, other.bottom);
  }
};
class ImpOcclusionBuffer;
extern void Umbra_Transformer_setScissor(ImpOcclusionBuffer *, const Rect &);

struct DepthIterator {
  char *row;
  char *endRow;
  __m128 *tile;
  int firstTile, tilesMinusOne, left;
  DepthIterator(const __m128 *data, int x, int y, int right, int bottom) {
    bottom -= y;
    char *start =
        reinterpret_cast<char *>(const_cast<__m128 *>(data)) + y * 1024;
    endRow = start + bottom * 1024;
    row = start;
    firstTile = x * 64;
    tilesMinusOne = (right - x) / 2 - 1;
    left = tilesMinusOne;
    tile = reinterpret_cast<__m128 *>(row + firstTile);
  }

  struct DepthQuad {
    __m128 depths;
    explicit DepthQuad(__m128 v) : depths(v) {}
    __m128 values() const { return depths; }
    void store(__m128 *out) const { *out = values(); }
    DepthQuad maximum(const DepthQuad &other) const {
      return DepthQuad(_mm_max_ps(values(), other.values()));
    }
  };
  // Each tile covers two adjacent four-by-four blocks.
  struct Block {
    __m128 values[4];
    __m128 *row(int y) { return values + y; }
  };
  __m128 *data() const { return tile; }
  Block *blocks() const { return reinterpret_cast<Block *>(data()); }
  template <int i> Block &block() const { return blocks()[i / 4]; }
  template <int i> __m128 *pixels() const { return block<i>().row(i % 4); }
  template <int i> DepthQuad load() const { return DepthQuad(*pixels<i>()); }
  template <int i> void store(const DepthQuad &q) const {
    q.store(pixels<i>());
  }
  template <int i> void merge(const DepthIterator &other) {
    store<i>(load<i>().maximum(other.load<i>()));
  }

  bool done() const { return left == 0 && row >= endRow; }
  void advance() {
    if (!left) {
      row += 1024;
      if (row < endRow) {
        tile = reinterpret_cast<__m128 *>(row + firstTile);
        left = tilesMinusOne;
      }
    } else {
      tile += 8;
      --left;
    }
  }
};

class ImpOcclusionBuffer {
  char camera[0x570];
  Rect m_scissor;
  char bufferState[16];
  void *m_buffer;
  int m_flags;
  float m_maxDepth;
  __m128 m_depth[16 * 16 * 4];

public:
  void combine(const ImpOcclusionBuffer &other);
};
// src: reasoned from the scissor and depth-buffer merge at 0x1428fee30
void ImpOcclusionBuffer::combine(const ImpOcclusionBuffer &other) {
  Rect source = other.m_scissor;
  if (other.m_maxDepth > m_maxDepth)
    m_maxDepth = other.m_maxDepth;
  Rect bounds = m_scissor;
  bounds.include(source);
  Umbra_Transformer_setScissor(this, bounds);
  if (m_buffer && other.m_buffer) {
    DepthBufferAccess dst;
    dst.reset();
    DepthBufferAccess src;
    src.reset();
    dst.bind(m_depth);
    src.bind(other.m_depth);
    int bottom = source.bottom >> 2, right = source.right >> 2;
    int top = source.top >> 2, left = source.left >> 2;
    DepthIterator target(dst.buffer, left, top, right, bottom);
    DepthIterator input(src.buffer, left, top, right, bottom);
    while (true) {
      if (target.done())
        return;
      target.merge<0>(input);
      target.merge<1>(input);
      target.merge<2>(input);
      target.merge<3>(input);
      target.merge<4>(input);
      target.merge<5>(input);
      target.merge<6>(input);
      target.merge<7>(input);
      target.advance();
      input.advance();
    }
  }
}
} // namespace Umbra
}   // namespace ns_Umbra_ImpOcclusionBuffer_combine

// @f4 0x1428ff2c0
namespace ns_Umbra_ImpOcclusionBuffer_dump8bpp {
// src: PDB 1.10.155 ?dump8bpp@ImpOcclusionBuffer@Umbra@@AEBA?AW4ErrorCode@OcclusionBuffer@2@PEAEAEBUBufferDesc@42@@Z
// Umbra occlusion buffer: writes the 64x64 depth buffer as an 8-bit histogram-equalised image.
// Member layouts are stand-ins built from the uses here.

namespace Umbra
{
    typedef __m128 SIMDRegister;

    // Four-float vector overlaid on a SIMD register.
    struct Vector4
    {
        Vector4() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}

        float& operator[](int i) { return lane[i]; }

        union
        {
            struct
            {
                float x;
                float y;
                float z;
                float w;
            };
            float lane[4];
            SIMDRegister simd;
        };
    };

    // Aligned store of a SIMD register into a vector.
    inline void SIMDStore(const SIMDRegister& r, Vector4& v)
    {
        _mm_store_ps(&v.x, r);
    }

    class Vector3
    {
    public:
        Vector3() {}
        Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
        float length() const { return sqrtf(x * x + y * y + z * z); }
        float x, y, z;
    };

    inline float dot(const Vector3& a, const Vector3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

    struct Plane
    {
        Vector3 normal() const { return Vector3(x, y, z); }
        float x, y, z, w;
    };

    class OcclusionBuffer
    {
    public:
        enum ErrorCode
        {
            ERROR_OK = 0,
            ERROR_NO_DATA = 4
        };

        struct BufferDesc
        {
            int width;
            int height;
            int stride;
            int format;
        };
    };

    class ImpOcclusionBuffer
    {
    public:
        uint64_t unknown000, unknown008, unknown010, unknown018, unknown020, unknown028, unknown030, unknown038;
        uint64_t unknown040, unknown048, unknown050, unknown058, unknown060, unknown068, unknown070, unknown078;
        Plane nearPlane;
        Plane farPlane;
        SIMDRegister unknown0a0, unknown0b0, unknown0c0, unknown0d0, unknown0e0, unknown0f0;
        SIMDRegister unknown100, unknown110, unknown120, unknown130, unknown140, unknown150, unknown160, unknown170;
        SIMDRegister unknown180, unknown190, unknown1a0, unknown1b0, unknown1c0, unknown1d0, unknown1e0, unknown1f0;
        SIMDRegister unknown200, unknown210, unknown220, unknown230, unknown240, unknown250, unknown260, unknown270;
        SIMDRegister unknown280, unknown290, unknown2a0, unknown2b0, unknown2c0, unknown2d0, unknown2e0, unknown2f0;
        SIMDRegister unknown300, unknown310, unknown320, unknown330, unknown340, unknown350, unknown360, unknown370;
        SIMDRegister unknown380, unknown390, unknown3a0, unknown3b0, unknown3c0, unknown3d0, unknown3e0, unknown3f0;
        SIMDRegister unknown400, unknown410, unknown420, unknown430, unknown440, unknown450, unknown460, unknown470;
        SIMDRegister unknown480, unknown490;
        Vector3 cameraPos;
        uint32_t unknown4ac;
        SIMDRegister unknown4b0, unknown4c0, unknown4d0, unknown4e0, unknown4f0;
        SIMDRegister unknown500, unknown510, unknown520, unknown530, unknown540, unknown550;
        bool hasFarPlane;
        bool linearDepth;
        uint8_t unknown562, unknown563;
        uint32_t unknown564;
        uint64_t unknown568, unknown570, unknown578, unknown580, unknown588;
        const SIMDRegister* depth;

    private:
        OcclusionBuffer::ErrorCode dump8bpp(unsigned char* pixels, const OcclusionBuffer::BufferDesc& desc) const;
    };

    inline SIMDRegister SIMDSet1(float v) { return _mm_set1_ps(v); }

    // Lane select by mask.
    inline SIMDRegister SIMDSelect(SIMDRegister mask, SIMDRegister a, SIMDRegister b)
    {
        return _mm_or_ps(_mm_andnot_ps(mask, b), _mm_and_ps(mask, a));
    }

    // Reciprocal estimate with one refinement step, zero divisors replaced by one.
    inline SIMDRegister SIMDReciprocal(SIMDRegister d)
    {
        SIMDRegister safe = SIMDSelect(_mm_cmpeq_ps(d, _mm_setzero_ps()), SIMDSet1(1.0f), d);
        SIMDRegister r = _mm_rcp_ps(safe);
        return _mm_sub_ps(_mm_add_ps(r, r), _mm_mul_ps(_mm_mul_ps(d, r), r));
    }

    // Converts projected depth to linear depth between the near and far distances.
    struct Linearizer
    {
        bool linear;
        bool useFar;
        SIMDRegister n, f, scale;
        Linearizer(bool lin, bool uf, float nearD, float farD) : linear(lin), useFar(uf)
        {
            n = SIMDSet1(nearD);
            f = SIMDSet1(farD);
            scale = _mm_mul_ps(_mm_mul_ps(SIMDSet1(2.0f), n), f);
        }
        SIMDRegister apply(SIMDRegister z) const
        {
            if (linear || !useFar)
                return z;
            SIMDRegister d = _mm_sub_ps(_mm_add_ps(_mm_mul_ps(n, z), f), _mm_mul_ps(f, z));
            return _mm_mul_ps(SIMDReciprocal(d), scale);
        }
        SIMDRegister applyPerspective(SIMDRegister z) const
        {
            SIMDRegister d = _mm_sub_ps(_mm_add_ps(_mm_mul_ps(n, z), f), _mm_mul_ps(f, z));
            return _mm_mul_ps(SIMDReciprocal(d), scale);
        }
    };

    inline float planeDistance(const Plane& p, const Vector3& c)
    {
        Vector3 n = p.normal();
        return (dot(n, c) + p.w) / n.length();
    }

    // Minimum of two values by reference.
    template <class T> inline const T& min2(const T& a, const T& b)
    {
        return a <= b ? a : b;
    }

    // Maximum of two values by reference.
    template <class T> inline const T& max2(const T& a, const T& b)
    {
        return a >= b ? a : b;
    }

    OcclusionBuffer::ErrorCode ImpOcclusionBuffer::dump8bpp(unsigned char* pixels, const OcclusionBuffer::BufferDesc& desc) const
    {
        const SIMDRegister* buffer = depth;
        if (!buffer)
            return OcclusionBuffer::ERROR_NO_DATA;

        int histogram[512];
        unsigned char lut[512];
        memset(histogram, 0, sizeof(histogram));

        bool useFar = hasFarPlane;
        bool linear = linearDepth;

        float nearDist = -planeDistance(nearPlane, cameraPos);
        float farDist = 0.0f;
        if (useFar)
        {
            farDist = planeDistance(farPlane, cameraPos);
            if (nearDist > farDist)
                std::swap(nearDist, farDist);
        }

        SIMDRegister one = SIMDSet1(1.0f);
        SIMDRegister zero = _mm_setzero_ps();
        SIMDRegister mn = one;
        SIMDRegister mx = zero;
        for (int i = 0; i < 1024; i++)
        {
            SIMDRegister z = buffer[i];
            mx = _mm_max_ps(mx, SIMDSelect(_mm_cmpeq_ps(SIMDSet1(1.0f), z), _mm_setzero_ps(), z));
            mn = _mm_min_ps(mn, z);
        }

        Vector4 lanes;
        SIMDStore(mn, lanes);
        if (lanes.x == 1.0f && lanes.y == 1.0f && lanes.z == 1.0f && lanes.w == 1.0f)
        {
            memset(pixels, 0xff, 64 * 64);
            return OcclusionBuffer::ERROR_OK;
        }

        Linearizer lin(linear, useFar, nearDist, farDist);
        mn = lin.apply(mn);
        mx = lin.apply(mx);

        SIMDStore(mn, lanes);
        float minValue = min2(lanes.x, min2(lanes.y, min2(lanes.z, lanes.w)));
        SIMDStore(mx, lanes);
        float maxValue = max2(lanes.x, max2(lanes.y, max2(lanes.z, lanes.w)));

        SIMDRegister scale = zero;
        SIMDRegister offset = zero;
        if (minValue == maxValue)
        {
            scale = one;
            offset = SIMDSet1(-minValue);
        }
        else if (maxValue > minValue)
        {
            scale = _mm_mul_ps(SIMDSet1(1.0f / (maxValue - minValue)), SIMDSet1(511.0f));
            offset = _mm_mul_ps(SIMDSet1(-minValue), scale);
        }

        float upper = _mm_cvtss_f32(_mm_add_ps(_mm_mul_ps(SIMDSet1(maxValue), scale), offset));
        int minBin = 0x7fffffff;
        int total = 0;
        Vector4 values;
        for (int i = 0; i < 1024; i++)
        {
            SIMDRegister z = buffer[i];
            z = lin.apply(z);
            SIMDStore(_mm_add_ps(_mm_mul_ps(z, scale), offset), values);
            for (int j = 0; j < 4; j++)
            {
                float v = values[j];
                if (v < 0.0f || v > upper)
                    continue;
                int bin = (int)v;
                histogram[bin]++;
                minBin = min2(minBin, bin);
                total++;
            }
        }

        if (total != 0)
        {
            int sum = 0;
            int minCount = histogram[minBin];
            float range = (float)(total - minCount);
            if (range == 0.0f)
                range = 1.0f;
            for (int i = 0; i < 512; i++)
            {
                if (histogram[i] == 0)
                {
                    lut[i] = 0;
                }
                else
                {
                    sum += histogram[i];
                    lut[i] = (unsigned char)(unsigned int)((float)(sum - minCount) / range * 254.0f);
                }
            }
        }

        for (int by = 0; by < 16; by++)
        {
            const SIMDRegister* src = buffer;
            for (int x = 0; x < 64; x += 4)
            {
                for (int y = 0; y < 4; y++)
                {
                    unsigned char* out = pixels + (y * desc.stride + x);
                    SIMDRegister z = _mm_max_ps(zero, *src);
                    if (!linear && useFar)
                        z = lin.applyPerspective(z);
                    SIMDStore(_mm_add_ps(_mm_mul_ps(z, scale), offset), values);
                    for (int j = 0; j < 4; j++)
                    {
                        float v = values[j];
                        if (v < 0.0f || v > upper)
                            *out++ = 0xff;
                        else
                            *out++ = lut[(int)v];
                    }
                    src++;
                }
            }
            buffer += 64;
            pixels += desc.stride * 4;
        }
        return OcclusionBuffer::ERROR_OK;
    }
}
}   // namespace ns_Umbra_ImpOcclusionBuffer_dump8bpp

// @f4 0x1429003c0
namespace ns_Umbra_ImpOcclusionBuffer_isAABBVisible {
extern "C" {
extern __declspec(align(16)) const float xmm_3f8000003f8000003f8000003f800000[4];
extern const __m128i xmm_80000000800000008000000080000000, xmm_0000000000000000ffffffffffffffff;
}
namespace Umbra {

// The class layouts are inferred from the frustum, scissor and camera routines.
// Field, parameter, local and inline helper names are ours.

class Vector4i {
public:
  __declspec(align(16)) int v[4];
  __forceinline __m128i load() const {
    return _mm_load_si128(reinterpret_cast<const __m128i *>(v));
  }
};

class Vector3 {
public:
  float v[3];
};

class Transformer {
public:
  __m128 rows[4];
  __m128 clipColumns[4];
  float planeCoefficients[22][4];
  __m128 equations[22];
  __m128 positiveCornerMasks[22];
  Vector3 camera;
  int numPlanes, projectionType;
  bool reflected;
  __m128 prediction;
  bool usePrediction;
  int activePlanes[22];
  __m128 boundsMin, boundsMax, cameraPlane;
  bool finiteFar, orthographic;
  Vector4i scissor;
  int threadIndex, threadCount, requestedColumns;

  // Q14: Read each packed column by value through a local reference.
  __forceinline __m128 column(int i) const {
    const __m128 &values = clipColumns[i];
    return values;
  }
  void transformBox(__m128i &rect, __m128 boxMin, __m128 boxMax, bool clipNear,
                    float &area) const;
};
// Q14: Inline the vector helpers and pass the selection operands by value.
static __forceinline __m128 select(__m128 condition, __m128 yes, __m128 no) {
  return _mm_or_ps(_mm_and_ps(condition, yes), _mm_andnot_ps(condition, no));
}

static __forceinline __m128 safeReciprocal(__m128 w) {
  return _mm_rcp_ps(
      select(_mm_cmpeq_ps(_mm_setzero_ps(), w), _mm_load_ps(xmm_3f8000003f8000003f8000003f800000), w));
}

static __forceinline __m128i max32(__m128i a, __m128i b) {
  const __m128i greater = _mm_cmpgt_epi32(a, b);
  return _mm_or_si128(_mm_and_si128(greater, a), _mm_andnot_si128(greater, b));
}

static __forceinline __m128 minimumXY(__m128 x, __m128 y) {
  return _mm_min_ps(_mm_unpacklo_ps(x, y), _mm_unpackhi_ps(x, y));
}

static __forceinline __m128 maximumXY(__m128 x, __m128 y) {
  return _mm_max_ps(_mm_unpacklo_ps(x, y), _mm_unpackhi_ps(x, y));
}
// Q14: Inline both projections with a raw SIMD output rectangle.
__forceinline void Transformer::transformBox(__m128i &rect, __m128 boxMin,
                                             __m128 boxMax, bool clipNear,
                                             float &area) const {
  const __m128 extent = _mm_sub_ps(boxMax, boxMin);
  const __m128 dx = _mm_mul_ps(_mm_shuffle_ps(extent, extent, 0), column(0));
  const __m128 dy = _mm_mul_ps(_mm_shuffle_ps(extent, extent, 0x55), column(1));
  const __m128 dz = _mm_mul_ps(_mm_shuffle_ps(extent, extent, 0xaa), column(2));
  __m128 origin = _mm_add_ps(
      _mm_mul_ps(_mm_shuffle_ps(boxMin, boxMin, 0xaa), column(2)), column(3));
  origin = _mm_add_ps(
      origin, _mm_mul_ps(_mm_shuffle_ps(boxMin, boxMin, 0x55), column(1)));
  origin = _mm_add_ps(origin,
                      _mm_mul_ps(_mm_shuffle_ps(boxMin, boxMin, 0), column(0)));
  // Q14: Build the diagonal from the right corner before computing the top.
  const __m128 right = _mm_add_ps(dx, origin);
  const __m128 diagonal = _mm_add_ps(right, dy);
  const __m128 top = _mm_add_ps(origin, dy);
  const __m128 lowA = _mm_unpacklo_ps(origin, diagonal);
  const __m128 lowB = _mm_unpacklo_ps(right, top);
  const __m128 highA = _mm_unpackhi_ps(origin, diagonal);
  const __m128 highB = _mm_unpackhi_ps(right, top);
  const __m128 x = _mm_unpacklo_ps(lowA, lowB);
  const __m128 y = _mm_unpackhi_ps(lowA, lowB);
  // Q14: Read the scissor after X and Y, before unpacking W.
  const __m128i bounds = scissor.load();
  const __m128 w = _mm_unpackhi_ps(highA, highB);
  const __m128 farX = _mm_add_ps(_mm_shuffle_ps(dz, dz, 0), x);
  const __m128 farY = _mm_add_ps(_mm_shuffle_ps(dz, dz, 0x55), y);
  const __m128 farW = _mm_add_ps(_mm_shuffle_ps(dz, dz, 0xff), w);
  // Q14: Name the near zero mask and use the reciprocal helper on the far face.
  const __m128 nearZero = _mm_cmpeq_ps(_mm_setzero_ps(), w);
  const __m128 invW =
      _mm_rcp_ps(select(nearZero, _mm_load_ps(xmm_3f8000003f8000003f8000003f800000), w));
  const __m128 invFarW = safeReciprocal(farW);
  const __m128 px = _mm_mul_ps(invW, x);
  const __m128 py = _mm_mul_ps(invW, y);
  const __m128 fx = _mm_mul_ps(invFarW, farX);
  const __m128 fy = _mm_mul_ps(invFarW, farY);
  __m128 lower, upper;
  if (clipNear &&
      _mm_movemask_ps(_mm_cmplt_ps(_mm_min_ps(w, farW), _mm_setzero_ps()))) {
    // Q14: Pair the tests per coordinate. Bind the lower tests by reference
    // and repeat each comparison in its inside mask.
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
  // Q14: Load positive one from the shared vector and broadcast negative one.
  // Store the area before applying the quarter scale.
  const __m128 normalized = _mm_max_ps(
      _mm_min_ps(limits, _mm_load_ps(xmm_3f8000003f8000003f8000003f800000)), _mm_set1_ps(-1.0f));
  const __m128 size =
      _mm_sub_ps(_mm_movehl_ps(normalized, normalized), normalized);
  _mm_store_ss(&area, _mm_mul_ps(_mm_shuffle_ps(size, size, 0x55), size));
  area *= 0.25f;
  // Q14: Keep the pixel scale and offsets literal. Repeat truncation in the
  // inline minimum and the call to max32. Bind the left/top mask by reference
  // and read the same mask from the shared vector for the other half.
  const __m128 scaled =
      _mm_add_ps(_mm_mul_ps(_mm_set1_ps(32.0f), limits),
                 _mm_setr_ps(32.f, 32.f, 32.999996f, 32.999996f));
  const __m128i &leftTop = _mm_set_epi32(0, 0, -1, -1);
  const __m128i greater = _mm_cmpgt_epi32(_mm_cvttps_epi32(scaled), bounds);
  const __m128i smaller =
      _mm_or_si128(_mm_and_si128(greater, bounds),
                   _mm_andnot_si128(greater, _mm_cvttps_epi32(scaled)));
  const __m128i larger = max32(_mm_cvttps_epi32(scaled), bounds);
  _mm_store_si128(&rect, _mm_castps_si128(_mm_or_ps(
                             _mm_andnot_ps(_mm_castsi128_ps(leftTop),
                                           _mm_castsi128_ps(smaller)),
                             _mm_and_ps(_mm_castsi128_ps(xmm_0000000000000000ffffffffffffffff),
                                        _mm_castsi128_ps(larger)))));
}

struct __declspec(align(16)) ClipDepth {
  float z, w, otherZ, otherW;
  // Q14: Initialize Z and W before the packed store, as in the depth query.
  ClipDepth() : z(0.f), w(0.f) {}
};

struct __declspec(align(16)) Vector4 {
  float x, y, z, w;
  // Q14: Read the three coordinates through a pointer into scalar locals.
  __forceinline Vector4(const Vector3 &p) {
    const float *point = p.v;
    const float px = point[0];
    const float py = point[1];
    const float pz = point[2];
    x = px;
    y = py;
    z = pz;
    w = 1.f;
  }
  __forceinline __m128 load() const { return _mm_load_ps(&x); }
};

class Vector2i {
public:
  int x, y;
};

struct ActivePlaneSet {
  int count;
  int indices[22];
};

class ImpOcclusionBuffer {
public:
  Transformer transformer;
  const __m128 *depthBuffer;
  bool isAABBVisible(const Vector3 &minimum, const Vector3 &maximum,
                     float *contribution) const;
};
extern bool Umbra_Transformer_frustumTestBounds(const Transformer *, __m128, __m128);
extern bool Umbra_Transformer_computeActivePlaneSet_2(const Transformer *, ActivePlaneSet &,
                          const ActivePlaneSet *, __m128, __m128);
extern void Umbra_Transformer_frustumShrinkBox(const Transformer *, const ActivePlaneSet *, __m128,
                          __m128, __m128 &, __m128 &);
extern bool Umbra_ImpOcclusionBuffer_isPixelAARectVisible_0(const ImpOcclusionBuffer *, const Vector2i &,
                          const Vector2i &, float);

// Q14: Clamp by reference so the selected depth can be read after projection.
static __forceinline const float &smaller(const float &a, const float &b) {
  return a <= b ? a : b;
}

template <int n> static __forceinline __m128 splat(__m128 x) {
  return _mm_shuffle_ps(x, x, n * 0x55);
}
// Q14: Start the sum with Y and X before adding Z and W.
static __forceinline __m128 dot4(__m128 a, __m128 b) {
  __m128 v = _mm_mul_ps(a, b);
  return _mm_add_ps(
      _mm_add_ps(_mm_add_ps(splat<1>(v), splat<0>(v)), splat<2>(v)),
      splat<3>(v));
}

// src: PDB 1.10.155 0x1429003c0
bool ImpOcclusionBuffer::isAABBVisible(const Vector3 &minimum,
                                       const Vector3 &maximum,
                                       float *contribution) const {
  float area;
  if (!contribution)
    contribution = &area;
  __m128 low = Vector4(minimum).load();
  __m128 high = Vector4(maximum).load();
  low = _mm_sub_ps(low, transformer.prediction);
  high = _mm_add_ps(high, transformer.prediction);
  // Q14: Preserve both expanded corners for the active plane test.
  const __m128 queryLow = low, queryHigh = high;
  *contribution = 0.f;
  if (Umbra_Transformer_frustumTestBounds(&transformer, low, high)) {
    ActivePlaneSet planes;
    if (Umbra_Transformer_computeActivePlaneSet_2(&transformer, planes, 0, queryLow, queryHigh))
      Umbra_Transformer_frustumShrinkBox(&transformer, &planes, low, high, low, high);
    if (!depthBuffer) {
      __m128i rect;
      transformer.transformBox(rect, low, high, true, *contribution);
      return true;
    }
    __m128 point = select(transformer.positiveCornerMasks[0], low, high);
    ClipDepth zw;
    _mm_store_ps(&zw.z, _mm_unpacklo_ps(dot4(transformer.rows[2], point),
                                        dot4(transformer.rows[3], point)));
    // Q14: Bind the projection by reference, then copy it for the zero test and
    // clamp.
    const float &projected = zw.z <= 0.f ? 0.f : zw.z / zw.w;
    float ratio = projected;
    if (ratio != 0.f) {
      float depth = smaller(ratio, 1.f);
      __m128i rect;
      // Q14: Clear only the depth path rectangle. The other path writes
      // its rectangle directly even though only the area is returned.
      _mm_store_si128(&rect, _mm_setzero_si128());
      transformer.transformBox(rect, low, high, false, *contribution);
      // Q14: Extract the end point before the start point.
      Vector2i end = {
          _mm_cvtsi128_si32(_mm_srli_si128(_mm_load_si128(&rect), 8)),
          _mm_cvtsi128_si32(_mm_srli_si128(_mm_load_si128(&rect), 12))};
      Vector2i start = {
          _mm_cvtsi128_si32(_mm_load_si128(&rect)),
          _mm_cvtsi128_si32(_mm_srli_si128(_mm_load_si128(&rect), 4))};
      return Umbra_ImpOcclusionBuffer_isPixelAARectVisible_0(this, start, end, depth);
    }
    *contribution = 1.f;
    return true;
  }
  return false;
}
} // namespace Umbra
}   // namespace ns_Umbra_ImpOcclusionBuffer_isAABBVisible

// @f4 0x1429019d0
namespace ns_Umbra_ImpOcclusionBuffer_visualizeHull {
namespace Umbra
{
struct Vector3
{
    float x, y, z;
    Vector3() : x(0), y(0), z(0) {}
    Vector3(float x, float y, float z) : x(x), y(y), z(z) {}
    Vector3 operator-(const Vector3& b) const { return Vector3(x - b.x, y - b.y, z - b.z); }
    float dot(const Vector3& b) const { return x * b.x + y * b.y + z * b.z; }
    Vector3 normalized() const
    {
        double squared = dot(*this);
        if (squared == 0)
            return *this;
        double scale = 1.0 / sqrt(squared);
        return Vector3(float(x * scale), float(y * scale), float(z * scale));
    }
    void normalize()
    {
        double squared = dot(*this);
        if (squared != 0)
        {
            double scale = 1.0 / sqrt(squared);
            x = float(x * scale);
            y = float(y * scale);
            z = float(z * scale);
        }
    }
};
struct Vector4
{
    float x, y, z, w;
    Vector4(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}
};
struct Matrix4x4
{
    float m[4][4];
    Matrix4x4(const Matrix4x4& other)
    {
        for (int i = 0; i < 4; ++i)
            for (int j = 0; j < 4; ++j)
                m[i][j] = other.m[i][j];
    }
    Vector3 project(const Vector3& p) const
    {
        double iw = 1.0 / (m[3][0] * p.x + m[3][1] * p.y + m[3][2] * p.z + m[3][3]);
        return Vector3(float((m[0][0] * p.x + m[0][1] * p.y + m[0][2] * p.z + m[0][3]) * iw),
                       float((m[1][0] * p.x + m[1][1] * p.y + m[1][2] * p.z + m[1][3]) * iw),
                       float((m[2][0] * p.x + m[2][1] * p.y + m[2][2] * p.z + m[2][3]) * iw));
    }
};
struct DebugRenderer;
extern void Umbra_Matrix4x4_invert(Matrix4x4*, const Matrix4x4*);
extern void Umbra_QueryContext_addQueryDebugQuad(DebugRenderer*, const Vector3&, const Vector3&, const Vector3&, const Vector3&,
                          const Vector4&);
static inline const int& minimum(const int& a, const int& b)
{
    return a <= b ? a : b;
}
struct Vector2i
{
    int x, y;
    Vector2i(int x, int y) : x(x), y(y) {}
};
struct DepthBlock
{
    float values[4][4];
};
struct OcclusionBuffer
{
    Matrix4x4 worldToClip;
    char cameraState[0x550];
    const DepthBlock* depth;
    float sample(int x, int y) const
    {
        return depth[(ptrdiff_t(y) >> 2) * 16 + (ptrdiff_t(x) >> 2)].values[y & 3][x & 3];
    }
    void Umbra_ImpOcclusionBuffer_visualizeHull(DebugRenderer* renderer) const;
};

// Draw adjacent equal-depth cells as one quad with side walls along the outer edges.
void OcclusionBuffer::Umbra_ImpOcclusionBuffer_visualizeHull(DebugRenderer* renderer) const
{
    if (!depth)
        return;
    Matrix4x4 inverse(worldToClip);
    Umbra_Matrix4x4_invert(&inverse, &inverse);
    int y = 0;
    Vector3 diagonal;
    const Vector3 light = Vector3(1, 1, 1).normalized();
    for (; y < 63; ++y)
    {
        const int nextY = y + 1;
        int x = 0;
        while (x < 63)
        {
            int end = x;
            int run = 0;
            Vector2i start(x, y);
            float d = sample(start.x, start.y);
            if (sample(start.x, start.y + 1) == d)
            {
                int limit = minimum(x + 16, 63);
                for (Vector2i cursor(start.x + 1, start.y); cursor.x < limit; ++cursor.x)
                {
                    if (sample(cursor.x, cursor.y) != d || sample(cursor.x, cursor.y + 1) != d)
                        break;
                    ++end;
                    ++run;
                }
            }
            if (!run)
                end = x + 1;
            Vector3 nearPlane[4], surface[4];
            for (int i = 0; i < 4; ++i)
            {
                int u = (i >> 1) == (i & 1) ? x : end;
                int v = (i & 2) ? nextY : y;
                float depthValue = sample(u, v);
                float sx = float(u) * (2.0f / 64) - 1.0f;
                float sy = float(v) * (2.0f / 64) - 1.0f;
                nearPlane[i] = inverse.project(Vector3(sx, sy, 0));
                surface[i] = inverse.project(Vector3(sx, sy, depthValue));
            }
            diagonal = surface[2] - surface[0];
            diagonal.normalize();
            float diffuse = light.dot(diagonal);
            float intensity = 0.5f * diffuse + 0.5f;
            Umbra_QueryContext_addQueryDebugQuad(renderer, surface[0], surface[1], surface[2], surface[3],
                          Vector4(0, intensity, 0, 0.5f));
            if (x == 0)
                Umbra_QueryContext_addQueryDebugQuad(renderer, nearPlane[0], nearPlane[3], surface[3], surface[0],
                              Vector4(0, 0.5f, 0, 0.5f));
            if (end == 63)
                Umbra_QueryContext_addQueryDebugQuad(renderer, nearPlane[1], nearPlane[2], surface[2], surface[1],
                              Vector4(0, 0.5f, 0, 0.5f));
            if (y == 0)
                Umbra_QueryContext_addQueryDebugQuad(renderer, nearPlane[0], nearPlane[1], surface[1], surface[0],
                              Vector4(0, 1, 0, 0.5f));
            if (nextY == 63)
                Umbra_QueryContext_addQueryDebugQuad(renderer, nearPlane[3], nearPlane[2], surface[2], surface[3],
                              Vector4(0, 1, 0, 0.5f));
            x = end;
        }
    }
}
}
}   // namespace ns_Umbra_ImpOcclusionBuffer_visualizeHull
