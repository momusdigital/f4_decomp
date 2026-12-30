// Functions of Havok/behavior/utilities/utils/hkbBehaviorQueryUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/hkaDefaultAnimationControl.h"
#include "types/hkaAnimationBinding.h"
#include "types/hkbEventPayload.h"

// @f4 0x141a801e0  Havok/behavior/utilities/utils/hkbBehaviorQueryUtils.cpp:249
class hkbNode {
public:
    uint8_t pad_00[0x88];
};

class hkbGenerator : public hkbNode {
};

struct hkbSymbolIdMap {
    uint8_t pad_00[0x10];
    int* m_internalToExternalMap;
};

class hkbBehaviorGraph : public hkbGenerator {
public:
    uint8_t pad_88[0xF0 - 0x88];
    hkbSymbolIdMap* m_eventIdMap; // 0xF0

    hkbNode* getNodeClone(hkbNode* node) const;
};

struct hkbClipTrigger {
    float m_localTime;            // 0x00
    uint32_t pad_04;              // 0x04
    int m_eventId;                // 0x08
    uint32_t pad_0C;              // 0x0C
    hkbEventPayload* m_payload;              // 0x10
    uint8_t m_relativeToEndOfClip;// 0x18
    uint8_t m_acyclic;            // 0x19
    uint8_t m_isAnnotation;       // 0x1A
    uint8_t pad_1B[5];            // 0x1B
};

struct hkbClipTriggerArray {
    uint8_t pad_00[0x10];
    hkbClipTrigger* m_data;       // 0x10
    int m_size;                   // 0x18
};


class hkbClipGenerator : public hkbGenerator {
public:
    enum PlaybackMode {
        MODE_SINGLE_PLAY = 0,
        MODE_LOOPING = 1,
        MODE_USER_CONTROLLED = 2,
        MODE_PING_PONG = 3
    };

    uint8_t pad_88[0x98 - 0x88];
    hkbClipTriggerArray* m_triggers;           // 0x98
    uint32_t m_userPartitionMask;              // 0xA0
    float m_cropStartAmountLocalTime;          // 0xA4
    float m_cropEndAmountLocalTime;            // 0xA8
    float m_startTime;                         // 0xAC
    float m_playbackSpeed;                     // 0xB0
    float m_enforcedDuration;                  // 0xB4
    float m_userControlledTimeFraction;        // 0xB8
    int16_t m_animationBindingIndex;           // 0xBC
    int8_t m_mode;                             // 0xBE
    int8_t m_flags;                            // 0xBF
    uint8_t pad_C0[0xD0 - 0xC0];
    hkaDefaultAnimationControl* m_animationControl; // 0xD0
    uint8_t pad_D8[0xE8 - 0xD8];
    hkaAnimationBinding* m_binding;                           // 0xE8

    float getDurationLocalTime() const;
};

extern "C" float hkbClipGenerator_getLocalLocalTime(const hkbClipGenerator* clip);

class hkbBehaviorQueryUtils {
public:
    static bool isClipInRange(
        const hkbBehaviorGraph* behavior,
        const hkbClipGenerator* clip,
        int externalStartEventId,
        int externalEndEventId,
        bool defaultValue);
};

// src: PC_PDB_2019 0x141a801e0
bool hkbBehaviorQueryUtils::isClipInRange(
    const hkbBehaviorGraph* behavior,
    const hkbClipGenerator* clip,
    int externalStartEventId,
    int externalEndEventId,
    bool defaultValue)
{
    if (behavior && clip) {
        if (!clip->m_binding) {
            clip = static_cast<const hkbClipGenerator*>(
                behavior->getNodeClone(const_cast<hkbClipGenerator*>(clip)));
        }

        if (clip && clip->m_triggers) {
            int numTriggers = clip->m_triggers->m_size;
            float localTime = hkbClipGenerator_getLocalLocalTime(clip);
            float duration = (clip->m_enforcedDuration > 0.0f)
                ? clip->m_enforcedDuration
                : clip->getDurationLocalTime();

            float startTime = localTime;
            float endTime = localTime;

            for (int i = 0; i < numTriggers; ++i) {
                const hkbClipTrigger& trigger = clip->m_triggers->m_data[i];
                int externalEventId = behavior->m_eventIdMap->m_internalToExternalMap[trigger.m_eventId];
                if (externalEventId == externalStartEventId) {
                    float t;
                    if (trigger.m_acyclic) {
                        t = trigger.m_localTime;
                    } else {
                        t = trigger.m_relativeToEndOfClip ? (duration + trigger.m_localTime) : trigger.m_localTime;
                        t = (t >= 0.0f) ? t : 0.0f;
                        t = (t > duration) ? duration : t;
                    }
                    float cropStart = clip->m_cropStartAmountLocalTime;
                    startTime = (cropStart + t) - cropStart;
                } else if (externalEventId == externalEndEventId) {
                    float t;
                    if (trigger.m_acyclic) {
                        t = trigger.m_localTime;
                    } else {
                        t = trigger.m_relativeToEndOfClip ? (duration + trigger.m_localTime) : trigger.m_localTime;
                        t = (t >= 0.0f) ? t : 0.0f;
                        t = (t > duration) ? duration : t;
                    }
                    float cropStart = clip->m_cropStartAmountLocalTime;
                    endTime = (cropStart + t) - cropStart;
                }
            }

            switch (clip->m_mode) {
            case hkbClipGenerator::MODE_SINGLE_PLAY:
            case hkbClipGenerator::MODE_USER_CONTROLLED:
                if (startTime <= endTime) {
                    return (localTime >= startTime) && (localTime < endTime);
                }
                return false;

            case hkbClipGenerator::MODE_LOOPING:
                if (startTime <= endTime) {
                    return (localTime >= startTime) && (localTime < endTime);
                }
                return (localTime >= startTime) || (localTime < endTime);

            case hkbClipGenerator::MODE_PING_PONG:
                if (startTime <= endTime) {
                    float speed = clip->m_animationControl->m_playbackSpeed;
                    return (speed >= 0.0f && localTime >= startTime && localTime < endTime) ||
                           (speed < 0.0f && localTime > startTime && localTime <= endTime);
                }
                return false;

            default:
                break;
            }
        }
    }

    return defaultValue;
}
