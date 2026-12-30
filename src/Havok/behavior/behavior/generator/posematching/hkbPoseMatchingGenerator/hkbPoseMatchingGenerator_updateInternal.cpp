#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#include "hkPlanarPrelude.h"
#include "hkbContext.h"
#include "havok_base.h"
#include "types/hkLocalFrame.h"
#include "types/hkRootLevelContainer.h"
#include "types/hkbCharacterController.h"

template <class T> class hkFixedArray
{
  public:
    T* begin() { return m_data.val(); }

  protected:
    hkPadSpu<T*> m_data;
    hkPadSpu<int> m_size;
};
template <class T> class hkLocalBuffer : public hkFixedArray<T>
{
  public:
    __forceinline hkLocalBuffer(int count)
    {
        this->m_data = hkAllocateStack<T>(count);
        this->m_size = count;
    }
    __forceinline ~hkLocalBuffer() { hkDeallocateStack<T>(this->m_data.val(), this->m_size.val()); }
};

class hkaPoseMatchingUtility
{
  public:
    int findBestCandidatePoseIndex(const hkQsTransformf* poseModelSpace, float& error) const;
};

class hkaSkeleton : public hkReferencedObject
{
  public:
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    struct Bone
    {
        hkStringPtr m_name;
        hkBool m_lockTranslation;
    };
    hkArray<Bone> m_bones;
    int getNumBones() const { return m_bones.getSize(); }
};

class hkbRigidBody;
class hkbConstraint;

class hkbRagdollInterface : public hkReferencedObject
{
  public:
    virtual bool isInWorld() const = 0;
    virtual hkbRagdollInterface* clone() const = 0;
    virtual void scaleBy(float) = 0;
    virtual hkbRigidBody* getRigidBodyOfBone(int boneIndex) const = 0;
    virtual hkbConstraint* getConstraintOfBone(int index) const = 0;
    virtual void updateConstraints() = 0;
    virtual const hkaSkeleton* getSkeleton() const = 0;
    virtual void setSkeleton(hkaSkeleton* skeleton) = 0;
    virtual void getPoseWorldSpace(hkQsTransformf* poseWorldSpaceOut) const = 0;
    __forceinline short getNumBones() const { return static_cast<short>(getSkeleton()->getNumBones()); }
    __forceinline void getPoseModelSpace(hkQsTransformf* poseOut, const hkQsTransformf& worldFromModel) const
    {
        getPoseWorldSpace(poseOut);
        const int numBones = getNumBones();
        hkQsTransformf modelFromWorld;
        modelFromWorld.setInverse(worldFromModel);
        for (int i = 0; i < numBones; i++)
        {
            hkQsTransformf& bone = poseOut[i];
            bone.setMul(modelFromWorld, bone);
        }
    }
};

class hkbRagdollController;
struct hkbCharacterSetup;
struct hkbCharacterControllerSetup;
struct hkbCharacterControllerInstanceSetup;
struct hkbRagdollControllerSetup;
struct hkbRagdollControllerInstanceSetup;

// Only the primary interface participates in the velocity query.
class hkbPhysicsInterface : public hkReferencedObject
{
  public:
    virtual hkbRagdollInterface* createRagdollInterface(const hkbCharacterSetup*,
                                                        const hkRootLevelContainer&) const = 0;
    virtual hkbCharacterController* createCharacterController(
        const hkbCharacterControllerSetup&, const hkbCharacterControllerInstanceSetup&) const = 0;
    virtual hkbRagdollController* createRagdollController(const hkbRagdollControllerSetup&,
                                                          const hkbRagdollControllerInstanceSetup&) const = 0;
    virtual hkBool isRigidBodyInWorld(hkbRigidBody*) const = 0;
    virtual hkBool isCollisionEnabled(hkUint32, hkUint32) const = 0;
    virtual void getGravity(hkVector4f&) const = 0;
    virtual void step(float) = 0;
    virtual void endFrame() = 0;
    virtual void getRigidBodyCenterOfMassImpl(hkbRigidBody*, hkVector4f&) const = 0;
    virtual void setRigidBodyTransformImpl(hkbRigidBody*, const hkQsTransformf&) = 0;
    virtual void getRigidBodyTransformImpl(hkbRigidBody*, hkQsTransformf&) const = 0;
    virtual void getRigidBodyFutureTransformImpl(hkbRigidBody*, float, hkQsTransformf&) const = 0;
    virtual const hkLocalFrame* getRigidBodyLocalFrameImpl(hkbRigidBody*) const = 0;
    virtual void setRigidBodyLinearVelocityImpl(hkbRigidBody*, const hkVector4f&) = 0;
    virtual void getRigidBodyLinearVelocityImpl(hkbRigidBody* rigidBody, hkVector4f& velocityOut) const = 0;
    void getRigidBodyLinearVelocity(hkbRigidBody* rigidBody, hkVector4f& velocityOut) const
    {
        getRigidBodyLinearVelocityImpl(rigidBody, velocityOut);
    }
};

class hkbCharacter
{
  public:
    // The character exposes the ragdoll directly at this offset.
    char m_characterState[0x48];
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    hkbRagdollInterface* getRagdollInterface() const { return m_ragdollInterface; }
};

// The call passes the context as the receiver. Its shared declaration omits the physics accessor.
extern hkbPhysicsInterface* hkbContext_getPhysicsInterface(const hkbContext* context);

class hkbRagdollDriver
{
  public:
    static void scalePose(bool abToPhysics, int aiNumTransf, const hkQsTransformf* apUnscaledTransfAC,
                          hkQsTransformf* apScaleTransfA, float afCharacterScale);
};

class hkbBlenderGeneratorChild
{
  public:
    char m_generatorData[0x40];
    float m_weight;
};

class hkbBlenderGenerator
{
  public:
    virtual ~hkbBlenderGenerator();
    char m_blenderSettings[0xa0 - sizeof(void*)];
    hkArray<hkbBlenderGeneratorChild*> m_children;
    char m_blenderState[0xe0 - 0xb0];
    int getNumChildren() const { return m_children.getSize(); }
    void setWeight(int i, float weight) { getChild(i)->m_weight = weight; }
    hkbBlenderGeneratorChild* getChild(int i) const { return m_children[i]; }
};
class hkbPoseMatchingGenerator : public hkbBlenderGenerator
{
  public:
    hkQuaternionf m_worldFromModelRotation;
    float m_blendSpeed;
    float m_minSpeedToSwitch;
    float m_minSwitchTimeNoError;
    float m_minSwitchTimeFullError;
    int m_startPlayingEventId;
    int m_startMatchingEventId;
    short m_rootBoneIndex;
    short m_otherBoneIndex;
    short m_anotherBoneIndex;
    short m_pelvisIndex;
    enum Mode
    {
        MODE_MATCH,
        MODE_PLAY
    };
    hkEnum<Mode, hkInt8> m_mode;
    int m_currentMatch;
    int m_bestMatch;
    float m_timeSinceBetterMatch;
    float m_error;
    hkBool m_resetCurrentMatchLocalTime;
    hkaPoseMatchingUtility* m_poseMatchingUtility;

  private:
    void updateInternal(const hkbContext& context, float timestep);
};

// src: PC_PDB_2019 0x1419bcfc0
void hkbPoseMatchingGenerator::updateInternal(const hkbContext& context, float timestep)
{
    if (m_mode == MODE_MATCH && m_poseMatchingUtility)
    {
        hkbRagdollInterface* ragdollInterface =
            context.m_character ? context.m_character->getRagdollInterface() : 0;
        hkbPhysicsInterface* physicsInterface = hkbContext_getPhysicsInterface(&context);
        if (ragdollInterface && physicsInterface)
        {
            const hkaSkeleton* skeleton = ragdollInterface->getSkeleton();
            hkQsTransformf worldFromModel;
            worldFromModel.setIdentity();
            worldFromModel.setRotation(m_worldFromModelRotation);
            hkLocalBuffer<hkQsTransformf> poseModelSpace(skeleton->getNumBones());
            ragdollInterface->getPoseModelSpace(poseModelSpace.begin(), worldFromModel);
            hkLocalBuffer<hkQsTransformf> scaledPose(skeleton->getNumBones());
            hkbRagdollDriver::scalePose(false, skeleton->getNumBones(), poseModelSpace.begin(),
                                        scaledPose.begin(), 1.0f);
            int bestMatch = m_poseMatchingUtility->findBestCandidatePoseIndex(scaledPose.begin(), m_error);
            if (bestMatch < 0)
                bestMatch = 0;
            if (m_currentMatch == -1)
            {
                m_currentMatch = bestMatch;
                for (int i = 0; i < getNumChildren(); i++)
                    setWeight(i, 0.0f);
                setWeight(m_currentMatch, 1.0f);
            }
            else
            {
                if (bestMatch == m_bestMatch)
                    m_timeSinceBetterMatch += timestep;
                else
                    m_timeSinceBetterMatch = 0.0f;
                m_bestMatch = bestMatch;
                bool canSwitch;
                if (bestMatch != m_currentMatch)
                {
                    canSwitch = true;
                    float minTime =
                        (1.0f - m_error) * m_minSwitchTimeNoError + m_error * m_minSwitchTimeFullError;
                    if (minTime >= m_timeSinceBetterMatch)
                        canSwitch = false;
                }
                else
                {
                    canSwitch = false;
                }
                float speed = 0.0f;
                if (m_pelvisIndex >= 0 && m_pelvisIndex < skeleton->getNumBones())
                {
                    hkbRigidBody* rigidBody = ragdollInterface->getRigidBodyOfBone(m_pelvisIndex);
                    if (rigidBody)
                    {
                        hkVector4f linearVelocity;
                        physicsInterface->getRigidBodyLinearVelocity(rigidBody, linearVelocity);
                        speed = linearVelocity.length<3>().getReal();
                    }
                }
                if (speed >= m_minSpeedToSwitch && canSwitch)
                {
                    m_currentMatch = bestMatch;
                    m_timeSinceBetterMatch = 0.0f;
                }
            }
        }
    }
    for (int i = 0; i < getNumChildren(); i++)
    {
        if (i == m_currentMatch)
        {
            getChild(i)->m_weight = hkMath::min2(1.0f, getChild(i)->m_weight + timestep * m_blendSpeed);
        }
        else
        {
            getChild(i)->m_weight = hkMath::max2(0.0f, getChild(i)->m_weight - timestep * m_blendSpeed);
        }
    }
}
