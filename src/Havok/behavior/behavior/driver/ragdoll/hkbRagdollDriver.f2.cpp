// Functions of Havok/behavior/behavior/driver/ragdoll/hkbRagdollDriver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkbContext.h"

// @f4 0x1416ff770  Havok/behavior/behavior/driver/ragdoll/hkbRagdollDriver.cpp:93
extern float real_3f800000;
extern float hkbRagdollDriver_m_fPhysicsToAnimationScaleS;
extern float hkbRagdollDriver_m_fAnimationToPhysicsScaleS;

void hkbRagdollDriver_setPhysicsToAnimationScale(float afScale)
{
    if (!(afScale == _mm_cvtss_f32(_mm_setzero_ps()))) {
        const float value81 = real_3f800000;
        hkbRagdollDriver_m_fPhysicsToAnimationScaleS = afScale;
        hkbRagdollDriver_m_fAnimationToPhysicsScaleS = (value81 / afScale);
    }
}

// @f4 0x141700a30  Havok/behavior/behavior/driver/ragdoll/hkbRagdollDriver.cpp:1857
#pragma push_macro("g_vectorfConstants")
#define g_vectorfConstants g_vectorfConstants_2

class hkbGeneratorOutput {
public:
  enum StandardTracks { TRACK_WORLD_FROM_MODEL = 0 };
  struct TrackHeader {
    hkInt16 m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    float m_onFraction;
    hkInt8 m_flags, m_type;
  };
  struct Tracks {
    hkInt32 m_numBytes, m_numTracks;
    hkInt8 m_unused[8];
    TrackHeader m_trackHeaders[1];
  };
  __forceinline const hkQsTransformf *getTrackDataQsTransform(int trackId) const {
    const hkQsTransformf *p = reinterpret_cast<const hkQsTransformf *>(reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[trackId].m_dataOffset);
    return p;
  }
  __forceinline const hkQsTransformf &getWorldFromModel() const { return *(getTrackDataQsTransform(TRACK_WORLD_FROM_MODEL)); }
  Tracks *m_tracks;
};

class hkbCharacter {
public:
  char m_pad[0x30];
  hkbGeneratorOutput *m_generatorOutput;
  __forceinline const hkQsTransformf &worldFromModel() const { return m_generatorOutput->getWorldFromModel(); }
};


class hkbPhysicsInterface {
public:
  virtual void v0();
  virtual void v1();
  virtual void getClassType();
  virtual void deleteThisReferencedObject();
  virtual void createRagdollInterface();
  virtual void createCharacterController();
  virtual void createRagdollController();
  virtual void isRigidBodyInWorld();
  virtual void isCollisionEnabled();
  virtual void getGravity();
  virtual void step();
  virtual void endFrame();
  virtual void getRigidBodyCenterOfMassImpl();
  virtual void setRigidBodyTransformImpl();
  virtual void getRigidBodyTransform(hkReferencedObject *rigidBody, hkQsTransformf &transformOut) const;
};

class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<char *> m_bones;
  hkArray<hkQsTransformf> m_referencePose;
};

class hkbRagdollInterface : public hkReferencedObject {
public:
  virtual bool isInWorld() const;
  virtual void clone();
  virtual void scaleBy();
  virtual hkReferencedObject *getRigidBodyOfBone(int index) const;
  virtual void getConstraintOfBone();
  virtual void updateConstraints();
  virtual const hkaSkeleton *getSkeleton() const;
  virtual void setSkeleton();
  virtual void getPoseWorldSpace(hkQsTransformf *poseWorldSpaceOut) const;
  short getNumBones() const { return (short)getSkeleton()->m_bones.getSize(); }
};

class hkaSkeletonUtils {
public:
  static void getModelSpaceScale(const hkaSkeleton &skeleton, const hkQsTransformf *poseLocal, int boneId,
                                 hkVector4f &scaleOut);
  static void transformWorldPoseToLocalPose(int numTransforms, const short *parentIndices,
                                            const hkQsTransformf &worldFromModel,
                                            const hkQsTransformf *__restrict poseWorld,
                                            hkQsTransformf *__restrict poseLocalOut);
  static void transformLocalPoseToWorldPose(int numTransforms, const short *parentIndices,
                                            const hkQsTransformf &worldFromModel,
                                            const hkQsTransformf *__restrict poseLocal,
                                            hkQsTransformf *__restrict poseWorldOut);
};

class hkaSampleAndCombineUtils {
public:
  static void scaleTranslations(float scaleR, hkQsTransformf *poseInOut, int numTransforms);
};

class hkbRagdollUtils {
public:
  static void getApproxCurrentPoseWorldSpace(hkbPhysicsInterface *physicsInterface,
                                             hkbRagdollInterface *ragdollInterface,
                                             hkQsTransformf *poseWorldSpaceOut, int poseOutSize, float timeRemainder);
};

class hkbRagdollDriver : public hkReferencedObject {
public:
  static void scalePose(bool abToPhysics, int aiNumTransf, const hkQsTransformf *apUnscaledTransfAC,
                        hkQsTransformf *apScaleTransfA, float afCharacterScale);
  static void scaleTransf(bool abToPhysics, const hkQsTransformf &arUnscaledTransfC, hkQsTransformf &arScaledTransf);

protected:
  void updateRagdollPoseWS(const hkbContext &context, float timeRemainder);

  float m_ragdollBlendOutTime;
  char m_worldFromModelModeData[8];
  hkBool m_autoAddRemoveRagdollToWorld;
  hkBool m_useAsynchronousStepping;
  hkBool m_wroteTransformToCharacter;
  hkQsTransformf m_lastWorldFromModel;
  char m_worldFromModelModeDataInternal[6];
  signed char m_worldFromModelMode;
  char m_pad;
  char m_attachedRigidBodyToIndexMap[16];
  hkbCharacter *m_character;
  hkbRagdollInterface *m_ragdollInterface;
  hkQsTransformf *m_ragdollPoseWS;
};

// src: PC_PDB_2019 0x141700a30
void hkbRagdollDriver::updateRagdollPoseWS(const hkbContext &context, float timeRemainder) {
  if (m_ragdollPoseWS == 0) {
    int numBones = m_ragdollInterface->getSkeleton()->m_bones.getSize();
    m_ragdollPoseWS = static_cast<hkQsTransformf *>(
        hkMemoryRouter::easyAlloc(hkMemoryRouter::getInstance().heap(), (short)numBones * (int)sizeof(hkQsTransformf)));
  }
  const int numBones = m_ragdollInterface->getNumBones();
  hkQsTransformf *poseWS = hkAllocateStack<hkQsTransformf>(numBones);
  if (m_useAsynchronousStepping && m_ragdollInterface->isInWorld()) {
    hkbPhysicsInterface *physicsInterface = context.getPhysicsInterface();
    if (physicsInterface) {
      hkbRagdollUtils::getApproxCurrentPoseWorldSpace(physicsInterface, m_ragdollInterface, poseWS,
                                                      m_ragdollInterface->getNumBones(), timeRemainder);
    }
  } else {
    m_ragdollInterface->getPoseWorldSpace(poseWS);
  }
  const float oneF = 1.0f;
  const float characterScale = m_character->worldFromModel().m_scale(0) > 0.0f
                                   ? m_character->worldFromModel().m_scale(0)
                                   : oneF;
  scalePose(false, numBones, poseWS, m_ragdollPoseWS, 1.0f);
  hkQsTransformf worldFromModel = m_character->worldFromModel();
  if (m_worldFromModelMode == 4) {
    hkQsTransformf ragdollWorldFromModel;
    ragdollWorldFromModel.setIdentity();
    hkReferencedObject *rigidBody = m_ragdollInterface->getRigidBodyOfBone(0);
    if (rigidBody) {
      hkbPhysicsInterface *physicsInterface = context.getPhysicsInterface();
      if (physicsInterface) {
        physicsInterface->getRigidBodyTransform(rigidBody, ragdollWorldFromModel);
        hkaSkeletonUtils::getModelSpaceScale(*m_ragdollInterface->getSkeleton(),
                                             m_ragdollInterface->getSkeleton()->m_referencePose.begin(), 0,
                                             ragdollWorldFromModel.m_scale);
      }
    }
    scaleTransf(false, ragdollWorldFromModel, worldFromModel);
  }
  hkVector4f ones, zero;
  ones.setAll(1.0f);
  zero.setZero();
  worldFromModel.m_scale.setXYZ_W(ones, zero);
  hkQsTransformf *poseLocal = hkAllocateStack<hkQsTransformf>(numBones);
  hkaSkeletonUtils::transformWorldPoseToLocalPose(numBones, m_ragdollInterface->getSkeleton()->m_parentIndices.begin(),
                                                  worldFromModel, m_ragdollPoseWS, poseLocal);
  hkaSampleAndCombineUtils::scaleTranslations(1.0f / characterScale, poseLocal, numBones);
  hkaSkeletonUtils::transformLocalPoseToWorldPose(numBones, m_ragdollInterface->getSkeleton()->m_parentIndices.begin(),
                                                  worldFromModel, poseLocal, m_ragdollPoseWS);
  hkDeallocateStack(poseLocal, numBones);
  hkDeallocateStack(poseWS, numBones);
}
#pragma pop_macro("g_vectorfConstants")
