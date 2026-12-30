// Functions of Havok/physics/physics/dynamics/solver/hknpSolverInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"

// @f4 0x141764850  Havok/physics/physics/dynamics/solver/hknpSolverInfo.cpp:37

// src: PC_PDB_2019 0x141764850
void hknpSolverInfo::setTauAndDamping(float tau, float damping)
{
    m_tau = tau;
    m_frictionTau = 0.5f * tau;
    m_damping.setFromFloat(damping);
    m_dampDivTau = damping / tau;
    m_dampDivFrictionTau = damping / m_frictionTau;
    m_tauDivDamp = tau / damping;
    m_frictionTauDivDamp = m_frictionTau / damping;
    m_integrateVelocityFactor.setAll(m_tauDivDamp);
    m_integrateVelocityFactor.zeroComponent<3>();
    m_invIntegrateVelocityFactor.setAll(m_dampDivTau);
    m_invIntegrateVelocityFactor.zeroComponent<3>();
    m_rhsFactor.setFromFloat(m_subStepInvDeltaTime.getReal() * m_tauDivDamp);
    m_frictionRhsFactor.setFromFloat(-(m_frictionTauDivDamp * m_subStepInvDeltaTime.getReal()));
}
