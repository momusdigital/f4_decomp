#include "f4_common.h"

#include "hkbContext.h"
#include "hkbGeneratorOutput.h"
#include "types/hkbDockingTarget.h"

class hkaSkeleton;

// src: REASONED The character setup supplies the skeleton for both pose queries.
// Only the setup and skeleton links are used here. The preceding members are inferred.
class hkbCharacterSetup : public hkReferencedObject
{
public:
    class hkbCharacterData* m_data;
    class hkbAnimationBindingSet* m_animationBindingSet;
    const hkaSkeleton* m_animationSkeleton;
};

class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter*> m_nearbyCharacters;
    int m_currentLod;
    int m_numTracksInLod;
    hkStringPtr m_name;
    class hkbRagdollDriver* m_ragdollDriver;
    class hkbCharacterControllerDriver* m_characterControllerDriver;
    class hkbFootIkDriver* m_footIkDriver;
    class hkbHandIkDriver* m_handIkDriver;
    class hkbAiControlDriver* m_aiControlDriver;
    class hkbDockingDriver* m_dockingDriver;
    class hkbAttachmentManager* m_attachmentManager;
    class hkbBehaviorGraph* m_behaviorGraph;
    class hkbProjectData* m_projectData;
    hkbCharacterSetup* m_setup;

    const hkaSkeleton* getSetupSkeleton() const
    {
        return m_setup->m_animationSkeleton;
    }
};

// src: REASONED The track headers index the variable-length output buffer.
struct hkbGeneratorOutput::Tracks
{
    enum TrackId
    {
        WORLD_FROM_MODEL = 0,
        POSE = 0x2,
        DOCKING = 7
    };

    struct TrackHeader
    {
        hkInt16 m_capacity;
        hkInt16 m_numData;
        hkInt16 m_dataOffset;
        hkInt16 m_elementSizeBytes;
        hkReal m_onFraction;
        hkUint8 m_flags;
        hkUint8 m_type;
    };

    struct TrackMasterHeader
    {
        unsigned int m_numBytes;
        int m_numTracks;
        hkUint64 m_userData;
    };

    TrackMasterHeader m_masterHeader;
    TrackHeader m_tracks[1];

    bool hasTrack(TrackId id) const
    {
        return id < m_masterHeader.m_numTracks && !(m_tracks[id].m_flags & 0x10);
    }

    struct Track
    {
        TrackHeader* m_header;
        void* m_data;

        hkBool isValid() const
        {
            return !(0.0f >= m_header->m_onFraction);
        }

        template <class T>
        T& accessData() const
        {
            return *static_cast<T*>(m_data);
        }
    };

    hkBool isTrackValid(TrackId id)
    {
        if (hasTrack(id))
            return getTrack(id).isValid();
        return false;
    }

    Track getTrack(TrackId id)
    {
        TrackHeader& header = m_tracks[id];
        Track track = { &header, hkAddByteOffset(this, header.m_dataOffset) };
        return track;
    }
};

// src: REASONED The docking track holds blend parameters and a bone-relative target.
struct hkbDockingControlData
{
    hkReal m_blend;
    hkReal m_offsetScale;
    hkReal m_predictionTime;
    hkReal m_boneIndex;
    hkQsTransformf m_boneFromTarget;
};


// src: PC_PDB_2019 0x14188d050
class hkbGeneratorOutputUtils
{
public:
    static bool isBoneWithinRange(const hkbGeneratorOutput&, const hkaSkeleton&, short, short);
};

// src: PC_PDB_2019 0x1418a6c20
class hkbLodUtils
{
public:
    static void transformLocalBoneToModelBone(int, const hkbGeneratorOutput&, const hkaSkeleton*, hkQsTransformf&);
};

// src: PC_PDB_2019 0x141a895b0
class hkbPosePredictionUtils
{
public:
    static void predictWorldFromModelWithBone(const hkbCharacter&, float, hkQsTransformf&, int, hkQsTransformf*);
};

// src: PC_PDB_2019 0x141a6a7a0
class hkbDockingDriver : public hkReferencedObject
{
    static __forceinline hkBool getDockingControl(hkbGeneratorOutput::Tracks& tracks, hkbDockingControlData*& data)
    {
        typedef hkbGeneratorOutput::Tracks Tracks;
        if (!tracks.isTrackValid(Tracks::DOCKING))
            return false;
        hkbDockingControlData* value = &tracks.getTrack(Tracks::DOCKING).accessData<hkbDockingControlData>();
        if (0.0f >= value->m_blend)
            return false;
        data = value;
        return true;
    }

    __forceinline void applyDockingError(const hkQsTransformf& referenceFromTarget,
        const hkQsTransformf& desiredReferenceFromTarget, hkbDockingControlData* control,
        hkQsTransformf& referenceFromModel)
    {
        hkQsTransformf error;
        getError(referenceFromTarget, desiredReferenceFromTarget, control->m_blend,
            control->m_offsetScale, error);
        referenceFromModel.m_translation.add(error.m_translation);
        referenceFromModel.m_rotation.setMul(error.m_rotation, referenceFromModel.m_rotation);
    }

    // Both products follow hkQuaternionf::setMul. The target pose is expressed
    // in reference space, then the desired pose is recorded in world space.
    // Q14: Separate inline versions keep the scalar broadcasts and SIMD order
    // of the two transform compositions.
    static __forceinline void composeDesiredWorldRotation(hkQuaternionf& result,
        const hkQuaternionf& a, const hkQuaternionf& b)
    {
        const hkVector4f left = a.getImag();
        const hkVector4f right = b.getImag();
        hkVector4f lwBroadcast;
        lwBroadcast.setBroadcast<3>(a.m_vec);
        hkSimdFloat32 lw;
        lw.m_real = lwBroadcast.m_quad;
        hkSimdFloat32 rw;
        rw.m_real = _mm_shuffle_ps(b.m_vec.m_quad, b.m_vec.m_quad, _MM_SHUFFLE(3, 3, 3, 3));
        hkVector4f combined;
        combined.setCross(left, right);
        combined.addMul(lw, right);
        combined.m_quad = _mm_add_ps(combined.m_quad, _mm_mul_ps(left.m_quad, rw.m_real));
        const hkSimdFloat32 scalar = (lw * rw) - left.dot<3>(right);
        result.m_vec.setXYZ_W(combined, scalar);
    }

    static __forceinline void composeDesiredWorldPose(hkQsTransformf& out,
        const hkQsTransformf& parent, const hkQsTransformf& local)
    {
        hkVector4f offset;
        offset._setRotatedDir(parent.m_rotation, local.m_translation);
        out.m_translation.setAdd(parent.m_translation, offset);
        composeDesiredWorldRotation(out.m_rotation, parent.m_rotation, local.m_rotation);
        out.m_scale.setMul(parent.m_scale, local.m_scale);
    }

    static __forceinline void composeTargetRotation(hkQuaternionf& result,
        const hkQuaternionf& a, const hkQuaternionf& b)
    {
        const hkSimdFloat32 rw = b.getRealPart();
        const hkVector4f left = a.getImag();
        const hkVector4f right = b.getImag();
        const hkSimdFloat32 lw = a.getRealPart();
        hkVector4f combined;
        combined.setCross(left, right);
        combined.addMul(lw, right);
        combined.m_quad = _mm_add_ps(combined.m_quad, _mm_mul_ps(left.m_quad, rw.m_real));
        const hkSimdFloat32 scalar = (lw * rw) - left.dot<3>(right);
        result.m_vec.setXYZ_W(combined, scalar);
    }

    static __forceinline void composeTargetPose(hkQsTransformf& out,
        const hkQsTransformf& parent, const hkQsTransformf& local)
    {
        hkVector4f offset;
        offset._setRotatedDir(parent.m_rotation, local.m_translation);
        out.m_translation.setAdd(parent.m_translation, offset);
        composeTargetRotation(out.m_rotation, parent.m_rotation, local.m_rotation);
        out.m_scale.setMul(parent.m_scale, local.m_scale);
    }

public:
    void dock(const hkbContext& context, hkbGeneratorOutput& generatorOutput);

protected:
    // src: PC_PDB_2019 0x141a6b510
    void getError(const hkQsTransformf&, const hkQsTransformf&, float, float, hkQsTransformf&);

    hkRefPtr<hkbDockingTarget> m_dockingTarget;
    hkQsTransformf m_worldFromNewReference;
    hkQsTransformf m_worldFromOldReference;
    hkQsTransformf m_lastTarget;
    hkQsTransformf m_firstTarget;
    hkQsTransformf m_lastDesiredTarget;
    float m_lastBlend;
};

static_assert(sizeof(hkbDockingDriver) == 288, "Docking driver layout");
static_assert(sizeof(hkbGeneratorOutput::Tracks) == 32, "Track table header");
static_assert(sizeof(hkbDockingControlData) == 64, "Docking control layout");

// src: PC_PDB_2019 0x141a6a7a0
void hkbDockingDriver::dock(const hkbContext& context, hkbGeneratorOutput& generatorOutput)
{
    typedef hkbGeneratorOutput::Tracks Tracks;
    hkQsTransformf referenceFromModel;
    referenceFromModel.setMulInverseMul(m_worldFromOldReference,
        generatorOutput.m_tracks->getTrack(Tracks::WORLD_FROM_MODEL).accessData<hkQsTransformf>());

    hkbDockingControlData* control;
    if (getDockingControl(*generatorOutput.m_tracks, control))
    {
        control->m_boneFromTarget.m_rotation.normalize();
        // Q14: Keep the nested lifetimes of the pose and target temporaries.
        hkQsTransformf referenceFromTarget;
        {
            hkQsTransformf desiredReferenceFromTarget;
            {
                hkQsTransformf modelFromTarget;
                {
                    hkQsTransformf effectiveReferenceFromModel;
                    effectiveReferenceFromModel = referenceFromModel;
                    hkQsTransformf effectiveModelFromBone;
                    const int boneIndex = static_cast<int>(control->m_boneIndex > 0.0f
                        ? control->m_boneIndex + 0.5f : control->m_boneIndex - 0.5f);

                    if (control->m_predictionTime > 0.0f)
                    {
                        hkQsTransformf effectiveWorldFromModel;
                        hkbPosePredictionUtils::predictWorldFromModelWithBone(*context.m_character,
                            control->m_predictionTime, effectiveWorldFromModel, boneIndex, &effectiveModelFromBone);
                        effectiveReferenceFromModel.setMulInverseMul(m_worldFromOldReference, effectiveWorldFromModel);
                    }
                    else
                    {
                        effectiveModelFromBone.setIdentity();
                        if (generatorOutput.m_tracks->hasTrack(Tracks::POSE) && boneIndex >= 0 &&
                            hkbGeneratorOutputUtils::isBoneWithinRange(generatorOutput,
                                *context.m_character->getSetupSkeleton(), static_cast<short>(boneIndex), 0))
                        {
                            hkbLodUtils::transformLocalBoneToModelBone(boneIndex, generatorOutput,
                                context.m_character->getSetupSkeleton(), effectiveModelFromBone);
                        }
                    }

                    // Use the bone position with the control track rotation.
                    effectiveModelFromBone.m_rotation.setIdentity();
                    modelFromTarget.setMul(effectiveModelFromBone, control->m_boneFromTarget);
                    composeTargetPose(referenceFromTarget, effectiveReferenceFromModel, modelFromTarget);
                }

                desiredReferenceFromTarget.setIdentity();
                if (m_dockingTarget)
                {
                    m_dockingTarget->getDockedTransform(referenceFromTarget, control->m_blend,
                        control->m_predictionTime, desiredReferenceFromTarget);
                    if (control->m_blend == 1.0f)
                    {
                        referenceFromModel.setMulMulInverse(desiredReferenceFromTarget, modelFromTarget);
                    }
                    else
                    {
                        applyDockingError(referenceFromTarget, desiredReferenceFromTarget,
                            control, referenceFromModel);
                    }
                }
                else
                {
                    desiredReferenceFromTarget = referenceFromTarget;
                }
            }

            m_lastTarget.setMul(m_worldFromNewReference, referenceFromTarget);
            composeDesiredWorldPose(m_lastDesiredTarget, m_worldFromNewReference, desiredReferenceFromTarget);
        }

        if (m_lastBlend == -1.0f)
        {
            m_firstTarget = m_lastTarget;
        }
        m_lastBlend = control->m_blend;
    }
    else
    {
        m_lastTarget.setIdentity();
        m_firstTarget.setIdentity();
        m_lastDesiredTarget.setIdentity();
        m_lastBlend = -1.0f;
    }

    generatorOutput.m_tracks->getTrack(Tracks::WORLD_FROM_MODEL).accessData<hkQsTransformf>()
        .setMul(m_worldFromNewReference, referenceFromModel);
    m_worldFromOldReference = m_worldFromNewReference;
}
