// Functions of Havok/behavior/behavior/utils/hkbHandle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include "types/hkLocalFrame.h"

// @f4 0x14198adb0  Havok/behavior/behavior/utils/hkbHandle.cpp:25
#pragma push_macro("g_vectorfConstants")
namespace ns_hkbHandle_getWorldFromHandleTransform {
#define g_vectorfConstants g_vectorfConstants_2

class hkbSpatialQueryInterface {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void lock();
    virtual void unlock();
};
class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface {
public:
    virtual void p4(); virtual void p5(); virtual void p6(); virtual void p7(); virtual void p8();
    virtual void p9(); virtual void p10(); virtual void p11(); virtual void p12(); virtual void p13();
    virtual void getRigidBodyTransformImpl(void *rigidBody, hkQsTransformf &transformOut) const;
    virtual void getRigidBodyFutureTransformImpl(void *rigidBody, hkReal timestep, hkQsTransformf &futureTransformOut) const;
};
class hkaSkeleton;
class hkbGeneratorOutput {
public:
    struct Tracks {
        int header[5];
        short worldFromModelOffset;
    } *m_tracks;
    const hkQsTransformf& worldFromModel() const {
        return *reinterpret_cast<const hkQsTransformf*>(reinterpret_cast<const char*>(m_tracks) + m_tracks->worldFromModelOffset);
    }
};
struct hkbCharacterSetup {
    hkReferencedObject base;
    hkArray<void*> m_retargetingSkeletonMappers;
    const hkaSkeleton* m_animationSkeleton;
};
class hkbCharacter {
public:
    char characterState[48];
    hkbGeneratorOutput* m_generatorOutput;
    void* m_drivers[8];
    hkbCharacterSetup* m_setup;
};
class hkbLodUtils {
public:
    static void transformLocalBoneToModelBone(int, const hkbGeneratorOutput&, const hkaSkeleton*, hkQsTransformf&);
};
typedef hkPointerMap<hkbCharacter*,hkbGeneratorOutput*,hkContainerHeapAllocator> CharacterOutputs;
class hkbHandle : public hkReferencedObject {
public:
    const hkLocalFrame* m_frame;
    hkReferencedObject* m_rigidBody;
    hkbCharacter* m_character;
    short m_animationBoneIndex;
    void getWorldFromHandleTransform(hkbPhysicsInterface*, hkTransformf&, const CharacterOutputs*) const;
};

// src: PC_PDB_2019 0x14198adb0
void hkbHandle::getWorldFromHandleTransform(hkbPhysicsInterface* physicsInterface, hkTransformf& worldFromHandle, const CharacterOutputs* characterOutputs) const {
    if (!m_rigidBody && !m_character) {
        worldFromHandle.setIdentity();
        return;
    }
    hkTransformf localFromFrame;
    if (!m_frame) localFromFrame.setIdentity();
    else m_frame->getTransformToRoot(localFromFrame);
    if (m_rigidBody) {
        if (!physicsInterface) {
            worldFromHandle.setIdentity();
            return;
        }
        hkQsTransformf transform;
        physicsInterface->lock();
        physicsInterface->getRigidBodyTransformImpl(m_rigidBody, transform);
        worldFromHandle.setMul(transform, localFromFrame);
        physicsInterface->unlock();
    } else {
        hkQsTransformf modelFromLocalQs;
        hkbGeneratorOutput* output;
        const hkQsTransformf* transform;
        if (m_animationBoneIndex == -1) {
            modelFromLocalQs.setIdentity();
            output = m_character->m_generatorOutput;
            transform = &output->worldFromModel();
        } else {
            const hkaSkeleton* skeleton = m_character->m_setup->m_animationSkeleton;
            output = m_character->m_generatorOutput;
            if (characterOutputs) output = characterOutputs->getWithDefault(m_character, output);
            hkbLodUtils::transformLocalBoneToModelBone(m_animationBoneIndex, *output, skeleton, modelFromLocalQs);
            transform = &output->worldFromModel();
        }
        hkQsTransformf worldFromLocalQs;
        worldFromLocalQs.setMul(*transform,modelFromLocalQs);
        hkTransformf worldFromLocal;
        worldFromLocal.setTranslation(worldFromLocalQs.m_translation);
        worldFromLocal.setRotation(worldFromLocalQs.m_rotation);
        worldFromHandle.setMul(worldFromLocal, localFromFrame);
    }
}
}   // namespace ns_hkbHandle_getWorldFromHandleTransform
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14198b0e0  Havok/behavior/behavior/utils/hkbHandle.cpp:99
#pragma push_macro("g_vectorfConstants")
namespace ns_hkbHandle_getExtrapolatedWorldFromHandle {
#define g_vectorfConstants g_vectorfConstants_2

class hkbSpatialQueryInterface {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void lock();
    virtual void unlock();
};
class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface {
public:
    virtual void p4(); virtual void p5(); virtual void p6(); virtual void p7(); virtual void p8();
    virtual void p9(); virtual void p10(); virtual void p11(); virtual void p12(); virtual void p13();
    virtual void getRigidBodyTransformImpl(void *rigidBody, hkQsTransformf &transformOut) const;
    virtual void getRigidBodyFutureTransformImpl(void *rigidBody, hkReal timestep, hkQsTransformf &futureTransformOut) const;
};
class hkbCharacter;
class hkbHandle : public hkReferencedObject {
public:
    const hkLocalFrame *m_frame;
    hkReferencedObject* m_rigidBody;
    hkbCharacter *m_character;
    void getExtrapolatedWorldFromHandle(hkbPhysicsInterface *physicsInterface, hkTransformf &worldFromHandle,
                                        hkReal timeStep) const;
};

// src: PC_PDB_2019 0x14198b0e0
void hkbHandle::getExtrapolatedWorldFromHandle(hkbPhysicsInterface *physicsInterface, hkTransformf &worldFromHandle,
                                               hkReal timeStep) const {
    if (!m_rigidBody && !m_character) {
        worldFromHandle.setIdentity();
        return;
    }
    hkTransformf localFromFrame;
    if (!m_frame) {
        localFromFrame.setIdentity();
    } else {
        m_frame->getTransformToRoot(localFromFrame);
    }
    if (!m_rigidBody) {
        return;
    }
    if (!physicsInterface) {
        worldFromHandle.setIdentity();
        return;
    }
    hkQsTransformf rigidBodyTransform;
    physicsInterface->lock();
    if (timeStep > 0.0f) {
        physicsInterface->getRigidBodyFutureTransformImpl(m_rigidBody, timeStep, rigidBodyTransform);
    } else {
        physicsInterface->getRigidBodyTransformImpl(m_rigidBody, rigidBodyTransform);
    }
    physicsInterface->unlock();
    worldFromHandle.setMul(rigidBodyTransform, localFromFrame);
}
}   // namespace ns_hkbHandle_getExtrapolatedWorldFromHandle
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14198b240  Havok/behavior/behavior/utils/hkbHandle.cpp:151
struct CompareRecord {
    uint8_t unk00[0x10];
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint16_t field28;
};

bool hkbHandle_areHandlesSame(const CompareRecord* lhs, const CompareRecord* rhs)
{
    return lhs->field10 == rhs->field10
        && lhs->field18 == rhs->field18
        && lhs->field20 == rhs->field20
        && lhs->field28 == rhs->field28;
}
