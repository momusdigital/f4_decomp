// Functions of Havok/behavior/behavior/driver/charactercontroller/hkbCharacterControllerDriverUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "types/hkbCharacterControllerDriverUtils.h"

// @f4 0x1419f7a60  Havok/behavior/behavior/driver/charactercontroller/hkbCharacterControllerDriverUtils.cpp:85
// src: PDB facts (names, parameter order and layout of hkbCharacterControllerControlData)
// target: ?calculateDesiredVelocity@hkbCharacterControllerDriverUtils@@SAXAEBUhkbCharacterControllerControlData@@AEBVhkVector4f@@11AEBVhkQsTransformf@@AEAV3@M@Z
// source: Havok/Behavior/Behavior/Driver/CharacterController/hkbCharacterControllerDriverUtils.cpp
struct hkbCharacterControllerControlData;
struct hkbCharacterControllerControlData
{
	hkVector4f m_initialVelocity;
	float m_verticalGain;
	float m_horizontalCatchUpGain;
	float m_maxVerticalSeparation;
	float m_maxHorizontalSeparation;
	float m_motionMode;
	float m_setInitialVelocity;
	float m_initialVelocityCoordinates;
	float m_forceDownwardMomentum;
};

void hkbCharacterControllerDriverUtils::calculateDesiredVelocity(hkbCharacterControllerControlData const& controlData, hkVector4f const& worldUp, hkVector4f const& characterControllerVelocity, hkVector4f const& previousPosition, hkQsTransformf const& currentTransform, hkVector4f& desiredVelocity, float timestep)
{
	desiredVelocity.setZero();
	hkVector4f initialVelocityWS;
	initialVelocityWS.setRotatedDir(currentTransform.m_rotation, controlData.m_initialVelocity);
	initialVelocityWS.setInterpolate(controlData.m_initialVelocity, initialVelocityWS, controlData.m_initialVelocityCoordinates);
	hkVector4f velocity;
	velocity.setInterpolate(characterControllerVelocity, initialVelocityWS, controlData.m_setInitialVelocity);
	// the game adds a zeroed vector here (addps with the register zeroed at +0x36, listing +0x14d)
	hkVector4f additionalVelocity;
	additionalVelocity.setZero();
	velocity.add(additionalVelocity);
	hkVector4f displacement;
	displacement.setSub(currentTransform.m_translation, previousPosition);
	displacement.mul(1.0f / timestep);
	float downward = hkMath::min2(0.0f, characterControllerVelocity.dot<3>(worldUp).getReal());
	float adjust = (downward - worldUp.dot<3>(displacement).getReal()) * controlData.m_forceDownwardMomentum;
	displacement.addMul(adjust, worldUp);
	desiredVelocity.setInterpolate(displacement, velocity, controlData.m_motionMode);
}
