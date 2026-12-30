// src: PC_PDB_2019 0x1420052e0
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkbGeneratorOutput.h"

class hkbVariableBindingSet;
class hkbBindable : public hkReferencedObject {
    hkbVariableBindingSet* m_variableBindingSet;
    hkArray<hkbBindable*, hkContainerHeapAllocator> m_cachedBindables;
    hkBool m_areBindablesCached;
};

class hkbNode : public hkbBindable {
    hkUlong m_userData;
    hkStringPtr m_name;
    hkInt16 m_id;
    hkInt8 m_cloneState;
};

class hkbGenerator : public hkbNode {
    hkUint64 m_generatorData0;
    hkUint64 m_generatorData1;
    hkUint64 m_generatorData2;
    hkUint64 m_generatorData3;
    hkUint64 m_generatorData4;
    hkUint64 m_generatorData5;
    hkUint64 m_generatorData6;
    hkUint64 m_generatorData7;
    hkUint64 m_generatorData8;
};

class hkbBoneWeightArray : public hkbBindable {
public:
    hkArray<hkReal, hkContainerHeapAllocator> m_boneWeights;
    inline const hkArray<hkReal, hkContainerHeapAllocator>& getBoneWeights() const { return m_boneWeights; }
};

class BSBoneSwitchGeneratorBoneData : public hkbBindable {
public:
    hkbGenerator* m_pGenerator;
    hkRefPtr<hkbBoneWeightArray> m_spBoneWeight;
    inline const hkbBoneWeightArray* getBoneWeight() const { return m_spBoneWeight.val(); }
};

class BSBoneSwitchGenerator : public hkbGenerator {
public:
    hkbGenerator* m_pDefaultGenerator;
    hkArray<BSBoneSwitchGeneratorBoneData*, hkContainerHeapAllocator> m_ChildrenA;
    hkUint64 m_runtimeData;

    inline hkbGenerator* getDefaultGenerator() const { return m_pDefaultGenerator; }
    inline const hkArray<BSBoneSwitchGeneratorBoneData*, hkContainerHeapAllocator>& getChildren() const { return m_ChildrenA; }
};

struct hkbGeneratorOutput::Tracks {
    enum TrackFlags {
        TRACK_FLAG_DISABLED = 0x10
    };
    enum TrackId {
        TRACK_ID_POSE_LOCAL = 2
    };
    struct TrackMasterHeader {
        hkInt32 m_numBytes;
        hkInt32 m_numTracks;
        hkUint64 m_reserved;
    };
    struct TrackHeader {
        hkInt16 m_capacity;
        hkInt16 m_numData;
        hkInt16 m_dataOffset;
        hkInt16 m_elementSizeBytes;
        hkReal m_onFraction;
        hkFlags<TrackFlags, hkInt8> m_flags;
        hkInt8 m_type;
    };
    TrackMasterHeader m_masterHeader;
    TrackHeader m_trackHeaders[1];
};

inline hkInt32 getNumTracks(const hkbGeneratorOutput& out) {
    return out.m_tracks->m_masterHeader.m_numTracks;
}

inline const hkbGeneratorOutput::Tracks::TrackHeader& getTrackHeader(const hkbGeneratorOutput& out, hkInt32 id) {
    return out.m_tracks->m_trackHeaders[id];
}

inline bool isTrackValid(const hkbGeneratorOutput& out, hkInt32 id) {
    return (id < getNumTracks(out)) && !getTrackHeader(out, id).m_flags.anyIsSet(hkbGeneratorOutput::Tracks::TRACK_FLAG_DISABLED);
}

inline hkInt32 getTrackSize(const hkbGeneratorOutput& out, hkInt32 id) {
    if (isTrackValid(out, id)) {
        return getTrackHeader(out, id).m_numData;
    }
    return 0;
}

inline const void* getTrackData(const hkbGeneratorOutput& out, hkInt32 id) {
    return hkAddByteOffsetConst(out.m_tracks, getTrackHeader(out, id).m_dataOffset);
}

inline void* accessTrackData(hkbGeneratorOutput& out, hkInt32 id) {
    return hkAddByteOffset(out.m_tracks, getTrackHeader(out, id).m_dataOffset);
}

inline const hkQsTransformf* getPoseLocal(const hkbGeneratorOutput& out) {
    return reinterpret_cast<const hkQsTransformf*>(getTrackData(out, hkbGeneratorOutput::Tracks::TRACK_ID_POSE_LOCAL));
}

inline hkQsTransformf* accessPoseLocal(hkbGeneratorOutput& out, hkInt32& numPoses) {
    numPoses = getTrackSize(out, hkbGeneratorOutput::Tracks::TRACK_ID_POSE_LOCAL);
    return numPoses > 0 ? reinterpret_cast<hkQsTransformf*>(accessTrackData(out, hkbGeneratorOutput::Tracks::TRACK_ID_POSE_LOCAL)) : nullptr;
}

inline hkInt32 getNumBoneWeights(const hkbGeneratorOutput& out) {
    if (isTrackValid(out, hkbGeneratorOutput::Tracks::TRACK_ID_POSE_LOCAL)) {
        return getTrackHeader(out, hkbGeneratorOutput::Tracks::TRACK_ID_POSE_LOCAL).m_numData + 1;
    }
    return 0;
}

inline const hkReal* getBoneWeights(const hkbGeneratorOutput& out) {
    return reinterpret_cast<const hkReal*>(hkAddByteOffsetConst(getPoseLocal(out), getTrackHeader(out, hkbGeneratorOutput::Tracks::TRACK_ID_POSE_LOCAL).m_numData * sizeof(hkQsTransformf)));
}

inline hkReal* accessBoneWeights(hkbGeneratorOutput& out, hkInt32 numPoses) {
    hkInt32 weightCount = getNumBoneWeights(out);
    if (weightCount <= 0 || numPoses > weightCount) {
        return nullptr;
    }
    return const_cast<hkReal*>(getBoneWeights(out));
}

inline bool isBoneWeightValid(const hkReal* weights, hkInt32 idx) {
    return weights[idx] != 0.0f;
}

inline void setBoneWeight(hkReal* weights, hkInt32 idx, hkReal w) {
    weights[idx] = w;
}

inline bool isBoneWeightActive(const hkArray<hkReal, hkContainerHeapAllocator>& weights, hkInt32 idx) {
    return weights[idx] > 0.0f;
}

class BSBoneSwitchGeneratorUtils {
public:
    static void generateInternal(const BSBoneSwitchGenerator& arOffsetGenerator, const hkbGeneratorOutput** apActiveChildrenOutput, hkbGeneratorOutput& arOutput);
};

void BSBoneSwitchGeneratorUtils::generateInternal(const BSBoneSwitchGenerator& arOffsetGenerator, const hkbGeneratorOutput** apActiveChildrenOutput, hkbGeneratorOutput& arOutput) {
    hkInt32 numPoses;
    hkQsTransformf* outputPose = accessPoseLocal(arOutput, numPoses);
    hkReal* outputWeights = accessBoneWeights(arOutput, numPoses);
    if (!arOffsetGenerator.getDefaultGenerator() || !outputPose || !outputWeights) {
        return;
    }

    bool bCopied = false;
    for (hkInt32 i = 0; i < arOffsetGenerator.getChildren().getSize(); ++i) {
        const hkQsTransformf* childPose = apActiveChildrenOutput[i + 1] ? getPoseLocal(*apActiveChildrenOutput[i + 1]) : nullptr;
        if (!childPose) {
            continue;
        }

        const hkbBoneWeightArray* boneMask = arOffsetGenerator.getChildren()[i]->getBoneWeight();
        if (!boneMask) {
            continue;
        }

        const hkArray<hkReal, hkContainerHeapAllocator>& boneWeights = boneMask->getBoneWeights();
        hkInt32 count = hkMath::min2(boneWeights.getSize(), numPoses);
        const hkReal* childWeights = getBoneWeights(*apActiveChildrenOutput[i + 1]);
        for (hkInt32 j = 0; j < count; ++j) {
            if (isBoneWeightActive(boneWeights, j) && isBoneWeightValid(childWeights, j)) {
                outputPose[j].setTranslation(childPose[j].getTranslation());
                bCopied = true;
                outputPose[j].setRotation(childPose[j].getRotation());
                setBoneWeight(outputWeights, j, 1.0f);
            }
        }
    }

    if (bCopied && outputWeights[numPoses] == 0.0f) {
        bool allValid = true;
        for (hkInt32 j = 0; j < numPoses; ++j) {
            allValid = allValid && isBoneWeightValid(outputWeights, j);
        }
        setBoneWeight(outputWeights, numPoses, allValid ? 1.0f : 0.0f);
    }
}
