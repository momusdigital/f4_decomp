// Functions of Havok/physics/physics/dynamics/world/hknpWorldBodyCommands in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"

// @f4 0x1414b40e0  Havok/physics/physics/dynamics/world/hknpWorldBodyCommands.cpp:1148
namespace ns_hknpWorld_applyBodyImpulseAt {
// Havok physics world body commands (Dynamics/World).

class hknpWorld;



// src: PC_PDB_2019 0x1414b40e0
enum hknpBodyFlag
{
	BODY_FLAG_KINEMATIC = 0x1,
	BODY_FLAG_ACTIVE = 0x2,
	BODY_FLAG_STATIC = 0x8
};

// src: PC_PDB_2019 0x1414b40e0
struct hknpBody
{
	char m_unknown000[0x40];
	unsigned int m_flags;      // 0x40
	char m_unknown044[0x24];
	hknpMotionId m_motionId;   // 0x68
	char m_unknown06c[0x24];
};


// src: PC_PDB_2019 0x1414b40e0
class hknpThreadSafetyCheck
{
	public:
		void acquireReadAccess();
		void releaseReadAccess();
		void acquireWriteAccess();
		void releaseWriteAccess();

		char m_unknown000[0x40];
};

// src: PC_PDB_2019 0x1414b40e0
template <typename ARG1, typename ARG2>
class hkSignal2
{
	public:
		void fire(ARG1 arg1, ARG2 arg2);

		char m_unknown000[0x10];
};

// src: PC_PDB_2019 0x1414b40e0
struct hknpWorldSignals
{
	char m_unknown000[0x88];
	hkSignal2<hknpWorld*, hknpBodyId> m_bodyChanged;   // 0x88
	char m_unknown098[0x50];
};

// src: PC_PDB_2019 0x1414b40e0
struct hknpBodyManager
{
	char m_unknown000[0x10];
	hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;   // 0x10
	char m_unknown020[0xa8];
};

// src: PC_PDB_2019 0x1414b40e0
struct hknpMotionManager
{
	char m_unknown000[0x8];
	hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;   // 0x8
	char m_unknown018[0x30];
};

// src: PC_PDB_2019 0x1414b7050
void hknpWorld_updateBodyAabbOfAcceleratedMotion(hknpWorld* world, hknpBodyId bodyId, const hknpMotion& motion);

// src: PC_PDB_2019 0x1414b40e0
class hknpWorld
{
	public:
		void activateBody(hknpBodyId bodyId);

		// src: PC_PDB_2019 0x1414b40e0
		void applyBodyImpulseAt(hknpBodyId bodyId, const hkVector4f& impulse, const hkVector4f& position);

		char m_unknown000[0x10];
		hknpBodyManager m_bodyManager;             // 0x10
		hknpMotionManager m_motionManager;         // 0xd8
		char m_unknown120[0x390];
		hknpWorldSignals m_signals;                // 0x4b0
		char m_unknown598[0xf8];
		hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690
};

// src: PC_PDB_2019 0x1414b40e0
void hknpWorld::applyBodyImpulseAt(hknpBodyId bodyId, const hkVector4f& impulse, const hkVector4f& position)
{
	hknpThreadSafetyCheck& threadSafetyCheck = m_threadSafetyCheck;

	threadSafetyCheck.acquireWriteAccess();
	threadSafetyCheck.acquireReadAccess();
	threadSafetyCheck.releaseReadAccess();
	threadSafetyCheck.acquireReadAccess();
	hknpBody& body = m_bodyManager.m_bodies[bodyId.m_value];
	threadSafetyCheck.releaseReadAccess();

	if ( (body.m_flags & BODY_FLAG_ACTIVE) != 0 )
	{
		if ( 0 == (body.m_flags & (BODY_FLAG_KINEMATIC | BODY_FLAG_STATIC)) )
			activateBody(bodyId);

		hknpMotionId motionId = body.m_motionId;
		threadSafetyCheck.acquireWriteAccess();
		hknpMotion& motion = m_motionManager.m_motions[motionId.m_value];
		threadSafetyCheck.releaseWriteAccess();

		hkVector4f inverseInertia;
		inverseInertia.load<4>(motion.m_inverseInertia);

		// The impulse applied away from the centre of mass changes the linear and
		// the angular velocity of the motion.
		// Q14: the unit keeps its own copy of the impulse and reads the parameter once.
		hkVector4f const appliedImpulse = impulse;

		hkVector4f relativePosition;
		relativePosition.setSub(position, motion.m_centerOfMassAndMassFactor);

		hkVector4f torque;
		torque.setCross(relativePosition, appliedImpulse);

		hkVector4f angularVelocityChange;
		angularVelocityChange._setRotatedInverseDir(motion.m_orientation, torque);
		angularVelocityChange.mul(inverseInertia);
		angularVelocityChange.add(motion.m_angularVelocity);

		hkVector4f linearVelocityChange;
		linearVelocityChange.setMul(impulse, inverseInertia.getComponent<3>());
		linearVelocityChange.add(motion.m_linearVelocity);

		linearVelocityChange.zeroComponent<3>();
		motion.m_linearVelocity = linearVelocityChange;

		angularVelocityChange.zeroComponent<3>();
		motion.m_angularVelocity = angularVelocityChange;

		hknpWorld_updateBodyAabbOfAcceleratedMotion(this, bodyId, motion);
		m_signals.m_bodyChanged.fire(this, bodyId);
	}

	threadSafetyCheck.releaseWriteAccess();
}
}   // namespace ns_hknpWorld_applyBodyImpulseAt
