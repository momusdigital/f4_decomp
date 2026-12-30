#include "hkbContext.h"
#include "hkbGeneratorOutput.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

class hkbGenerator;
class hkbBehaviorGraphData;
class hkbPhysicsInterface;
class hkbBehaviorGraph;
class hkaSkeletonMapper;
class hkaAnimationBinding;
class hkbCharacter;
class hkaBone;

class hkaSkeleton : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
};

class hkaSkeletonUtils {
public:
    static void __cdecl transformLocalPoseToModelPose(int numTransforms, const hkInt16* parentIndices,
                                                      const hkQsTransformf* __restrict poseLocal,
                                                      hkQsTransformf* __restrict poseModelOut);
};

class hkaSkeletonMapper {
public:
    enum ConstraintSource { NO_CONSTRAINTS, REFERENCE_POSE, CURRENT_POSE };
    void mapPose(const hkQsTransformf* poseAModelSpace, const hkQsTransformf* originalPoseBLocalSpace,
                 hkQsTransformf* poseBModelSpace, ConstraintSource source) const;
};

class hkaPoseMatchingUtility {
public:
    hkaPoseMatchingUtility(hkInt16 rootBoneIdx, hkInt16 otherBoneIdx, hkInt16 anotherBoneIdx,
                           const hkVector4f& rootBoneAxis);
    int addCandidatePose(const hkQsTransformf* poseModelSpace, const hkaAnimationBinding* binding, hkReal time);

private:
    char m_storage[0x30];

public:
    static void* operator new(size_t n) throw()
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc((int)n);
    }
};

class hkbRagdollInterface : public hkReferencedObject {
public:
    virtual bool isInWorld() const;
    virtual hkbRagdollInterface* clone() const;
    virtual void scaleBy(hkReal scale);
    virtual void getRigidBodyOfBone();
    virtual void getConstraintOfBone();
    virtual void updateConstraints();
    virtual const hkaSkeleton* getSkeleton() const;
};

class BSIRagdollDriverSingleton {
public:
    virtual void vf0();
    virtual void TransformWorldSpacePoseToCharacterWorldSpaceImpl();
    virtual void TransformCharacterWorldSpacePoseToWorldSpaceImpl();
    virtual hkInt16 remap(const hkbContext& context, hkInt16 boneIndex);
};
extern BSIRagdollDriverSingleton* BSIRagdollDriverSingleton_pInstanceS;

class hkbCharacterData {
public:
    char m_pad[0x40];
    hkVector4f m_modelUpMS;
};

class hkbCharacterSetup {
public:
    char m_pad0[0x20];
    hkRefPtr<const hkaSkeleton> m_animationSkeleton;
    char m_pad1[8];
    hkRefPtr<const hkaSkeletonMapper> m_animationToRagdollSkeletonMapper;
    char m_pad2[8];
    hkRefPtr<hkbCharacterData> m_data;

    const hkbCharacterData* getData() const { return m_data; }
};

class hkbGenerator : public hkReferencedObject {};

class hkbBehaviorGraph : public hkbGenerator {
public:
    hkbBehaviorGraph(hkbGenerator* rootGenerator, hkbBehaviorGraphData* data);
    hkbBehaviorGraph* cloneShallow(hkbGenerator* optionalRootGenerator);
    void setRootGenerator(hkbGenerator* rootGenerator);
    void setData(hkbBehaviorGraphData* data);
    void generate(const hkbContext& context, class hkbGeneratorOutput& output, bool setCharacterPose,
                  hkReal timeOffset, bool doUpdateActiveNodesFirst);
    virtual void collectBindables();
    virtual void copyVariablesToMembers();
    virtual void copyVariableToEnable();
    virtual void activate(const hkbContext& context);
    virtual void update();
    virtual void handleEvent();
    virtual void deactivate(const hkbContext& context);
    static void* operator new(size_t n) throw()
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc((int)n);
    }

    char m_pad0[0x30 - 0x10];
    hkUlong m_userData;
    char m_pad1[0xc8 - 0x38];
    hkRefPtr<hkbBehaviorGraphData> m_data;
    hkbBehaviorGraphData* getData() const { return m_data; }
    char m_pad2[0x118 - 0xd0];
    hkPointerMap<hkbNode*, hkbNode*, hkContainerHeapAllocator>* m_nodeTemplateToCloneMap;
    char m_pad3[0x1ab - 0x120];
    hkBool m_isLinked;
    char m_pad4[2];
    hkBool m_checkNodeValidity;
};

class hkbCharacter {
public:
    char m_pad0[0x48];
    hkbRagdollInterface* m_ragdollInterface;
    char m_pad1[0x78 - 0x50];
    hkRefPtr<hkbCharacterSetup> m_setup;
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
    void setBehavior(hkbBehaviorGraph* newBehavior);
    hkbBehaviorGraph* getBehavior() const { return m_behaviorGraph; }
    const hkbCharacterSetup* getSetup() const { return m_setup; }
    hkbRagdollInterface* getRagdollInterface() const { return m_ragdollInterface; }
};

extern hkbPhysicsInterface* hkbContext_getPhysicsInterface(const hkbContext* self);
// The copy constructor and destructor take the storage address as their object argument.
extern hkbContext* hkbContext_ctor(hkbContext* self, const hkbContext& other);
extern void hkbContext_dtor(hkbContext* self);

struct ContextCopy {
    hkUint64 storage[sizeof(hkbContext) / sizeof(hkUint64)];

    hkbContext* get() { return reinterpret_cast<hkbContext*>(storage); }
    explicit ContextCopy(const hkbContext& context) { hkbContext_ctor(get(), context); }
    ~ContextCopy() { hkbContext_dtor(get()); }
};

static __forceinline hkbCharacter* getCharacter(const hkbContext& context)
{
    return context.m_character;
}

static __forceinline hkbBehaviorGraph* getBehavior(const hkbContext& context)
{
    return context.m_behavior;
}

static __forceinline hkbRagdollInterface* getRagdollInterface(const hkbContext& context)
{
    hkbCharacter* character = getCharacter(context);
    return character ? character->getRagdollInterface() : 0;
}

static __forceinline hkbBehaviorGraph* getRootBehavior(const hkbContext& context)
{
    return context.m_rootBehavior ? context.m_rootBehavior : getCharacter(context)->getBehavior();
}

struct OutputSetup {
    int m_numPoseLocal, m_numRagdollBones, m_numAttributes, m_numHands, m_numFloatSlots, m_numTracks;
    hkArray<unsigned> m_enabledTrackWords;
    int m_numBits;

    OutputSetup() : m_numPoseLocal(0), m_numRagdollBones(0), m_numAttributes(0), m_numHands(0),
                    m_numFloatSlots(0), m_numTracks(21), m_numBits(0) {}
};

struct TrackHeader {
    hkInt16 m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    hkReal m_onFraction;
    enum Flag { ADDITIVE_MASK = 3, VARIABLE_COUNT_MASK = 0xc };
    hkFlags<Flag, hkUint8> m_flags;
    hkInt8 m_type;
};

struct hkbGeneratorOutput::Tracks {
    enum { TRACK_POSE = 2 };
    hkInt32 m_numBytes, m_numTracks;
    hkInt8 m_unused[8];
    TrackHeader m_trackHeaders[1];
};

// The output constructor takes the output address followed by the setup reference.
extern hkbGeneratorOutput* hkbGeneratorOutput_ctor_OutputSetup(hkbGeneratorOutput* self, const OutputSetup& setup);

struct ScopedOutput : hkbGeneratorOutput {
    explicit ScopedOutput(const OutputSetup& setup) { hkbGeneratorOutput_ctor_OutputSetup(this, setup); }

    __forceinline void clearTracks()
    {
        for (int t = 0; t < m_tracks->m_numTracks; t++) {
            m_tracks->m_trackHeaders[t].m_onFraction = 0.0f;
            m_tracks->m_trackHeaders[t].m_flags.andWith(~TrackHeader::ADDITIVE_MASK);
            if (m_tracks->m_trackHeaders[t].m_flags.anyIsSet(TrackHeader::VARIABLE_COUNT_MASK)) {
                m_tracks->m_trackHeaders[t].m_numData = 0;
            }
        }
    }

    const hkQsTransformf* getPoseLocal() const
    {
        const char* data = reinterpret_cast<const char*>(m_tracks);
        return reinterpret_cast<const hkQsTransformf*>(data + m_tracks->m_trackHeaders[Tracks::TRACK_POSE].m_dataOffset);
    }

    ~ScopedOutput()
    {
        if (m_deleteTracks) {
            void* p = m_tracks;
            hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), p);
        }
    }
};

struct hkbBlenderGeneratorChild {
    char m_pad[0x30];
    hkRefPtr<hkbGenerator> m_generator;
    char m_pad2[8];
    hkReal m_weight;
};

class hkbBlenderGenerator {
public:
    virtual void activate(const hkbContext& context);
    char m_pad[0xa0 - 8];
    hkArray<hkbBlenderGeneratorChild*> m_children;

    hkbBlenderGeneratorChild* getChild(int index) const { return m_children[index]; }
    hkbGenerator* getGenerator(int index) const { return getChild(index)->m_generator; }
    char m_pad1[0xe0 - 0xb0];
};

class hkbPoseMatchingGenerator : public hkbBlenderGenerator {
public:
    virtual void activate(const hkbContext& context);

    hkQuaternionf m_worldFromModelRotation;
    hkReal m_blendSpeed;
    hkReal m_minSpeedToSwitch;
    hkReal m_minSwitchTimeNoError;
    hkReal m_minSwitchTimeFullError;
    hkInt32 m_startPlayingEventId;
    hkInt32 m_startMatchingEventId;
    hkInt16 m_rootBoneIndex;
    hkInt16 m_otherBoneIndex;
    hkInt16 m_anotherBoneIndex;
    hkInt16 m_pelvisIndex;
    enum Mode { MODE_MATCH, MODE_PLAY };
    hkInt8 m_mode;
    int m_currentMatch;
    int m_bestMatch;
    hkReal m_timeSinceBetterMatch;
    hkReal m_error;
    hkBool m_resetCurrentMatchLocalTime;
    hkaPoseMatchingUtility* m_poseMatchingUtility;

private:
    void updateInternal(const hkbContext& context, hkReal timestep);
    static __forceinline hkInt16 remapBone(const hkbContext& context, hkInt16 boneIndex)
    {
        hkInt16 result = boneIndex;
        if (BSIRagdollDriverSingleton_pInstanceS) {
            result = BSIRagdollDriverSingleton_pInstanceS->remap(context, boneIndex);
        }
        return result;
    }
};

// src: PC_PDB_2019 0x1419bc330
void hkbPoseMatchingGenerator::activate(const hkbContext& context)
{
    m_error = 1.0f;
    m_currentMatch = -1;
    m_bestMatch = -1;
    m_mode = MODE_MATCH;

    hkbRagdollInterface* ragdollInterface = getRagdollInterface(context);
    hkbPhysicsInterface* physicsInterface = hkbContext_getPhysicsInterface(&context);

    if (m_poseMatchingUtility == 0 && ragdollInterface && physicsInterface) {
        ContextCopy context2(context);
        hkbContext& contextCopy = *context2.get();
        contextCopy.m_nodeToIndexMap = 0;
        const hkbCharacterSetup* setup = getCharacter(context)->getSetup();

        const hkaSkeleton* ragdollSkeleton = ragdollInterface->getSkeleton();
        const hkInt16 numRagdollBones = (hkInt16)ragdollSkeleton->m_bones.getSize();

        m_rootBoneIndex = remapBone(context, m_rootBoneIndex);
        m_otherBoneIndex = remapBone(context, m_otherBoneIndex);
        m_anotherBoneIndex = remapBone(context, m_anotherBoneIndex);

        if (m_rootBoneIndex >= 0 && m_rootBoneIndex < numRagdollBones && m_otherBoneIndex >= 0 &&
            m_otherBoneIndex < numRagdollBones && m_anotherBoneIndex >= 0 && m_anotherBoneIndex < numRagdollBones &&
            m_rootBoneIndex != m_otherBoneIndex && m_otherBoneIndex != m_anotherBoneIndex &&
            m_anotherBoneIndex != m_rootBoneIndex) {
            m_poseMatchingUtility = new hkaPoseMatchingUtility(m_rootBoneIndex, m_otherBoneIndex, m_anotherBoneIndex,
                                                               setup->getData()->m_modelUpMS);

            const hkaSkeleton* animationSkeleton = setup->m_animationSkeleton;
            const int numBones = animationSkeleton->m_bones.getSize();
            OutputSetup outputSetup;
            outputSetup.m_numPoseLocal = numBones;
            ScopedOutput output(outputSetup);

            const int numChildren = m_children.getSize();
            for (int i = 0; i < numChildren; i++) {
                hkbBehaviorGraph* childGraph;
                hkRefPtr<hkbBehaviorGraph> wrapperGraph;
                if (getRootBehavior(context)->m_nodeTemplateToCloneMap != 0) {
                    childGraph = getBehavior(context)->cloneShallow(0);
                    childGraph->setRootGenerator(getGenerator(i));
                    childGraph->setData(getBehavior(context)->getData());
                    wrapperGraph = hkRefNew<hkbBehaviorGraph>(getRootBehavior(context)->cloneShallow(0));
                    wrapperGraph->setRootGenerator(childGraph);
                    wrapperGraph->setData(getRootBehavior(context)->getData());
                } else {
                    childGraph = new hkbBehaviorGraph(getGenerator(i), getBehavior(context)->getData());
                    wrapperGraph = hkRefNew<hkbBehaviorGraph>(
                        new hkbBehaviorGraph(childGraph, getRootBehavior(context)->getData()));
                }
                childGraph->m_checkNodeValidity = getBehavior(context)->m_checkNodeValidity;

                hkRefPtr<hkbBehaviorGraph> oldBehavior(getCharacter(context)->getBehavior());
                getCharacter(context)->setBehavior(wrapperGraph);
                wrapperGraph->m_userData = oldBehavior->m_userData;
                childGraph->m_userData = getBehavior(context)->m_userData;
                childGraph->m_isLinked = true;

                contextCopy.m_behavior = 0;
                contextCopy.m_syncVariableSetup = 0;
                wrapperGraph->activate(contextCopy);
                wrapperGraph->generate(contextCopy, output, false, 0.0f, false);
                wrapperGraph->deactivate(contextCopy);

                output.clearTracks();

                getCharacter(context)->setBehavior(oldBehavior.val());
                childGraph->removeReference();
                // Drop the wrapper before allocating the model poses.
                hkbBehaviorGraph* releasedGraph = wrapperGraph.val();
                wrapperGraph.unsetAndDontDecrementRefCount();
                releasedGraph->removeReference();

                hkQsTransformf* poseAnimModel = hkAllocateStack<hkQsTransformf>(numBones);
                hkaSkeletonUtils::transformLocalPoseToModelPose(
                    animationSkeleton->m_bones.getSize(), animationSkeleton->m_parentIndices.begin(),
                    output.getPoseLocal(), poseAnimModel);

                const hkaSkeleton* poseSkeleton = ragdollInterface->getSkeleton();
                const int ragdollPoseSize = poseSkeleton->m_bones.getSize();
                hkQsTransformf* poseRagdollModel = hkAllocateStack<hkQsTransformf>(ragdollPoseSize);
                hkaSkeletonUtils::transformLocalPoseToModelPose(
                    poseSkeleton->m_bones.getSize(), poseSkeleton->m_parentIndices.begin(),
                    poseSkeleton->m_referencePose.begin(), poseRagdollModel);
                setup->m_animationToRagdollSkeletonMapper->mapPose(
                    poseAnimModel, poseSkeleton->m_referencePose.begin(), poseRagdollModel,
                    hkaSkeletonMapper::CURRENT_POSE);
                m_poseMatchingUtility->addCandidatePose(poseRagdollModel, 0, 0.0f);
                hkDeallocateStack<hkQsTransformf>(poseRagdollModel, ragdollPoseSize);
                hkDeallocateStack<hkQsTransformf>(poseAnimModel, numBones);
            }
        }
    }

    const hkArray<hkbBlenderGeneratorChild*>& children = m_children;
    for (int i = 0; i < children.getSize(); i++) {
        children[i]->m_weight = 0.0f;
    }
    updateInternal(context, 0.0f);
    hkbBlenderGenerator::activate(context);
}
