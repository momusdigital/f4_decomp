#include "f4_common.h"
#include "hkbContext.h"
#include "shared/hkFixedArray.h"


class hkbCharacter;
class hkbBehaviorGraph;
class hkbGenerator;
class hkbNode;
class hkbGeneratorSyncInfo;
class hkbBindableCollector;
struct hkbNodeChildInfo;

enum hkbNodeType
{
    HKB_NODE_TYPE_UNKNOWN = 0,
    HKB_NODE_TRANSITION_EFFECT_FIRST = 0x30,
    HKB_NODE_TRANSITION_EFFECT_LAST = 0x3f
};

// src: Havok 2014.1.0 SDK, hkLocalArray.h
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline hkBool wasReallocated() const
    {
        return m_localMemory != this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (wasReallocated() != true)
        {
            hkArray<T>::clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};


// src: Havok 2014.1.0 SDK, hkLocalBuffer.h
template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    __forceinline hkLocalBuffer(int capacity, const char* what = 0)
    {
        this->m_data = hkAllocateStack<T>(capacity);
        this->m_size = capacity;
    }

    __forceinline ~hkLocalBuffer()
    {
        hkDeallocateStack<T>(this->m_data, this->m_size);
    }

    __forceinline int getSize() const
    {
        return this->m_size;
    }
};

// src: PDB 1.10.155 (the sync info: the nested sync point and active interval records, the members and the size)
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

    // src: Havok 2014.1.0 SDK, hkMemoryRouter.h
    __forceinline void* operator new(hk_size_t)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(sizeof(hkbGeneratorSyncInfo)));
    }

    hkbGeneratorSyncInfo();

    void setUnsyncable()
    {
        m_numSyncPoints = 0;
        m_duration = 0.0f;
        m_localTime = 0.0f;
        m_playbackSpeed = 1.0f;
        m_nativePlaybackSpeed = 1.0f;
        m_activeInterval.m_fraction = -1.0f;
    }

    SyncPoint m_syncPoints[16];
    float m_duration;
    float m_localTime;
    float m_playbackSpeed;
    signed char m_numSyncPoints;
    hkBool m_isCyclic;
    hkBool m_isMirrored;
    hkBool m_isAdditive;
    ActiveInterval m_activeInterval;
    float m_nativePlaybackSpeed;
};

// src: PDB 1.10.155 (the base)
class hkbBindable : public hkReferencedObject
{
public:
    virtual void collectBindables(hkbBindableCollector&);
    virtual void copyVariablesToMembers();
    virtual void copyVariableToEnable();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();

    uint8_t unknown010[0x20];
};

// src: PDB 1.10.155 (the node base and its members up to the used ones)
class hkbNodeInfo;
class hkbNode : public hkbBindable
{
public:
    enum CloneState
    {
        CLONE_STATE_UNKNOWN = 0
    };

    bool isTransitionEffect() const
    {
        return m_type.val() >= HKB_NODE_TRANSITION_EFFECT_FIRST && m_type.val() <= HKB_NODE_TRANSITION_EFFECT_LAST;
    }

    unsigned __int64 m_userData;
    hkStringPtr m_name;
    unsigned short m_id;
    hkEnum<CloneState, signed char> m_cloneState;
    hkEnum<hkbNodeType, unsigned char> m_type;
    uint8_t unknown044[0x4];
    hkbNodeInfo* m_nodeInfo;
};

// src: PDB 1.10.155 (the generator: its virtual slots, the sync info access and the node type test)
class hkbGenerator : public hkbNode
{
public:
    virtual void updateSync(const hkbContext&);
    virtual void setLocalTime();
    virtual void startEcho();
    virtual void preUpdate();
    virtual void computePartitionInfo();

    hkbGeneratorSyncInfo& accessSyncInfo()
    {
        if (!m_syncInfo)
            m_syncInfo = new hkbGeneratorSyncInfo();

        return *m_syncInfo;
    }

    const hkbGeneratorSyncInfo& getSyncInfo() const
    {
        return *m_syncInfo;
    }

    uint8_t unknown050[0x28];
    hkbGeneratorSyncInfo* m_syncInfo;
    uint8_t unknown080[0x8];
};

// src: PDB 1.10.155 (the transition effect: its generators and members)
class hkbTransitionEffect : public hkbGenerator
{
public:
    enum SelfTransitionMode
    {
        SELF_TRANSITION_MODE_CONTINUE_IF_CYCLIC_BLEND_IF_ACYCLIC = 0,
        SELF_TRANSITION_MODE_CONTINUE = 1,
        SELF_TRANSITION_MODE_RESET = 2,
        SELF_TRANSITION_MODE_BLEND = 3
    };

    enum EventMode
    {
        EVENT_MODE_DEFAULT = 0,
        EVENT_MODE_PROCESS_ALL = 1,
        EVENT_MODE_IGNORE_FROM_GENERATOR = 2,
        EVENT_MODE_IGNORE_TO_GENERATOR = 3
    };

    static const unsigned char SELF_TRANSITION_MODE_CONTINUE_PREVIOUSLY_ACTIVE_FLAG = 0x80;
    static const unsigned char SELF_TRANSITION_MODE_MASK = 0x7f;

    virtual void isDone();
    virtual void getFromGeneratorBlendOutTime();
    virtual void getToGeneratorBlendInTime();
    virtual void setParentStateMachine();
    virtual void computePatchedBindings();

protected:
    void applySelfTransitionMode(const hkbContext&, hkbGenerator*, SelfTransitionMode);

public:
    hkEnum<SelfTransitionMode, signed char> m_selfTransitionMode;
    hkEnum<EventMode, signed char> m_eventMode;
    hkEnum<EventMode, signed char> m_defaultEventMode;
    uint8_t unknown08b[0x5];
    hkRefPtr<hkReferencedObject> m_patchedBindingInfo;
    hkbGenerator* m_fromGenerator;
    hkbGenerator* m_toGenerator;
};

// src: PDB 1.10.155 (the graph: the node clone, the active generator time and the clone-aware sync info lookup)
class hkbBehaviorGraph : public hkbGenerator
{
public:
    hkbNode* getNodeClone(hkbNode*) const;
    void setActiveGeneratorLocalTime(const hkbContext&, hkbGenerator*, float);

    const hkbGeneratorSyncInfo& getSyncInfoIsCloneIffIsTransitionEffect(const hkbGenerator* gen) const
    {
        if (gen->isTransitionEffect())
            return gen->getSyncInfo();

        return static_cast<hkbGenerator*>(getNodeClone(const_cast<hkbGenerator*>(gen)))->getSyncInfo();
    }

    uint8_t unknown088[0x128];
};

// src: PDB 1.10.155 (the character: the behavior graph pointer)
class hkbCharacter : public hkReferencedObject
{
public:
    uint8_t unknown010[0x70];
    hkbBehaviorGraph* m_behaviorGraph;
    uint8_t unknown088[0x50];
};

// src: PDB 1.10.155 (the sync utilities: computePlaybackSpeeds)
class hkbSyncUtils
{
public:
    static void computePlaybackSpeeds(hkbGeneratorSyncInfo**, float*, int, hkbGeneratorSyncInfo**, float*, int, hkbGeneratorSyncInfo*);
};

// src: PDB 1.10.155 (the blending transition effect: its flags, members and the sync method)
class hkbBlendingTransitionEffect : public hkbTransitionEffect
{
public:
    enum FlagBits
    {
        FLAG_NONE = 0,
        FLAG_IGNORE_FROM_WORLD_FROM_MODEL = 1,
        FLAG_SYNC = 2,
        FLAG_IGNORE_TO_WORLD_FROM_MODEL = 4,
        FLAG_IGNORE_TO_WORLD_FROM_MODEL_ROTATION = 8
    };

    enum EndMode
    {
        END_MODE_NONE = 0,
        END_MODE_TRANSITION_UNTIL_END_OF_FROM_GENERATOR = 1,
        END_MODE_CAP_DURATION_AT_END_OF_FROM_GENERATOR = 2
    };

    virtual bool isSyncable(hkbBehaviorGraph&);
    virtual bool hasToGeneratorBeenActivatedInThisFrame() const;
    virtual bool useFromGeneratorToSyncOnly() const;
    virtual const hkbGeneratorSyncInfo& getFromGeneratorSyncInfo(hkbBehaviorGraph&);
    virtual float getTransitionDuration() const;

protected:
    void updateTimeRemaining(float, const hkbGeneratorSyncInfo&);

public:
    void updateSync(const hkbContext& context, const hkbGenerator* apSyncGenerator);

    float m_duration;
    float m_toGeneratorStartTimeFraction;
    hkFlags<FlagBits, unsigned short> m_flags;
    hkEnum<EndMode, signed char> m_endMode;
    uint8_t unknown0b3[1];
    short m_alignmentBone;
    uint8_t unknown0b6[0xa];
    hkVector4f m_fromPos;
    hkQuaternionf m_fromRot;
    hkVector4f m_toPos;
    hkQuaternionf m_toRot;
    hkVector4f m_lastPos;
    hkQuaternionf m_lastRot;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_characterPoseAtBeginningOfTransition;
    float m_timeRemaining;
    float m_timeInTransition;
    hkEnum<hkbTransitionEffect::SelfTransitionMode, signed char> m_toGeneratorSelfTranstitionMode;
    hkBool m_initializeCharacterPose;
    hkBool m_alignThisFrame;
    hkBool m_alignmentFinished;
    uint8_t unknown13c[0x4];
};

// src: PC_PDB_2019 0x141eccaf0
void hkbBlendingTransitionEffect::updateSync(const hkbContext& context, const hkbGenerator* apSyncGenerator)
{
    hkbBehaviorGraph* behaviorGraph = context.m_rootBehavior;
    if (!behaviorGraph)
        behaviorGraph = context.m_character->m_behaviorGraph;

    hkbGeneratorSyncInfo* syncInfo = &const_cast<hkbGenerator*>(apSyncGenerator)->accessSyncInfo();

    if (m_toGeneratorSelfTranstitionMode != SELF_TRANSITION_MODE_CONTINUE)
    {
        if (hasToGeneratorBeenActivatedInThisFrame())
        {
            applySelfTransitionMode(context, m_toGenerator, m_toGeneratorSelfTranstitionMode);

            if ((m_toGeneratorSelfTranstitionMode.val() & SELF_TRANSITION_MODE_MASK) != SELF_TRANSITION_MODE_CONTINUE)
            {
                if (!m_flags.anyIsSet(FLAG_SYNC))
                {
                    if (m_toGeneratorStartTimeFraction != 0.0f)
                    {
                        const hkbGeneratorSyncInfo& toSyncInfo = behaviorGraph->getSyncInfoIsCloneIffIsTransitionEffect(m_toGenerator);
                        if (toSyncInfo.m_duration != 0.0f)
                            behaviorGraph->setActiveGeneratorLocalTime(context, m_toGenerator, toSyncInfo.m_duration * m_toGeneratorStartTimeFraction);
                    }
                }
            }

            m_toGeneratorSelfTranstitionMode = SELF_TRANSITION_MODE_CONTINUE;
        }
    }

    if (m_fromGenerator == m_toGenerator)
    {
        hkString::memCpy(syncInfo, &behaviorGraph->getSyncInfoIsCloneIffIsTransitionEffect(m_fromGenerator), sizeof(hkbGeneratorSyncInfo));
        syncInfo->m_isMirrored = false;
    }
    else if (m_flags.anyIsSet(FLAG_SYNC))
    {
        if (isSyncable(*behaviorGraph))
        {
            if (useFromGeneratorToSyncOnly())
            {
                hkString::memCpy(syncInfo, &getFromGeneratorSyncInfo(*behaviorGraph), sizeof(hkbGeneratorSyncInfo));
                syncInfo->m_isMirrored = false;
                updateTimeRemaining(getTransitionDuration(), *syncInfo);
                return;
            }
            else
            {
                syncInfo->m_duration = m_timeRemaining + m_timeInTransition;

                const hkbGeneratorSyncInfo& fromSyncInfo = getFromGeneratorSyncInfo(*behaviorGraph);
                const hkbGeneratorSyncInfo* toSyncInfo = &behaviorGraph->getSyncInfoIsCloneIffIsTransitionEffect(m_toGenerator);

                syncInfo->m_isAdditive = fromSyncInfo.m_isAdditive && toSyncInfo->m_isAdditive;

                float blendFraction = 0.0f;
                float complementBlendFraction = 1.0f;
                if (syncInfo->m_duration != 0.0f)
                    blendFraction = hkMath::min2(1.0f, m_timeInTransition / syncInfo->m_duration);
                complementBlendFraction -= blendFraction;

                {
                    hkLocalArray<hkbGeneratorSyncInfo*> activeSyncInfos(2);
                    hkLocalArray<hkbGeneratorSyncInfo*> newSyncInfos(2);
                    hkLocalArray<float> activeBlendWeights(2);
                    hkLocalArray<float> newBlendWeights(2);

                    if (hasToGeneratorBeenActivatedInThisFrame())
                    {
                        activeSyncInfos.pushBack(const_cast<hkbGeneratorSyncInfo*>(&fromSyncInfo));
                        activeBlendWeights.pushBack(complementBlendFraction);
                        newSyncInfos.pushBack(const_cast<hkbGeneratorSyncInfo*>(toSyncInfo));
                        newBlendWeights.pushBack(blendFraction);
                    }
                    else
                    {
                        activeSyncInfos.pushBack(const_cast<hkbGeneratorSyncInfo*>(&fromSyncInfo));
                        activeSyncInfos.pushBack(const_cast<hkbGeneratorSyncInfo*>(toSyncInfo));
                        activeBlendWeights.pushBack(complementBlendFraction);
                        activeBlendWeights.pushBack(blendFraction);
                    }

                    hkLocalBuffer<hkbGeneratorSyncInfo*> syncInfoBuffer(16); // Q14: stack buffer allocated before the playback-speed call and freed at the end of the block, kept for the bytes (the PDB lists no such local); 2637 B with it (exact), 2513 B without it
                    hkbSyncUtils::computePlaybackSpeeds(activeSyncInfos.begin(), activeBlendWeights.begin(), activeSyncInfos.getSize(), newSyncInfos.begin(), newBlendWeights.begin(), newSyncInfos.getSize(), syncInfo);

                    if (newSyncInfos.getSize() > 0)
                    {
                        hkbGeneratorSyncInfo* newToSyncInfo = newSyncInfos[0];
                        if (newToSyncInfo->m_activeInterval.m_fraction != -1.0f)
                            behaviorGraph->setActiveGeneratorLocalTime(context, m_toGenerator, newToSyncInfo->m_localTime);
                    }
                }
            }
        }
        else
        {
            syncInfo->setUnsyncable();
        }
    }
    else
    {
        syncInfo->setUnsyncable();

        if (hasToGeneratorBeenActivatedInThisFrame())
        {
            if (m_toGeneratorStartTimeFraction != 0.0f)
            {
                const hkbGeneratorSyncInfo& toSyncInfo = behaviorGraph->getSyncInfoIsCloneIffIsTransitionEffect(m_toGenerator);
                if (toSyncInfo.m_duration != 0.0f)
                    behaviorGraph->setActiveGeneratorLocalTime(context, m_toGenerator, toSyncInfo.m_duration * m_toGeneratorStartTimeFraction);
            }
        }

        updateTimeRemaining(getTransitionDuration(), getFromGeneratorSyncInfo(*behaviorGraph));
        return;
    }

    updateTimeRemaining(getTransitionDuration(), *syncInfo);
}
