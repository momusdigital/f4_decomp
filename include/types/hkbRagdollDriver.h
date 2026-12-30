// hkbRagdollDriver: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"
#include "types/hkQsTransformf.h"
#include "types/hkbWorldFromModelModeData.h"

class hkQsTransformf;
class hkReferencedObject;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;
class hkbRagdollController;
class hkbRagdollInterface;

class hkbRagdollDriver : public hkReferencedObject
{
public:
    virtual ~hkbRagdollDriver();
    void setRagdollInterface(hkbRagdollInterface *);
    void setRagdollPoseFromHighResLocal(const hkQsTransformf *, int);
    void extractRagdollPose(const hkbContext &, hkbGeneratorOutput &, bool, int, int, int);
    void driveToPose(float, const hkbContext &, hkbGeneratorOutput &);
    void postPhysics(const hkbContext &, float, hkbGeneratorOutput &);
    void reset();
    void addAttachedRigidBody(hkReferencedObject *);
    void removeAttachedRigidBody(hkReferencedObject *);
    static void setPhysicsToAnimationScale(float);
    static void scalePose(bool, int, const hkQsTransformf *, hkQsTransformf *, float);
    static void scaleTransf(bool, const hkQsTransformf &, hkQsTransformf &);
    void mapHighResPoseLocalToLowResPoseLocal(const hkQsTransformf *, int, hkQsTransformf *, int) const;
    void mapHighResPoseLocalToLowResPoseWorld(const hkQsTransformf *, const hkQsTransformf &, hkQsTransformf *) const;
    void initRagdollPoseAndVelocity(const hkbContext &, const hkbGeneratorOutput &, float);
    void saveRagdollPoseHiResLocal(const hkbContext &, hkbGeneratorOutput &);
    void updateRagdollPoseWS(const hkbContext &, float);
    void discardRagdollPoseWS();
    void addRagdollToWorld(const hkbContext &, hkbGeneratorOutput &, float);
    void extractRagdollPoseInternal(const hkbContext &, hkbGeneratorOutput &, float, float, bool, bool, int, int, int);

    float m_ragdollBlendOutTime;   // 0x10
    hkbWorldFromModelModeData m_worldFromModelModeData;   // 0x14
    hkBool m_autoAddRemoveRagdollToWorld;   // 0x1c
    hkBool m_useAsynchronousStepping;   // 0x1d
    hkBool m_wroteTransformToCharacter;   // 0x1e
    hkQsTransformf m_lastWorldFromModel;   // 0x20
    hkbWorldFromModelModeData m_worldFromModelModeDataInternal;   // 0x50
    __declspec(align(8)) uint8_t m_attachedRigidBodyToIndexMap[0x10];   // hkPointerMap<hkReferencedObject *,unsigned int,hkContainerHeapAllocator>, 0x58
    hkbCharacter *m_character;   // 0x68
    hkbRagdollInterface *m_ragdollInterface;   // 0x70
    hkQsTransformf *m_ragdollPoseWS;   // 0x78
    hkbRagdollController *m_ragdollPoweredController;   // 0x80
    hkbRagdollController *m_ragdollRigidBodyController;   // 0x88
    hkQsTransformf *m_ragdollPoseHiResLocal;   // 0x90
    hkQsTransformf *m_lastPoseLocal;   // 0x98
    int m_lastNumPoseLocal;   // 0xa0
    float m_lastFrameRigidBodyOnFraction;   // 0xa4
    float m_lastFramePoweredOnFraction;   // 0xa8
    float m_timeRigidBodyControllerActive;   // 0xac
    float m_ragdollBlendOutTimeElapsed;   // 0xb0
    hkBool m_firstGenerateAfterRagdollIsAddedToWorld;   // 0xb4
    hkBool m_firstGenerateAfterRigidBodyControllerActive;   // 0xb5
    hkBool m_firstGenerateAfterPoweredControllerActive;   // 0xb6
    hkBool m_isEnabled;   // 0xb7
    hkBool m_isPoweredControllerEnabled;   // 0xb8
    hkBool m_isRigidBodyControllerEnabled;   // 0xb9
    hkBool m_ragdollPoseWasUsed;   // 0xba
    hkBool m_allBonesKeyframed;   // 0xbb
    hkBool m_lastDriveHadPoweredRagdoll;   // 0xbc

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void preGenerate(const hkbContext &, float);
};   // 0xc0
