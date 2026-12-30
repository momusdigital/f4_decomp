// Functions of Umbra/ImpOcclusionBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <math.h>
#include <string.h>
#include <atomic>
#include <xmmintrin.h>
#include <float.h>
#include <stdint.h>
#include <emmintrin.h>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include "NiPoint3.h"
#include <stddef.h>
#include <intrin.h>
#include "shared/Point3.h"

// @f4 0x1428a78d0
void UmbraMatrix4x4SetIdentity(float* matrix);
void Umbra_Matrix4x4_ident(float* matrix);

struct Element
{
    uint64_t first;
    uint64_t second;
};

struct Scene
{
    float matrixA[16];
    float matrixB[16];
    Element elements[22];
    uint8_t unk1e0[0x2c0];
    uint64_t field4a0;
    uint32_t field4a8;
    uint8_t unk4ac[0xc4];
    uint64_t field570;
    uint64_t field578;
    uint8_t unk580[0x10];
    uint64_t field590;
    uint8_t field598;
    uint32_t field59c;
};

Scene* Umbra_ImpOcclusionBuffer_ctor(Scene* scene)
{
    UmbraMatrix4x4SetIdentity(scene->matrixA);
    Umbra_Matrix4x4_ident(scene->matrixB);

    uint64_t* cursor;
    int count = 21;
    cursor = &scene->elements[0].second;
    for (; count >= 0; --count)
    {
        cursor[-1] = 0;
        cursor[0] = 0;
        cursor += 2;
    }

    scene->field4a0 = 0;
    scene->field4a8 = 0;
    scene->field570 = 0;
    (&scene->field578)[0] = 0;
    scene->field590 = 0;
    scene->field598 = 0;
    scene->field59c = 0;

    return scene;
}

// @f4 0x1428a8d70
namespace ns_Umbra_ImpOcclusionBuffer_operator_assign {
struct RenderStateBlock
{
    RenderStateBlock& operator=(const RenderStateBlock& other);

    unsigned char m_data[0x590];
};

namespace Umbra
{
class ImpOcclusionBuffer
{
 public:
    ImpOcclusionBuffer& operator=(const ImpOcclusionBuffer& other);

 private:
    RenderStateBlock m_transformer;
    void* m_buffer;
    bool m_valid;
    int m_depth;
    __m128 m_storage[0x400];
};

// src: PDB 1.10.155 0x1428a8d70 (Umbra::ImpOcclusionBuffer::operator=); the Transformer copy at +0 is the folded
// function the shared map names RenderStateBlock::operator=
ImpOcclusionBuffer& ImpOcclusionBuffer::operator=(const ImpOcclusionBuffer& other)
{
    m_valid = other.m_valid;
    m_transformer = other.m_transformer;
    m_buffer = 0;
    m_depth = other.m_depth;
    if (other.m_buffer)
    {
        m_buffer = m_storage;
        memcpy(m_buffer, other.m_buffer, sizeof(m_storage));
    }
    return *this;
}
}
}   // namespace ns_Umbra_ImpOcclusionBuffer_operator_assign

// @f4 0x1428aee10
void* Umbra_ImpOcclusionBuffer_getTransformer(void* self) {
    return self;
}

// @f4 0x1428aee20
void* Umbra_ImpOcclusionBuffer_getTransformer_2(void* self) {
    return self;
}

// @f4 0x1428b89c0
void Umbra_Transformer_operator_assign();

void Umbra_ImpOcclusionBuffer_setTransformer(void)
{
    Umbra_Transformer_operator_assign();
    return;
}

// @f4 0x1428ffaa0
struct ImageHeader {
    int32_t width;
    int32_t height;
    int32_t size;
    uint32_t format;
};

int32_t Umbra_ImpOcclusionBuffer_dump8bpp(void* context, void* data);
int32_t Umbra_ImpOcclusionBuffer_dumpFloat(void* context, void* data);

// Validates a 64x64 block image and decodes it by format.
int32_t Umbra_ImpOcclusionBuffer_dumpDebugBuffer(void* context, void* data, const ImageHeader* header) {
    if (!data) {
        return 4;
    }
    if (header->width != 64 || header->height != 64) {
        return 1;
    }
    uint32_t format = header->format;
    int32_t bits = static_cast<uint8_t>(format) * 64;
    if (header->size < (bits + 7) / 8) {
        return 2;
    }
    switch (format) {
    case 8:
        return Umbra_ImpOcclusionBuffer_dump8bpp(context, data);
    case 0x120:
        return Umbra_ImpOcclusionBuffer_dumpFloat(context, data);
    default:
        return 3;
    }
}

// @f4 0x1428ffb10
namespace ns_Umbra_ImpOcclusionBuffer_dumpFloat {
namespace Umbra {
class OcclusionBuffer {
  public:
    enum ErrorCode { Success = 0, DepthUnavailable = 4 };
    enum Format : int;
    struct BufferDesc {
        int width, height, stride;
        Format format;
    };
};
class ImpOcclusionBuffer {
    char frustumState[0x4b0];
    int depthRange;
    char queryState[0xdc];
    const __m128 *depthBuffer;
    OcclusionBuffer::ErrorCode dumpFloat(float *output, const OcclusionBuffer::BufferDesc &layout) const;
};

extern const __m128 xmm_3f8000003f8000003f8000003f800000, xmm_40000000400000004000000040000000, xmm_bf800000bf800000bf800000bf800000;

template <bool Aligned> static __forceinline void storeDepth(float *pixel, __m128 value) {
    if (Aligned)
        _mm_store_ps(pixel, value);
    else
        _mm_storeu_ps(pixel, value);
}
template <bool Aligned>
static __forceinline void copyTiles(const __m128 *&source, float *dest, __m128 scale, __m128 bias) {
    size_t remaining = 4;
    do {
        __m128 depth0 = _mm_add_ps(_mm_mul_ps(*source, scale), bias);
        source += 4;
        __m128 depth1 = _mm_add_ps(_mm_mul_ps(*source, scale), bias);
        source += 4;
        __m128 depth2 = _mm_add_ps(_mm_mul_ps(*source, scale), bias);
        source += 4;
        __m128 depth3 = _mm_add_ps(_mm_mul_ps(*source, scale), bias);
        source += 4;
        float *next = dest + 16;
        storeDepth<Aligned>(next - 16, depth0);
        storeDepth<Aligned>(next - 12, depth1);
        storeDepth<Aligned>(next - 8, depth2);
        storeDepth<Aligned>(next - 4, depth3);
        dest = next;

    } while (--remaining);
}

// src: PC_PDB_2019 0x1428ffb10
OcclusionBuffer::ErrorCode ImpOcclusionBuffer::dumpFloat(float *output,
                                                         const OcclusionBuffer::BufferDesc &layout) const {
    const __m128 *band = depthBuffer;
    if (!band)
        return OcclusionBuffer::DepthUnavailable;
    __m128 scale = xmm_3f8000003f8000003f8000003f800000;
    __m128 bias = _mm_setzero_ps();
    if (depthRange == 1) {
        scale = xmm_40000000400000004000000040000000;
        bias = xmm_bf800000bf800000bf800000bf800000;
    }
    for (int group = 0; group < 16; ++group) {
        const __m128 *row = band;
        for (int y = 0; y < 4; ++y) {
            const __m128 *source = row;
            float *dest = output;
            if ((reinterpret_cast<size_t>(dest) & 15) == 0)
                copyTiles<true>(source, dest, scale, bias);
            else
                copyTiles<false>(source, dest, scale, bias);
            ++row;
            output = reinterpret_cast<float *>(reinterpret_cast<char *>(output) + layout.stride);
        }
        band += 64;
    }
    return OcclusionBuffer::Success;
}
} // namespace Umbra
}   // namespace ns_Umbra_ImpOcclusionBuffer_dumpFloat

// @f4 0x1428fff90
namespace ns_Umbra_ImpOcclusionBuffer_init {
struct Owner {
    void Umbra_Transformer_operator_assign(void* source);
    void Umbra_ImpOcclusionBuffer_init(void* source, void* attachment);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    void* attachment;
    bool attached;
    uint32_t counter;
};

// Sets the flag at 0x598, runs the base set-up on the source, then stores the second argument and clears the
// counter at 0x59C.
void Owner::Umbra_ImpOcclusionBuffer_init(void* source, void* attachment)
{
    attached = true;
    Umbra_Transformer_operator_assign(source);
    this->attachment = attachment;
    counter = 0;
}
}   // namespace ns_Umbra_ImpOcclusionBuffer_init

// @f4 0x142900000
namespace ns_Umbra_ImpOcclusionBuffer_isAABBFullyVisible {
struct __declspec(align(16)) ClipDepth {
  float z, w, otherZ, otherW;
  ClipDepth() : z(0.f), w(0.f) {}
};
struct __declspec(align(16)) HPoint {
  float x, y, z, w;
  HPoint(const Point3 &p) : x(p.x), y(p.y), z(p.z), w(1.f) {}
  __m128 load() const { return _mm_load_ps(&x); }
};
template <class T> const T &smaller(const T &a, const T &b) {
  if (a <= b)
    return a;
  return b;
}
template <class T> const T &larger(const T &a, const T &b) {
  return a >= b ? a : b;
}

struct Int2 {
  int x, y;
};
struct OcclusionQuery {
  __m128 rows[4];
  __declspec(align(16)) float clipColumns[4][4];
  char frustumData[0x2c0];
  __m128 depthMask;
  char cameraData[0x170];
  __m128 prediction;
  char rasterState[0xa0];
  __m128i clip;
  char queryState[0x10];
  void *depthBuffer;
};
extern bool Umbra_Transformer_frustumTestBoundsFully_ActivePlaneSet(const OcclusionQuery *, const void *, const __m128 &,
                          const __m128 &);
extern bool Umbra_ImpOcclusionBuffer_isPixelAARectVisible_1(const OcclusionQuery *, const Int2 &, const Int2 &,
                          float);
extern __declspec(align(16)) const float xmm_3f8000003f8000003f8000003f800000[4];

extern const __m128i xmm_0000000000000000ffffffffffffffff;

static __m128 choose(__m128 mask, __m128 a, __m128 b) {
  return _mm_or_ps(_mm_and_ps(mask, a), _mm_andnot_ps(mask, b));
}
template <int n> static __m128 splat(__m128 x) {
  return _mm_shuffle_ps(x, x, n * 0x55);
}
static __m128 dot4(__m128 a, __m128 b) {
  __m128 v = _mm_mul_ps(a, b);
  return _mm_add_ps(
      _mm_add_ps(_mm_add_ps(splat<0>(v), splat<1>(v)), splat<2>(v)),
      splat<3>(v));
}
static __forceinline __m128 minimumXY(__m128 x, __m128 y) {
  return _mm_min_ps(_mm_unpacklo_ps(x, y), _mm_unpackhi_ps(x, y));
}
static __forceinline __m128 maximumXY(__m128 x, __m128 y) {
  return _mm_max_ps(_mm_unpacklo_ps(x, y), _mm_unpackhi_ps(x, y));
}
static __forceinline void transformBox(const OcclusionQuery &query,
                                       __m128i &pixels, __m128 boxMin,
                                       __m128 boxMax, __m128i bounds,
                                       float &area) {
  const __m128 extent = _mm_sub_ps(boxMax, boxMin);
  const __m128 dx = _mm_mul_ps(_mm_shuffle_ps(extent, extent, 0),
                               _mm_load_ps(query.clipColumns[0]));
  const __m128 dy = _mm_mul_ps(_mm_shuffle_ps(extent, extent, 0x55),
                               _mm_load_ps(query.clipColumns[1]));
  const __m128 dz = _mm_mul_ps(_mm_shuffle_ps(extent, extent, 0xaa),
                               _mm_load_ps(query.clipColumns[2]));
  __m128 origin = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(boxMin, boxMin, 0xaa),
                                        _mm_load_ps(query.clipColumns[2])),
                             _mm_load_ps(query.clipColumns[3]));
  origin = _mm_add_ps(origin, _mm_mul_ps(_mm_shuffle_ps(boxMin, boxMin, 0x55),
                                         _mm_load_ps(query.clipColumns[1])));
  origin = _mm_add_ps(origin, _mm_mul_ps(_mm_shuffle_ps(boxMin, boxMin, 0),
                                         _mm_load_ps(query.clipColumns[0])));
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
  const __m128 &farX = _mm_add_ps(_mm_shuffle_ps(dz, dz, 0), x);
  const __m128 &farY = _mm_add_ps(_mm_shuffle_ps(dz, dz, 0x55), y);
  const __m128 farW = _mm_add_ps(_mm_shuffle_ps(dz, dz, 0xff), w);
  const __m128 &zeroW = _mm_cmpeq_ps(_mm_setzero_ps(), w);
  const __m128 safeW = choose(zeroW, _mm_load_ps(xmm_3f8000003f8000003f8000003f800000), w);
  const __m128 invW = _mm_rcp_ps(safeW);
  const __m128 &zeroFarW = _mm_cmpeq_ps(_mm_setzero_ps(), farW);
  const __m128 safeFarW =
      _mm_or_ps(_mm_and_ps(zeroFarW, _mm_load_ps(xmm_3f8000003f8000003f8000003f800000)),
                _mm_andnot_ps(_mm_cmpeq_ps(_mm_setzero_ps(), farW), farW));
  const __m128 invFarW = _mm_rcp_ps(safeFarW);
  const __m128 px = _mm_mul_ps(invW, x);
  const __m128 py = _mm_mul_ps(invW, y);
  const __m128 fx = _mm_mul_ps(invFarW, farX);
  const __m128 fy = _mm_mul_ps(invFarW, farY);
  __m128 lower, upper;
  lower = minimumXY(_mm_min_ps(px, fx), _mm_min_ps(py, fy));
  upper = maximumXY(_mm_max_ps(px, fx), _mm_max_ps(py, fy));
  lower = _mm_min_ps(lower, _mm_movehl_ps(lower, lower));
  upper = _mm_max_ps(upper, _mm_movehl_ps(upper, upper));
  const __m128 limits = _mm_movelh_ps(lower, upper);
  const __m128 normalized = _mm_max_ps(
      _mm_min_ps(limits, _mm_load_ps(xmm_3f8000003f8000003f8000003f800000)), _mm_set1_ps(-1.0f));
  const __m128 size =
      _mm_sub_ps(_mm_movehl_ps(normalized, normalized), normalized);
  _mm_store_ss(&area, _mm_mul_ps(_mm_shuffle_ps(size, size, 0x55), size));
  const __m128i screen = _mm_cvttps_epi32(_mm_add_ps(
      _mm_mul_ps(_mm_set1_ps(32.f), limits),
      _mm_set_ps(32.999996185302734f, 32.999996185302734f, 32.f, 32.f)));
  const __m128i &leftTop = _mm_set_epi32(0, 0, -1, -1);
  const __m128i greater = _mm_cmpgt_epi32(screen, bounds);
  const __m128i smaller = _mm_or_si128(_mm_and_si128(greater, bounds),
                                       _mm_andnot_si128(greater, screen));
  const __m128i larger = _mm_or_si128(_mm_and_si128(greater, screen),
                                      _mm_andnot_si128(greater, bounds));
  _mm_store_si128(&pixels, _mm_castps_si128(_mm_or_ps(
                               _mm_andnot_ps(_mm_castsi128_ps(leftTop),
                                             _mm_castsi128_ps(smaller)),
                               _mm_and_ps(_mm_castsi128_ps(xmm_0000000000000000ffffffffffffffff),
                                          _mm_castsi128_ps(larger)))));
}
bool Umbra_ImpOcclusionBuffer_isAABBFullyVisible(const OcclusionQuery &query, const Point3 &low,
                   const Point3 &high) {
  HPoint low4(low), high4(high);
  __m128 minimum = _mm_sub_ps(low4.load(), query.prediction);
  __m128 maximum = _mm_add_ps(high4.load(), query.prediction);
  _mm_store_ps(&low4.x, minimum);
  _mm_store_ps(&high4.x, maximum);
  if (Umbra_Transformer_frustumTestBoundsFully_ActivePlaneSet(&query, 0, low4.load(), high4.load())) {
    if (!query.depthBuffer)
      return true;
    __m128 point = choose(query.depthMask, maximum, minimum);

    ClipDepth zw;
    _mm_store_ps(&zw.z, _mm_unpacklo_ps(dot4(query.rows[2], point),
                                        dot4(query.rows[3], point)));
    float ratio = zw.z <= 0.f ? 0.f : zw.z / zw.w;
    float positive = larger(ratio, 0.f);
    float depth = smaller(positive, 1.f);
    float area;
    __m128i pixels;
    _mm_store_si128(&pixels, _mm_setzero_si128());
    transformBox(query, pixels, minimum, maximum, query.clip, area);
    Int2 end = {_mm_cvtsi128_si32(_mm_srli_si128(pixels, 8)),
                _mm_cvtsi128_si32(_mm_srli_si128(pixels, 12))};
    Int2 start = {_mm_cvtsi128_si32(pixels),
                  _mm_cvtsi128_si32(_mm_srli_si128(pixels, 4))};
    return Umbra_ImpOcclusionBuffer_isPixelAARectVisible_1(&query, start, end, depth);
  }
  return false;
}
}   // namespace ns_Umbra_ImpOcclusionBuffer_isAABBFullyVisible

// @f4 0x142900c40
namespace ns_Umbra_ImpOcclusionBuffer_isAARectFullyVisible {
// Umbra_ImpOcclusionBuffer_isAARectFullyVisible: without the object at +0x590 the answer is true. Otherwise the amount is first mapped from -1..1 to
// 0..1 when the mode at +0x4b0 is 1; the two inputs are converted (Umbra_Transformer_transformClipXYToRaster, the third one with its flag set)
// and Umbra_ImpOcclusionBuffer_isPixelAARectVisible_1 compares them with the amount and gives the answer. The owner and the converted value are
// private stand-ins in own words.

// A converted value, returned by value.
class ConvertedValue
{
public:
    ConvertedValue() {}

    uint8_t unknown000[0x8];
};

class Owner
{
public:
    bool Umbra_ImpOcclusionBuffer_isAARectFullyVisible(const void* first, const void* second, float amount);
    ConvertedValue Umbra_Transformer_transformClipXYToRaster(const void* input, bool flag);
    bool Umbra_ImpOcclusionBuffer_isPixelAARectVisible_1(const ConvertedValue& first, const ConvertedValue& second, float amount);

    uint8_t unknown000[0x4b0];
    uint32_t unknown4b0;
    uint8_t unknown4b4[0xdc];
    void* unknown590;
};

bool Owner::Umbra_ImpOcclusionBuffer_isAARectFullyVisible(const void* first, const void* second, float amount)
{
    if (!unknown590)
        return true;
    if (unknown4b0 == 1)
        amount = amount * 0.5f + 0.5f;
    return Umbra_ImpOcclusionBuffer_isPixelAARectVisible_1(Umbra_Transformer_transformClipXYToRaster(first, false), Umbra_Transformer_transformClipXYToRaster(second, true), amount);
}
}   // namespace ns_Umbra_ImpOcclusionBuffer_isAARectFullyVisible

// @f4 0x142900ce0
// Handle to a navigation location; non-trivial, so it is returned through memory.
struct LocationHandle
{
    void* location;

    LocationHandle() {}
    LocationHandle(const LocationHandle& other) : location(other.location) {}
};

struct PositionInput;

// Path query with an owner at 0x590 and a mode at 0x4b0.
struct PathQuery
{
    uint8_t header[0x4b0];
    int mode;       // 0x4b0
    uint8_t pad4b4[0xdc];
    void* owner;    // 0x590

    LocationHandle Umbra_Transformer_transformClipXYToRaster(const PositionInput* position, bool isGoal);
    bool Umbra_ImpOcclusionBuffer_isPixelAARectVisible_0(const LocationHandle& start, const LocationHandle& goal, float weight);
    bool Umbra_ImpOcclusionBuffer_isAARectVisible(const PositionInput* start, const PositionInput* goal, float weight);
};

// Resolves both ends and runs the query; in mode 1 the weight is remapped from [-1, 1] to [0, 1].
bool PathQuery::Umbra_ImpOcclusionBuffer_isAARectVisible(const PositionInput* start, const PositionInput* goal, float weight)
{
    if (!owner)
        return true;
    if (mode == 1)
        weight = weight * 0.5f + 0.5f;
    return Umbra_ImpOcclusionBuffer_isPixelAARectVisible_0(Umbra_Transformer_transformClipXYToRaster(start, false), Umbra_Transformer_transformClipXYToRaster(goal, true), weight);
}
