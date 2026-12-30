#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#ifndef HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#endif
#include "hkPlanarPrelude.h"

class hkInertiaTensorComputer;
struct hkMassElement;
struct hkMassProperties;
// Havok/common/geometryutilities/inertia/hkinertiatensorcomputer.h:80  (size 0x1)
class hkInertiaTensorComputer
{
public:
    static hkResult computeCapsuleVolumeMassProperties(hkVector4f const & startAxis, hkVector4f const & endAxis, float radius, float mass, hkMassProperties & result);   // the target
    static hkResult computeSphereVolumeMassProperties(float radius, float mass, hkMassProperties & result);   // callee 0x1417652b0
    static void shiftInertiaToCom(hkVector4f const & shift, hkSimdFloat32 const & mass, hkMatrix3f & inertia);   // callee 0x141768030
    static hkResult combineMassProperties(hkArray<hkMassElement,hkContainerHeapAllocator> const & elements, hkMassProperties & result);   // callee 0x141767bd0
};
// src: Havok 2013.2 Source/Common/GeometryUtilities/Inertia/hkInertiaTensorComputer.h:26-54 (size 0x50)
struct hkMassProperties
{
    float m_volume;   // 0x0
    float m_mass;   // 0x4
    hkVector4f m_centerOfMass;   // 0x10
    hkMatrix3f m_inertiaTensor;   // 0x20
    hkMassProperties() : m_volume(0), m_mass(0) { m_centerOfMass.setZero(); m_inertiaTensor.setZero(); }
};

// src: Havok 2013.2 Source/Common/GeometryUtilities/Inertia/hkInertiaTensorComputer.h:58-75 (implicit copy constructor)
struct hkMassElement
{
    hkMassElement() { m_transform.setIdentity(); }
    hkMassProperties m_properties;
    hkTransform m_transform;
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkInertiaTensorComputer hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
typedef hkMassProperties hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 80 ? 1 : -1];
typedef char hkl_off1_m_volume[offsetof(hkl_t1, m_volume) == 0 ? 1 : -1];
typedef char hkl_off1_m_mass[offsetof(hkl_t1, m_mass) == 4 ? 1 : -1];
typedef char hkl_off1_m_centerOfMass[offsetof(hkl_t1, m_centerOfMass) == 16 ? 1 : -1];
typedef char hkl_off1_m_inertiaTensor[offsetof(hkl_t1, m_inertiaTensor) == 32 ? 1 : -1];
// src: PC_PDB_2019 0x141765490
// src: Havok 2013.2 Source/Common/GeometryUtilities/Inertia/hkInertiaTensorComputer.cpp:527-718
hkResult hkInertiaTensorComputer::computeCapsuleVolumeMassProperties(const hkVector4& startAxis, const hkVector4& endAxis, hkReal radius, hkReal mass, hkMassProperties& result)
{
	hkSimdReal m; m.load<1>(&mass);
	if (m.isLessEqualZero())
	{
		return HK_FAILURE;
	}

	hkSimdReal r; r.load<1>(&radius);
	if (r.isLessEqualZero())
	{
		return HK_FAILURE;
	}

	hkVector4 axis;
	axis.setSub(endAxis, startAxis);
	const hkSimdReal height = axis.length<3, HK_ACC_FULL, HK_SQRT_SET_ZERO>();
	hkTransform capsuleToLocal;
	if (height.isGreaterZero())
	{
		axis.normalize<3>();

		const hkSimdReal axisZExtent = axis.getComponent<2>();
		hkSimdReal absAxisExtent; absAxisExtent.setAbs(axisZExtent);
		if (absAxisExtent < hkSimdReal::fromFloat(1.0f - 1e-5f))
		{
			hkVector4 rotAxis;
			const hkVector4 canonicalZ = hkVector4::getConstant<HK_QUADREAL_0010>();
			rotAxis.setCross(canonicalZ, axis);
			rotAxis.normalize<3>();

			hkSimdReal rotAngle;
			rotAngle.m_real = hkMath::quadAcos(axisZExtent.m_real);
			hkQuaternion q; q.setAxisAngle(rotAxis, rotAngle);
			capsuleToLocal.setRotation(q);
		}
		else
		{
			capsuleToLocal.setIdentity();
		}
	}
	else
	{
		capsuleToLocal.setIdentity();
	}

	// hkSimdReal_Inv2, _4PiOver3, _Pi, _Inv4, _Inv3 in the SDK text: the kit has no such macros, so their expansions are written out
	const hkSimdReal half = hkSimdReal::getConstant<HK_QUADREAL_INV_2>();
	hkSimdReal zero; zero.setZero();

	{
		hkVector4 toCentre;
		toCentre.setAdd(startAxis, endAxis);
		toCentre.mul(half);
		capsuleToLocal.setTranslation(toCentre);
	}

	const hkSimdReal volumeOfCaps = hkSimdReal::getConstant<HK_QUADREAL_FOUR_PI_THIRD>() * r * r * r;
	const hkSimdReal volumeOfCylinder = hkSimdReal::getConstant<HK_QUADREAL_PI>() * r * r * height;
	const hkSimdReal totalVolume = volumeOfCaps + volumeOfCylinder;

	hkSimdReal massOfCapsules = m * volumeOfCaps; massOfCapsules.div<HK_ACC_FULL, HK_DIV_IGNORE>(totalVolume);
	hkSimdReal massOfCylinder = m * volumeOfCylinder; massOfCylinder.div<HK_ACC_FULL, HK_DIV_IGNORE>(totalVolume);

	hkInplaceArray<hkMassElement, 3> elements;

	{
		hkMassElement cylinderElement;
		cylinderElement.m_transform = capsuleToLocal;

		const hkSimdReal quarter = hkSimdReal::getConstant<HK_QUADREAL_INV_4>();
		const hkSimdReal third = hkSimdReal::getConstant<HK_QUADREAL_INV_3>();

		const hkSimdReal f = ((r * r) + (height * height * third)) * quarter;
		hkVector4 diag; diag.set(f, f, r * r * half, quarter);
		// hkMatrix3Util::_setDiagonal(diag, m_inertiaTensor), inline body: src: Havok 2013.2 Source/Common/Base/Math/Matrix/hkMatrix3Util.inl:347-353
		{
			hkVector4 c0; c0.setMul(hkVector4::getConstant<HK_QUADREAL_1000>(), diag);
			hkVector4 c1; c1.setMul(hkVector4::getConstant<HK_QUADREAL_0100>(), diag);
			hkVector4 c2; c2.setMul(hkVector4::getConstant<HK_QUADREAL_0010>(), diag);
			cylinderElement.m_properties.m_inertiaTensor.setCols(c0, c1, c2);
		}

		cylinderElement.m_properties.m_inertiaTensor.mul(massOfCylinder);

		cylinderElement.m_properties.m_centerOfMass.setZero();

		volumeOfCylinder.store<1>(&cylinderElement.m_properties.m_volume);
		massOfCylinder.store<1>(&cylinderElement.m_properties.m_mass);

		elements.pushBack(cylinderElement);
	}

	{
		hkMassElement capElement;
		capElement.m_transform = capsuleToLocal;
		hkVector4 pos; pos.set(zero, zero, (height * half), zero);
		pos._setRotatedDir(capsuleToLocal.getRotation(), pos);
		pos.add(capElement.m_transform.getTranslation());
		capElement.m_transform.setTranslation(pos);

		capElement.m_properties.m_centerOfMass.set(zero, zero, hkSimdReal::fromFloat(3.0f / 8.0f) * r, zero);
		{
			hkMassProperties sphereResult;
			if (HK_FAILURE == computeSphereVolumeMassProperties(radius, massOfCapsules.getReal(), sphereResult))
			{
				return HK_FAILURE;
			}

			capElement.m_properties.m_inertiaTensor = sphereResult.m_inertiaTensor;
			capElement.m_properties.m_inertiaTensor.mul(half);

			shiftInertiaToCom(capElement.m_properties.m_centerOfMass, massOfCapsules * half, capElement.m_properties.m_inertiaTensor);
		}

		(volumeOfCaps * half).store<1>(&capElement.m_properties.m_volume);
		(massOfCapsules * half).store<1>(&capElement.m_properties.m_mass);

		elements.pushBack(capElement);
	}

	{
		hkMassElement capElement;
		capElement.m_transform = capsuleToLocal;
		hkVector4 pos; pos.set(zero, zero, -(height * half), zero);
		pos._setRotatedDir(capsuleToLocal.getRotation(), pos);
		pos.add(capElement.m_transform.getTranslation());
		capElement.m_transform.setTranslation(pos);

		capElement.m_properties.m_centerOfMass.set(zero, zero, hkSimdReal::fromFloat(-3.0f / 8.0f) * r, zero);
		{
			hkMassProperties sphereResult;
			if (HK_FAILURE == computeSphereVolumeMassProperties(radius, massOfCapsules.getReal(), sphereResult))
			{
				return HK_FAILURE;
			}

			capElement.m_properties.m_inertiaTensor = sphereResult.m_inertiaTensor;
			capElement.m_properties.m_inertiaTensor.mul(half);

			shiftInertiaToCom(capElement.m_properties.m_centerOfMass, massOfCapsules * half, capElement.m_properties.m_inertiaTensor);
		}

		(volumeOfCaps * half).store<1>(&capElement.m_properties.m_volume);
		(massOfCapsules * half).store<1>(&capElement.m_properties.m_mass);

		elements.pushBack(capElement);
	}

	return combineMassProperties(elements, result);
}
