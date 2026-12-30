#pragma once
#include "f4_common.h"

// How a generator's bones are split between partitions.  src: modding community (Buffout 4 PDB)
class hkaMirroredSkeleton;
class hkaSkeleton;
class hkbGeneratorPartitionInfo {
public:
    // src: PC_PDB_2019 (bound name)
    hkbGeneratorPartitionInfo();
    uint8_t pad00[0x28];

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void initWithPartitionIndices(const hkaSkeleton &, const short *, int);
    void initWithAllPartitions(const hkaSkeleton &);
    void mirror(const hkaSkeleton &, const hkaMirroredSkeleton &);
    void setNumLodBones(const hkaSkeleton &, short);
    void mergePartitionInfos(const hkaSkeleton &, const hkbGeneratorPartitionInfo &);
    bool hasPartitions() const;
    bool hasRootBone() const;
    bool hasPartitionIndex(const short) const;
    bool hasBoneIndex(const short) const;
    bool hasSameNumBones(const hkbGeneratorPartitionInfo &, short) const;
    bool isAllPartitions() const;
    short getBoneIndexFromTrackIdx(const hkaSkeleton &, const short) const;
    short getTrackIndexFromBoneIndex(short) const;
    short getNumBones() const;
    short getMaxNumPartitions() const;
    void setNumBones(const hkaSkeleton &, short);
    void truncateMasksToLOD(const hkaSkeleton &);
    void truncateBoneMaskToNumBones(int);
    void truncatePartitionMaskToNumBones(const hkaSkeleton &, int);
};
