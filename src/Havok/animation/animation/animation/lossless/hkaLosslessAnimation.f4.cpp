// Functions of Havok/animation/animation/animation/lossless/hkaLosslessAnimation in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkaAnimatedReferenceFrame.h"

// @f4 0x141fa2110  Havok/animation/animation/animation/lossless/hkaLosslessAnimation.cpp:21
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: reasoned (hkQsTransformf::getIdentity() reads the float array hkQsTransformf_identityStorage, which has no map
// name yet: it is hkQsTransformf_identityStorage_2)
extern hkFloat32 hkQsTransformf_identityStorage_2[];

class hkaAnnotationTrack;
class hkaChunkCache;
// src: PC_PDB_2019 (hkaAnimation, 56 bytes; virtual slots in Havok declaration order, getNumOriginalFrames at +0x48)
class hkaAnimation : public hkReferencedObject
{
  public:
    enum AnimationType
    {
        HK_UNKNOWN_ANIMATION,
        HK_INTERLEAVED_ANIMATION
    };
    virtual ~hkaAnimation();
    virtual void sampleTracks(float, hkQsTransformf *, float *, hkaChunkCache *) const;
    virtual void samplePartialTracks(float, unsigned int, hkQsTransformf *, unsigned int, float *,
                                     hkaChunkCache *) const;
    virtual void clearAllCacheKeys(hkaChunkCache *) const;
    virtual void sampleIndividualTransformTracks(float, const unsigned short *, unsigned int, hkQsTransformf *) const;
    virtual void sampleIndividualFloatTracks(float, const unsigned short *, unsigned int, float *) const;
    virtual int getNumOriginalFrames() const;
    AnimationType m_type;
    float m_duration;
    int m_numberOfTransformTracks, m_numberOfFloatTracks;
    hkRefPtr<hkaAnimatedReferenceFrame> m_extractedMotion;
    hkArray<hkaAnnotationTrack> m_annotationTracks;

  protected:
    hkaAnimation(const hkaAnimation &);
};
// src: PC_PDB_2019 (hkaInterleavedUncompressedAnimation, 88 bytes)
class hkaInterleavedUncompressedAnimation : public hkaAnimation
{
  public:
    hkArray<hkQsTransformf> m_transforms;
    hkArray<float> m_floats;
};
// src: PC_PDB_2019 (hkaLosslessCompressedAnimation, 224 bytes); getType<unsigned short> / getType<unsigned __int64>
// have no map names and are called as getType / getType
class hkaLosslessCompressedAnimation : public hkaAnimation
{
  public:
    hkaLosslessCompressedAnimation(const hkaInterleavedUncompressedAnimation &, float, float, float);
    hkArray<float> m_dynamicTranslations;
    hkArray<float> m_staticTranslations;
    hkArray<unsigned __int64> m_translationTypeAndOffsets;
    hkArray<hkQuaternionf> m_dynamicRotations;
    hkArray<hkQuaternionf> m_staticRotations;
    hkArray<unsigned short> m_rotationTypeAndOffsets;
    hkArray<float> m_dynamicScales;
    hkArray<float> m_staticScales;
    hkArray<unsigned __int64> m_scaleTypeAndOffsets;
    hkArray<float> m_floats;
    int m_numFrames;

  private:
    enum LosslessTrackType
    {
        REFERENCE_TRACK,
        STATIC_TRACK,
        DYNAMIC_TRACK
    };
    LosslessTrackType compare(const hkVector4f &, const hkVector4f &, const hkVector4f &, int, float);
    LosslessTrackType compare(const hkQuaternionf &, const hkQuaternionf &, const hkQuaternionf &, float);
    template <class T> void setType(T *, int, unsigned char, LosslessTrackType);
    template <class T> void setOffset(T *, int, unsigned char, unsigned short);
    LosslessTrackType getType(const unsigned short *, int, unsigned char);
    LosslessTrackType getType(const unsigned __int64 *, int, unsigned char);
};

// src: PC_PDB_2019 0x141fa2110
hkaLosslessCompressedAnimation::hkaLosslessCompressedAnimation(const hkaInterleavedUncompressedAnimation &animation,
                                                               float translationTolerance, float rotationTolerance,
                                                               float scaleTolerance)
    : hkaAnimation(animation)
{
    m_type = HK_UNKNOWN_ANIMATION;
    m_numberOfFloatTracks = animation.m_numberOfFloatTracks;
    m_numberOfTransformTracks = animation.m_numberOfTransformTracks;
    m_numFrames = animation.getNumOriginalFrames();
    m_duration = animation.m_duration;
    m_translationTypeAndOffsets.setSize(m_numberOfTransformTracks, 0);
    m_rotationTypeAndOffsets.setSize(m_numberOfTransformTracks, 0);
    m_scaleTypeAndOffsets.setSize(m_numberOfTransformTracks, 0);
    // hkQsTransformf::getIdentity(), read through its float storage (unaligned loads, as the game's movups)
    const hkQsTransformf referenceTransform = *reinterpret_cast<const hkQsTransformf*>(hkQsTransformf_identityStorage_2);
    for (int track = 0; track < animation.m_numberOfTransformTracks; ++track)
    {
        hkQsTransformf firstFrame;
        LosslessTrackType translationTrackTypes[3];
        LosslessTrackType scaleTrackTypes[3];
        LosslessTrackType rotationTrackType = REFERENCE_TRACK;
        for (int frame = 0; frame < animation.getNumOriginalFrames(); ++frame)
        {
            if (frame == 0)
            {
                // Q14: the frame is copied member by member with the scale read after the translation store (the
                // game's load, load, store, load, store, store order; a whole-struct copy stores each member at once)
                const hkVector4f translation = animation.m_transforms[track].m_translation;
                const hkQuaternionf rotation = animation.m_transforms[track].m_rotation;
                firstFrame.m_translation = translation;
                const hkVector4f scale = animation.m_transforms[track].m_scale;
                firstFrame.m_rotation = rotation;
                firstFrame.m_scale = scale;
                for (int component = 0; component < 3; ++component)
                    translationTrackTypes[component] =
                        compare(firstFrame.m_translation, firstFrame.m_translation, referenceTransform.m_translation,
                                component, translationTolerance);
                rotationTrackType = compare(firstFrame.m_rotation, firstFrame.m_rotation, referenceTransform.m_rotation,
                                            rotationTolerance);
                for (int component = 0; component < 3; ++component)
                    scaleTrackTypes[component] = compare(firstFrame.m_scale, firstFrame.m_scale,
                                                         referenceTransform.m_scale, component, scaleTolerance);
            }
            else
            {
                // Q14: same member-by-member copy order as the first frame
                const hkVector4f translation = animation.m_transforms[frame * animation.m_numberOfTransformTracks + track].m_translation;
                const hkQuaternionf rotation = animation.m_transforms[frame * animation.m_numberOfTransformTracks + track].m_rotation;
                hkQsTransformf currentFrame;
                currentFrame.m_translation = translation;
                const hkVector4f scale = animation.m_transforms[frame * animation.m_numberOfTransformTracks + track].m_scale;
                currentFrame.m_rotation = rotation;
                currentFrame.m_scale = scale;
                for (int component = 0; component < 3; ++component)
                {
                    LosslessTrackType type = compare(firstFrame.m_translation, currentFrame.m_translation,
                                                     referenceTransform.m_translation, component, translationTolerance);
                    translationTrackTypes[component] =
                        type == translationTrackTypes[component] ? translationTrackTypes[component] : DYNAMIC_TRACK;
                }
                LosslessTrackType type = compare(firstFrame.m_rotation, currentFrame.m_rotation,
                                                 referenceTransform.m_rotation, rotationTolerance);
                rotationTrackType = type == rotationTrackType ? rotationTrackType : DYNAMIC_TRACK;
                for (int component = 0; component < 3; ++component)
                {
                    LosslessTrackType scaleType = compare(firstFrame.m_scale, currentFrame.m_scale,
                                                          referenceTransform.m_scale, component, scaleTolerance);
                    scaleTrackTypes[component] =
                        scaleType == scaleTrackTypes[component] ? scaleTrackTypes[component] : DYNAMIC_TRACK;
                }
            }
        }
        for (unsigned char component = 0; component < 3; ++component)
            setType(m_translationTypeAndOffsets.begin(), track, component, translationTrackTypes[component]);
        setType(m_rotationTypeAndOffsets.begin(), track, 0, rotationTrackType);
        for (unsigned char component = 0; component < 3; ++component)
            setType(m_scaleTypeAndOffsets.begin(), track, component, scaleTrackTypes[component]);
    }
    for (int frame = 0; frame < animation.getNumOriginalFrames(); ++frame)
    {
        for (int track = 0; track < animation.m_numberOfTransformTracks; ++track)
        {
            const hkQsTransformf &currentFrame =
                animation.m_transforms[frame * animation.m_numberOfTransformTracks + track];
            for (unsigned char component = 0; component < 3; ++component)
            {
                LosslessTrackType type = getType(m_translationTypeAndOffsets.begin(), track, component);
                if (frame == 0 && type == STATIC_TRACK)
                {
                    m_staticTranslations.pushBack(currentFrame.m_translation(component));
                    setOffset(m_translationTypeAndOffsets.begin(), track, component,
                              static_cast<unsigned short>(m_staticTranslations.getSize() - 1));
                }
                else if (type == DYNAMIC_TRACK)
                {
                    m_dynamicTranslations.pushBack(currentFrame.m_translation(component));
                    if (frame == 0)
                        setOffset(m_translationTypeAndOffsets.begin(), track, component,
                                  static_cast<unsigned short>(m_dynamicTranslations.getSize() - 1));
                }
            }
            LosslessTrackType rotationType = getType(m_rotationTypeAndOffsets.begin(), track, 0);
            if (frame == 0 && rotationType == STATIC_TRACK)
            {
                m_staticRotations.pushBack(currentFrame.m_rotation);
                setOffset(m_rotationTypeAndOffsets.begin(), track, 0,
                          static_cast<unsigned short>(m_staticRotations.getSize() - 1));
            }
            else if (rotationType == DYNAMIC_TRACK)
            {
                m_dynamicRotations.pushBack(currentFrame.m_rotation);
                if (frame == 0)
                    setOffset(m_rotationTypeAndOffsets.begin(), track, 0,
                              static_cast<unsigned short>(m_dynamicRotations.getSize() - 1));
            }
            for (unsigned char component = 0; component < 3; ++component)
            {
                LosslessTrackType type = getType(m_scaleTypeAndOffsets.begin(), track, component);
                if (frame == 0 && type == STATIC_TRACK)
                {
                    m_staticScales.pushBack(currentFrame.m_scale(component));
                    setOffset(m_scaleTypeAndOffsets.begin(), track, component,
                              static_cast<unsigned short>(m_staticScales.getSize() - 1));
                }
                else if (type == DYNAMIC_TRACK)
                {
                    m_dynamicScales.pushBack(currentFrame.m_scale(component));
                    if (frame == 0)
                        setOffset(m_scaleTypeAndOffsets.begin(), track, component,
                                  static_cast<unsigned short>(m_dynamicScales.getSize() - 1));
                }
            }
        }
    }
    m_floats.setSize(animation.m_floats.getSize());
    hkArrayBase<float>::copy(m_floats.begin(), animation.m_floats.begin(), m_floats.getSize());
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
