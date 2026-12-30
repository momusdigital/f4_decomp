// Functions of bsanimation/BShkbUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include <float.h>
#include "BSFixedString.h"
#include "shared/hkbVariableBindingSet.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "shared/hkPseudoRandomGenerator.h"
#include "hkbGeneratorOutput.h"
#include "shared/hkbEventProperty.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/hkbEventPayload.h"

// @f4 0x141704fc0  bsanimation/BShkbUtils.cpp:1112
namespace ns_BShkbUtils_GetActiveSyncInfo {

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
};

template <class First, class Second> struct BSTTuple;

template <class T, class Allocator, unsigned int PageSize> class BSTObjectArena {
public:
    template <class First, class Second> unsigned int Add(First first, Second second);
};

class hkbGeneratorSyncInfo {
public:
    struct SyncPoint {
        int m_id;
        float m_time;
    };

    struct ActiveInterval {
        SyncPoint m_start;
        SyncPoint m_end;
        float m_fraction;
    };

    SyncPoint m_syncPoints[16];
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

struct hkbNodeInfo;

class hkbBindable : public hkReferencedObject {
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable {
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};


class hkbGenerator : public hkbNode {
public:
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};

class hkbStateMachine;

class hkbBehaviorGraph : public hkbGenerator {
public:
    hkbNode* getNodeClone(hkbNode* nodeTemplate) const;

    hkInt8 m_variableMode;
    hkArray<hkUint16> m_uniqueIdPool;
    hkPointerMap<short, hkbStateMachine*>* m_idToStateMachineTemplateMap;
    hkArray<int> m_mirroredExternalIdMap;
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;
    hkRefPtr<hkbGenerator> m_rootGenerator;
};

class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbCharacterControllerDriver;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbDockingDriver;
class hkbCharacterSetup;

class hkbCharacter : public hkReferencedObject {
public:
    hkArray<hkbCharacter*> m_nearbyCharacters;
    hkUlong m_userData;
    hkInt16 m_currentLod;
    hkInt16 m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;
    hkRefPtr<hkbDockingDriver> m_dockingDriver;
    hkRefPtr<hkReferencedObject> m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
};

namespace BShkbUtils {
// src: PC_PDB_2019 0x141704fc0
bool GetActiveSyncInfo(const hkbCharacter& arCharacter, const BSTArray<BSFixedString, BSTArrayHeapAllocator>& arEventNamesAC,
                       float& arfCurrentTime, float& arfTimeMultiplier, float& arfDuration,
                       BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>& arSyncPointA)
{
    const hkbBehaviorGraph* graph = arCharacter.m_behaviorGraph;
    if (graph) {
        const hkbGenerator* generator = static_cast<hkbGenerator*>(graph->getNodeClone(graph->m_rootGenerator));
        if (generator) {
            const hkbGeneratorSyncInfo& sync = *generator->m_syncInfo;
            if (sync.m_duration != 0.0f) {
                arfCurrentTime = sync.m_localTime;
                arfDuration = sync.m_duration;
                arfTimeMultiplier = sync.m_nativePlaybackSpeed;
                for (int i = 0; i < sync.m_numSyncPoints; ++i) {
                    const hkbGeneratorSyncInfo::SyncPoint& point = sync.m_syncPoints[i];
                    if (point.m_id >= 0 && static_cast<unsigned int>(point.m_id) < arEventNamesAC.size)
                        arSyncPointA.Add<const BSFixedString&, float>(arEventNamesAC[point.m_id], point.m_time);
                }
                return true;
            }
            return false;
        }
    }
    return false;
}
}
}   // namespace ns_BShkbUtils_GetActiveSyncInfo

// @f4 0x141705910  bsanimation/BShkbUtils.cpp:1584
namespace ns_BShkbUtils_GetTimeUntilEvent {

class hkbClipTrigger
{
public:
    float m_localTime;
    hkbEventProperty m_event;
    hkBool m_relativeToEndOfClip;
    hkBool m_acyclic;
    hkBool m_isAnnotation;

    float getTriggerTime(float duration) const
    {
        if (m_acyclic)
            return m_localTime;
        float time = m_relativeToEndOfClip ? duration + m_localTime : m_localTime;
        if (time < 0.0f)
            time = 0.0f;
        if (time > duration)
            time = duration;
        return time;
    }
};

class hkbClipTriggerArray : public hkReferencedObject
{
public:
    hkArray<hkbClipTrigger> m_triggers;
};

class hkaDefaultAnimationControl : public hkReferencedObject
{
public:
    float m_localTime;
};

class hkbNode
{
public:
    enum
    {
        CLIP_GENERATOR = 4
    };
    unsigned char nodeState[0x43];
    unsigned char m_type;
};

struct hkbNodeInfo
{
    hkbNode* m_nodeTemplate;
};

class hkbBehaviorGraph
{
public:
    unsigned char graphState[0xe0];
    hkArray<hkbNodeInfo*>* m_activeNodes;

    hkbNode* getNodeClone(hkbNode* nodeTemplate) const;
};

class hkbClipGenerator : public hkbNode
{
public:
    enum PlaybackMode
    {
        MODE_SINGLE_PLAY,
        MODE_LOOPING,
        MODE_USER_CONTROLLED,
        MODE_PING_PONG
    };

    unsigned char generatorState[0x98 - 0x44];
    hkbClipTriggerArray* m_triggers;
    unsigned int m_userPartitionMask;
    float m_cropStartAmountLocalTime;
    float m_cropEndAmountLocalTime;
    float m_startTime;
    float m_playbackSpeed;
    float m_enforcedDuration;
    float m_userControlledTimeFraction;
    short m_animationBindingIndex;
    hkEnum<PlaybackMode, signed char> m_mode;
    signed char m_flags;
    unsigned char animationData[0x10];
    hkaDefaultAnimationControl* m_animationControl;
    unsigned char playbackState[0x78];
    hkBool m_atEnd;
    hkBool m_ignoreStartTime;
    hkBool m_pingPongBackward;

    float getDurationLocalTime() const;
};

namespace BShkbUtils
{
// src: PC_PDB_2019 0x141705910
float GetTimeUntilEvent(const hkbBehaviorGraph& arBehaviorGraph)
{
    const hkArray<hkbNodeInfo*>& nodes = *arBehaviorGraph.m_activeNodes;
    float best = FLT_MAX;
    for (int i = 0; i < nodes.getSize(); ++i)
    {
        if (!nodes.begin()[i] || !nodes.begin()[i]->m_nodeTemplate ||
            nodes.begin()[i]->m_nodeTemplate->m_type != hkbNode::CLIP_GENERATOR)
            continue;
        const hkbClipGenerator* clip =
            static_cast<hkbClipGenerator*>(arBehaviorGraph.getNodeClone(nodes.begin()[i]->m_nodeTemplate));
        if (!clip || !clip->m_triggers || !clip->m_triggers->m_triggers.getSize())
            continue;

        float speed = clip->m_playbackSpeed;
        float duration = clip->getDurationLocalTime();
        if (clip->m_enforcedDuration > 0.0f)
        {
            speed *= duration / clip->m_enforcedDuration;
            duration = clip->m_enforcedDuration;
        }
        if (clip->m_mode == hkbClipGenerator::MODE_PING_PONG && clip->m_pingPongBackward)
            speed = -speed;
        if (speed == 0.0f || duration <= 0.0f)
            continue;

        float now = clip->m_animationControl->m_localTime;
        float maxAfter = -FLT_MAX;
        float minBefore = FLT_MAX;
        float minAfter = FLT_MAX;
        float maxBefore = -FLT_MAX;
        const hkArray<hkbClipTrigger>& triggers = clip->m_triggers->m_triggers;
        for (int j = 0; j < triggers.getSize(); ++j)
        {
            float time = triggers[j].getTriggerTime(duration);
            if (time < now)
            {
                if (minBefore >= time)
                    minBefore = time;
                if (maxBefore <= time)
                    maxBefore = time;
            }
            else
            {
                if (maxAfter <= time)
                    maxAfter = time;
                if (minAfter >= time)
                    minAfter = time;
            }
        }
        if (speed < 0.0f)
        {
            now = duration - now;
            minBefore = duration - maxAfter;
            minAfter = duration - maxBefore;
            speed = -speed;
        }
        float delay;
        switch (clip->m_mode)
        {
        case hkbClipGenerator::MODE_LOOPING: {
            float direct = (minAfter - now) / speed;
            float wrapped = ((duration - now) + minBefore) / speed;
            delay = direct < wrapped ? direct : wrapped;
            if (delay < best)
                best = delay;
            break;
        }
        default:
            if (duration < minAfter)
                minAfter = duration;
            delay = (minAfter - now) / speed;
            if (delay < best)
                best = delay;
            break;
        }
    }
    return best;
}
}
}   // namespace ns_BShkbUtils_GetTimeUntilEvent
