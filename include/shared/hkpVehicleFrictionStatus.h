#pragma once
#include "f4_common.h"

struct hkpVehicleFrictionStatus
{
	struct AxisStatus;
	struct AxisStatus
	{
		float m_forward_slip_velocity;
		float m_side_slip_velocity;
		float m_skid_energy_density;
		float m_side_force;
		float m_delayed_forward_impulse;
		float m_sideRhs;
		float m_forwardRhs;
		float m_relativeSideForce;
		float m_relativeForwardForce;
	};
	hkpVehicleFrictionStatus::AxisStatus m_axis[2];
};
