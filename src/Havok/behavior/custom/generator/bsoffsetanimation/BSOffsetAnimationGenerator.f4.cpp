// Functions of Havok/behavior/custom/generator/bsoffsetanimation/BSOffsetAnimationGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f70320  Havok/behavior/custom/generator/bsoffsetanimation/BSOffsetAnimationGenerator.cpp:208
extern hkError* hkSingleton_hkError_s_instance;

class hkaAnimation : public hkReferencedObject {
public:
    virtual void sampleTracks();
    virtual void samplePartialTracks();
    virtual void sampleIndividualTransformTracks();
    virtual void sampleIndividualFloatTracks();
    virtual void getSizeInBytes();
    virtual int getNumOriginalFrames() const;

    __forceinline void getFrameAndDelta(hkReal time, hkUint32& frameOut, hkReal& deltaOut) const;

    hkInt32 m_type;                     // 0x10
    hkReal m_duration;                  // 0x14
    int m_numberOfTransformTracks;      // 0x18
};

__forceinline void hkaAnimation::getFrameAndDelta(hkReal time, hkUint32& frameOut, hkReal& deltaOut) const
{
    const hkUint32 maxFrameIndex = getNumOriginalFrames() - 1;

    const hkSimdReal t = hkSimdReal::fromFloat(time);

    hkSimdReal frameFloat;
    hkSimdReal d;
    d.load<1>(&m_duration);
    frameFloat.setFromInt32((hkInt32)maxFrameIndex);
    frameFloat.mul(t / d);
    frameFloat.zeroIfFalse(d.greaterZero());

    hkSimdReal floorFrame;
    floorFrame.setFloor(frameFloat);
    floorFrame.storeSaturateInt32((hkInt32*)&frameOut);

    if (frameOut > maxFrameIndex - 1) {
        frameOut = maxFrameIndex - 1;
        deltaOut = hkReal(1);
        return;
    }

    hkSimdReal clampedDelta;
    clampedDelta.setClampedZeroOne(frameFloat - floorFrame);
    deltaOut = clampedDelta.getReal();
}

class hkaAnimationBinding : public hkReferencedObject {
public:
    enum BlendHint {
        NORMAL = 0,
        ADDITIVE_DEPRECATED = 1,
        ADDITIVE = 2
    };

    hkStringPtr m_originalSkeletonName;         // 0x10
    hkRefPtr<hkaAnimation> m_animation;         // 0x18
    char m_pad20[0x30];
    hkEnum<BlendHint, hkInt8> m_blendHint;      // 0x50
};

class hkbAnimationBindingWithTriggers : public hkReferencedObject {
public:
    hkRefPtr<hkaAnimationBinding> m_binding;    // 0x10
};

class hkbAnimationBindingSet : public hkReferencedObject {
public:
    hkArray<hkbAnimationBindingWithTriggers*> m_bindings;   // 0x10
};

class hkbCharacterSetup {
public:
    char m_pad00[0x38];
    hkbAnimationBindingSet* m_animationBindingSet;          // 0x38
};

class hkbCharacter {
public:
    inline const hkbAnimationBindingSet* getAnimationBindingSet() const;

    char m_pad00[0x78];
    hkbCharacterSetup* m_setup;                             // 0x78
    char m_pad80[0x10];
    hkbAnimationBindingSet* m_animationBindingSet;          // 0x90
};

inline const hkbAnimationBindingSet* hkbCharacter::getAnimationBindingSet() const
{
    if (m_animationBindingSet != 0) {
        return m_animationBindingSet;
    } else if (m_setup != 0) {
        return m_setup->m_animationBindingSet;
    } else {
        return 0;
    }
}

class hkbContext {
public:
    hkbCharacter* m_character;
};

enum hkbNodeType {
    HKB_NODE_TYPE_CLIP_GENERATOR = 4
};

class hkbNode : public hkReferencedObject {
public:
    char m_pad10[0x20];
    hkUlong m_userData;                         // 0x30
    hkStringPtr m_name;                         // 0x38
    hkUint16 m_id;                              // 0x40
    hkInt8 m_cloneState;                        // 0x42
    hkEnum<hkbNodeType, hkUint8> m_type;        // 0x43
};

class hkbGenerator : public hkbNode {
public:
    char m_pad48[0x48];
};

class hkbClipGenerator : public hkbGenerator {
public:
    char m_pad90[0x2c];
    hkInt16 m_animationBindingIndex;            // 0xbc
};

class IAnimationClipLoaderSingleton {
public:
    virtual ~IAnimationClipLoaderSingleton();
    virtual hkbAnimationBindingWithTriggers* getBindingForClip(const hkbContext& context, hkbClipGenerator* clip);
};
extern IAnimationClipLoaderSingleton* IAnimationClipLoaderSingleton_pInstance;

class BSOffsetAnimationGenerator : public hkbGenerator {
private:
    void SetupOffset(const hkbContext& arContext);
    hkBool SampleOffsetData(const hkaAnimationBinding& arBinding, const hkaAnimation& arAnimation, float afSampleTime);

    hkbGenerator* m_pDefaultGenerator;          // 0x90
    char m_pad98[8];
    hkbGenerator* m_pOffsetClipGenerator;       // 0xa0
    float m_fOffsetVariable;                    // 0xa8
    float m_fOffsetRangeStart;                  // 0xac
    float m_fOffsetRangeEnd;                    // 0xb0
    hkArray<hkQsTransformf> m_BoneOffsetA;      // 0xb8
    hkArray<short> m_BoneIndexA;                // 0xc8
    float m_fCurrentPercentage;                 // 0xd8
    unsigned int m_iCurrentFrame;               // 0xdc
    hkBool m_bZeroOffset;                       // 0xe0
    hkBool m_bOffsetValid;                      // 0xe1
};

// src: PC_PDB_2019 0x141f70320
void BSOffsetAnimationGenerator::SetupOffset(const hkbContext& arContext)
{
    const hkReal fRange = m_fOffsetRangeEnd - m_fOffsetRangeStart;
    const hkReal fPercentage = hkMath::clamp((fRange > 1.1920929e-7f) ? m_fOffsetVariable / fRange : 0.0f, 0.0f, 1.0f);

    if (!m_bOffsetValid || hkMath::fabs(fPercentage - m_fCurrentPercentage) > 1.1920929e-7f) {
        m_fCurrentPercentage = fPercentage;

        hkbClipGenerator* pClip = (m_pOffsetClipGenerator && m_pOffsetClipGenerator->m_type == HKB_NODE_TYPE_CLIP_GENERATOR)
                                      ? static_cast<hkbClipGenerator*>(m_pOffsetClipGenerator)
                                      : 0;

        hkbAnimationBindingWithTriggers* pBindingWithTriggers = 0;
        if (pClip->m_userData == 4) {
            if (IAnimationClipLoaderSingleton_pInstance)
                pBindingWithTriggers = IAnimationClipLoaderSingleton_pInstance->getBindingForClip(arContext, pClip);
        } else {
            const hkUint16 index = pClip->m_animationBindingIndex;
            const hkbAnimationBindingSet* pBindingSet = arContext.m_character ? arContext.m_character->getAnimationBindingSet() : 0;
            if (pBindingSet && index < pBindingSet->m_bindings.getSize())
                pBindingWithTriggers = pBindingSet->m_bindings[index];
        }

        const hkaAnimationBinding* pBinding = pBindingWithTriggers ? pBindingWithTriggers->m_binding : 0;
        const hkaAnimation* pAnimation = pBinding ? pBinding->m_animation : 0;

        if (pAnimation && pBinding->m_blendHint == hkaAnimationBinding::ADDITIVE) {
            const hkReal fDuration = pAnimation->m_duration;
            const hkReal fFrameDuration = fDuration / (hkReal)(pAnimation->getNumOriginalFrames() - 1);
            const hkReal fSampleTime = (fDuration - fFrameDuration) * fPercentage + fFrameDuration;

            hkUint32 uiFrame;
            hkReal fDelta;
            pAnimation->getFrameAndDelta(fSampleTime, uiFrame, fDelta);

            if (uiFrame != m_iCurrentFrame) {
                m_iCurrentFrame = uiFrame;
                if (!m_bOffsetValid) {
                    const int iNumTracks = pAnimation->m_numberOfTransformTracks;
                    if (iNumTracks > 0) {
                        m_BoneIndexA.setSize(iNumTracks, -1);
                        m_BoneOffsetA.setSize(iNumTracks);
                    }
                    m_bOffsetValid = true;
                }
                m_bZeroOffset = !SampleOffsetData(*pBinding, *pAnimation, fSampleTime);
            }
        } else {
            m_bZeroOffset = true;
            if (pAnimation) {
                hkStringBuf errStr;
                errStr.printf("The BSOffsetAnimationGenerator, %s, pointed to a non-additive animation %s.", m_name.cString(), pClip->m_name.cString());
                hkSingleton_hkError_s_instance->message(hkError::MESSAGE_WARNING, 0, errStr.cString(), "Generator\\BSOffsetAnimation\\BSOffsetAnimationGenerator.cpp", 264);
            }
        }
    }
}
