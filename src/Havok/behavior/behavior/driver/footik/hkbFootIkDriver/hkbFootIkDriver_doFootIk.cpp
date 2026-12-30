#include "f4_common.h"
#include "hkbContext.h"
#include "hkbGeneratorOutput.h"
#include "shared/hkaRaycastInterface.h"
#include "shared/hkbSpatialQueryInterface.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "shared/hkbProjectData.h"

// Private helper names, enum labels and local names absent from the symbols are ours.
// Q14: Keep the pose, track, character, gain, solver, bit field, timer and local buffer
// accessors inline. Their expansion affects operand order throughout the pose loop.
class hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
};

static inline int alignToFour(int n) { return (n + 3) & ~3; }

class hkaPose
{
public:
    enum BoneFlags { LOCAL_DIRTY = 1, MODEL_DIRTY = 2, DESCENDANT = 4 };

    static inline int getRequiredMemorySize(const hkaSkeleton& skeleton)
    {
        const int wordsPerBone = 2 * sizeof(hkQsTransformf) / sizeof(hkUint32) + 1;
        int words = alignToFour(skeleton.m_bones.getSize()) * wordsPerBone + alignToFour(skeleton.m_floatSlots.getSize());
        return (words * sizeof(hkUint32) + 15) & ~15;
    }

    __forceinline hkaPose(const hkaSkeleton& skeleton, void* buffer)
        : m_skeleton(&skeleton),
          m_localPose(static_cast<hkQsTransformf*>(buffer), skeleton.m_bones.getSize(), skeleton.m_bones.getSize()),
          m_modelPose(m_localPose.begin() + skeleton.m_bones.getSize(), skeleton.m_bones.getSize(), skeleton.m_bones.getSize()),
          m_boneFlags(reinterpret_cast<hkUint32*>(m_modelPose.begin() + skeleton.m_bones.getSize()), skeleton.m_bones.getSize(), skeleton.m_bones.getSize()),
          m_modelInSync(false), m_localInSync(false),
          m_floatSlotValues(reinterpret_cast<float*>(m_boneFlags.begin() + skeleton.m_bones.getSize()), skeleton.m_floatSlots.getSize(),
                            alignToFour(skeleton.m_floatSlots.getSize())) {}
    ~hkaPose();
    hkQsTransformf& accessBoneLocalSpace(int bone);

    // Q14: Separate indexed flag access from operations on a flag word. Keep the local
    // transform calculation inside the getter and propagate dirty flags in two passes.
    inline hkUint32& accessBoneFlags(int bone) const { return m_boneFlags[bone]; }
    inline const hkaSkeleton* getSkeleton() const { return m_skeleton; }
    inline int getParentIndex(int bone) const { return getSkeleton()->m_parentIndices[bone]; }
    inline int getNumBones() const { return getSkeleton()->m_bones.getSize(); }
    static inline int isFlagOnExplicit(hkUint32 bits, hkUint32 flag) { return bits & flag; }
    static inline void setFlagExplicit(hkUint32& bits, hkUint32 flag) { bits |= flag; }
    static inline void clearFlagExplicit(hkUint32& bits, hkUint32 flag) { bits &= ~flag; }
    __forceinline int isFlagOn(int bone, hkUint32 flag) const
    {
        return isFlagOnExplicit(accessBoneFlags(bone), flag);
    }
    __forceinline void clearFlag(int bone, hkUint32 flag) const { clearFlagExplicit(accessBoneFlags(bone), flag); }
    __forceinline void setFlag(int bone, hkUint32 flag) const { setFlagExplicit(accessBoneFlags(bone), flag); }

    __forceinline const hkQsTransformf& getBoneModelSpace(int bone) const
    {
        if (!isFlagOn(bone, MODEL_DIRTY))
            return m_modelPose[bone];
        return calculateBoneModelSpace(bone);
    }

    __forceinline const hkQsTransformf& getBoneLocalSpace(int bone) const
    {
        if (!isFlagOn(bone, LOCAL_DIRTY))
            return m_localPose[bone];

        const hkQsTransformf& model = m_modelPose[bone];
        const short parent = getParentIndex(bone);
        if (parent != -1)
        {
            const hkQsTransformf& modelFromParent = getBoneModelSpace(parent);
            m_localPose[bone].setMulInverseMul(modelFromParent, model);
        }
        else
            m_localPose[bone] = model;
        clearFlag(bone, LOCAL_DIRTY);
        return m_localPose[bone];
    }

    __forceinline void setBoneLocalSpace(int bone, const hkQsTransformf& transform)
    {
        makeAllChildrenLocalSpace(bone);
        m_localPose[bone] = transform;
        accessBoneFlags(bone) = MODEL_DIRTY;
        m_modelInSync = false;
    }

    __forceinline void makeAllChildrenLocalSpace(int bone) const
    {
        const int numBones = getNumBones();
        setFlag(bone, DESCENDANT);
        for (int i = bone + 1; i < numBones; ++i)
        {
            const short parent = getParentIndex(i);
            if (parent != -1 && isFlagOn(parent, DESCENDANT))
            {
                getBoneLocalSpace(i);
                setFlag(i, DESCENDANT);
                m_modelInSync = false;
            }
        }
        for (int i = bone + 1; i < numBones; ++i)
        {
            hkUint32 flags = accessBoneFlags(i);
            if (isFlagOnExplicit(flags, DESCENDANT))
            {
                setFlagExplicit(flags, MODEL_DIRTY);
                clearFlagExplicit(flags, DESCENDANT);
                accessBoneFlags(i) = flags;
            }
        }
    }

private:
    const hkQsTransformf& calculateBoneModelSpace(int bone) const;
    const hkaSkeleton* m_skeleton;
    mutable hkArray<hkQsTransformf> m_localPose, m_modelPose;
    mutable hkArray<hkUint32> m_boneFlags;
    mutable hkBool m_modelInSync, m_localInSync;
    hkArray<float> m_floatSlotValues;
};

extern hkArray<hkQsTransformf>& hkaPose_accessUnsyncedPoseLocalSpace(hkaPose*);
extern const hkArray<hkQsTransformf>& hkaPose_getSyncedPoseLocalSpace(const hkaPose*);
extern hkArray<hkQsTransformf>& hkaPose_accessSyncedPoseLocalSpace(hkaPose*);
extern const hkVector4f& hkbContext_getWorldUpWS(const hkbContext*);
extern void hkbGeneratorOutput_setPoseLocalDense(hkbGeneratorOutput*);

struct hkbGeneratorOutput::Tracks
{
    enum TrackId { WORLD_FROM_MODEL = 0, POSE = 2, CONTROLLER = 12, FOOT_IK = 20 };
    enum TrackFlags { TRACK_FLAG_DISABLED = 0x10 };
    enum TrackTypes : int;
    // The master header reserve and single trailing track header are declared in the symbols.
    struct TrackMasterHeader
    {
        int m_numBytes;
        int m_numTracks;
        char m_unused[8];
    };
    struct TrackHeader
    {
        short m_capacity;
        short m_numData;
        short m_dataOffset;
        short m_elementSizeBytes;
        float m_onFraction;
        hkFlags<TrackFlags, signed char> m_flags;
        hkEnum<TrackTypes, signed char> m_type;
    };
    TrackMasterHeader m_masterHeader;
    TrackHeader m_trackHeaders[1];

    struct ConstTrack
    {
        const TrackHeader* m_header;
        const void* m_data;
        ConstTrack(const TrackHeader* header, const void* data) : m_header(header), m_data(data) {}
        inline const hkQsTransformf* getDataQsTransform() const { return static_cast<const hkQsTransformf*>(m_data); }
    };
    inline int getNumTracks() const { return m_masterHeader.m_numTracks; }
    inline const TrackHeader& getTrackHeader(int index) const { return m_trackHeaders[index]; }
    inline float getOnFraction(int index) const { return getTrackHeader(index).m_onFraction; }
    inline int getNumData(int index) const { return getTrackHeader(index).m_numData; }
    __forceinline ConstTrack getTrack(int index)
    {
        const TrackHeader* header = &getTrackHeader(index);
        return ConstTrack(header, getTrackDataReal(index));
    }

    __forceinline bool trackExists(int track) const
    {
        return getNumTracks() > track && !getTrackHeader(track).m_flags.anyIsSet(TRACK_FLAG_DISABLED);
    }
    __forceinline bool isValid(int track) const
    {
        if (trackExists(track))
            return getOnFraction(track) > 0.0f;
        return false;
    }
    __forceinline const float* getTrackDataReal(int index) const
    {
        const char* start = reinterpret_cast<const char*>(this);
        return reinterpret_cast<const float*>(start + getTrackHeader(index).m_dataOffset);
    }
    __forceinline hkQsTransformf* accessTrackDataQsTransform(int index)
    {
        char* start = reinterpret_cast<char*>(this);
        return reinterpret_cast<hkQsTransformf*>(start + getTrackHeader(index).m_dataOffset);
    }
    __forceinline const hkQsTransformf* getTrackDataQsTransform(int index) const
    {
        return reinterpret_cast<const hkQsTransformf*>(getTrackDataReal(index));
    }
    __forceinline const hkQsTransformf& getWorldFromModel() const
    {
        return *getTrackDataQsTransform(WORLD_FROM_MODEL);
    }
    __forceinline int getNumPoseLocal() const { return trackExists(POSE) ? getNumData(POSE) : 0; }
    __forceinline int getNumBoneWeights() const { return trackExists(POSE) ? getNumData(POSE) + 1 : 0; }
    __forceinline hkQsTransformf* accessPoseLocal() { return accessTrackDataQsTransform(POSE); }
    __forceinline hkQsTransformf& accessWorldFromModel() { return *accessTrackDataQsTransform(WORLD_FROM_MODEL); }
    __forceinline const float* getBoneWeights()
    {
        // Q14: Take the data pointer from the track and the count from the indexed header.
        // Reading both through the track changes three indexed loads in the offset loop.
        const ConstTrack track = getTrack(POSE);
        return reinterpret_cast<const float*>(track.getDataQsTransform() + getNumData(POSE));
    }
    __forceinline const hkbGeneratorPartitionInfo& getPartitionInfo()
    {
        return *reinterpret_cast<const hkbGeneratorPartitionInfo*>(getBoneWeights() + alignToFour(getNumBoneWeights()));
    }
};

struct hkbFootIkGains
{
    __forceinline hkbFootIkGains()
        : m_onOffGain(0.2f),
          m_groundAscendingGain(1.0f),
          m_groundDescendingGain(1.0f),
          m_footPlantedGain(1.0f),
          m_footRaisedGain(1.0f),
          m_footLockingGain(1.0f),
          m_worldFromModelFeedbackGain(0.0f),
          m_errorUpDownBias(1.0f),
          m_alignWorldFromModelGain(0.0f),
          m_hipOrientationGain(0.0f),
          m_maxKneeAngleDifference(0.0f),
          m_ankleOrientationGain(0.5f) {}

    inline float getMaxKneeAngleDifference() const { return m_maxKneeAngleDifference; }
    inline float getFootLockingGain() const { return m_footLockingGain; }
    inline float getFootRaisedGain() const { return m_footRaisedGain; }
    inline float getFootPlantedGain() const { return m_footPlantedGain; }
    inline float getGroundDescendingGain() const { return m_groundDescendingGain; }
    inline float getGroundAscendingGain() const { return m_groundAscendingGain; }
    inline float getOnOffGain() const { return m_onOffGain; }
    inline float getErrorUpDownBias() const { return m_errorUpDownBias; }
    float m_onOffGain;
    float m_groundAscendingGain;
    float m_groundDescendingGain;
    float m_footPlantedGain;
    float m_footRaisedGain;
    float m_footLockingGain;
    float m_worldFromModelFeedbackGain;
    float m_errorUpDownBias;
    float m_alignWorldFromModelGain;
    float m_hipOrientationGain;
    float m_maxKneeAngleDifference;
    float m_ankleOrientationGain;
};

struct hkbFootIkControlData
{
    hkbFootIkGains m_gains;
    float m_enabled[8];
};

class hkbFootIkDriverInfo : public hkReferencedObject
{
public:
    struct Leg
    {
        hkVector4f m_kneeAxisLS;
        hkVector4f m_footEndLS;
        float m_footPlantedAnkleHeightMS;
        float m_footRaisedAnkleHeightMS;
        float m_maxAnkleHeightMS;
        float m_minAnkleHeightMS;
        float m_maxKneeAngleDegrees;
        float m_minKneeAngleDegrees;
        float m_maxAnkleAngleDegrees;
        short m_hipIndex;
        short m_hipSiblingIndex;
        short m_kneeIndex;
        short m_kneeSiblingIndex;
        short m_ankleIndex;
        inline float getFootPlantedAnkleHeightMS() const { return m_footPlantedAnkleHeightMS; }
        inline float getMaxAnkleAngleDegrees() const { return m_maxAnkleAngleDegrees; }
        // Q14: Return sibling indices by reference so the sign tests share the loads with pose indexing.
        inline const short& getHipSiblingIndex() const { return m_hipSiblingIndex; }
        inline const short& getKneeSiblingIndex() const { return m_kneeSiblingIndex; }
        inline short getHipIndex() const { return m_hipIndex; }
        inline short getKneeIndex() const { return m_kneeIndex; }
        inline short getAnkleIndex() const { return m_ankleIndex; }
    };

    hkArray<Leg> m_legs;
    float m_raycastDistanceUp;
    float m_raycastDistanceDown;
    float m_originalGroundHeightMS;
    float m_verticalOffset;
    hkUint32 m_collisionFilterInfo;
    float m_forwardAlignFraction;
    float m_sidewaysAlignFraction;
    float m_sidewaysSampleWidth;
    hkBool m_lockFeetWhenPlanted;
    hkBool m_useCharacterUpVector;
    hkBool m_isQuadrupedNarrow;
    hkBool m_keepSourceFootEndAboveGround;

    inline int getNumLegs() const { return m_legs.getSize(); }
    inline const Leg& getLeg(int i) const { return m_legs[i]; }
    bool isValid(const hkaSkeleton*, hkStringPtr&) const;
};

// Character fields through the last access come from PC_PDB_2019.
class hkaBoneAttachment;
class hkaSkeletonMapper;
class hkbAnimationBindingSet;
class hkbBehaviorGraph;
class hkbCharacterControllerDriver;
class hkbDockingDriver;
class hkbEventQueue;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbProjectAssetManager;
class hkbRagdollDriver;
class hkbRagdollInterface;
struct hkbVariableInfo;
class hkbVariableValueSet;
class hkbWorld;

struct hkbShapeSetup
{
    enum Type : int;
    float m_capsuleHeight;
    float m_capsuleRadius;
    hkStringPtr m_fileName;
    hkEnum<Type, signed char> m_type;
};

struct hkbRigidBodySetup
{
    enum Type : int;
    unsigned int m_collisionFilterInfo;
    hkEnum<Type, signed char> m_type;
    hkbShapeSetup m_shapeSetup;
};

struct hkbCharacterControllerSetup
{
    hkbRigidBodySetup m_rigidBodySetup;
    hkRefPtr<hkReferencedObject> m_controllerCinfo;
};

class hkbCharacterData : public hkReferencedObject
{
public:
    hkbCharacterControllerSetup m_characterControllerSetup;
    hkVector4f m_modelUpMS;
    hkVector4f m_modelForwardMS;
    hkVector4f m_modelRightMS;
    hkArray<hkbVariableInfo> m_characterPropertyInfos;
    hkArray<int> m_numBonesPerLod;
    hkRefPtr<hkbVariableValueSet> m_characterPropertyValues;
    hkRefPtr<hkbFootIkDriverInfo> m_footIkDriverInfo;
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
    hkArray<hkRefPtr<hkaSkeletonMapper const>> m_retargetingSkeletonMappers;
    hkRefPtr<hkaSkeleton const> m_animationSkeleton;
    hkRefPtr<hkaSkeletonMapper const> m_ragdollToAnimationSkeletonMapper;
    hkRefPtr<hkaSkeletonMapper const> m_animationToRagdollSkeletonMapper;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
    hkRefPtr<hkbCharacterData> m_data;
};

class hkbCharacter : public hkReferencedObject
{
public:
    enum CapabilityTypes { CHARACTER_CONTROL = 0x10 };
    hkArray<hkbCharacter *> m_nearbyCharacters;
    unsigned __int64 m_userData;
    short m_currentLod;
    short m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;
    hkRefPtr<hkbDockingDriver> m_dockingDriver;
    hkRefPtr<hkReferencedObject> m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
    hkRefPtr<hkbProjectData> m_projectData;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
    hkbSpatialQueryInterface* m_spatialQueryInterface;
    hkbWorld* m_world;
    hkArray<hkaBoneAttachment *> m_boneAttachments;
    hkbEventQueue* m_eventQueue;
    void* m_characterLuaState;
    hkbProjectAssetManager* m_assetManager;
    int m_capabilities;
    int m_effectiveCapabilities;
    inline const hkbCharacterData* getCharacterData() const { return getSetup()->m_data; }
    inline const hkaSkeleton* getAnimationSkeleton() const { return getSetup()->m_animationSkeleton; }
    inline const hkbCharacterSetup* getSetup() const { return m_setup; }
    hkbSpatialQueryInterface* getSpatialQueryInterface() const;
    inline bool isCapabilityEnabled(int mask) const
    {
        int bits = m_effectiveCapabilities;
        clearUnsupportedBits(bits, false);
        return (bits & mask) != 0;
    }
private:
    void clearUnsupportedBits(int&, bool) const;
};

class BSIFootIkRaycastInterfaceDB
{
public:
    virtual ~BSIFootIkRaycastInterfaceDB();
    virtual hkbSpatialQueryInterface* RequestImpl(const hkbCharacter*) = 0;
    virtual float GetPhysicsToAnimConversionImpl() = 0;
};
extern BSIFootIkRaycastInterfaceDB* BSIFootIkRaycastInterfaceDB_pInstanceS;

class hkaFootPlacementIkSolver : public hkReferencedObject
{
public:
    struct Setup
    {
        const hkaSkeleton* m_skeleton;
        short m_hipIndex;
        short m_kneeIndex;
        short m_ankleIndex;
        hkVector4f m_kneeAxisLS;
        hkVector4f m_footEndLS;
        hkVector4f m_worldUpDirectionWS;
        hkVector4f m_modelUpDirectionMS;
        float m_originalGroundHeightMS;
        float m_footPlantedAnkleHeightMS;
        float m_footRaisedAnkleHeightMS;
        float m_maxAnkleHeightMS;
        float m_minAnkleHeightMS;
        float m_cosineMaxKneeAngle;
        float m_cosineMinKneeAngle;
        float m_raycastDistanceUp;
        float m_raycastDistanceDown;
        bool m_useFootLocking;
    };
    struct Input
    {
        Input();
        hkQsTransformf m_originalAnkleTransformMS;
        hkQsTransformf m_worldFromModel;
        bool m_footPlacementOn;
        hkaRaycastInterface* m_raycastInterface;
        float m_onOffGain;
        float m_groundAscendingGain;
        float m_groundDescendingGain;
        float m_footPlantedGain;
        float m_footRaisedGain;
        float m_footLockingGain;
        float m_maxKneeAngleDifference;
        hkUint32 m_collisionFilterInfo;
        bool m_useCollisionFilterInfo;
        hkBool m_keepSourceFootEndAboveGround;
    };
    struct Output
    {
        hkVector4f m_groundNormal;
        float m_verticalError;
        hkVector4f m_targetProjectedPositionWS;
        bool m_hitSomething;
    };

    Setup m_setup;
    inline Setup& accessSetup() { return m_setup; }
    void doFootPlacement(const Input&, Output&, hkaPose&);
};

class hkbUtils { public: static float calcTimeDeltaAdjustedGain(float, float, float); };
class hkaSampleAndCombineUtils { public: static void scaleTranslations(float, hkQsTransformf*, int); };
class hkbLodUtils
{
public:
    static void initPoseFromPartialPoseLocal(const hkbGeneratorOutput&, const hkaSkeleton*,
        const hkbGeneratorPartitionInfo&, hkQsTransformf*, int);
};
class hkbGeneratorOutputUtils
{
public:
    static bool isBoneWithinRange(const hkbGeneratorOutput&, const hkaSkeleton&, short, short);
};

class hkBitField
{
public:
    inline int get(int index) const
    {
        const int word = (index >> 5) - m_storage.getOffset();
        return (m_storage.m_words[word] >> (index & 31)) & 1;
    }
    inline void set(int index)
    {
        const int word = (index >> 5) - m_storage.getOffset();
        m_storage.m_words[word] |= 1u << (index & 31);
    }
private:
    struct Storage
    {
        hkArray<hkUint32> m_words;
        int m_numBits;
        inline int getOffset() const { return 0; }
    } m_storage;
};

class hkbFootIkDriver : public hkReferencedObject
{
public:
    void doFootIk(const hkbContext&, float, float, hkbGeneratorOutput&);
private:
    struct InternalLegData
    {
        hkVector4f m_groundPosition;
        hkVector4f m_groundNormal;
        hkaFootPlacementIkSolver* m_footIkSolver;
        float m_verticalError;
        hkBool m_hitSomething;
        hkBool m_isPlantedMS;

        inline void removeVerticalOffset(float offset)
        {
            m_footIkSolver->m_setup.m_maxAnkleHeightMS -= offset;
            m_footIkSolver->m_setup.m_minAnkleHeightMS -= offset;
            m_footIkSolver->m_setup.m_originalGroundHeightMS -= offset;
        }
        inline hkaFootPlacementIkSolver::Setup& accessSetup() const
        {
            return m_footIkSolver->accessSetup();
        }

        __forceinline InternalLegData()
            : m_groundPosition(hkVector4f::getZero()),
              m_groundNormal(hkVector4f::getZero()),
              m_footIkSolver(0),
              m_verticalError(0.0f),
              m_hitSomething(false),
              m_isPlantedMS(false) {}
    };

    void setup(const hkbContext&, const hkaSkeleton&);
    void alignWorldFromModelUpWithGroundNormal(const hkbContext&, const hkVector4f&, hkbGeneratorOutput&, hkbFootIkGains&);
    void adjustHipOrientation(const hkbContext&, hkbGeneratorOutput&, hkaPose&, const hkVector4f&, hkbFootIkGains&);
    float computeError(float);

    hkArray<InternalLegData> m_internalLegData;
    hkVector4f m_errorOutTranslation;
    hkQuaternionf m_alignWithGroundRotation;
    hkArray<hkQuaternionf> m_prevAnkleRotLSA;
    hkBitField m_prevSetup;
    float m_worldFromModelFeedback;
    float m_prevIsFootIkEnabled;
    hkBool m_isSetUp;
    hkBool m_isGroundPositionValid;
    hkBool m_isDisabled;
    float m_timeStep;
    float m_worldFromModelFeedbackGainGain;
};

extern void hkbFootIkDriver_disableFootIk(hkbFootIkDriver*);

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_string;
        hkUint32 m_time0, m_time1;
        inline void setTime() { m_time0 = static_cast<hkUint32>(__rdtsc()); }
    };
    TimerCommand *m_start, *m_end, *m_capacity, *m_capacityMinus16;
    inline bool memoryAvailable() const { return m_end < m_capacityMinus16; }
    inline TimerCommand* getEnd() { return m_end; }
    inline void setEnd(TimerCommand* end) { m_end = end; }
    inline void emitTimer(const char* name)
    {
        if (memoryAvailable())
        {
            TimerCommand* cmd = getEnd();
            cmd->m_string = name;
            cmd->setTime();
            setEnd(cmd + 1);
        }
    }
};
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;
struct hkTimeFunctionHelper
{
    hkMonitorStream* m_stream;
    __forceinline explicit hkTimeFunctionHelper(hkMonitorStream* s) : m_stream(s) {}
    __forceinline ~hkTimeFunctionHelper() { m_stream->emitTimer("Et"); }
};

template<class T> struct hkFixedArray
{
    hkPadSpu<T*> m_data;
    int m_size;
    inline T* begin() { return m_data.val(); }
    inline T& operator[](int index) { return m_data.val()[index]; }
};

template<class T> struct hkLocalBuffer : hkFixedArray<T>
{
    __forceinline explicit hkLocalBuffer(int size, const char* what = 0)
    {
        this->m_data = hkAllocateStack<T>(size);
        this->m_size = size;
    }
    __forceinline ~hkLocalBuffer() { hkDeallocateStack(this->m_data.val(), this->m_size); }
};

static_assert(sizeof(hkbCharacter) == 0xd8, "Character layout");
static_assert(offsetof(hkbCharacterSetup, m_data) == 0x40, "Character data offset");
static_assert(offsetof(hkbCharacterData, m_footIkDriverInfo) == 0x98, "Driver info offset");
static_assert(sizeof(hkbFootIkDriver) == 128, "Foot IK driver layout");
static_assert(sizeof(hkaPose) == 0x50, "Pose layout");
static_assert(sizeof(hkbFootIkDriverInfo::Leg) == 0x50, "Leg layout");
static_assert(sizeof(hkaFootPlacementIkSolver::Setup) == 0x80, "Foot placement setup layout");
static_assert(sizeof(hkaFootPlacementIkSolver::Input) == 0xa0, "Foot placement input layout");
static_assert(sizeof(hkaFootPlacementIkSolver::Output) == 0x40, "Foot placement output layout");

static inline hkbCharacter* getCharacter(const hkbContext& context)
{
    return context.m_character;
}

static inline hkbGeneratorOutput::Tracks& accessTracks(hkbGeneratorOutput& output)
{
    return *output.m_tracks;
}

// src: PC_PDB_2019 0x141723ff0
void hkbFootIkDriver::doFootIk(const hkbContext& context, float timestep, float baseTimestep, hkbGeneratorOutput& inOut)
{
    typedef hkbGeneratorOutput::Tracks Tracks;
    const hkbFootIkDriverInfo* info = getCharacter(context)->getCharacterData()->m_footIkDriverInfo;
    if (m_isDisabled || accessTracks(inOut).getNumTracks() <= Tracks::FOOT_IK || !info)
        return;

    {
        // Q14: The timer has its own scope and both empty counts share a single exit.
        hkMonitorStream& monitorStream = *hkMonitorStream__m_instance.getData();
        monitorStream.emitTimer("TtFootIkController");
        hkTimeFunctionHelper timer(&monitorStream);
        const int numPoseTransforms = accessTracks(inOut).getNumPoseLocal();
        const int numLegs = info->getNumLegs();
        if (!numLegs || !numPoseTransforms)
            return;

        {
            // Q14: Keep the validation string in a nested scope with the early exits to preserve its stack slot.
            hkStringPtr errorString;
            if (!info->isValid(getCharacter(context)->getAnimationSkeleton(), errorString))
                return;

            if (accessTracks(inOut).isValid(Tracks::FOOT_IK))
            {
                // Q14: Keep the database result separate from the raycast interface used for fallback.
                hkbSpatialQueryInterface* spatialQuery = 0;
                if (BSIFootIkRaycastInterfaceDB_pInstanceS)
                    spatialQuery = BSIFootIkRaycastInterfaceDB_pInstanceS->RequestImpl(getCharacter(context));
                hkaRaycastInterface* raycast = spatialQuery;
                if (!raycast)
                    raycast = getCharacter(context)->getSpatialQueryInterface();
                if (!raycast)
                    return;

                // Q14: Read the control data and fraction directly. Copy all gains before adjusting for time.
                const hkbFootIkControlData& controls = *reinterpret_cast<const hkbFootIkControlData*>(accessTracks(inOut).getTrackDataReal(Tracks::FOOT_IK));
                const float enabled = accessTracks(inOut).getOnFraction(Tracks::FOOT_IK);
                hkbFootIkGains gains;
                hkString::memCpy(&gains, &controls.m_gains, sizeof(gains));
                if (baseTimestep > 0.0f)
                {
                    gains.m_onOffGain = hkbUtils::calcTimeDeltaAdjustedGain(gains.m_onOffGain, timestep, baseTimestep);
                    gains.m_groundAscendingGain = hkbUtils::calcTimeDeltaAdjustedGain(gains.m_groundAscendingGain, timestep, baseTimestep);
                    gains.m_groundDescendingGain = hkbUtils::calcTimeDeltaAdjustedGain(gains.m_groundDescendingGain, timestep, baseTimestep);
                    gains.m_footLockingGain = hkbUtils::calcTimeDeltaAdjustedGain(gains.m_footLockingGain, timestep, baseTimestep);
                    gains.m_ankleOrientationGain = hkbUtils::calcTimeDeltaAdjustedGain(gains.m_ankleOrientationGain, timestep, baseTimestep);
                    gains.m_worldFromModelFeedbackGain = hkbUtils::calcTimeDeltaAdjustedGain(gains.m_worldFromModelFeedbackGain, timestep, baseTimestep);
                    gains.m_alignWorldFromModelGain = hkbUtils::calcTimeDeltaAdjustedGain(gains.m_alignWorldFromModelGain, timestep, baseTimestep);
                }

                // Q14: The zero-first conditional preserves the placement branch and both flag stores.
                bool placementOn = false;
                if (enabled - m_prevIsFootIkEnabled >= 0.0f)
                {
                    placementOn = enabled == 0.0f ? false : true;
                }
                m_prevIsFootIkEnabled = enabled;

                hkQsTransformf& worldFromModel = accessTracks(inOut).accessWorldFromModel();
                const float worldScale = worldFromModel.getScale()(0);
                const float inverseScale = worldScale != 0.0f ? 1.0f / worldScale : 0.0f;
                // Q14: Share one zero between the two scale writes and scale the root at each call site.
                hkSimdFloat32 zero;
                zero.setZero();
                {
                    hkVector4f one;
                    one.setAll(1.0f);
                    worldFromModel.m_scale.setXYZ_W(one, zero);
                }
                hkaSampleAndCombineUtils::scaleTranslations(worldScale, accessTracks(inOut).accessPoseLocal(), accessTracks(inOut).getNumPoseLocal());
                if (accessTracks(inOut).getNumPoseLocal() > 0)
                    accessTracks(inOut).accessPoseLocal()[0].m_scale.mul(worldScale);

                const hkaSkeleton& skeleton = *getCharacter(context)->getAnimationSkeleton();
                if (!m_isSetUp)
                {
                    m_internalLegData.setSize(numLegs);
                    m_prevAnkleRotLSA.setSize(numLegs);
                    setup(context, skeleton);
                }

                hkLocalBuffer<char> poseBuffer(hkaPose::getRequiredMemorySize(skeleton));
                hkaPose pose(skeleton, poseBuffer.begin());
                hkbLodUtils::initPoseFromPartialPoseLocal(inOut, &skeleton, accessTracks(inOut).getPartitionInfo(),
                    hkaPose_accessUnsyncedPoseLocalSpace(&pose).begin(), skeleton.m_bones.getSize());

                hkVector4f upVector;
                if (info->m_useCharacterUpVector)
                    upVector.setRotatedDir(accessTracks(inOut).getWorldFromModel().getRotation(), getCharacter(context)->getCharacterData()->m_modelUpMS);
                else
                    upVector = hkbContext_getWorldUpWS(&context);

                {
                    hkVector4f upVectorMS;
                    upVectorMS.setRotatedInverseDir(accessTracks(inOut).getWorldFromModel().getRotation(), upVector);
                    pose.accessBoneLocalSpace(0).m_translation.addMul(info->m_verticalOffset, upVectorMS);
                }

                for (int i = 0; i < numLegs; ++i)
                {
                    // Q14: Read the live offset for each addition. Undo it with the saved value in removeVerticalOffset.
                    InternalLegData& state = m_internalLegData[i];
                    state.m_footIkSolver->m_setup.m_maxAnkleHeightMS += info->m_verticalOffset;
                    state.m_footIkSolver->m_setup.m_minAnkleHeightMS += info->m_verticalOffset;
                    state.m_footIkSolver->m_setup.m_originalGroundHeightMS += info->m_verticalOffset;
                }

                if (gains.m_worldFromModelFeedbackGain > 0.0f &&
                    !(accessTracks(inOut).isValid(Tracks::CONTROLLER) && getCharacter(context)->isCapabilityEnabled(hkbCharacter::CHARACTER_CONTROL)))
                {
                    m_errorOutTranslation.setMul(hkSimdFloat32::fromFloat(m_worldFromModelFeedback), upVector);
                    accessTracks(inOut).accessWorldFromModel().m_translation.add(m_errorOutTranslation);
                }

                if (numLegs > 1 && m_isGroundPositionValid)
                    alignWorldFromModelUpWithGroundNormal(context, upVector, inOut, gains);

                if (info->m_useCharacterUpVector)
                    upVector.setRotatedDir(accessTracks(inOut).getWorldFromModel().getRotation(), getCharacter(context)->getCharacterData()->m_modelUpMS);

                hkLocalBuffer<hkQsTransformf> originalAnkles(numLegs);
                for (int i = 0; i < numLegs; ++i)
                    originalAnkles[i] = pose.getBoneModelSpace(info->getLeg(i).getAnkleIndex());

                adjustHipOrientation(context, inOut, pose, upVector, gains);

                hkaFootPlacementIkSolver::Input footPlacementInput;
                footPlacementInput.m_raycastInterface = raycast;
                footPlacementInput.m_worldFromModel = accessTracks(inOut).getWorldFromModel();
                footPlacementInput.m_footPlacementOn = placementOn;
                footPlacementInput.m_groundAscendingGain = gains.getGroundAscendingGain();
                footPlacementInput.m_groundDescendingGain = gains.getGroundDescendingGain();
                footPlacementInput.m_footPlantedGain = gains.getFootPlantedGain();
                footPlacementInput.m_footRaisedGain = gains.getFootRaisedGain();
                footPlacementInput.m_footLockingGain = gains.getFootLockingGain();
                footPlacementInput.m_maxKneeAngleDifference = gains.getMaxKneeAngleDifference();
                // Q14: Assign the on-off gain after the knee limit to retain the input store order.
                footPlacementInput.m_onOffGain = gains.getOnOffGain();
                footPlacementInput.m_collisionFilterInfo = info->m_collisionFilterInfo;
                footPlacementInput.m_useCollisionFilterInfo = true;
                footPlacementInput.m_keepSourceFootEndAboveGround = info->m_keepSourceFootEndAboveGround;
                const float verticalOffset = info->m_verticalOffset;

                for (int i = 0; i < numLegs; ++i)
                {
                    const hkbFootIkDriverInfo::Leg& leg = info->getLeg(i);
                    if (!hkbGeneratorOutputUtils::isBoneWithinRange(inOut, skeleton, leg.getAnkleIndex(), 0) ||
                        !hkbGeneratorOutputUtils::isBoneWithinRange(inOut, skeleton, leg.getKneeIndex(), 0) ||
                        !hkbGeneratorOutputUtils::isBoneWithinRange(inOut, skeleton, leg.getHipIndex(), 0) ||
                        (i < 8 && controls.m_enabled[i] < 0.0001f))
                        continue;

                    hkQuaternionf hipRelative = hkQuaternionf::getIdentity();
                    hkQuaternionf kneeRelative = hkQuaternionf::getIdentity();
                    if (leg.getHipSiblingIndex() >= 0)
                    {
                        const hkQsTransformf& sibling = hkaPose_getSyncedPoseLocalSpace(&pose)[leg.getHipSiblingIndex()];
                        const hkQsTransformf& hip = hkaPose_getSyncedPoseLocalSpace(&pose)[leg.getHipIndex()];
                        hipRelative.setInverseMul(sibling.getRotation(), hip.getRotation());
                    }
                    if (leg.getKneeSiblingIndex() >= 0)
                    {
                        const hkQsTransformf& sibling = hkaPose_getSyncedPoseLocalSpace(&pose)[leg.getKneeSiblingIndex()];
                        const hkQsTransformf& knee = hkaPose_getSyncedPoseLocalSpace(&pose)[leg.getKneeIndex()];
                        kneeRelative.setInverseMul(sibling.getRotation(), knee.getRotation());
                    }

                    InternalLegData& state = m_internalLegData[i];
                    footPlacementInput.m_originalAnkleTransformMS = originalAnkles[i];
                    state.accessSetup().m_worldUpDirectionWS = upVector;
                    hkaFootPlacementIkSolver::Output footPlacementOutput;
                    state.m_footIkSolver->doFootPlacement(footPlacementInput, footPlacementOutput, pose);
                    state.m_groundNormal = footPlacementOutput.m_groundNormal;
                    state.m_verticalError = footPlacementOutput.m_verticalError;
                    state.m_hitSomething = footPlacementOutput.m_hitSomething;
                    if (footPlacementOutput.m_hitSomething)
                        state.m_verticalError += verticalOffset;
                    state.m_isPlantedMS = state.accessSetup().m_modelUpDirectionMS.dot<3>(footPlacementInput.m_originalAnkleTransformMS.getTranslation()).getReal() < leg.getFootPlantedAnkleHeightMS();
                    if (gains.m_alignWorldFromModelGain > 0.0f)
                    {
                        state.m_groundPosition = footPlacementOutput.m_targetProjectedPositionWS;
                        m_isGroundPositionValid = true;
                    }
                    if (leg.getHipSiblingIndex() >= 0)
                    {
                        hkQuaternionf sibling;
                        sibling.setMulInverse(hkaPose_getSyncedPoseLocalSpace(&pose)[leg.getHipIndex()].getRotation(), hipRelative);
                        hkaPose_accessSyncedPoseLocalSpace(&pose)[leg.getHipSiblingIndex()].setRotation(sibling);
                    }
                    if (leg.getKneeSiblingIndex() >= 0)
                    {
                        hkQuaternionf sibling;
                        sibling.setMulInverse(hkaPose_getSyncedPoseLocalSpace(&pose)[leg.getKneeIndex()].getRotation(), kneeRelative);
                        hkaPose_accessSyncedPoseLocalSpace(&pose)[leg.getKneeSiblingIndex()].setRotation(sibling);
                    }

                    if (m_prevSetup.get(i))
                    {
                        const hkQsTransformf& ankle = pose.getBoneLocalSpace(leg.getAnkleIndex());
                        hkQuaternionf adjustedAnkleRotLS;
                        adjustedAnkleRotLS.setSlerp(m_prevAnkleRotLSA[i], ankle.getRotation(), hkSimdFloat32::fromFloat(gains.m_ankleOrientationGain));
                        // Q14: Compare the imaginary components and pass unnamed transforms at both ankle updates.
                        if (!adjustedAnkleRotLS.getImag().allEqual<3>(ankle.getRotation().getImag(), 0.01f))
                        {
                            pose.setBoneLocalSpace(leg.getAnkleIndex(),
                                hkQsTransformf(ankle.getTranslation(), adjustedAnkleRotLS, ankle.getScale()));
                        }
                    }

                    const hkQuaternionf& refRot = skeleton.m_referencePose[leg.getAnkleIndex()].getRotation();
                    const hkQsTransformf& ankle = pose.getBoneLocalSpace(leg.getAnkleIndex());
                    const float maxAngle = leg.getMaxAnkleAngleDegrees() * (3.14159265358979323846f / 180.0f);
                    hkQuaternionf rotFromRefToPoseLS;
                    rotFromRefToPoseLS.setInverseMul(refRot, ankle.getRotation());
                    if (rotFromRefToPoseLS.getAngle() > maxAngle && rotFromRefToPoseLS.hasValidAxis())
                    {
                        hkVector4f axis;
                        rotFromRefToPoseLS.getAxis(axis);
                        rotFromRefToPoseLS.setAxisAngle(axis, maxAngle);
                        hkQuaternionf clamped;
                        clamped.setMul(refRot, rotFromRefToPoseLS);
                        pose.setBoneLocalSpace(leg.getAnkleIndex(),
                            hkQsTransformf(ankle.getTranslation(), clamped, ankle.getScale()));
                    }
                    m_prevAnkleRotLSA[i] = pose.getBoneLocalSpace(leg.getAnkleIndex()).getRotation();
                    m_prevSetup.set(i);
                }

                for (int i = 0; i < numLegs; ++i)
                {
                    m_internalLegData[i].removeVerticalOffset(verticalOffset);
                }

                // Q14: Keep the error first in the tolerance check. Use conditional bounds and
                // negate the negative gain separately so each branch retains its own product.
                const float error = computeError(gains.getErrorUpDownBias());
                if (hkMath::equal(error, 0.0f, 0.001f))
                    m_worldFromModelFeedbackGainGain *= 0.8f;
                else if (error > 0.0f)
                {
                    if (m_worldFromModelFeedbackGainGain < 0.0f)
                        m_worldFromModelFeedbackGainGain = 0.0f;
                    const float change = error * 0.33f;
                    m_worldFromModelFeedbackGainGain += (change >= 0.75f ? change : 0.75f) * m_timeStep;
                    m_worldFromModelFeedbackGainGain = m_worldFromModelFeedbackGainGain > gains.m_worldFromModelFeedbackGain
                        ? gains.m_worldFromModelFeedbackGain : m_worldFromModelFeedbackGainGain;
                    m_worldFromModelFeedback = m_worldFromModelFeedbackGainGain * error;
                }
                else
                {
                    if (m_worldFromModelFeedbackGainGain > 0.0f)
                        m_worldFromModelFeedbackGainGain = 0.0f;
                    const float change = error * 0.33f;
                    m_worldFromModelFeedbackGainGain += (change <= -0.75f ? change : -0.75f) * m_timeStep;
                    m_worldFromModelFeedbackGainGain = m_worldFromModelFeedbackGainGain < -gains.m_worldFromModelFeedbackGain
                        ? -gains.m_worldFromModelFeedbackGain : m_worldFromModelFeedbackGainGain;
                    const float negGain = -m_worldFromModelFeedbackGainGain;
                    m_worldFromModelFeedback = negGain * error;
                }

                hkString::memCpy(accessTracks(inOut).accessPoseLocal(), hkaPose_getSyncedPoseLocalSpace(&pose).begin(), numPoseTransforms * sizeof(hkQsTransformf));
                hkbGeneratorOutput_setPoseLocalDense(&inOut);
                hkaSampleAndCombineUtils::scaleTranslations(inverseScale, accessTracks(inOut).accessPoseLocal(), accessTracks(inOut).getNumPoseLocal());
                if (accessTracks(inOut).getNumPoseLocal() > 0)
                    accessTracks(inOut).accessPoseLocal()[0].m_scale.mul(inverseScale);
                hkVector4f scale;
                scale.setAll(worldScale);
                accessTracks(inOut).accessWorldFromModel().m_scale.setXYZ_W(scale, zero);
            }
            else
            {
                hkbFootIkDriver_disableFootIk(this);
            }
        }
    }
}
