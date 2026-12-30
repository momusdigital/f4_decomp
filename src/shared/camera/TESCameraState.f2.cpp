// Functions of shared/camera/TESCameraState in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14082ec30  shared/camera/TESCameraState.cpp:51
// src: PC_PDB_2019 0x14082ec30

class NiQuaternion
{
public:
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;

    NiQuaternion operator-() const;
};

class TransitionState
{
public:
    static void CorrectQuaternion(NiQuaternion& arQuat1, NiQuaternion const& arQuat2);
};

void TransitionState::CorrectQuaternion(NiQuaternion& arQuat1, NiQuaternion const& arQuat2)
{
    float dot = arQuat1.m_fW * arQuat2.m_fW
              + arQuat1.m_fX * arQuat2.m_fX
              + arQuat1.m_fY * arQuat2.m_fY
              + arQuat1.m_fZ * arQuat2.m_fZ;

    if (dot < 0.0f)
        arQuat1 = -arQuat1;
}
