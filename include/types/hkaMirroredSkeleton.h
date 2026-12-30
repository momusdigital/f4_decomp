// hkaMirroredSkeleton: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkQsTransformf;
class hkQuaternionf;
class hkaPose;
class hkaSkeleton;

class hkaMirroredSkeleton : public hkReferencedObject
{
public:
    virtual ~hkaMirroredSkeleton();
    void mirrorExtractedMotion(hkQsTransformf &) const;
    void mirrorPairedBone(hkQsTransformf &, int, bool) const;
    void setAllBoneInvariantsFromReferencePose(const hkQuaternionf &, float);
    void setAllBoneInvariantsFromSymmetricPose(const hkQuaternionf &, float, const hkQsTransformf *);
    void setAllBoneInvariantsFromSymmetricPose(const hkQuaternionf &, float, const hkaPose &);
    const hkQuaternionf &getBoneInvariant(int) const;
    void setBoneInvariant(int, const hkQuaternionf &);
    void setPartitionPairMap(const short *, int);
    short getPartitionPair(short) const;
    void setBonePairMap(const short *, int);
    short getBonePair(short) const;
    const char *getAnnotationNamePair(const char *) const;
    void getDataChunks(void *) const;
    static void mirrorBonesNormal(hkQsTransformf *, const short *, const hkQuaternionf *, const short *, int);
    static void mirrorBonesAdditive(hkQsTransformf *, const short *, const hkQuaternionf *, const short *, int);
    int getBoneParent(int) const;
    void canonicalize(hkQuaternionf &, float, const hkQuaternionf *, int);
    static void inplaceSwap(hkQsTransformf *, const short *, int);
    int numBones() const;

    short *m_bonePairMap;   // 0x10
    short *m_partitionPairMap;   // 0x18
    const hkaSkeleton *m_skeleton;   // 0x20
    const short *m_parentIndices;   // 0x28
    int m_numBones;   // 0x30
    hkQuaternionf *m_boneInvariants;   // 0x38
    __declspec(align(8)) uint8_t m_annotationNameMap[0x18];   // hkStringMap<char const *,hkContainerHeapAllocator>, 0x40
    void *m_partitions;   // const hkaSkeleton::Partition *, 0x58
    short m_numPartitions;   // 0x60

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void setBonePair(short, short);
    void setAnnotationPair(void *, void *);
    void setAnnotationNamePair(const char *, const char *);
};   // 0x68
