// Functions of Umbra/ShadowCullerExt in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <float.h>
#include <new>
#include <stdint.h>
#include <emmintrin.h>
#include <cstdint>
#include <algorithm>

// @f4 0x1428a85b0
void Umbra_ImpShadowCuller_operator_assign(char* a, char* b);

// Runs Umbra_ImpShadowCuller_operator_assign on the 16-aligned buffers.
char* Umbra_ShadowCullerExt_ctor(char* first, char* second)
{
    char* b;
    if (!second) {
        b = 0;
    } else {
        b = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(second) + 0xF) & ~static_cast<uintptr_t>(0xF));
    }
    char* a = first ? reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(first) + 0xF) & ~static_cast<uintptr_t>(0xF)) : 0;
    Umbra_ImpShadowCuller_operator_assign(a, b);
    return first;
}

// @f4 0x1428a85f0
namespace ns_Umbra_ShadowCullerExt_ctor_2 {
namespace Umbra
{
class ImpShadowCullerExt;
void Umbra_ImpShadowCuller_ctor(ImpShadowCullerExt* imp);

class ImpShadowCullerExt
{
public:
    ImpShadowCullerExt()
    {
        Umbra_ImpShadowCuller_ctor(this);
    }
};

class ShadowCullerExt
{
public:
    ShadowCullerExt();

private:
    unsigned char m_mem[0x1d0];
};

// src: PDB 1.10.155 0x1428a85f0 (Umbra::ShadowCullerExt::ShadowCullerExt)
ShadowCullerExt::ShadowCullerExt()
{
    void* mem = this ? (void*)(((uintptr_t)this + 15) & ~(uintptr_t)15) : 0;
    new (mem) ImpShadowCullerExt;
}
}
}   // namespace ns_Umbra_ShadowCullerExt_ctor_2

// @f4 0x1428a9540
void Umbra_ImpShadowCuller_operator_assign(char* a, char* b);

// Runs Umbra_ImpShadowCuller_operator_assign on the 16-aligned buffers.
char* Umbra_ShadowCullerExt_operator_assign(char* first, char* second)
{
    char* b;
    if (!second) {
        b = 0;
    } else {
        b = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(second) + 0xF) & ~static_cast<uintptr_t>(0xF));
    }
    char* a = first ? reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(first) + 0xF) & ~static_cast<uintptr_t>(0xF)) : 0;
    Umbra_ImpShadowCuller_operator_assign(a, b);
    return first;
}

// @f4 0x1428aeb40
void Umbra_ImpReceiverMaskBuffer_init(char* a, char* b, char* c);

// Runs Umbra_ImpReceiverMaskBuffer_init on the 2-aligned second buffer and the 16-aligned first buffer (+0xf0).
int Umbra_ShadowCullerExt_getReceiverMaskBuffer(char* first, char* second)
{
    char* a;
    if (!second) {
        a = 0;
    } else {
        a = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(second) + 1) & ~static_cast<uintptr_t>(1));
    }
    char* b = first ? reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(first) + 0xF) & ~static_cast<uintptr_t>(0xF)) : 0;
    Umbra_ImpReceiverMaskBuffer_init(a, b + 0xf0, b);
    return 0;
}

// @f4 0x1428b11d0
namespace ns_Umbra_ShadowCullerExt_isAABBActive {
namespace Umbra
{
	typedef __m128 SIMDRegister;
	typedef __m128i SIMDRegister32;

	static __forceinline SIMDRegister SIMDAdd(SIMDRegister a, SIMDRegister b) { return _mm_add_ps(a, b); }
	static __forceinline SIMDRegister SIMDMultiply(SIMDRegister a, SIMDRegister b) { return _mm_mul_ps(a, b); }
	static __forceinline SIMDRegister SIMDMin(SIMDRegister a, SIMDRegister b) { return _mm_min_ps(a, b); }
	static __forceinline SIMDRegister SIMDMax(SIMDRegister a, SIMDRegister b) { return _mm_max_ps(a, b); }
	static __forceinline SIMDRegister SIMDBitwiseOr(SIMDRegister a, SIMDRegister b) { return _mm_or_ps(a, b); }
	static __forceinline SIMDRegister SIMDCompareGT(SIMDRegister a, SIMDRegister b) { return _mm_cmpgt_ps(a, b); }
	static __forceinline SIMDRegister SIMDSelect(SIMDRegister a, SIMDRegister b, SIMDRegister mask) { return _mm_or_ps(_mm_and_ps(mask, b), _mm_andnot_ps(mask, a)); }
	static __forceinline SIMDRegister SIMDZero() { return _mm_setzero_ps(); }
	static __forceinline int SIMDBitMask(SIMDRegister a) { return _mm_movemask_ps(a); }
	static __forceinline SIMDRegister SIMDLoadAligned(const float* a) { return _mm_load_ps(a); }
	static __forceinline SIMDRegister SIMDLowToHigh(SIMDRegister a, SIMDRegister b) { return _mm_movelh_ps(a, b); }
	template <int I> static __forceinline SIMDRegister SIMDReplicate(SIMDRegister a) { return _mm_shuffle_ps(a, a, _MM_SHUFFLE(I, I, I, I)); }
	static __forceinline SIMDRegister32 SIMDFloatToInt(SIMDRegister a) { return _mm_cvttps_epi32(a); }

	struct __declspec(align(16)) Vector4i
	{
		int i;
		int j;
		int k;
		int l;
	};

	class Vector3
	{
	public:
		float x;
		float y;
		float z;
	};

	struct __declspec(align(16)) Vector4
	{
		Vector4(const Vector3& v, float w_) : x(v.x), y(v.y), z(v.z), w(w_) {}
		float x;
		float y;
		float z;
		float w;
	};

	static __forceinline SIMDRegister SIMDDot4(SIMDRegister a)
	{
		return SIMDAdd(SIMDAdd(SIMDAdd(SIMDReplicate<1>(a), SIMDReplicate<0>(a)), SIMDReplicate<2>(a)), SIMDReplicate<3>(a));
	}

	static __forceinline SIMDRegister SIMDLoadVector3(const Vector3& v)
	{
		Vector4 v4(v, 1.f);
		return SIMDLoadAligned(&v4.x);
	}

	struct ShadowVolume
	{
		SIMDRegister m_edges[30];
		SIMDRegister m_planes[22];
		SIMDRegister m_planeMasks[22];
		int unk4a0;
		int unk4a4;
		int unk4a8;
		int m_numPlanes;
		int unk4b0;
		int unk4b4;
		int unk4b8;
		int unk4bc;
		int unk4c0;
		int unk4c4;
		int unk4c8;
		int unk4cc;
		int unk4d0;
		int m_planeIdx[23];
		SIMDRegister m_boundsMin;
		SIMDRegister m_boundsMax;

		__forceinline SIMDRegister planeDistance(SIMDRegister mn, SIMDRegister mx, int p) const
		{
			SIMDRegister corner = SIMDSelect(mn, mx, m_planeMasks[p]);
			return SIMDDot4(SIMDMultiply(corner, m_planes[p]));
		}
	};

	struct ImpShadowCuller
	{
		uint64_t unk00;
		uint64_t unk08;
		uint64_t unk10;
		uint64_t unk18;
		uint64_t unk20;
		uint64_t unk28;
		uint64_t unk30;
		uint64_t unk38;
		SIMDRegister m_toGrid[4];
		SIMDRegister unk80;
		SIMDRegister unk90;
		SIMDRegister unkA0;
		SIMDRegister unkB0;
		SIMDRegister m_gridScale;
		SIMDRegister m_gridMax;
		SIMDRegister m_depthScale;
		unsigned short m_depth[0x4000];
		SIMDRegister unk80F0;
		SIMDRegister unk8100;
		ShadowVolume m_volume;
		SIMDRegister unk8660;
		SIMDRegister unk8670;
		SIMDRegister unk8680;
		SIMDRegister unk8690;
		SIMDRegister unk86a0;
		uint64_t unk86b0;
		bool m_useDepth;

		__forceinline void projectRect(SIMDRegister lo, SIMDRegister hi, SIMDRegister scale, SIMDRegister32& rect) const
		{
			SIMDRegister zero = SIMDZero();
			rect = _mm_setzero_si128();
			SIMDRegister bias = SIMDAdd(_mm_set_ps(1.f, 1.f, 0.f, 0.f), scale);
			SIMDRegister gridPos = SIMDAdd(SIMDMultiply(SIMDLowToHigh(lo, hi), scale), bias);
			_mm_store_si128(&rect, SIMDFloatToInt(SIMDMin(m_gridMax, SIMDMax(zero, gridPos))));
		}

		__forceinline void projectDepth(SIMDRegister lo, Vector4i& depth) const
		{
			SIMDRegister zero = SIMDZero();
			SIMDRegister depthScale = m_depthScale;
			_mm_store_si128(reinterpret_cast<SIMDRegister32*>(&depth), SIMDFloatToInt(SIMDMin(depthScale, SIMDMax(zero, SIMDMultiply(SIMDReplicate<2>(lo), depthScale)))));
		}

		__forceinline bool isDepthVisible(SIMDRegister bmin, SIMDRegister bmax) const
		{
			SIMDRegister scale = m_gridScale;
			Vector4i depth;
			depth.i = 0;

			SIMDRegister m0 = m_toGrid[0];
			SIMDRegister m1 = m_toGrid[1];
			SIMDRegister m2 = m_toGrid[2];
			SIMDRegister m3 = m_toGrid[3];
			SIMDRegister ax = SIMDMultiply(SIMDReplicate<0>(bmin), m0);
			SIMDRegister ay = SIMDMultiply(SIMDReplicate<1>(bmin), m1);
			SIMDRegister az = SIMDMultiply(SIMDReplicate<2>(bmin), m2);
			SIMDRegister bx = SIMDMultiply(SIMDReplicate<0>(bmax), m0);
			SIMDRegister by = SIMDMultiply(SIMDReplicate<1>(bmax), m1);
			SIMDRegister bz = SIMDMultiply(SIMDReplicate<2>(bmax), m2);
			SIMDRegister mX = SIMDCompareGT(ax, bx);
			SIMDRegister mY = SIMDCompareGT(ay, by);
			SIMDRegister mZ = SIMDCompareGT(az, bz);
			SIMDRegister lo = SIMDAdd(SIMDSelect(ax, bx, mX), m3);
			SIMDRegister hi = SIMDAdd(SIMDSelect(bx, ax, mX), m3);
			lo = SIMDAdd(lo, SIMDSelect(ay, by, mY));
			lo = SIMDAdd(lo, SIMDSelect(az, bz, mZ));
			hi = SIMDAdd(hi, SIMDSelect(by, ay, mY));
			hi = SIMDAdd(hi, SIMDSelect(bz, az, mZ));

			SIMDRegister32 rect;
			projectRect(lo, hi, scale, rect);
			projectDepth(lo, depth);

			for (int y = rect.m128i_i32[1]; y < rect.m128i_i32[3]; y++)
			{
				for (int x = rect.m128i_i32[0]; x < rect.m128i_i32[2]; x++)
				{
					if (depth.i < m_depth[y * 128 + x])
						return true;
				}
			}
			return false;
		}

		__forceinline bool isAABBActivePlanes(SIMDRegister bmin, SIMDRegister bmax) const
		{
			const ShadowVolume& volume = m_volume;
			int numPlanes = volume.m_numPlanes;
			const int* planeIdx = volume.m_planeIdx;
			if (numPlanes)
			{
				SIMDRegister outside = SIMDBitwiseOr(SIMDCompareGT(bmin, volume.m_boundsMax), SIMDCompareGT(volume.m_boundsMin, bmax));
				SIMDRegister zero = SIMDZero();
				SIMDRegister minDist = zero;
				while (numPlanes >= 4)
				{
					int p0 = planeIdx[0];
					int p1 = planeIdx[1];
					int p2 = planeIdx[2];
					int p3 = planeIdx[3];
					planeIdx += 4;
					SIMDRegister d0 = volume.planeDistance(bmin, bmax, p0);
					SIMDRegister d1 = volume.planeDistance(bmin, bmax, p1);
					SIMDRegister d2 = volume.planeDistance(bmin, bmax, p2);
					SIMDRegister d3 = volume.planeDistance(bmin, bmax, p3);
					minDist = SIMDMin(minDist, SIMDMin(SIMDMin(d0, d1), SIMDMin(d2, d3)));
					numPlanes -= 4;
				}
				switch (numPlanes)
				{
				case 3:
				{
					int p = *planeIdx++;
					minDist = SIMDMin(minDist, volume.planeDistance(bmin, bmax, p));
				}
				case 2:
				{
					int p = *planeIdx++;
					minDist = SIMDMin(minDist, volume.planeDistance(bmin, bmax, p));
				}
				case 1:
				{
					int p = *planeIdx++;
					minDist = SIMDMin(minDist, volume.planeDistance(bmin, bmax, p));
				}
				}
				if (SIMDBitMask(SIMDBitwiseOr(SIMDCompareGT(zero, minDist), outside)))
					return false;
			}
			return true;
		}

		__forceinline bool isAABBActive(SIMDRegister bmin, SIMDRegister bmax) const
		{
			return isAABBActivePlanes(bmin, bmax) && (!m_useDepth || isDepthVisible(bmin, bmax));
		}
	};

	class ShadowCullerExt
	{
	public:
		bool isAABBActive(const Vector3& mn, const Vector3& mx) const;

		const ImpShadowCuller* getImp() const
		{
			if (!this)
				return 0;
			return reinterpret_cast<const ImpShadowCuller*>((reinterpret_cast<uintptr_t>(this) + 15) & ~uintptr_t(15));
		}

		uint64_t m_mem;
	};
}

// src: reasoned from the isAABBActive overload at 0x1428b17d0 and shadow visibility callers
bool Umbra::ShadowCullerExt::isAABBActive(const Vector3& mn, const Vector3& mx) const
{
	return getImp()->isAABBActive(SIMDLoadVector3(mn), SIMDLoadVector3(mx));
}
}   // namespace ns_Umbra_ShadowCullerExt_isAABBActive

// @f4 0x1428b17d0
namespace ns_Umbra_ShadowCullerExt_isAABBActive_uint {
namespace Umbra {
class Vector3 {
  public:
    float x, y, z;
};
class __declspec(align(16)) Vector4 {
  public:
    float x, y, z, w;
    Vector4(const Vector3 &p) : x(p.x), y(p.y), z(p.z), w(1.0f) {}
    __m128 load() const { return _mm_load_ps(&x); }
};

static __forceinline __m128 select(__m128 mask, __m128 a, __m128 b) {
    return _mm_or_ps(_mm_and_ps(mask, a), _mm_andnot_ps(mask, b));
}

struct ActivePlaneSet;
class Transformer {
  public:
    __m128 transformData[30];
    __m128 planes[22], signMasks[22];
    Vector3 camera;
    int count;
    int cameraState[9];
    int indices[22];
    __m128 boundsMin, boundsMax;
    __m128 projectionData[4];

    static __m128 sum(__m128 product) {
        const __m128 x = _mm_shuffle_ps(product, product, 0);
        const __m128 y = _mm_shuffle_ps(product, product, 0x55);
        const __m128 z = _mm_shuffle_ps(product, product, 0xaa);
        const __m128 w = _mm_shuffle_ps(product, product, 0xff);
        return _mm_add_ps(_mm_add_ps(_mm_add_ps(y, x), z), w);
    }
    static __m128 choose(__m128 sign, __m128 low, __m128 high) {
        return _mm_or_ps(_mm_and_ps(sign, high), _mm_andnot_ps(sign, low));
    }
    __forceinline bool intersects(__m128 low, __m128 high) const {
        const Transformer &volume = *this;
        int count = volume.count;
        const int *indices = volume.indices;
        const __m128 hi = _mm_cmpgt_ps(low, volume.boundsMax);
        const __m128 lo = _mm_cmpgt_ps(volume.boundsMin, high);
        if (!count)
            return true;
        const __m128 outside = _mm_or_ps(hi, lo);
        __m128 minimum = _mm_setzero_ps();
        while (count >= 4) {
            const int aIndex = indices[0];
            const int bIndex = indices[1];
            const int cIndex = indices[2];
            const int dIndex = indices[3];
            indices += 4;
            const __m128 aMask = volume.signMasks[aIndex];
            const __m128 a =
                volume.sum(_mm_mul_ps(volume.choose(aMask, low, high), volume.planes[aIndex]));
            const __m128 bMask = volume.signMasks[bIndex];
            const __m128 b =
                volume.sum(_mm_mul_ps(volume.choose(bMask, low, high), volume.planes[bIndex]));
            const __m128 cMask = volume.signMasks[cIndex];
            const __m128 c =
                volume.sum(_mm_mul_ps(volume.choose(cMask, low, high), volume.planes[cIndex]));
            const __m128 dMask = volume.signMasks[dIndex];
            const __m128 d =
                volume.sum(_mm_mul_ps(volume.choose(dMask, low, high), volume.planes[dIndex]));
            minimum = _mm_min_ps(minimum, _mm_min_ps(_mm_min_ps(a, b), _mm_min_ps(c, d)));
            count -= 4;
        }
        switch (count) {
        case 3: {
            const int index = *indices;
            ++indices;
            const __m128 sign = volume.signMasks[index];
            const __m128 corner = _mm_or_ps(_mm_and_ps(sign, high), _mm_andnot_ps(sign, low));
            const __m128 product = _mm_mul_ps(corner, volume.planes[index]);
            minimum = _mm_min_ps(minimum, volume.sum(product));
        }
        case 2: {
            const int index = *indices;
            ++indices;
            const __m128 sign = volume.signMasks[index];
            const __m128 corner = _mm_or_ps(_mm_and_ps(sign, high), _mm_andnot_ps(sign, low));
            const __m128 product = _mm_mul_ps(corner, volume.planes[index]);
            minimum = _mm_min_ps(minimum, volume.sum(product));
        }
        case 1: {
            const int index = *indices;
            const __m128 sign = volume.signMasks[index];
            const __m128 corner = _mm_or_ps(_mm_and_ps(sign, high), _mm_andnot_ps(sign, low));
            const __m128 product = _mm_mul_ps(corner, volume.planes[index]);
            minimum = _mm_min_ps(minimum, volume.sum(product));
        }
        }
        return static_cast<bool>(
            _mm_movemask_ps(_mm_or_ps(_mm_cmplt_ps(minimum, _mm_setzero_ps()), outside)) == 0);
    }
};
static_assert(sizeof(Transformer) == 0x590, "Transformer stride");
// Each cascade reads the same two corner slots throughout the loop.
extern bool Umbra_Transformer_frustumTestBounds(const Transformer *, const __m128 &, const __m128 &);
// The optional test takes fresh copies of both vectors on each call.
extern bool Umbra_Transformer_frustumTestBoundsFully_ActivePlaneSet(const Transformer *, const ActivePlaneSet *, __m128, __m128);

struct ShadowMap {
    __m128 rows[4], columns[4], inverse[4];
    __m128 scale, dimensions, depthScale;
    unsigned short depths[128][128];
    __m128 depthRange[2];

    __forceinline bool visible(__m128 low, __m128 high) const {
        const __m128 columnX = columns[0];
        const __m128 columnY = columns[1];
        const __m128 columnZ = columns[2];
        const __m128 columnW = columns[3];
        const __m128 lxLane = _mm_shuffle_ps(low, low, 0);
        const __m128 lyLane = _mm_shuffle_ps(low, low, 0x55);
        const __m128 lzLane = _mm_shuffle_ps(low, low, 0xaa);
        const __m128 hxLane = _mm_shuffle_ps(high, high, 0);
        const __m128 hyLane = _mm_shuffle_ps(high, high, 0x55);
        const __m128 hzLane = _mm_shuffle_ps(high, high, 0xaa);
        __m128 lx = _mm_mul_ps(lxLane, columnX);
        __m128 ly = _mm_mul_ps(lyLane, columnY);
        __m128 lz = _mm_mul_ps(lzLane, columnZ);
        __m128 hx = _mm_mul_ps(hxLane, columnX);
        __m128 hy = _mm_mul_ps(hyLane, columnY);
        __m128 hz = _mm_mul_ps(hzLane, columnZ);
        __m128 mx = _mm_cmplt_ps(hx, lx), my = _mm_cmplt_ps(hy, ly), mz = _mm_cmplt_ps(hz, lz);
        __m128 minimum =
            _mm_add_ps(_mm_add_ps(_mm_add_ps(columnW, select(mx, hx, lx)), select(my, hy, ly)),
                       select(mz, hz, lz));
        __m128 maximum =
            _mm_add_ps(_mm_add_ps(_mm_add_ps(columnW, select(mx, lx, hx)), select(my, ly, hy)),
                       select(mz, lz, hz));

        __m128i bounds, projectedDepth;
        _mm_store_si128(&bounds, _mm_setzero_si128());
        projectedDepth.m128i_i32[0] = 0;

        // Round the upper bounds outward for the half-open scan.
        __m128 rect = _mm_movelh_ps(minimum, maximum);
        rect = _mm_add_ps(_mm_mul_ps(rect, scale), _mm_add_ps(scale, _mm_set_ps(1.f, 1.f, 0.f, 0.f)));
        rect = _mm_min_ps(dimensions, _mm_max_ps(_mm_setzero_ps(), rect));
        __m128 z = _mm_mul_ps(_mm_shuffle_ps(minimum, minimum, 0xaa), depthScale);
        z = _mm_min_ps(depthScale, _mm_max_ps(_mm_setzero_ps(), z));
        _mm_store_si128(&bounds, _mm_cvttps_epi32(rect));
        _mm_store_si128(&projectedDepth, _mm_cvttps_epi32(z));

        for (int y = bounds.m128i_i32[1]; y < bounds.m128i_i32[3]; ++y)
            for (int x = bounds.m128i_i32[0]; x < bounds.m128i_i32[2]; ++x)
                if (projectedDepth.m128i_i32[0] < depths[y][x])
                    return true;
        return false;
    }
};

struct ShadowCuller {
    ShadowMap map;
    Transformer frustum;
    __m128 shadowBounds;
    unsigned lightData[2];
    bool useMap;
    unsigned flags;
    int cascadeCount;
    Transformer cascades[32];
};

class ShadowCullerExt {
    unsigned char storage[sizeof(ShadowCuller) + 15];
    const ShadowCuller *getImplementation() const {
        if (!this)
            return 0;
        return reinterpret_cast<const ShadowCuller *>((reinterpret_cast<uintptr_t>(storage) + 15) &
                                                      ~uintptr_t(15));
    }

  public:
    bool isAABBActive(const Vector3 &, const Vector3 &, unsigned &) const;
};

// src: PDB 1.10.155 0x1428b17d0
bool ShadowCullerExt::isAABBActive(const Vector3 &mn, const Vector3 &mx, unsigned &mask) const {
    const ShadowCuller *culler = getImplementation();
    mask = 0;
    Vector4 low(mn);
    const __m128 &minPoint = low.load();
    Vector4 high(mx);
    const __m128 &maxPoint = high.load();
    bool stopWhenInside = (culler->flags & 16) != 0;
    if (!culler->frustum.intersects(minPoint, maxPoint) ||
        (culler->useMap && !culler->map.visible(minPoint, maxPoint)))
        return false;
    if (!culler->cascadeCount)
        return true;
    int i = 0;
    if (i < culler->cascadeCount) {
        const __m128 hi = high.load();
        const __m128 lo = low.load();
        do {
            const Transformer &cascade = culler->cascades[i];
            if (Umbra_Transformer_frustumTestBounds(&cascade, lo, hi)) {
                mask |= 1u << i;
                if (stopWhenInside && Umbra_Transformer_frustumTestBoundsFully_ActivePlaneSet(&cascade, 0, low.load(), high.load()))
                    break;
            }
        } while (++i < culler->cascadeCount);
    }
    return mask != 0;
}
} // namespace Umbra
}   // namespace ns_Umbra_ShadowCullerExt_isAABBActive_uint
