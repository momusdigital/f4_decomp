// Functions of Havok/physics/constraintsolver/vehiclefriction/hkpVehicleFrictionSolver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <math.h>
#include "shared/hkpVehicleFrictionStatus.h"

// @f4 0x142011690  Havok/physics/constraintsolver/vehiclefriction/hkpVehicleFrictionSolver.cpp:28
// src: reasoned (layout from the field offsets this function uses)
struct hkVehicleFrictionDescription : public hkReferencedObject
{
	struct Cinfo
	{
		hkVector4 m_wheelPosition[2];
		hkVector4 m_chassisCenterOfMass;
		hkVector4 m_directionRight;
		hkVector4 m_directionFront;
		hkVector4 m_directionUp;
		hkMatrix3 m_chassisFrictionInertiaInv;
		hkReal m_chassisMassInv;
		hkReal m_wheelAxleAngularInertia[2];
		hkReal m_wheelRadius[2];
		hkReal m_frictionEqualizer;
	};

	struct AxisDescription
	{
		hkReal m_frictionCircleYtab[16];
		hkReal m_xStep;
		hkReal m_xStart;
		hkReal m_wheelSurfaceInertia;
		hkReal m_wheelSurfaceInertiaInv;
		hkReal m_wheelChassisMassRatio;
		hkReal m_wheelRadius;
		hkReal m_wheelRadiusInv;
		hkReal m_wheelDownForceFactor;
		hkReal m_wheelDownForceSumFactor;
	};

	hkReal m_wheelDistance;
	hkReal m_chassisMassInv;
	AxisDescription m_axleDescr[2];
};

// src: PC_PDB_2019 0x142011690
void hkVehicleFrictionDescriptionInitValues(const hkVehicleFrictionDescription::Cinfo& ci, hkVehicleFrictionDescription& out)
{
	out.m_chassisMassInv = ci.m_chassisMassInv;
	out.m_axleDescr[0].m_wheelRadius = ci.m_wheelRadius[0];
	out.m_axleDescr[1].m_wheelRadius = ci.m_wheelRadius[1];
	out.m_axleDescr[0].m_wheelRadiusInv = 1.0f / ci.m_wheelRadius[0];
	out.m_axleDescr[1].m_wheelRadiusInv = 1.0f / ci.m_wheelRadius[1];
	out.m_axleDescr[0].m_wheelSurfaceInertia = ci.m_wheelAxleAngularInertia[0] * out.m_axleDescr[0].m_wheelRadiusInv;
	out.m_axleDescr[1].m_wheelSurfaceInertia = ci.m_wheelAxleAngularInertia[1] * out.m_axleDescr[1].m_wheelRadiusInv;
	out.m_axleDescr[0].m_wheelSurfaceInertiaInv = 1.0f / out.m_axleDescr[0].m_wheelSurfaceInertia;
	out.m_axleDescr[1].m_wheelSurfaceInertiaInv = 1.0f / out.m_axleDescr[1].m_wheelSurfaceInertia;

	hkReal pos0 = ci.m_directionFront.dot<3>(ci.m_wheelPosition[0]).getReal();
	hkReal pos1 = ci.m_wheelPosition[1].dot<3>(ci.m_directionFront).getReal();
	out.m_wheelDistance = hkMath::fabs(pos0 - pos1);

	hkReal distInv = 1.0f / out.m_wheelDistance;
	hkReal weight0 = hkMath::fabs(-(distInv * pos1));
	hkReal weight1 = hkMath::fabs(distInv * pos0);
	out.m_axleDescr[0].m_wheelDownForceFactor = 1.0f - ci.m_frictionEqualizer;
	out.m_axleDescr[0].m_wheelDownForceSumFactor = weight0 * ci.m_frictionEqualizer;
	out.m_axleDescr[1].m_wheelDownForceFactor = 1.0f - ci.m_frictionEqualizer;
	out.m_axleDescr[1].m_wheelDownForceSumFactor = weight1 * ci.m_frictionEqualizer;

	hkReal virtInvMass[2];
	for (int i = 0; i < 2; i++)
	{
		hkVector4 arm;
		arm.setSub(ci.m_wheelPosition[i], ci.m_chassisCenterOfMass);
		hkSimdReal radius;
		radius.setFromFloat(-ci.m_wheelRadius[i]);
		arm.setAddMul(arm, ci.m_directionUp, radius);
		hkVector4 lever;
		lever.setCross(arm, ci.m_directionRight);
		hkVector4 rotated;
		ci.m_chassisFrictionInertiaInv.multiplyVector(lever, rotated);
		virtInvMass[i] = rotated.dot<3>(lever).getReal() + out.m_chassisMassInv;
	}

	for (int i = 0; i < 2; i++)
	{
		hkReal ratio = virtInvMass[i] * out.m_axleDescr[i].m_wheelSurfaceInertia;
		out.m_axleDescr[i].m_wheelChassisMassRatio = ratio;
		hkReal x = ratio * (1.0f / 16.0f);
		out.m_axleDescr[i].m_xStart = x;
		hkReal step = powf(1.0f / x, 1.0f / 15.0f);
		out.m_axleDescr[i].m_xStep = step;
		int j;
		for (j = 0; j < 15; j++)
		{
			out.m_axleDescr[i].m_frictionCircleYtab[j] = 1.0f - powf(1.0f - x, 1.0f / ratio);
			x *= step;
		}
		out.m_axleDescr[i].m_frictionCircleYtab[j] = 1.0f;
	}
}

// @f4 0x142012b40  Havok/physics/constraintsolver/vehiclefriction/hkpVehicleFrictionSolver.cpp:190
#pragma push_macro("HK_REAL_HIGH")
#define HK_REAL_HIGH    1.8446726e+019f

extern "C" const float real_3f800000;   // 1.0f
extern "C" const float real_34000000;   // FLT_EPSILON

// src: PDB 1.10.155
struct hkp1Lin2AngJacobian
{
	hkVector4f m_linear0;
	hkVector4f m_angular[2];
};

// src: PDB 1.10.155
struct hkpVehicleFrictionAxisTmp
{
	hkp1Lin2AngJacobian m_forwardJac;
	hkp1Lin2AngJacobian m_sideJac;
	hkReal m_forward_vel;
	hkReal m_forwardSlipVel;
	hkReal m_sideSlipVel;
	hkReal m_wheel_down_force;
	hkReal m_sideVirtMass;
	hkReal m_invSideVirtMass;
	hkReal m_wheelForwardVirtMass;
	hkReal m_invWheelForwardVirtMass;
	hkReal m_forwardImpulse;
	hkReal m_sideImpulse;
	hkReal m_maxForwardImpulse;
	hkReal m_maxSideImpulse;
	hkReal m_invMaxForwardImpulse;
	hkReal m_invMaxSideImpulse;
	hkReal m_restForwardSlipImpulse;
};


// src: PDB 1.10.155
struct hkpVehicleFrictionDescription
{
	struct AxisDescription
	{
		hkReal m_frictionCircleYtab[16];
		hkReal m_xStep;
		hkReal m_xStart;
		hkReal m_wheelSurfaceInertia;
		hkReal m_wheelSurfaceInertiaInv;
		hkReal m_wheelChassisMassRatio;
		hkReal m_wheelRadius;
		hkReal m_wheelRadiusInv;
		hkReal m_wheelDownForceFactor;
		hkReal m_wheelDownForceSumFactor;
	};
};

struct hkpVehicleFrictionSolverAxleParams;

// src: PDB 1.10.155
static void hkCalculateFrictionalEllipsoidScale( const hkpVehicleFrictionDescription::AxisDescription* adesc,
										  hkReal sideForce,
										  hkReal forwardForce,
										  hkReal& scaleXOut,
										  hkReal& scaleYOut )
{
	hkReal sideScaled = sideForce * adesc->m_xStart;
	hkReal forwardScaled = forwardForce * adesc->m_frictionCircleYtab[0];
	hkReal sum = forwardScaled * forwardScaled + sideScaled * sideScaled;
	for ( int i = 0; i < 16; ++i )
	{
		hkReal t = forwardForce * adesc->m_frictionCircleYtab[i];
		hkReal u = sideScaled * adesc->m_xStep;
		forwardScaled = t;
		sideScaled = u;
		sum = t * t + u * u;
		if ( sum > 1.0f )
			break;
	}
	hkReal root = hkMath::sqrt( sum );
	hkReal other = hkMath::sqrt( forwardScaled * forwardScaled ) - 1.0f;
	scaleXOut = hkMath::clamp( root - other, -1.1f, 1.1f );
	scaleYOut = hkMath::clamp( other + root, -1.1f, 1.1f );
}

// src: PC_PDB_2019 0x142012b40
void hkVehicleFrictionSolverClipImpulse( const hkpVehicleFrictionSolverAxleParams& apar,
										 hkpVehicleFrictionAxisTmp* atmp,
										 const hkpVehicleFrictionDescription::AxisDescription* adesc,
										 hkpVehicleFrictionStatus::AxisStatus* astatus )
{
	const hkReal relativeSideForce = hkMath::clamp( atmp->m_invMaxSideImpulse * atmp->m_sideImpulse,
													-HK_REAL_HIGH, HK_REAL_HIGH );
	const hkReal relativeForwardForce = hkMath::clamp( atmp->m_invMaxForwardImpulse * atmp->m_forwardImpulse,
													   -HK_REAL_HIGH, HK_REAL_HIGH );

	astatus->m_relativeSideForce = relativeSideForce;
	astatus->m_relativeForwardForce = relativeForwardForce;

	if ( !(relativeForwardForce * relativeForwardForce + relativeSideForce * relativeSideForce >= 1.0f) )
	{
		atmp->m_restForwardSlipImpulse = 0.0f;
		return;
	}

	hkReal scaleX;
	hkReal scaleY;

	hkCalculateFrictionalEllipsoidScale( adesc, relativeSideForce, relativeForwardForce, scaleX, scaleY );
	const hkReal epsilon = 1.1920929e-07f;

	hkReal sideResidual = atmp->m_sideImpulse;
	const hkReal newSideImpulse = atmp->m_maxSideImpulse * scaleX;
	const hkReal newForwardImpulse = atmp->m_maxForwardImpulse * scaleY;
	atmp->m_sideImpulse = newSideImpulse;
	sideResidual -= newSideImpulse;
	atmp->m_restForwardSlipImpulse = atmp->m_forwardImpulse - newForwardImpulse;
	atmp->m_forwardImpulse = newForwardImpulse;

	scaleX = atmp->m_forward_vel * atmp->m_forward_vel + atmp->m_sideSlipVel * atmp->m_sideSlipVel;
	if ( hkMath::equal( scaleX, 0.0f, epsilon ) )
		scaleX = epsilon;

	const hkReal forwardEnergy = atmp->m_invWheelForwardVirtMass * atmp->m_restForwardSlipImpulse * atmp->m_maxForwardImpulse;
	const hkReal sideEnergy = sideResidual * atmp->m_invSideVirtMass * atmp->m_maxSideImpulse;

	scaleX = ( sideEnergy * sideEnergy + forwardEnergy * forwardEnergy ) * ( 1.0f / scaleX );
	astatus->m_skid_energy_density = hkMath::sqrt( scaleX );
}
#pragma pop_macro("HK_REAL_HIGH")
