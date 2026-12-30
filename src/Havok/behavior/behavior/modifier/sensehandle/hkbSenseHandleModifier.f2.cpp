// Functions of Havok/behavior/behavior/modifier/sensehandle/hkbSenseHandleModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkbVariableBindingSet.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbEventProperty.h"
#include "types/hkbHandle.h"
#include "types/hkbEventPayload.h"

// @f4 0x141ef39a0  Havok/behavior/behavior/modifier/sensehandle/hkbSenseHandleModifier.cpp:119
namespace ns_hkbSenseHandleModifier_isValid {
class hkbCharacter;
class hkbNodeInfo;


class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

    hkUlong m_userData;
    hkStringPtr m_name;
    hkInt16 m_id;
    hkInt8 m_cloneState;
    hkInt8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbModifier : public hkbNode
{
public:
    hkBool m_enable;
    hkUint8 m_padModifier[3];
};





class hkbSenseHandleModifier : public hkbModifier
{
public:
    struct Range
    {
        hkbEventProperty m_event;
        hkReal m_minDistance;
        hkReal m_maxDistance;
        hkBool m_ignoreHandle;
    };

    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

    hkbHandle m_handle;
    hkVector4f m_sensorLocalOffset;
    hkArray<Range> m_ranges;
    hkRefPtr<hkbHandle> m_handleOut;
    hkRefPtr<hkbHandle> m_handleIn;
    hkStringPtr m_localFrameName;
    hkStringPtr m_sensorLocalFrameName;
    hkReal m_minDistance;
    hkReal m_maxDistance;
    hkReal m_distanceOut;
    hkUint32 m_collisionFilterInfo;
    hkInt16 m_sensorRagdollBoneIndex;
    hkInt16 m_sensorAnimationBoneIndex;
    hkInt8 m_sensingMode;
    hkBool m_extrapolateSensorPosition;
    hkBool m_keepFirstSensedHandle;
    hkBool m_foundHandleOut;
    hkReal m_timeSinceLastModify;
    int m_rangeIndexForEventToSendNextUpdate;
};

// src: PC_PDB_2019 0x141ef39a0
bool hkbSenseHandleModifier::isValid(const hkbCharacter* character, hkStringPtr& errorString) const
{
    const hkbVariableBindingSet* bindingSet = m_variableBindingSet;
    const bool ragdollBoneSet = (m_sensorRagdollBoneIndex >= 0) || (bindingSet && bindingSet->findBindingByMemberPath("sensorRagdollBoneIndex"));
    const bool animationBoneSet = (m_sensorAnimationBoneIndex >= 0) || (bindingSet && bindingSet->findBindingByMemberPath("sensorAnimationBoneIndex"));
    if (ragdollBoneSet)
    {
        if (animationBoneSet)
        {
            errorString = "You cannot specify both a ragdoll bone and an animation bone for sensing.";
            return false;
        }
    }
    else if (m_extrapolateSensorPosition)
    {
        errorString = "You can only extrapolate the sensor position when using a ragdoll bone for sensing.";
        return false;
    }
    for (int i = 0; i < m_ranges.getSize(); i++)
    {
        if (m_ranges[i].m_maxDistance < m_ranges[i].m_minDistance)
        {
            errorString = "The minimum distance between the sensor position and the sensed handle cannot be greater than the maximum distance.";
            return false;
        }
        if (m_ranges[i].m_maxDistance <= 0.0f)
        {
            errorString = "The maximum distance to a handle must be greater than zero.";
            return false;
        }
    }
    return true;
}
}   // namespace ns_hkbSenseHandleModifier_isValid

// @f4 0x141ef3ed0  Havok/behavior/behavior/modifier/sensehandle/hkbSenseHandleModifier.cpp:300
class hkbSenseHandleModifier {
public:
    struct Range {
        char m_event[0x10];
        hkReal m_minDistance;
        hkReal m_maxDistance;
        hkBool m_ignoreHandle;
        char pad[7];
    };
    char pad[0xa0];
    hkArray<Range> m_ranges;
    char pad1[0xd0 - 0xb0];
    hkReal m_minDistance;
    hkReal m_maxDistance;
    void computeMinAndMaxDistance(hkReal &minDistance, hkReal &maxDistance) const;
};

// src: PC_PDB_2019 0x141ef3ed0
void hkbSenseHandleModifier::computeMinAndMaxDistance(hkReal &minDistance, hkReal &maxDistance) const {
    maxDistance = m_maxDistance;
    minDistance = m_minDistance;
    const int numRanges = m_ranges.getSize();
    for (int i = 0; i < numRanges; i++) {
        if (m_ranges[i].m_maxDistance > maxDistance) {
            maxDistance = m_ranges[i].m_maxDistance;
        }
        if (m_ranges[i].m_minDistance < minDistance) {
            minDistance = m_ranges[i].m_minDistance;
        }
    }
}

// @f4 0x141ef4df0  Havok/behavior/behavior/modifier/sensehandle/hkbSenseHandleModifier.cpp:647
namespace ns_hkbSenseHandleModifier_setOutputProperties {
class hkbCharacter;
class hkLocalFrame;
struct hkbHandle : hkReferencedObject {
    const hkLocalFrame* m_frame;
    hkRefPtr<hkReferencedObject> m_rigidBody;
    hkbCharacter* m_character;
    short m_animationBoneIndex;

    __forceinline void clear() {
        m_frame = 0;
        m_rigidBody = 0;
        m_character = 0;
        m_animationBoneIndex = -1;
    }
};
struct hkbSenseHandleModifier {
    struct EventProperty {
        int m_id;
        hkRefPtr<hkReferencedObject> m_payload;
    };
    struct Range {
        EventProperty m_event;
        float m_minDistance, m_maxDistance;
        hkBool m_ignoreHandle;
    };
    char m_modifier[88];
    hkbHandle m_handle;
    hkVector4f m_sensorLocalOffset;
    hkArray<Range> m_ranges;
    hkRefPtr<hkbHandle> m_handleOut, m_handleIn;
    hkStringPtr m_localFrameName, m_sensorLocalFrameName;
    float m_minDistance, m_maxDistance, m_distanceOut;
    unsigned m_collisionFilterInfo;
    short m_sensorRagdollBoneIndex, m_sensorAnimationBoneIndex;
    char m_sensingMode;
    hkBool m_extrapolateSensorPosition, m_keepFirstSensedHandle, m_foundHandleOut;
    float m_timeSinceLastModify;
    int m_rangeIndexForEventToSendNextUpdate;
private:
    void setOutputProperties();
};

// src: PC_PDB_2019 0x141ef4df0
void hkbSenseHandleModifier::setOutputProperties() {
    if (!m_handle.m_rigidBody && !m_handle.m_character) {
        if (m_handleOut) m_handleOut->clear();
        m_foundHandleOut = false;
        return;
    }
    if (m_handleOut) {
        hkbHandle& output = *m_handleOut;
        output.m_frame = m_handle.m_frame;
        output.m_rigidBody = m_handle.m_rigidBody;
        output.m_character = m_handle.m_character;
        output.m_animationBoneIndex = m_handle.m_animationBoneIndex;
    }
    m_foundHandleOut = true;
    const int rangeCount = m_ranges.getSize();
    for (int rangeIndex = 0; rangeIndex < rangeCount; ++rangeIndex) {
        if (m_distanceOut > m_ranges[rangeIndex].m_minDistance && m_distanceOut <= m_ranges[rangeIndex].m_maxDistance) {
            m_rangeIndexForEventToSendNextUpdate = rangeIndex;
            if (m_ranges[m_rangeIndexForEventToSendNextUpdate].m_ignoreHandle) {
                if (m_handleOut) m_handleOut->clear();
                m_foundHandleOut = false;
            }
            break;
        }
    }
}
}   // namespace ns_hkbSenseHandleModifier_setOutputProperties
