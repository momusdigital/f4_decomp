// Functions of Havok/animation/animation/animation/quantized/hkaQuantizedAnimation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkaQuantizedAnimation.h"

// @f4 0x141fac420  Havok/animation/animation/animation/quantized/hkaQuantizedAnimation.cpp:175
extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;
struct AnimationTempAllocator {
    hkMemoryAllocator &get(const void *) const { return hkContainerTempAllocator_s_alloc; }
};
struct PoseHeader {
    unsigned short headerSize, numBones, numFloats;
};

void hkaQuantizedAnimation::sampleFullPose(const unsigned char *headerData, int numBones, int numFloats,
    hkQsTransformf *bonesOut, float *floatsOut, float *boneWeightsOut,
    float *floatWeightsOut, const hkQsTransformf *referencePose,
    const float *referenceFloats, float time, bool useSlerp, float frameSteppingTolerance) {
    const PoseHeader *header = reinterpret_cast<const PoseHeader *>(headerData);
    hkArray<hkQsTransformf, AnimationTempAllocator> bones0((header->numBones + 3) & ~3);
    hkArray<hkQsTransformf, AnimationTempAllocator> bones1((header->numBones + 3) & ~3);
    hkArray<float, AnimationTempAllocator> floats0((header->numFloats + 3) & ~3);
    hkArray<float, AnimationTempAllocator> floats1((header->numFloats + 3) & ~3);
    hkaQuantizedAnimation::sampleFullPose(headerData, numBones, numFloats, bonesOut,
        floatsOut, boneWeightsOut, floatWeightsOut, referencePose, referenceFloats,
        bones0.begin(), bones1.begin(), floats0.begin(), floats1.begin(),
        time, useSlerp, frameSteppingTolerance);
}
