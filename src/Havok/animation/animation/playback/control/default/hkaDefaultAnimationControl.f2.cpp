// Functions of Havok/animation/animation/playback/control/default/hkaDefaultAnimationControl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "havok_base.h"
#include "shared/hkbVariableBindingSet.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "types/hkaAnimation.h"

// @f4 0x1418dfa00  Havok/animation/animation/playback/control/default/hkaDefaultAnimationControl.cpp:81
namespace ns_hkaDefaultAnimationControl_update {
class hkaAnimationBinding : public hkReferencedObject {
public:
    const char *m_originalSkeletonName;
    hkaAnimation *m_animation;
};
class hkaAnimationControl : public hkReferencedObject {
public:
    virtual void update(float) = 0;
    float m_localTime, m_weight;
    hkArray<unsigned char> m_transformTrackWeights, m_floatTrackWeights;
    const hkaAnimationBinding *m_binding;
    hkArray<void *> m_listeners;
    float m_motionTrackWeight;
};
class hkaDefaultAnimationControl;
class hkaDefaultAnimationControlListener {
public:
    virtual void loopOverflowCallback(hkaDefaultAnimationControl *, float, int) = 0;
    virtual void loopUnderflowCallback(hkaDefaultAnimationControl *, float, int) = 0;
    virtual void easedInCallback(hkaDefaultAnimationControl *, float) = 0;
    virtual void easedOutCallback(hkaDefaultAnimationControl *, float) = 0;
};
class hkaDefaultAnimationControl : public hkaAnimationControl {
public:
    float m_masterWeight, m_playbackSpeed;
    unsigned m_overflowCount, m_underflowCount;
    int m_maxCycles;
    hkVector4f m_easeInCurve, m_easeOutCurve;
    float m_easeInvDuration, m_easeT;
    enum EaseStatus { EASING_IN, EASED_IN, EASING_OUT, EASED_OUT } m_easeStatus;
    float m_cropStartAmountLocalTime, m_cropEndAmountLocalTime;
    hkArray<hkaDefaultAnimationControlListener *> m_defaultListeners;
    virtual void update(float stepDelta);
};

// src: PC_PDB_2019 0x1418dfa00
void hkaDefaultAnimationControl::update(float stepDelta) {
    float duration = 3.40282e38f;
    if (m_binding && m_binding->m_animation)
        duration = hkMath::max2(0.0f, m_binding->m_animation->m_duration - m_cropEndAmountLocalTime - m_cropStartAmountLocalTime);
    m_localTime -= m_cropStartAmountLocalTime;
    if (m_localTime < 0.0f) m_localTime = 0.0f;
    if (duration != 0.0f) {
        int loops = 0;
        m_localTime += stepDelta * m_playbackSpeed;
        if (m_localTime > duration) {
            loops = hkMath::hkFloatToInt(m_localTime / duration);
            m_localTime = hkMath::max2(m_localTime - loops * duration, 0.0f);
            m_overflowCount += loops;
        } else if (m_localTime < 0.0f) {
            int underflows = hkMath::hkFloatToInt(-(m_localTime / duration));
            m_localTime = hkMath::min2(m_localTime + (underflows + 1) * duration, duration);
            m_underflowCount += underflows + 1;
            loops = -1 - underflows;
        }
        if (m_maxCycles > 0) {
            if (m_overflowCount >= unsigned(m_maxCycles)) {
                m_localTime = duration;
                m_playbackSpeed = 0;
            } else if (m_underflowCount >= unsigned(m_maxCycles + 1)) {
                m_localTime = 0;
                m_playbackSpeed = 0;
            }
        }
        bool finished = false;
        if (m_easeT < 1.0f) {
            m_easeT += hkMath::fabs(stepDelta) * m_easeInvDuration;
            if (m_easeT >= 1.0f) {
                m_easeT = 1.0f;
                finished = true;
                m_easeStatus = m_easeStatus == EASING_IN ? EASED_IN : EASED_OUT;
            }
        }
        const hkVector4f &c = (m_easeStatus == EASING_IN || m_easeStatus == EASED_IN) ? m_easeInCurve : m_easeOutCurve;
        const float &t = m_easeT;
        m_weight = ((3*c(1) - c(0) - 3*c(2) + c(3)) * (t*t*t)
                  + (3*c(0) - 6*c(1) + 3*c(2)) * (t*t)
                  + (3*c(1) - 3*c(0)) * t + c(0)) * m_masterWeight;
        if (loops) {
            for (int i = 0; i < m_defaultListeners.getSize(); ++i)
                if (loops > 0) m_defaultListeners[i]->loopOverflowCallback(this, stepDelta, loops);
                else m_defaultListeners[i]->loopUnderflowCallback(this, stepDelta, -loops);
        }
        if (finished) {
            for (int i = 0; i < m_defaultListeners.getSize(); ++i)
                if (m_easeStatus == EASING_IN || m_easeStatus == EASED_IN) m_defaultListeners[i]->easedInCallback(this, stepDelta);
                else m_defaultListeners[i]->easedOutCallback(this, stepDelta);
        }
    }
    m_localTime += m_cropStartAmountLocalTime;
}
}   // namespace ns_hkaDefaultAnimationControl_update

// @f4 0x1418dfda0  Havok/animation/animation/playback/control/default/hkaDefaultAnimationControl.cpp:227
namespace ns_hkaDefaultAnimationControl_getFutureTime {
typedef int8_t hkInt8;
typedef uint8_t hkUint8;
typedef int16_t hkInt16;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;







template<typename T>
class hkRefPtr
{
public:
    T* m_pntr;
};



class hkbNodeInfo;
class hkbGeneratorSyncInfo;
class hkbEventPayload;
class hkbCustomIdSelector;
class hkbTransitionEffect;
class hkbCondition;
class hkbStateListener;
class hkbStateMachineEventPropertyArray;
enum hkbNodeType {};

class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*, hkContainerHeapAllocator> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    enum CloneState {};

    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkEnum<CloneState, hkInt8> m_cloneState;
    hkEnum<hkbNodeType, hkUint8> m_type;
    hkbNodeInfo* m_nodeInfo;
};


class hkbGenerator : public hkbNode
{
public:
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    char m_pad[4]; // the Havok header's own member
};

class hkbClipTriggerArray;
class hkaDefaultAnimationControlListener;
class hkaDefaultAnimationControlMapperData;
class hkaAnimationBinding;
class hkaAnimationControlListener;


namespace hkMath
{
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline float max2(float x, float y) { return _mm_cvtss_f32(_mm_max_ss(_mm_load_ss(&x), _mm_load_ss(&y))); }
    __forceinline int hkFloatToInt(const float& r) { return _mm_cvtt_ss2si(_mm_load_ss(&r)); }
}


class hkaAnimationBinding : public hkReferencedObject
{
public:
    hkStringPtr m_originalSkeletonName;
    hkRefPtr<hkaAnimation> m_animation;
};

class hkaAnimationControl : public hkReferencedObject
{
public:
    float m_localTime;
    float m_weight;
    hkArray<hkUint8, hkContainerHeapAllocator> m_transformTrackWeights;
    hkArray<hkUint8, hkContainerHeapAllocator> m_floatTrackWeights;
    hkRefPtr<const hkaAnimationBinding> m_binding;
    hkArray<hkaAnimationControlListener*, hkContainerHeapAllocator> m_listeners;
    float m_motionTrackWeight;
};

class hkaDefaultAnimationControl : public hkaAnimationControl
{
public:
    enum EaseStatus {};

    virtual void getFutureTime(float stepDelta, float& localTimeOut, int& loopsOut) const;

    float m_masterWeight;
    float m_playbackSpeed;
    hkUint32 m_overflowCount;
    hkUint32 m_underflowCount;
    int m_maxCycles;
    hkVector4f m_easeInCurve;
    hkVector4f m_easeOutCurve;
    float m_easeInvDuration;
    float m_easeT;
    EaseStatus m_easeStatus;
    float m_cropStartAmountLocalTime;
    float m_cropEndAmountLocalTime;
    hkArray<hkaDefaultAnimationControlListener*, hkContainerHeapAllocator> m_defaultListeners;
    hkaDefaultAnimationControlMapperData* m_mapper;
};

// Local time and loop count after advancing by stepDelta, honouring the crop and the maximum number of cycles.
// src: PC_PDB_2019 0x1418dfda0
void hkaDefaultAnimationControl::getFutureTime(float stepDelta, float& localTimeOut, int& loopsOut) const
{
    const float duration = m_binding.m_pntr->m_animation.m_pntr->m_duration - m_cropEndAmountLocalTime - m_cropStartAmountLocalTime;
    if (duration <= 0.0f)
    {
        localTimeOut = m_localTime;
        loopsOut = 0;
    }
    else
    {
        localTimeOut = m_localTime - m_cropStartAmountLocalTime + stepDelta * m_playbackSpeed;
        loopsOut = 0;
        if (localTimeOut > duration)
        {
            loopsOut = hkMath::hkFloatToInt(localTimeOut / duration);
            if (m_maxCycles > 0 && hkUint32(m_overflowCount + loopsOut) >= hkUint32(m_maxCycles))
            {
                localTimeOut = duration;
                loopsOut = m_maxCycles - m_overflowCount - 1;
            }
            else
            {
                localTimeOut -= loopsOut * duration;
            }
        }
        else if (localTimeOut < 0.0f)
        {
            loopsOut = hkMath::hkFloatToInt(localTimeOut / duration) - 1;
            if (m_maxCycles > 0 && hkUint32(m_underflowCount - loopsOut) >= hkUint32(m_maxCycles + 1))
            {
                localTimeOut = 0.0f;
                loopsOut = m_maxCycles - m_underflowCount;
            }
            else
            {
                localTimeOut -= loopsOut * duration;
            }
        }
        localTimeOut += m_cropStartAmountLocalTime;
    }
    localTimeOut = hkMath::max2(localTimeOut, 0.0f);
}
}   // namespace ns_hkaDefaultAnimationControl_getFutureTime
