// Functions of Havok/behavior/physicsbridge/hkbnpPhysicsInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkbnpRefCountedId.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "types/hkLocalFrame.h"

// @f4 0x1418d73d0  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.cpp:1284
#pragma push_macro("g_vectorfConstants")
#define g_vectorfConstants g_vectorfConstants_2

typedef hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> hknpBodyId;
typedef hkHandle<unsigned, 0x7fffffff, struct hknpConstraintIdDiscriminant> hknpConstraintId;
struct hkbConstraintSetup {
    enum Type { BALL_AND_SOCKET, RAGDOLL };
    hkEnum<Type, hkInt8> m_type;
};
struct hkbConstraintInstanceSetup {
    hkbnpRefCountedId<hknpBodyId>* m_rigidBodyA;
    hkbnpRefCountedId<hknpBodyId>* m_rigidBodyB;
    const hkLocalFrame* m_frame;
};

struct hknpBody {
    hkTransformf m_transform;
    unsigned m_flags;
    char m_shapeProperties[40];
    unsigned m_addedToWorldFlags;
    char m_motionProperties[32];
};
struct ReadAccess {
    hknpThreadSafetyCheck& check;
    ReadAccess(hknpThreadSafetyCheck& check) : check(check) { check.acquireReadAccess(); }
    ~ReadAccess() { check.releaseReadAccess(); }
};
class hknpConstraintCinfo {
public:
    hkRefPtr<hkReferencedObject> m_constraintData;
    hknpBodyId m_bodyA, m_bodyB;
    unsigned char m_flags;
    hknpConstraintCinfo() : m_flags(0) {}
};
class hknpWorld {
public:
    char m_header[32];
    hkArray<hknpBody> m_bodies;
    char m_simulationState[0x690-0x30];
    hknpThreadSafetyCheck m_threadSafetyCheck;
    __forceinline hkBool32 isBodyValid(hknpBodyId id) {
        ReadAccess lock(m_threadSafetyCheck);
        hkBool32 valid = id.isValid() && id.m_value < unsigned(m_bodies.getCapacity()) &&
                     (m_bodies[int(id.m_value)].m_flags & 3);
        return valid;
    }
    __forceinline hkBool32 isBodyAdded(hknpBodyId id) {
        ReadAccess lock(m_threadSafetyCheck);
        hkBool32 added = isBodyValid(id) && m_bodies[int(id.m_value)].m_addedToWorldFlags + 1u;
        return added;
    }
    hknpConstraintId createConstraint(const hknpConstraintCinfo&);
};
class hkpRagdollConstraintData : public hkReferencedObject {
public:
    hkpRagdollConstraintData();
    void setInBodySpace(const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&);
    char m_localAtoms[0x138-16];
    float m_twistMin, m_twistMax;
    char m_coneAtom[0x15c-0x140];
    float m_coneMax;
    char m_planeAtom[0x178-0x160];
    float m_planeMin, m_planeMax;
    char m_ballSocketAtom[0x20];
};
class hkpBallAndSocketConstraintData : public hkReferencedObject {
public:
    hkpBallAndSocketConstraintData();
    void setInBodySpace(const hkVector4f&, const hkVector4f&);
    char m_atoms[0x60];
};
class hkbnpPhysicsInterface : public hkReferencedObject {
public:
    void* m_spatialInterface;
    hknpWorld* m_world;
    hkbnpRefCountedId<hknpConstraintId>* createHandle(hknpConstraintId) const;
protected:
    virtual hkReferencedObject* createConstraintImpl(const hkbConstraintSetup&, const hkbConstraintInstanceSetup&);
};
extern int hkError_messageWarning(int, const char*, const char*, int);
extern void hkReferencedObject_removeReference(const hkReferencedObject*);
extern const hkVector4f xmm_0000000000000000000000003f800000;
extern const hkVector4f xmm_000000003f8000000000000000000000;

// src: PC_PDB_2019 0x1418d73d0
hkReferencedObject* hkbnpPhysicsInterface::createConstraintImpl(const hkbConstraintSetup& setup, const hkbConstraintInstanceSetup& instanceSetup) {
    hkbnpRefCountedId<hknpBodyId>* bodyA = instanceSetup.m_rigidBodyA;
    hkbnpRefCountedId<hknpBodyId>* bodyB = instanceSetup.m_rigidBodyB;
    if (!m_world || !bodyA->m_id.isValid() || !bodyB->m_id.isValid() ||
        !m_world->isBodyAdded(bodyA->m_id) || !m_world->isBodyAdded(bodyB->m_id)) {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "Stored rigid body is no longer valid.";
        hkError_messageWarning(0x22440081, assertBuf, "hkbnpPhysicsInterface.cpp", 1296);
        return 0;
    }
    hkReferencedObject* data;
    switch (setup.m_type) {
    case hkbConstraintSetup::RAGDOLL: {
        hkTransformf transformA, transformB;
        if (!instanceSetup.m_frame) transformA.setIdentity();
        else instanceSetup.m_frame->getTransformToRoot(transformA);
        if (!instanceSetup.m_frame) transformB.setIdentity();
        else instanceSetup.m_frame->getTransformToRoot(transformB);
        hkVector4f twistAxis = xmm_0000000000000000000000003f800000, planeAxis = xmm_000000003f8000000000000000000000;
        hkVector4f twistA, twistB, planeA, planeB;
        twistA.setRotatedDir(transformA.getRotation(), twistAxis);
        twistB.setRotatedDir(transformB.getRotation(), twistAxis);
        planeA.setRotatedDir(transformA.getRotation(), planeAxis);
        planeB.setRotatedDir(transformB.getRotation(), planeAxis);
        hkVector4f pivotA = transformA.getTranslation(), pivotB = transformB.getTranslation();
        hkpRagdollConstraintData* ragdoll = new hkpRagdollConstraintData;
        ragdoll->setInBodySpace(pivotA, pivotB, planeA, planeB, twistA, twistB);
        ragdoll->m_twistMin = ragdoll->m_twistMax = 0;
        ragdoll->m_planeMin = ragdoll->m_planeMax = 0;
        ragdoll->m_coneMax = 0;
        data = ragdoll;
        break;
    }
    case hkbConstraintSetup::BALL_AND_SOCKET: {
        hkVector4f pivotA, pivotB;
        if (!instanceSetup.m_frame) pivotA.setZero();
        else instanceSetup.m_frame->getPositionInRoot(pivotA);
        if (!instanceSetup.m_frame) pivotB.setZero();
        else instanceSetup.m_frame->getPositionInRoot(pivotB);
        hkpBallAndSocketConstraintData* ball = new hkpBallAndSocketConstraintData;
        ball->setInBodySpace(pivotA, pivotB);
        data = ball;
        break;
    }
    default:
        return 0;
    }
    hknpConstraintCinfo cinfo;
    cinfo.m_constraintData = data;
    cinfo.m_bodyA = bodyA->m_id;
    cinfo.m_bodyB = bodyB->m_id;
    hknpConstraintId constraintId = m_world->createConstraint(cinfo);
    hkReferencedObject_removeReference(data);
    return createHandle(constraintId);
}
#pragma pop_macro("g_vectorfConstants")
