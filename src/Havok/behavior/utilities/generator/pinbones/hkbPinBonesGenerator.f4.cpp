// Functions of Havok/behavior/utilities/generator/pinbones/hkbPinBonesGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <intrin.h>
#include "shared/hkbGeneratorPartitionInfo.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbEventProperty.h"
#include "types/hkbEventPayload.h"

// @f4 0x141f51bc0  Havok/behavior/utilities/generator/pinbones/hkbPinBonesGenerator.cpp:29
#pragma push_macro("HK_FORCE_INLINE")
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;



class hkbVariableBindingSet : public hkReferencedObject {
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    uint8_t m_cachedBindables[0x10];                       // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanges;                               // +29
};
// A node of a behavior graph.  src: modding community (Buffout 4 PDB)
class hkbNode : public hkbBindable {
protected:
    // src: PC_PDB_2019 (bound name)
    hkbNode(const hkbNode& other);
public:
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    uint8_t pad40[0x10];
};
// A node that changes the pose or the character.  src: modding community (Buffout 4 PDB)
class hkbModifier : public hkbNode {
protected:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enable(other.m_enable) {}
public:
    bool m_enable;          // +50
};
// A list of bones.  src: modding community (Buffout 4 PDB)
class hkbBoneIndexArray : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbBoneIndexArray(const hkbBoneIndexArray& other);
    uint8_t m_boneIndices[0x10];
};
// A node that makes a pose.  src: modding community (Buffout 4 PDB)
class hkbGeneratorSyncInfo;
class hkbGenerator : public hkbNode {
protected:
    hkbGenerator(const hkbGenerator& other) : hkbNode(other), m_syncInfo(0) {}
public:
    hkbGeneratorPartitionInfo m_partitionInfo;  // +50
    hkbGeneratorSyncInfo* m_syncInfo;                           // +78
    uint64_t pad80;
};
// Pins chosen bones of one generator's pose to another's.  src: PC_PDB_2019 (class name, field names and types)
class hkbPinBonesGenerator : public hkbGenerator {
public:
    // src: PC_PDB_2019 0x141f51bc0
    hkbPinBonesGenerator(const hkbPinBonesGenerator& pinBoneGen);

    hkRefPtr<hkbGenerator> m_referenceFrameGenerator;  // +88
    hkRefPtr<hkbGenerator> m_pinnedGenerator;          // +90
    hkRefPtr<hkbBoneIndexArray> m_boneIndices;         // +98
    float m_fraction;                                  // +A0
};

// Copies the generator; a bone list with bindings gets its own copy.  src: PC_PDB_2019 0x141f51bc0
hkbPinBonesGenerator::hkbPinBonesGenerator(const hkbPinBonesGenerator& pinBoneGen) :
    hkbGenerator(pinBoneGen), m_referenceFrameGenerator(pinBoneGen.m_referenceFrameGenerator),
    m_pinnedGenerator(pinBoneGen.m_pinnedGenerator), m_fraction(1.0f)
{
    if (pinBoneGen.m_boneIndices) {
        if (!pinBoneGen.m_boneIndices->m_variableBindingSet)
            m_boneIndices = pinBoneGen.m_boneIndices;
        else
            m_boneIndices.setAndDontIncrementRefCount(new hkbBoneIndexArray(*pinBoneGen.m_boneIndices));
    }
}
#pragma pop_macro("HK_FORCE_INLINE")
