// Functions of bsshader/shaders/BSUtilityShaderCommon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <math.h>
#include <float.h>

// @f4 0x14290e2a0
extern __m128 Umbra_g_intScale;
extern const __m128 xmm_00000000ffffffffffffffffffffffff;

namespace Umbra
{
	typedef __m128 SIMDRegister;
	typedef __m128i SIMDRegister32;

	static inline SIMDRegister SIMDAdd(SIMDRegister a, SIMDRegister b) { return _mm_add_ps(a, b); }
	static inline SIMDRegister SIMDSub(SIMDRegister a, SIMDRegister b) { return _mm_sub_ps(a, b); }
	static inline SIMDRegister SIMDMultiply(SIMDRegister a, SIMDRegister b) { return _mm_mul_ps(a, b); }
	static inline SIMDRegister SIMDMin(SIMDRegister a, SIMDRegister b) { return _mm_min_ps(a, b); }
	static inline SIMDRegister SIMDMax(SIMDRegister a, SIMDRegister b) { return _mm_max_ps(a, b); }
	static inline SIMDRegister SIMDBitwiseAnd(SIMDRegister a, SIMDRegister b) { return _mm_and_ps(a, b); }
	static inline SIMDRegister SIMDZero() { return _mm_setzero_ps(); }
	static inline SIMDRegister SIMDLoadAligned(const float* a) { return _mm_load_ps(a); }
	static inline void SIMDStoreAligned(float* dst, SIMDRegister a) { _mm_store_ps(dst, a); }
	template <int I> static inline SIMDRegister SIMDReplicate(SIMDRegister a) { return _mm_shuffle_ps(a, a, _MM_SHUFFLE(I, I, I, I)); }
	static inline SIMDRegister SIMDIntToFloat(SIMDRegister32 a) { return _mm_cvtepi32_ps(a); }
	static inline SIMDRegister32 SIMDSet1(int a) { return _mm_set1_epi32(a); }
	static inline SIMDRegister32 SIMDSet(int a, int b, int c, int d) { return _mm_set_epi32(d, c, b, a); }

	static inline float SIMDStoreScalar(SIMDRegister a)
	{
		float f;
		_mm_store_ss(&f, a);
		return f;
	}

	static inline SIMDRegister SIMDDot4(SIMDRegister a)
	{
		return SIMDAdd(SIMDAdd(SIMDAdd(SIMDReplicate<1>(a), SIMDReplicate<0>(a)), SIMDReplicate<2>(a)), SIMDReplicate<3>(a));
	}

	template <class T>
	static inline const T& min(const T& a, const T& b)
	{
		return (a >= b) ? b : a;
	}

	class Vector3
	{
	public:
		Vector3() {}
		Vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

		float& operator[](int i) { return lane[i]; }
		const float& operator[](int i) const { return lane[i]; }

		Vector3 operator-(const Vector3& o) const { return Vector3(x - o.x, y - o.y, z - o.z); }
		Vector3 operator+(const Vector3& o) const { return Vector3(x + o.x, y + o.y, z + o.z); }
		Vector3 operator*(float s) const { return Vector3(x * s, y * s, z * s); }
		Vector3& operator*=(float s) { x *= s; y *= s; z *= s; return *this; }
		Vector3& operator-=(const Vector3& o) { x -= o.x; y -= o.y; z -= o.z; return *this; }

		float dot(const Vector3& o) const { return y * o.y + x * o.x + z * o.z; }
		float lengthSqr() const { return y * y + x * x + z * z; }
		float length() const { return sqrtf(lengthSqr()); }
		Vector3& normalize(float& len)
		{
			float l = length();
			len = l;
			if (l != 0.0f)
			{
				float inv = 1.0f / l;
				x *= inv;
				y *= inv;
				z *= inv;
			}
			return *this;
		}

		union
		{
			struct { float x, y, z; };
			float lane[3];
		};
	};

	// four-float SIMD vector, 16-byte aligned so it loads and stores as one aligned register
	struct __declspec(align(16)) Vector4
	{
		Vector4() { v[0] = 0.0f; v[1] = 0.0f; v[2] = 0.0f; v[3] = 0.0f; }
		Vector4(const Vector3& a, float w) { v[0] = a.x; v[1] = a.y; v[2] = a.z; v[3] = w; }

		float& operator[](int i) { return v[i]; }
		const float& operator[](int i) const { return v[i]; }

		float v[4];
	};

	class Portal
	{
	public:
		bool isPolygon() const { return ((m_data >> 27) & 1) != 0; }
		int getSide() const { return (int)((m_data >> 29) & 7); }
		int getAxis() const { return getSide() >> 1; }
		int getPlaneCoord() const { return (int)(m_target & 0xffff); }
		int getMinU() const { return (int)(m_xy >> 16); }
		int getMaxU() const { return (int)(m_xy & 0xffff); }
		int getMinV() const { return (int)(m_zw >> 16); }
		int getMaxV() const { return (int)(m_zw & 0xffff); }
		uint32_t getVertexIndex() const { return m_zw >> 12; }
		int getVertexCount() const { return (int)(m_zw & 0xfff); }

		uint32_t m_data;
		uint32_t m_target;
		uint32_t m_xy;
		uint32_t m_zw;
	};

	class ImpTome
	{
	public:
		// Q14: read the y component through the value accessor to reproduce
		// the load order of a triangle-fan copy. The source vertex is unchanged.
		Vector3 getFanVertex(size_t i) const
		{
			const Vector3* p = getPortalVertices();
			Vector3 vertex;
			vertex.x = p[i].x;
			vertex.y = getPortalVertex(i)[1];
			vertex.z = p[i].z;
			return vertex;
		}

		const Vector3* getPortalVertices() const
		{
			return reinterpret_cast<const Vector3*>(reinterpret_cast<const uint8_t*>(this) + m_portalVerticesOfs);
		}

		Vector3 getPortalVertexRaw(size_t i) const
		{
			const Vector3* p = getPortalVertices();
			Vector3 r = p[i];
			return r;
		}

		Vector3 getPortalVertex(size_t i) const
		{
			const Vector3* p = getPortalVertices();
			return Vector3(p[i].x, p[i].y, p[i].z);
		}

		Vector3 getBoundsMin() const { return Vector3(m_boundsMin[0], m_boundsMin[1], m_boundsMin[2]); }
		Vector3 getBoundsMax() const { return Vector3(m_boundsMax[0], m_boundsMax[1], m_boundsMax[2]); }

		uint32_t unk00;
		uint32_t unk04;
		uint32_t unk08;
		uint32_t unk0c;
		uint32_t unk10;
		float m_boundsMin[3];
		float m_boundsMax[3];
		uint32_t unk2c;
		uint32_t unk30;
		uint32_t unk34;
		uint32_t unk38;
		uint32_t unk3c;
		uint32_t unk40;
		uint32_t unk44;
		uint32_t unk48;
		uint32_t unk4c;
		uint32_t unk50;
		uint32_t unk54;
		uint32_t unk58;
		uint32_t unk5c;
		uint32_t unk60;
		uint32_t unk64;
		uint32_t unk68;
		uint32_t unk6c;
		uint32_t m_portalVerticesOfs;
	};

	static inline float unquantize(int v)
	{
		return SIMDStoreScalar(SIMDMultiply(SIMDIntToFloat(SIMDSet1(v)), Umbra_g_intScale));
	}

	static inline SIMDRegister unquantize4(int a, int b, int c, int d)
	{
		return SIMDMultiply(SIMDIntToFloat(SIMDSet(a, b, c, d)), Umbra_g_intScale);
	}

	class MappedTome
	{
	public:
		bool intersectPortalSphere(const Portal& portal, const Vector3& point, float radius, float* insideDist, float* outsideDist) const;

		uint64_t unk00;
		uint64_t unk08;
		const ImpTome* m_tome;
	};
}

// Q14: same-unit point-to-triangle squared distance, reconstructed from the local call target.
// The helper uses an absolute determinant and rejects degenerate triangles.
// It is included for the call's register usage. Only intersectPortalSphere is claimed here.
// @f4-second-body 0x14290f570
static float Umbra_DepthFirstRegionFinder_execute_helper_2(const Umbra::Vector3& point, const Umbra::Vector3& v0, const Umbra::Vector3& v1, const Umbra::Vector3& v2)
{
	Umbra::Vector3 diff = v0 - point;
	Umbra::Vector3 edge0 = v1 - v0;
	Umbra::Vector3 edge1 = v2 - v0;
	float a00 = edge0.dot(edge0);
	float a01 = edge0.dot(edge1);
	float a11 = edge1.dot(edge1);
	float b0 = diff.dot(edge0);
	float b1 = diff.dot(edge1);
	float c = diff.dot(diff);
	float det = fabsf(a00 * a11 - a01 * a01);
	float s = a01 * b1 - a11 * b0;
	float t = a01 * b0 - a00 * b1;
	if (det < 1.0e-4f)
		return FLT_MAX;

	float sqrDist;
	if (s + t <= det)
	{
		if (s < 0.0f)
		{
			if (t < 0.0f)
			{
				if (b0 < 0.0f)
				{
					t = 0.0f;
					if (-b0 >= a00) { s = 1.0f; sqrDist = a00 + 2.0f * b0 + c; }
					else { s = -b0 / a00; sqrDist = b0 * s + c; }
				}
				else
				{
					s = 0.0f;
					if (b1 >= 0.0f) { t = 0.0f; sqrDist = c; }
					else if (-b1 >= a11) { t = 1.0f; sqrDist = a11 + 2.0f * b1 + c; }
					else { t = -b1 / a11; sqrDist = b1 * t + c; }
				}
			}
			else
			{
				s = 0.0f;
				if (b1 >= 0.0f) { t = 0.0f; sqrDist = c; }
				else if (-b1 >= a11) { t = 1.0f; sqrDist = a11 + 2.0f * b1 + c; }
				else { t = -b1 / a11; sqrDist = b1 * t + c; }
			}
		}
		else if (t < 0.0f)
		{
			t = 0.0f;
			if (b0 >= 0.0f) { s = 0.0f; sqrDist = c; }
			else if (-b0 >= a00) { s = 1.0f; sqrDist = a00 + 2.0f * b0 + c; }
			else { s = -b0 / a00; sqrDist = b0 * s + c; }
		}
		else
		{
			float invDet = 1.0f / det;
			s *= invDet;
			t *= invDet;
			sqrDist = s * (a00 * s + a01 * t + 2.0f * b0) + t * (a01 * s + a11 * t + 2.0f * b1) + c;
		}
	}
	else
	{
		if (s < 0.0f)
		{
			float tmp0 = a01 + b0;
			float tmp1 = a11 + b1;
			if (tmp1 > tmp0)
			{
				float numer = tmp1 - tmp0;
				float denom = a00 - 2.0f * a01 + a11;
				if (numer >= denom) { s = 1.0f; t = 0.0f; sqrDist = a00 + 2.0f * b0 + c; }
				else { s = numer / denom; t = 1.0f - s; sqrDist = s * (a00 * s + a01 * t + 2.0f * b0) + t * (a01 * s + a11 * t + 2.0f * b1) + c; }
			}
			else
			{
				s = 0.0f;
				if (tmp1 <= 0.0f) { t = 1.0f; sqrDist = a11 + 2.0f * b1 + c; }
				else if (b1 >= 0.0f) { t = 0.0f; sqrDist = c; }
				else { t = -b1 / a11; sqrDist = b1 * t + c; }
			}
		}
		else if (t < 0.0f)
		{
			float tmp0 = a01 + b1;
			float tmp1 = a00 + b0;
			if (tmp1 > tmp0)
			{
				float numer = tmp1 - tmp0;
				float denom = a00 - 2.0f * a01 + a11;
				if (numer >= denom) { t = 1.0f; s = 0.0f; sqrDist = a11 + 2.0f * b1 + c; }
				else { t = numer / denom; s = 1.0f - t; sqrDist = s * (a00 * s + a01 * t + 2.0f * b0) + t * (a01 * s + a11 * t + 2.0f * b1) + c; }
			}
			else
			{
				t = 0.0f;
				if (tmp1 <= 0.0f) { s = 1.0f; sqrDist = a00 + 2.0f * b0 + c; }
				else if (b0 >= 0.0f) { s = 0.0f; sqrDist = c; }
				else { s = -b0 / a00; sqrDist = b0 * s + c; }
			}
		}
		else
		{
			float numer = a11 + b1 - a01 - b0;
			if (numer <= 0.0f) { s = 0.0f; t = 1.0f; sqrDist = a11 + 2.0f * b1 + c; }
			else
			{
				float denom = a00 - 2.0f * a01 + a11;
				if (numer >= denom) { s = 1.0f; t = 0.0f; sqrDist = a00 + 2.0f * b0 + c; }
				else { s = numer / denom; t = 1.0f - s; sqrDist = s * (a00 * s + a01 * t + 2.0f * b0) + t * (a01 * s + a11 * t + 2.0f * b1) + c; }
			}
		}
	}
	return fabsf(sqrDist);
}

// src: reasoned from Umbra::ImpTome portal layout and sibling portal traversal functions
// Sphere against a stored portal shape: a disc with a triangle fan (flag bit 27) or a quantised rectangle inside the
// tile bounds. Folds the penetration depth or the gap into the optional minimum outputs; returns true when inside.
bool Umbra::MappedTome::intersectPortalSphere(const Portal& portal, const Vector3& point, float radius, float* insideDist, float* outsideDist) const
{
	float radiusSq = radius * radius;
	if (portal.isPolygon())
	{
		const ImpTome* tome = m_tome;
		uint32_t index = portal.getVertexIndex();
		int count = portal.getVertexCount();

		float innerRadius = tome->getPortalVertexRaw((size_t)index + 2)[1];
		Vector3 center = tome->getPortalVertex(index);
		const Vector3& normal = tome->getPortalVertex((size_t)index + 1);
		float outerRadius = tome->getPortalVertexRaw((size_t)index + 2)[2];
		float planeD = tome->getPortalVertexRaw((size_t)index + 2).x;

		// Q14: accumulate Y, X, Z explicitly to preserve the original product order.
		float planeDist = normal.y * point.y;
		planeDist += normal.x * point.x;
		planeDist += normal.z * point.z;
		planeDist += planeD;
		Vector3 diff = center - point;
		Vector3 proj = point - normal * planeDist;
		proj -= center;
		float dist;
		proj.normalize(dist);

		float clampedOuter = min(dist, outerRadius);
		Vector3 outerVec = diff + proj * clampedOuter;
		float outerSq = outerVec.lengthSqr();
		if (outerSq > radiusSq)
		{
			if (outsideDist)
				*outsideDist = min(sqrtf(outerSq) - radius, *outsideDist);
			return false;
		}

		float clampedInner = min(dist, innerRadius);
		Vector3 innerVec = diff + proj * clampedInner;
		float innerSq = innerVec.lengthSqr();
		if (innerSq < radiusSq)
		{
			if (insideDist)
				*insideDist = min(radius - sqrtf(innerSq), *insideDist);
			return true;
		}

		float minDistSq = FLT_MAX;
		int numTris = count - 5;
		for (int i = 0; i < numTris; i++)
		{
			Vector3 v0 = tome->getPortalVertex((size_t)index + 3);
			Vector3 v1 = tome->getPortalVertex((size_t)index + 4 + i);
			Vector3 v2 = tome->getFanVertex((size_t)index + 5 + i);
			float triDistSq = Umbra_DepthFirstRegionFinder_execute_helper_2(point, v0, v1, v2);
			minDistSq = min(triDistSq, minDistSq);
			if (!insideDist && minDistSq <= radiusSq)
				break;
		}

		bool inside = (minDistSq <= radiusSq);
		if (inside)
		{
			if (insideDist)
				*insideDist = min(radius - sqrtf(minDistSq), *insideDist);
		}
		else if (outsideDist)
		{
			*outsideDist = min(sqrtf(minDistSq) - radius, *outsideDist);
		}
		return inside;
	}

	const ImpTome* tome = m_tome;
	int axis = portal.getAxis();
	float expand = 0.0f;
	Vector3 mn = tome->getBoundsMin();
	Vector3 mx = tome->getBoundsMax();

	Vector4 boxMin;
	Vector4 boxMax;
	Vector4 uv;

	float tPlane = unquantize(portal.getPlaneCoord());
	SIMDRegister t4 = unquantize4(portal.getMinU(), portal.getMaxU(), portal.getMinV(), portal.getMaxV());
	SIMDStoreAligned(uv.v, t4);

	float p = mn[axis] * (1.0f - tPlane) + mx[axis] * tPlane;
	boxMax[axis] = p;
	boxMin[axis] = p;

	int a1 = (axis + 1) % 3;
	float lo1 = mn[a1];
	float hi1 = mx[a1];
	boxMin[a1] = (lo1 * (1.0f - uv[0]) + hi1 * uv[0]) - expand;
	boxMax[a1] = (lo1 * (1.0f - uv[1]) + hi1 * uv[1]) + expand;

	int a2 = (a1 + 1) % 3;
	float lo2 = mn[a2];
	float hi2 = mx[a2];
	boxMin[a2] = (lo2 * (1.0f - uv[2]) + hi2 * uv[2]) - expand;
	boxMax[a2] = (lo2 * (1.0f - uv[3]) + hi2 * uv[3]) + expand;

	Vector4 pt(point, 0.0f);

	SIMDRegister pVec = SIMDLoadAligned(pt.v);
	SIMDRegister clamped = SIMDMin(SIMDLoadAligned(boxMax.v), SIMDMax(SIMDLoadAligned(boxMin.v), pVec));
	SIMDRegister delta = SIMDBitwiseAnd(SIMDSub(clamped, pVec), xmm_00000000ffffffffffffffffffffffff);
	float distSq = SIMDStoreScalar(SIMDDot4(SIMDMultiply(delta, delta)));

	bool inside = (distSq <= radiusSq);
	if (inside)
	{
		if (insideDist)
			*insideDist = min(radius - sqrtf(distSq), *insideDist);
	}
	else if (outsideDist)
	{
		*outsideDist = min(sqrtf(distSq) - radius, *outsideDist);
	}
	return inside;
}
