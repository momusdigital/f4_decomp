// Functions of Havok/common/geometryutilities/inertia/hkInertiaTensorComputer in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417668e0  Havok/common/geometryutilities/inertia/hkInertiaTensorComputer.cpp:712
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatOne")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_piOver2")
#pragma push_macro("hkSse_signMask")
#pragma push_macro("s_alloc")
namespace ns_hkInertiaTensorComputer_computeCylinderVolumeMassProperties {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_piOver2 hkMath_hkSse_piOver2
#define s_alloc hkContainerHeapAllocator_s_alloc

#undef s_alloc
#undef hkSse_piOver2
#undef hkSse_signMask
#undef hkSse_floatOne
#undef hkSse_floatHalf
#undef hkSse_floatThree
#undef g_vectorfConstants

// src: PC_PDB_2019 hkMassProperties
struct hkMassProperties
{
    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
    __forceinline hkMassProperties() : m_volume(0), m_mass(0)
    {
        m_centerOfMass.setZero();
        m_inertiaTensor.setZero();
    }
};
// src: PC_PDB_2019 hkMassElement
struct hkMassElement
{
    hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
    hkMassProperties m_properties;
    hkTransformf m_transform;
    __forceinline hkMassElement()
    {
        m_transform.setIdentity();
    }
};
// src: PC_PDB_2019 hkInertiaTensorComputer
class hkInertiaTensorComputer
{
  public:
    static hkResult combineMassProperties(const hkArray<hkMassElement> &, hkMassProperties &);
    static hkResult computeCylinderVolumeMassProperties(const hkVector4f &, const hkVector4f &, float, float,
                                                        hkMassProperties &);
};
static_assert(sizeof(hkMassProperties) == 80, "mass properties size");
static_assert(sizeof(hkMassElement) == 144, "mass element size");
static_assert(offsetof(hkMassElement, m_transform) == 80, "mass element transform");

// src: PC_PDB_2019 0x1417668e0
hkResult hkInertiaTensorComputer::computeCylinderVolumeMassProperties(const hkVector4f &startAxis,
                                                                      const hkVector4f &endAxis, float radius,
                                                                      float mass, hkMassProperties &result)
{
    const hkSimdFloat32 totalMass(mass);
    if (!totalMass.isGreaterZero())
        return HK_FAILURE;
    hkSimdFloat32 cylinderRadius(radius);
    if (!cylinderRadius.isGreaterZero())
        return HK_FAILURE;
    hkVector4f axis;
    axis.setSub(endAxis, startAxis);
    hkSimdFloat32 height = axis.length<3, HK_ACC_FULL, HK_SQRT_SET_ZERO>();
    if (!height.isGreaterZero())
        return HK_FAILURE;
    axis.normalize<3>();
    hkTransformf capsuleToLocal;
    hkSimdFloat32 z = axis.getComponent<2>();
    hkSimdFloat32 absZ;
    absZ.setAbs(z);
    if (absZ.isLess(hkSimdFloat32::fromFloat(0.99999f)))
    {
        hkVector4f rotAxis;
        rotAxis.setCross(hkVector4f::getConstant<HK_QUADREAL_0010>(), axis);
        rotAxis.normalize<3>();
        hkSimdFloat32 rotAngle = hkVector4Util::aCos(z);
        hkQuaternionf q;
        q.setAxisAngle(rotAxis, rotAngle);
        capsuleToLocal.getRotation().set(q);
    }
    else
    {
        capsuleToLocal.getRotation().setIdentity();
    }
    capsuleToLocal.getTranslation().setAdd(startAxis, endAxis);
    capsuleToLocal.getTranslation().mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    const hkSimdFloat32 volume =
        cylinderRadius * hkSimdFloat32::getConstant<HK_QUADREAL_PI>() * cylinderRadius * height;
    hkSimdFloat32 massOfCylinder = totalMass;
    hkInplaceArray<hkMassElement, 1> elements;
    elements.setSize(1);
    hkMassElement &element = elements[0];
    hkMassProperties &cylinder = element.m_properties;
    element.m_transform = capsuleToLocal;
    const hkSimdFloat32 quarter = hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>();
    cylinderRadius.mul(cylinderRadius);
    height.mul(height);
    height.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_3>());
    height.add(cylinderRadius);
    height.mul(quarter);
    cylinderRadius.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    hkVector4f moments;
    moments.set(height, height, cylinderRadius, quarter);
    cylinder.m_inertiaTensor.setIdentity();
    cylinder.m_inertiaTensor.getColumn<1>().mul(moments);
    cylinder.m_inertiaTensor.getColumn<2>().mul(moments);
    cylinder.m_inertiaTensor.getColumn<0>().mul(moments);
    cylinder.m_inertiaTensor.mul(massOfCylinder);
    cylinder.m_volume = volume.getReal();
    cylinder.m_mass = massOfCylinder.getReal();
    cylinder.m_centerOfMass.setZero();
    return combineMassProperties(elements, result);
}
}   // namespace ns_hkInertiaTensorComputer_computeCylinderVolumeMassProperties
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatOne")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_piOver2")
#pragma pop_macro("hkSse_signMask")
#pragma pop_macro("s_alloc")

// @f4 0x1417671b0  Havok/common/geometryutilities/inertia/hkInertiaTensorComputer.cpp:824
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkInertiaTensorComputer_computeGeometrySurfaceMassProperties {
// src: Havok 2013.2 Common/GeometryUtilities/Inertia/hkInertiaTensorComputer.cpp (computeGeometrySurfaceMassProperties)
// src: PC_PDB_2019 0x1417671b0 (layouts of hkGeometry and hkMassProperties)
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" void hkMatrix3f_add(hkMatrix3f* self, const hkMatrix3f& a); // src: PC_PDB_2019 0x14169cdf0 (hkMatrix3f::add)

// src: Havok 2013.2 Common/Base/Types/Geometry/hkGeometry.h
struct hkGeometry : public hkReferencedObject
{
	struct Triangle
	{
		int m_a;
		int m_b;
		int m_c;
		int m_material;
	};
	hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;
	hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
};

// src: Havok 2013.2 Common/GeometryUtilities/Inertia/hkInertiaTensorComputer.h
struct hkMassProperties
{
	hkMassProperties()
		: m_volume(0), m_mass(0)
	{
		m_centerOfMass.setZero();
		m_inertiaTensor.setZero();
	}

	hkReal m_volume;
	hkReal m_mass;
	hkVector4 m_centerOfMass;
	hkMatrix3 m_inertiaTensor;
};

// src: Havok 2013.2 Common/GeometryUtilities/Inertia/hkInertiaTensorComputer.h
class hkInertiaTensorComputer
{
public:
	static hkResult __cdecl computeGeometrySurfaceMassProperties(const hkGeometry* geom, hkReal surfaceThickness, hkBool distributeUniformly, hkReal mass, hkMassProperties& result);
	static hkResult __cdecl computeTriangleSurfaceMassProperties(const hkVector4& v0, const hkVector4& v1, const hkVector4& v2, hkReal mass, hkReal surfaceThickness, hkMassProperties& result);
	static void __cdecl shiftInertiaToCom(const hkVector4& shift, const hkSimdReal& mass, hkMatrix3& inertia);
	static void __cdecl shiftInertiaFromCom(const hkVector4& shift, const hkSimdReal& mass, hkMatrix3& inertia);
};

hkResult __cdecl hkInertiaTensorComputer::computeGeometrySurfaceMassProperties(const hkGeometry* geom, hkReal surfaceThickness, hkBool distributeUniformly, hkReal mass, hkMassProperties& result)
{
	hkSimdReal m; m.load<1>(&mass);
	hkSimdReal mArg; mArg.load<1>(&mass); // Q14: avoid address-escape of m across loops
	if (m.isLessEqualZero())
	{
		return HK_FAILURE;
	}

	hkSimdReal s; s.load<1>(&surfaceThickness);
	if (s.isLessEqualZero())
	{
		return HK_FAILURE;
	}

	result.m_inertiaTensor.setZero();
	result.m_centerOfMass.setZero();

	int i;

	const hkSimdReal minTwiceArea = hkSimdReal::fromFloat(1e-5f);
	hkArray<hkSimdReal> triArea;
	hkSimdReal totalArea;

	if (distributeUniformly)
	{
		triArea.setSize(geom->m_triangles.getSize());
		totalArea.setZero();
		for (i = 0; i < geom->m_triangles.getSize(); i++)
		{
			const hkGeometry::Triangle& tri = geom->m_triangles[i];

			hkVector4 normal;
			{
				const hkVector4& v0 = geom->m_vertices[tri.m_a];
				const hkVector4& v1 = geom->m_vertices[tri.m_b];
				const hkVector4& v2 = geom->m_vertices[tri.m_c];

				hkVector4 cb;
				hkVector4 ab;
				cb.setSub(v2, v1);
				ab.setSub(v0, v1);

				normal.setCross(cb, ab);
			}
			const hkSimdReal twiceArea = normal.length<3, HK_ACC_FULL, HK_SQRT_SET_ZERO>();

			// A minimum area is allowed so as to avoid breaking the convex hull code
			triArea[i].setMax(minTwiceArea, twiceArea);
			triArea[i].mul(hkSimdReal::getConstant<HK_QUADREAL_INV_2>());

			totalArea.add(triArea[i]);
		}
		totalArea.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(totalArea);
	}
	else
	{
		// Every triangle gets the same area
		totalArea.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(hkSimdReal::fromInt32(geom->m_triangles.getSize()));
	}

	for (i = 0; i < geom->m_triangles.getSize(); i++)
	{
		const hkGeometry::Triangle& tri = geom->m_triangles[i];

		const hkVector4& v0 = geom->m_vertices[tri.m_a];
		const hkVector4& v1 = geom->m_vertices[tri.m_b];
		const hkVector4& v2 = geom->m_vertices[tri.m_c];

		hkSimdReal triMass = m * totalArea;
		hkSimdReal triMassArg;
		triMassArg.m_real = triMass.m_real; // Q14: avoid address-escape of triMass across computeTriangleSurfaceMassProperties
		if (distributeUniformly)
		{
			triMass.mul(triArea[i]);
			triMassArg.m_real = triMass.m_real;
		}

		hkMassProperties triMassProperties;
		if (computeTriangleSurfaceMassProperties(v0, v1, v2, triMass.getReal(), surfaceThickness, triMassProperties) != HK_FAILURE)
		{
			const hkVector4& com = triMassProperties.m_centerOfMass;
			hkMatrix3& it = triMassProperties.m_inertiaTensor;

			result.m_centerOfMass.addMul(triMass, com);
			// Move the tensor to a common space before adding it
			shiftInertiaFromCom(com, triMassArg, it);
			hkMatrix3f_add(&result.m_inertiaTensor, it);
		}
	}

	result.m_mass = mass;
	hkSimdReal invM; invM.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(m);
	result.m_centerOfMass.mul(invM);
	// Shift back to the new center of mass
	shiftInertiaToCom(result.m_centerOfMass, mArg, result.m_inertiaTensor);

	return HK_SUCCESS;
}
}   // namespace ns_hkInertiaTensorComputer_computeGeometrySurfaceMassProperties
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
