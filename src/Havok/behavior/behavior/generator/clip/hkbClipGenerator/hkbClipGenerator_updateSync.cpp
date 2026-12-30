#include "f4_common.h"
#include "hkbContext.h"
#include "havok_base.h"
#include "shared/hkbVariableBindingSet.h"
#include "shared/hkPseudoRandomGenerator.h"
#include "shared/hkbVariableBounds.h"
#include "shared/hkbEventProperty.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "types/hkaAnimation.h"
#include "types/hkaDefaultAnimationControlMapperData.h"
#include "types/hkbBehaviorGraphStringData.h"

class hkaAnimationControlListener;
class hkaDefaultAnimationControlListener;
class hkbEventPayload;
class hkbGenerateNodesJob;
class hkbNodeInfo;
class hkbNodePartitionInfo;
class hkbStateListener;
class hkbStateMachine;
class hkbVariableInfo;
class hkbVariableValueSet;

class hkaAnimationBinding : public hkReferencedObject
{
public:
    enum BlendHint
    {
        NORMAL = 0,
        ADDITIVE_DEPRECATED = 1,
        ADDITIVE = 2
    };

    hkBool isAdditive() const
    {
        return m_blendHint == ADDITIVE_DEPRECATED || m_blendHint == ADDITIVE;
    }

    hkStringPtr m_originalSkeletonName;
    hkRefPtr<hkaAnimation> m_animation;
    hkArray<short, hkContainerHeapAllocator> m_transformTrackToBoneIndices;
    hkArray<short, hkContainerHeapAllocator> m_floatTrackToFloatSlotIndices;
    hkArray<short, hkContainerHeapAllocator> m_partitionIndices;
    hkEnum<BlendHint, signed char> m_blendHint;
};

class hkaAnimationControl : public hkReferencedObject
{
public:
    const hkaAnimationBinding* getAnimationBinding() const { return m_binding; }

    float m_localTime;
    float m_weight;
    hkArray<unsigned char, hkContainerHeapAllocator> m_transformTrackWeights;
    hkArray<unsigned char, hkContainerHeapAllocator> m_floatTrackWeights;
    hkRefPtr<const hkaAnimationBinding> m_binding;
    hkArray<hkaAnimationControlListener*, hkContainerHeapAllocator> m_listeners;
    float m_motionTrackWeight;
};

class hkaDefaultAnimationControl : public hkaAnimationControl
{
public:
    enum EaseStatus
    {
        EASING_IN,
        EASED_IN,
        EASING_OUT,
        EASED_OUT
    };

    float getCropStartAmountLocalTime() const { return m_cropStartAmountLocalTime; }

    float m_masterWeight;
    float m_playbackSpeed;
    unsigned int m_overflowCount;
    unsigned int m_underflowCount;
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


class hkbClipTrigger
{
public:
    float m_localTime;
    hkbEventProperty m_event;
    hkBool m_relativeToEndOfClip;
    hkBool m_acyclic;
    hkBool m_isAnnotation;
};

class hkbClipTriggerArray : public hkReferencedObject
{
public:
    hkArray<hkbClipTrigger, hkContainerHeapAllocator> m_triggers;
};

class hkbEventInfo
{
public:
    enum Flags
    {
        FLAG_SILENT = 1,
        FLAG_SYNC_POINT = 2
    };

    hkbEventInfo() : m_flags(0) {}
    hkBool isSyncPoint() const { return m_flags.anyIsSet(FLAG_SYNC_POINT) != 0; }

    hkFlags<Flags, unsigned int> m_flags;
};

class hkbBehaviorGraphData : public hkReferencedObject
{
public:
    hkbEventInfo getEventInfo(int id) const
    {
        if (id < m_eventInfos.getSize())
            return m_eventInfos[id];
        return hkbEventInfo();
    }

    hkArray<float, hkContainerHeapAllocator> m_attributeDefaults;
    hkArray<hkbVariableInfo, hkContainerHeapAllocator> m_variableInfos;
    hkArray<hkbVariableInfo, hkContainerHeapAllocator> m_characterPropertyInfos;
    hkArray<hkbEventInfo, hkContainerHeapAllocator> m_eventInfos;
    hkArray<hkbVariableBounds, hkContainerHeapAllocator> m_variableBounds;
    hkbVariableValueSet* m_variableInitialValues;
    hkRefPtr<hkbBehaviorGraphStringData> m_stringData;
};

class hkbSymbolIdMap : public hkReferencedObject
{
public:
    virtual int getExternal(int internalId) const;

    hkArray<int, hkContainerHeapAllocator> m_internalToExternalMap;
    hkPointerMap<int, int, hkContainerHeapAllocator> m_externalToInternalMap;
};

class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*, hkContainerHeapAllocator> m_cachedBindables;
    hkBool m_areBindablesCached;
};

class hkbNode : public hkbBindable
{
public:
    unsigned __int64 m_userData;
    hkStringPtr m_name;
    unsigned short m_id;
    signed char m_cloneState;
    unsigned char m_type;
    hkbNodeInfo* m_nodeInfo;
};


class hkbGeneratorSyncInfo
{
public:
    struct SyncPoint
    {
        int m_id;
        float m_time;
    };

    struct ActiveInterval
    {
        SyncPoint m_syncPoints[2];
        float m_fraction;
    };

    hkbGeneratorSyncInfo();

    static void* operator new(size_t numBytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(numBytes));
    }
    static void operator delete(void* p, size_t numBytes)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, static_cast<int>(numBytes));
    }

    void mirrorSyncInfo(const hkbContext& context);

    enum { MAX_SYNC_POINTS = 16 };

    SyncPoint m_syncPoints[MAX_SYNC_POINTS];
    float m_duration;
    float m_localTime;
    float m_playbackSpeed;
    char m_numSyncPoints;
    hkBool m_isCyclic;
    hkBool m_isMirrored;
    hkBool m_isAdditive;
    ActiveInterval m_activeInterval;
    float m_nativePlaybackSpeed;
};

class hkbGenerator : public hkbNode
{
public:
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    char m_pad[4];
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    class GlobalTransitionData;

    signed char m_variableMode;
    hkArray<unsigned short, hkContainerHeapAllocator> m_uniqueIdPool;
    hkPointerMap<unsigned short, hkbStateMachine*, hkContainerHeapAllocator>* m_idToStateMachineTemplateMap;
    hkArray<int, hkContainerHeapAllocator> m_mirroredExternalIdMap;
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkRefPtr<hkbBehaviorGraphData> m_data;
    hkRefPtr<hkbBehaviorGraph> m_template;
    hkbGenerator* m_rootGeneratorClone;
    hkArray<hkbNodeInfo*, hkContainerHeapAllocator>* m_activeNodes;
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;
};

namespace hkaAnimationSampleOnlyJob
{
    struct AnimationData;
}

class hkbClipGenerator : public hkbGenerator
{
public:
    enum PlaybackMode
    {
        MODE_SINGLE_PLAY = 0,
        MODE_LOOPING = 1,
        MODE_USER_CONTROLLED = 2,
        MODE_PING_PONG = 3
    };

    enum ClipFlags
    {
        FLAG_CONTINUE_MOTION_AT_END = 1,
        FLAG_SYNC_HALF_CYCLE_IN_PING_PONG_MODE = 2,
        FLAG_MIRROR = 4
    };

    struct Echo
    {
        float m_offsetLocalTime;
        float m_weight;
        float m_dwdt;
    };

    virtual void updateSync(const hkbContext& context);

    float getDurationLocalTime() const;

private:
    float computeSpeed() const;
    float computeStartTime() const;

public:
    hkStringPtr m_animationBundleName;
    hkStringPtr m_animationName;
    hkRefPtr<hkbClipTriggerArray> m_triggers;
    unsigned int m_userPartitionMask;
    float m_cropStartAmountLocalTime;
    float m_cropEndAmountLocalTime;
    float m_startTime;
    float m_playbackSpeed;
    float m_enforcedDuration;
    float m_userControlledTimeFraction;
    short m_animationBindingIndex;
    hkEnum<PlaybackMode, signed char> m_mode;
    char m_flags;
    hkArray<hkaAnimationSampleOnlyJob::AnimationData, hkContainerHeapAllocator> m_animDatas;
    hkRefPtr<hkaDefaultAnimationControl> m_animationControl;
    hkRefPtr<hkbClipTriggerArray> m_originalTriggers;
    hkaDefaultAnimationControlMapperData* m_mapperData;
    hkaAnimationBinding* m_binding;
    int m_numAnimationTracks;
    hkQsTransformf m_extractedMotion;
    hkArray<Echo, hkContainerHeapAllocator> m_echos;
    float m_localTime;
    float m_time;
    float m_previousUserControlledTimeFraction;
    int m_bufferSize;
    hkBool m_atEnd;
    hkBool m_ignoreStartTime;
    hkBool m_pingPongBackward;
};

// src: PC_PDB_2019 0x1418ab980
void hkbClipGenerator::updateSync(const hkbContext& context)
{
    // Q14: the two checks are gathered in a flag; one direct test gives the same behaviour
    bool hasAnimation = true;
    hasAnimation = hasAnimation && m_animationControl != 0;
    hasAnimation = hasAnimation && m_animationControl->getAnimationBinding() != 0;
    if (!hasAnimation)
        return;

    if (m_syncInfo == 0)
        m_syncInfo = new hkbGeneratorSyncInfo();

    hkbGeneratorSyncInfo* syncInfo = m_syncInfo;
    syncInfo->m_numSyncPoints = 0;
    syncInfo->m_playbackSpeed = 1.0f;
    syncInfo->m_isCyclic = (m_mode == MODE_LOOPING);

    const float speed = computeSpeed();
    syncInfo->m_nativePlaybackSpeed = speed;
    if (speed == 0.0f)
    {
        syncInfo->m_duration = 0.0f;
    }
    else
    {
        const float absSpeed = hkMath::fabs(speed);
        const float durationLocalTime = getDurationLocalTime();
        const float invSpeed = 1.0f / absSpeed;
        float duration = invSpeed * durationLocalTime;
        if (duration == 0.0f)
        {
            syncInfo->m_numSyncPoints = 0;
            syncInfo->m_duration = 0.0f;
            syncInfo->m_localTime = 0.0f;
            syncInfo->m_playbackSpeed = 1.0f;
            syncInfo->m_nativePlaybackSpeed = 1.0f;
            syncInfo->m_activeInterval.m_fraction = -1.0f;
            return;
        }

        float localTime = m_localTime - m_animationControl->getCropStartAmountLocalTime();
        localTime = (localTime - computeStartTime()) * invSpeed;
        if (localTime < 0.0f)
            localTime += duration;

        if (m_mode == MODE_PING_PONG && (m_flags & FLAG_SYNC_HALF_CYCLE_IN_PING_PONG_MODE) == 0)
            duration *= 2.0f;

        if (speed < 0.0f)
            localTime = duration - localTime;

        syncInfo->m_duration = duration;
        syncInfo->m_localTime = hkMath::clamp(localTime, 0.0f, duration);

        if (m_triggers != 0)
        {
            hkbBehaviorGraph* behavior = context.m_behavior;
            const int numTriggers = m_triggers->m_triggers.getSize();
            hkbBehaviorGraphData* data = behavior->m_data;
            const bool hasData = data != 0;
            const hkbSymbolIdMap* eventIdMap = behavior->m_eventIdMap;
            const float timeScale = 1.0f / hkMath::fabs(m_playbackSpeed);

            for (int i = 0; i < numTriggers; ++i)
            {
                if (syncInfo->m_numSyncPoints >= hkbGeneratorSyncInfo::MAX_SYNC_POINTS)
                    break;

                hkbClipTrigger& trigger = m_triggers->m_triggers[i];
                int eventId = trigger.m_event.m_id;
                if (hasData && data->getEventInfo(eventId).isSyncPoint())
                {
                    const int index = syncInfo->m_numSyncPoints;
                    if (eventIdMap != 0)
                        eventId = eventIdMap->getExternal(eventId);

                    syncInfo->m_syncPoints[index].m_id = eventId;

                    float time;
                    if (trigger.m_acyclic)
                    {
                        time = trigger.m_localTime;
                    }
                    else
                    {
                        if (trigger.m_relativeToEndOfClip)
                            time = durationLocalTime + trigger.m_localTime;
                        else
                            time = trigger.m_localTime;
                        if (time < 0.0f)
                            time = 0.0f;
                        if (time > durationLocalTime)
                            time = durationLocalTime;
                    }
                    syncInfo->m_syncPoints[index].m_time = time * timeScale;
                    ++syncInfo->m_numSyncPoints;
                }
            }
        }
    }

    syncInfo->m_isMirrored = false;
    const hkaAnimationBinding* binding = m_animationControl->getAnimationBinding();
    syncInfo->m_isAdditive = binding ? binding->isAdditive() : hkBool(false);
    if (m_flags & FLAG_MIRROR)
        syncInfo->mirrorSyncInfo(context);
}
