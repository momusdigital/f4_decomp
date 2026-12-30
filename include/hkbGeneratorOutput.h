// hkbGeneratorOutput.h: hkbGeneratorOutput (havok/behavior/behavior/generator/hkbgeneratoroutput.h, class, 0x10)
// Prep wave, 6 Dec 2026: written from the PC_PDB_2019 facts (credit: mathisto, with the 1.10.155 names). The compiler's own
// layout of this header (VS2012, /d1reportSingleClassLayout) equals the PDB field by field: every offset and the size.
// The verified sources that declared it privately agree with it. Flag-only under Q5: a private copy stays accepted
// (counted as Q5 debt); including this header is preferred. Data members only: static members and methods are left
// out (call a method you need through its FUN_<address> name).
// hkbGeneratorOutput::Tracks (struct, 0x20) is declared, not defined.
#pragma once
#include "f4_common.h"

class hkQsTransformf;
class hkbGeneratorPartitionInfo;
class hkbGeneratorOutput
{
public:
    struct Tracks;

    Tracks* m_tracks;   // 0x0
    bool m_deleteTracks;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void clearTracks();
    void setValid(int);
    bool isValid(int) const;
    bool trackExists(int) const;
    const float *getTrackDataReal(int) const;
    const hkQsTransformf *getTrackDataQsTransform(int) const;
    const hkQsTransformf &getWorldFromModel() const;
    const hkQsTransformf &getExtractedMotion() const;
    const hkQsTransformf *getPoseLocal() const;
    const float *getBoneWeights() const;
    const hkbGeneratorPartitionInfo &getPartitionInfo() const;
    int getNumTracks() const;
    int getNumPoseLocal() const;
    int getNumBoneWeights() const;
    int getNumData(int) const;
    int getCapacity(int) const;
    float *accessTrackDataReal(int);
    hkQsTransformf *accessTrackDataQsTransform(int);
    hkQsTransformf &accessWorldFromModel();
    hkQsTransformf &accessExtractedMotion();
    hkQsTransformf *accessPoseLocal();
    float *accessBoneWeights();
    hkbGeneratorPartitionInfo &accessPartitionInfo();
    bool isPoseAdditive() const;
    void setPoseLocalDense();
    void clearPoseData();
};
