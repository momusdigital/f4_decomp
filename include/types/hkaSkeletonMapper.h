// hkaSkeletonMapper: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkaSkeletonMapperData.h"

class hkQsTransformf;
class hkaPose;
class hkaSkeletonMapperData;

class hkaSkeletonMapper : public hkReferencedObject
{
public:
    // src: PC_PDB_2019
    enum ConstraintSource
    {
        NO_CONSTRAINTS,
        REFERENCE_POSE,
        CURRENT_POSE,
    };

    virtual ~hkaSkeletonMapper();
    void mapPose(const hkaPose &, hkaPose &, int) const;
    void mapPose(const hkQsTransformf *, const hkQsTransformf *, hkQsTransformf *, int) const;
    void mapPoseLocalSpace(const hkQsTransformf *, hkQsTransformf *, const short *, const short *, int, const float *, float *) const;
    void mapPoseLocalSpace(const hkQsTransformf *, hkQsTransformf *, int) const;
    void mapExtractedMotion(const hkQsTransformf &, hkQsTransformf &) const;
    static void combinedPoseFromAdditivePoseAndReferencePose(const hkQsTransformf *, const hkQsTransformf *, const short *, int, int, int, hkQsTransformf *);
    static void additivePoseFromCombinedPoseAndReferencePose(const hkQsTransformf *, const hkQsTransformf *, const short *, int, int, int, hkQsTransformf *);
    static void combineSparsePoseWithFullPose(const hkQsTransformf *, const hkQsTransformf *, const short *, int, int, int, hkQsTransformf *);
    static void checkMappingLocalSpace(const hkaSkeletonMapperData &);
    static bool checkTransform(int, const hkQsTransformf &);
    static void setMulWithScaling(int, hkQsTransformf &, const hkQsTransformf &, const hkQsTransformf &);

    hkaSkeletonMapperData m_mapping;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void checkMapping(const hkaSkeletonMapperData &);
};   // 0xc0
