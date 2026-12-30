// Functions of Havok/physics/physics/dynamics/world/hknpWorldBodyCommands in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include "hknpCollisionTypes.h"
#include "types/hknpBodyIdBaseDiscriminant.h"

// @f4 0x1414b3b40  Havok/physics/physics/dynamics/world/hknpWorldBodyCommands.cpp:801
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpWorld_setBodyVelocity {
#define g_vectorfConstants g_vectorfConstants_2

class hknpThreadSafetyCheck {
public:
  void acquireWriteAccess();
  void releaseWriteAccess();
  void acquireReadAccess();
  void releaseReadAccess();
};
class hknpBody {
public:
  hkTransformf m_transform;
  enum Flags {
    STATIC = 1,
    DYNAMIC = 2,
    ACTIVE = 8,
    ACTIVE_OR_STATIC = STATIC | ACTIVE
  };
  hkFlags<Flags, unsigned> m_flags;
  bool testFlags(Flags mask) const {
    const Flags selected = static_cast<Flags>(m_flags.get() & mask);
    return (static_cast<unsigned char>(selected) &
            static_cast<unsigned char>(selected)) != 0;
  }
  char collisionState[0x24];
  int m_motionId;
  char motionState[0x24];
};
static __forceinline void addQuaternionAxisTerm(hkVector4f &result,
                                                hkVector4f axis,
                                                const hkVector4f &direction) {
  result.addMul(axis, axis.dot<3>(direction));
}
class hknpMotion {
public:
  hkVector4f m_centerOfMass;
  hkQuaternionf m_orientation;
  char massProperties[32];
  hkVector4f m_linearVelocity, m_angularVelocity;
  char motionState[32];
  void setAngularVelocity(const hkVector4f &angularVelocity) {
    const hkQuaternionf &orientation = m_orientation;
    const hkVector4f &imag = orientation.getImag();
    hkVector4f result, cross;
    hkSimdFloat32 real = imag.getComponent<3>();
    result.setMul(angularVelocity,
                  real * real -
                      hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    addQuaternionAxisTerm(result, imag, angularVelocity);
    cross.setCross(angularVelocity, imag);
    result.addMul(cross, real);
    m_angularVelocity.setAdd(result, result);
  }
  hkVector4f getAngularVelocity() const {
    hkVector4f velocity;
    velocity._setRotatedDir(m_orientation, m_angularVelocity);
    return velocity;
  }
};
class hknpWorld {
public:
  char worldState[0x20];
  hknpBody *m_bodies;
  char bodyManager[0xb8];
  hknpMotion *m_motions;
  char motionManager[0x450];
  char m_bodyVelocityChanged[0x158];
  hknpThreadSafetyCheck m_threadSafetyCheck;
  void activateBody(hknpBodyId);
  void setBodyVelocity(hknpBodyId, const hkVector4f &, const hkVector4f &);
};
extern void hknpWorld_updateBodyAabbOfAcceleratedMotion_hknpWorld_hknpBodyId(hknpWorld *, hknpBodyId, const hknpMotion &);
extern void hkSignal2_hknpWorld_hknpBodyId_fire(void *, hknpWorld *, hknpBodyId);

// src: PC_PDB_2019 0x1414b3b40
void hknpWorld::setBodyVelocity(hknpBodyId bodyId,
                                const hkVector4f &linearVelocity,
                                const hkVector4f &angularVelocity) {
  m_threadSafetyCheck.acquireWriteAccess();
  m_threadSafetyCheck.acquireReadAccess();
  m_threadSafetyCheck.releaseReadAccess();
  m_threadSafetyCheck.acquireReadAccess();
  const hknpBody &body = m_bodies[static_cast<int>(bodyId.value())];
  m_threadSafetyCheck.releaseReadAccess();
  if (body.m_flags.get() & hknpBody::DYNAMIC) {
    int motionId = body.m_motionId;
    m_threadSafetyCheck.acquireWriteAccess();
    hknpMotion &motion = m_motions[motionId];
    m_threadSafetyCheck.releaseWriteAccess();
    const hkSimdFloat32 epsilon = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
    if (!linearVelocity.allEqual<3>(motion.m_linearVelocity, epsilon) ||
        !angularVelocity.allEqual<3>(motion.getAngularVelocity(), epsilon)) {
      if (!body.testFlags(hknpBody::ACTIVE_OR_STATIC))
        activateBody(bodyId);
      motion.m_linearVelocity.setXYZ_0(linearVelocity);
      motion.setAngularVelocity(angularVelocity);
      hknpWorld_updateBodyAabbOfAcceleratedMotion_hknpWorld_hknpBodyId(this, bodyId, motion);
      hkSignal2_hknpWorld_hknpBodyId_fire(m_bodyVelocityChanged, this, bodyId);
    }
  }
  m_threadSafetyCheck.releaseWriteAccess();
}
}   // namespace ns_hknpWorld_setBodyVelocity
#pragma pop_macro("g_vectorfConstants")
