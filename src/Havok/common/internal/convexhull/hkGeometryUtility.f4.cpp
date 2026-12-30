// Functions of Havok/common/internal/convexhull/hkGeometryUtility in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hkStridedVertices.h"
#include "havok_base.h"

// @f4 0x14169ef90  Havok/common/internal/convexhull/hkGeometryUtility.cpp:117
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace ns_getMeanAndCovariance {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Q14: stand-in for the SDK's pseudo-random generator (no shared header declares it): seed and current value at
// 0x0 and 0x4, size 0x8; the inline constructor sets both from the seed, as the two stores before the call show.
class hkPseudoRandomGenerator
{
public:
	hkPseudoRandomGenerator(int s)
	{
		m_seed = hkUint32(s);
		m_current = m_seed;
	}
	void getRandomVector01( hkVector4& vecOut );
private:
	hkUint32 m_seed;
	hkUint32 m_current;
};

// src: PC_PDB_2019 0x14169ef90
// Mean and covariance of a triangle soup: each triangle contributes its centroid weighted by its area.
void getMeanAndCovariance(const float* vertexArray, int numVertices, int striding, hkMatrix3f& cov, hkVector4f& mu, hkBool perturb)
{
	hkSimdReal totalArea; totalArea.setZero();
	const int numTriangles = numVertices / 3;
	hkVector4 mean; mean.setZero();
	hkArray<hkVector4> mbuffer;
	hkVector4* m = mbuffer.expandBy(numTriangles);

	cov.setZero();

	const float* v = vertexArray;
	int j, k;
	for (int i = 0; i < numTriangles; i++)
	{
		hkVector4 p, q, r;
		p.load<3>(v);
		v = hkAddByteOffsetConst(v, striding);
		q.load<3>(v);
		v = hkAddByteOffsetConst(v, striding);
		r.load<3>(v);
		v = hkAddByteOffsetConst(v, striding);

		hkVector4 e0, e1;
		hkSimdReal area;
		if (perturb)
		{
			hkPseudoRandomGenerator prng(numVertices);
			hkVector4 randvec;
			prng.getRandomVector01(randvec);
			hkVector4 pp; pp.setAddMul(p, randvec, hkSimdReal::fromFloat(0.01f));
			e0.setSub(pp, q);
			e1.setSub(p, r);
			hkVector4 n; n.setCross(e0, e1);
			area = n.length<3>() * hkSimdReal::getConstant<HK_QUADREAL_INV_2>();
		}
		else
		{
			e0.setSub(p, q);
			e1.setSub(p, r);
			hkVector4 n; n.setCross(e0, e1);
			area = n.length<3>() * hkSimdReal::getConstant<HK_QUADREAL_INV_2>();
		}

		if (area.isGreaterZero())
		{
			hkVector4 mh;
			mh.setAdd(p, q);
			mh.add(r);
			mh.mul(hkSimdReal::getConstant<HK_QUADREAL_INV_3>());
			totalArea.add(area);
			m[i] = mh;
			mean.addMul(area, m[i]);
			const hkReal Ak = area.getReal();
			for (j = 0; j < 3; j++) for (k = 0; k < 3; k++) cov(j,k) += Ak * (9.0f * m[i](j) * m[i](k) + p(j)*p(k) + q(j)*q(k) + r(j)*r(k));
		}
		else
		{
			m[i].setAdd(p, q);
			m[i].add(r);
			m[i].mul(hkSimdReal::getConstant<HK_QUADREAL_INV_3>());
			for (j = 0; j < 3; j++) for (k = 0; k < 3; k++) cov(j,k) += (p(j)*p(k) + q(j)*q(k) + r(j)*r(k));
		}
	}

	if (totalArea.isLessEqualZero())
	{
		mu.setZero();
		cov.setIdentity();
		return;
	}

	hkSimdReal invArea; invArea.setReciprocal(totalArea);
	mean.mul(invArea);
	const hkReal ta = totalArea.getReal();
	for (j = 0; j < 3; j++) for (k = 0; k < 3; k++) cov(j,k) = (cov(j,k) * (1.0f / 12.0f)) - (mean(j) * mean(k)) * ta;
	mu = mean;
}
}   // namespace ns_getMeanAndCovariance
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

// @f4 0x14169fd10  Havok/common/internal/convexhull/hkGeometryUtility.cpp:492
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

class hkSphere {
public:
    hkVector4f m_pos;
};
class hkGeometryUtility {
public:
    static hkSphere createMinBoundingSphere(const hkStridedVertices& vertices);
};

// src: PC_PDB_2019 0x14169fd10
bool getIsBoxGeometry(const hkArray<hkVector4f>& vertices, hkVector4f& halfExtents,
                      hkTransformf& boxToGeom, hkReal epsilonR) {
    const hkSimdFloat32 epsilon = hkSimdFloat32::fromFloat(epsilonR);
    hkStridedVertices stridedVerts;
    stridedVerts.m_numVertices = vertices.getSize();
    stridedVerts.m_vertices = reinterpret_cast<const hkReal*>(vertices.begin());
    stridedVerts.m_striding = sizeof(hkVector4f);
    const hkVector4f sphereCenter = hkGeometryUtility::createMinBoundingSphere(stridedVerts).m_pos;
    const hkSimdFloat32 sphereRadius = sphereCenter.getComponent<3>();
    hkArray<hkVector4f> ttemp(8);
    hkArray<hkVector4f> possible_points;
    const int count = vertices.getSize();
    for (int i = 0; i < count; ++i) {
        hkVector4f delta; delta.setSub(vertices[i], sphereCenter);
        hkSimdFloat32 difference;
        difference.setAbs(delta.length<3>() - sphereRadius);
        if (difference < epsilon) possible_points.pushBack(vertices[i]);
    }
    if (possible_points.getSize() != 8) return false;
    for (int i = 0; i < 8; ++i) ttemp[i] = possible_points[i];
    hkVector4f edge0, edge1;
    edge0.setSub(ttemp[0], ttemp[1]);
    edge1.setSub(ttemp[0], ttemp[2]);
    for (int i = 3; i < 8; ++i) {
        hkVector4f edge; edge.setSub(ttemp[0], ttemp[i]);
        if (edge.lengthSquared<3>() < edge0.lengthSquared<3>()) {
            if (edge0.lengthSquared<3>() < edge1.lengthSquared<3>()) edge1 = edge0;
            edge0 = edge;
        } else if (edge.lengthSquared<3>() < edge1.lengthSquared<3>()) {
            edge1 = edge;
        }
    }
    if (edge1.dot<3>(edge0) > hkSimdFloat32::fromFloat(1e-5f)) return false;
    hkVector4f normal; normal.setCross(edge0, edge1);
    edge0.normalize<3>(); edge1.normalize<3>(); normal.normalize<3>();
    hkRotationf rot;
    rot.setCols(edge0, edge1, normal);
    rot.invert(0.01f);
    for (int i = 0; i < 8; ++i) rot.multiplyVector(ttemp[i], ttemp[i]);
    hkVector4f minimum = ttemp[0], maximum = ttemp[0];
    for (int i = 1; i < 8; ++i) {
        minimum.setMin(minimum, ttemp[i]);
        maximum.setMax(maximum, ttemp[i]);
    }
    const hkSimdFloat32 tolerance = hkSimdFloat32::fromFloat(0.001f);
    for (int i = 0; i < 8; ++i) {
        if (!(ttemp[i].allEqual<3>(minimum, tolerance) |
              ttemp[i].allEqual<3>(maximum, tolerance))) return false;
    }
    halfExtents = maximum;
    halfExtents.sub(minimum);
    halfExtents.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    hkTransformf geomToBox;
    geomToBox.setRotation(rot);
    hkVector4f translation; translation.setAdd(maximum, minimum);
    hkSimdFloat32 minusHalf;
    hkSimdFloat32 zero; zero.setZero();
    minusHalf.setSub(zero, hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    translation.mul(minusHalf);
    geomToBox.setTranslation(translation);
    boxToGeom.setInverse(geomToBox);
    const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    hkVector4f absolute;
    hkSimdFloat32 deviation;
    absolute.setAbs(rot.getColumn<0>());
    deviation.setAbs(absolute.horizontalMax<3>() - one);
    if (deviation < epsilon) {
        absolute.setAbs(rot.getColumn<1>());
        deviation.setAbs(absolute.horizontalMax<3>() - one);
        if (deviation < epsilon) {
            absolute.setAbs(rot.getColumn<2>());
            deviation.setAbs(absolute.horizontalMax<3>() - one);
            if (deviation < epsilon) {
                boxToGeom.getRotation().multiplyVector(halfExtents, halfExtents);
                halfExtents.zeroComponent<3>();
                halfExtents.setAbs(halfExtents);
                rot.setIdentity();
                boxToGeom.setRotation(rot);
            }
        }
    }
    geomToBox.setInverse(boxToGeom);
    hkVector4f limit;
    hkVector4f scale; scale.setAll(1.001f);
    limit.setMul(scale, halfExtents);
    for (int i = 0; i < vertices.getSize(); ++i) {
        hkVector4f point; geomToBox.getRotation().multiplyVector(vertices[i], point);
        point.add(geomToBox.getTranslation());
        if (limit.less(point).anyIsSet<hkVector4ComparisonMask::MASK_XYZ>()) return false;
    }
    return true;
}
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

// @f4 0x1416a2140  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hkVector4f_dtor {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x1416a2140
extern unsigned int hkMemoryRouter_s_memoryRouter;


extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkLifoAllocator
{
public:
	static void free(void* p, int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
		int iSize16 = (iSize + 0xF) & ~0xF;
		if (iSize <= pAlloc->m_iBlockSize
			&& (char*)p + iSize16 == pAlloc->m_pCur
			&& pAlloc->m_pBlockStart != p)
		{
			pAlloc->m_pCur = (char*)p;
			return;
		}
		pAlloc->slowBlockFree(p, iSize16);
	}

	char m_pad0[0x10];
	int m_iBlockSize;
	char m_pad1[4];
	char* m_pCur;
	char m_pad2[8];
	void* m_pBlockStart;

protected:
	void slowBlockFree(void* p, int numBytes);
};

struct Elem
{
	char m_pad[16];
};


template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	T* m_pLocal;
	int m_iLocalSize;

	~hkLocalArray()
	{
		if (m_pLocal == this->m_data)
			this->m_size = 0;

		hkLifoAllocator::free(m_pLocal, m_iLocalSize * (int)sizeof(T));
	}
};

template class hkLocalArray<Elem>;
}   // namespace ns_hkLocalArray_hkVector4f_dtor
