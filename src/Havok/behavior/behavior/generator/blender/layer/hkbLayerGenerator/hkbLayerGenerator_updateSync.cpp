#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkbContext.h"

class hkbBehaviorGraph;
class hkbLayer;
class hkbGenerator;

// Havok's stack-backed array (hkLocalArray.h): the storage comes from the
// memory router's LIFO stack and falls back to the heap when it grows.
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
        {
            hkArray<T>::clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

// Synchronisation data of a generator: sync points, duration, playback speed
// and the flags the layer generator combines over its children.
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

    static void* operator new(hk_size_t nbytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes);
    }
    static void operator delete(void* p, hk_size_t nbytes)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, (int)nbytes);
    }

    SyncPoint m_syncPoints[16];      // 0x00
    float m_duration;               // 0x80
    float m_localTime;              // 0x84
    float m_playbackSpeed;          // 0x88
    char m_numSyncPoints;           // 0x8C
    hkBool m_isCyclic;              // 0x8D
    hkBool m_isMirrored;            // 0x8E
    hkBool m_isAdditive;            // 0x8F
    ActiveInterval m_activeInterval; // 0x90
    float m_nativePlaybackSpeed;    // 0xA4
};

class hkbBehaviorGraph
{
public:
    hkbNode* getNodeClone(hkbNode* node) const;
    void setActiveGeneratorLocalTime(const hkbContext& context, hkbGenerator* generator, float localTime);
};

class hkbSyncUtils
{
public:
    static void computePlaybackSpeeds(hkbGeneratorSyncInfo** activeSyncInfos, float* activeBlendWeights,
                                      int numActiveSyncInfos, hkbGeneratorSyncInfo** newSyncInfos,
                                      float* newBlendWeights, int numNewSyncInfos,
                                      hkbGeneratorSyncInfo* parentSyncInfo);
};

class hkbCharacter
{
public:
    char m_pad00[0x80];
    hkbBehaviorGraph* m_behaviorGraph;  // 0x80
};

class hkbNode
{
public:
    virtual ~hkbNode();
    char m_base[0x70];
};

class hkbGenerator : public hkbNode
{
public:
    hkbGeneratorSyncInfo* m_syncInfo;  // 0x78
    char m_pad84[4];
};

class hkbGeneratorThisView : public hkbNode
{
public:
    hkbGeneratorSyncInfo* volatile m_syncInfo;  // 0x78
    char m_pad84[4];
};

class hkbLayer
{
public:
    hkbGenerator* getGenerator() const { return m_generator; }

    char m_base[0x30];
    hkbGenerator* m_generator;  // 0x30
};

class hkbLayerGenerator : public hkbGenerator
{
public:
    enum LayerFlagBits
    {
        FLAG_SYNC = 1
    };

    struct LayerInternalState
    {
        float m_weight;             // 0x0
        float m_timeElapsed;        // 0x4
        float m_onFraction;         // 0x8
        signed char m_fadingState;  // 0xC
        hkBool m_useMotion;          // 0xD
        hkBool m_syncNextFrame;      // 0xE
        hkBool m_isActive;           // 0xF
    };

    virtual void updateSync(const hkbContext& context);

    hkArray<hkbLayer*, hkContainerHeapAllocator> m_layers;                       // 0x88
    __int16 m_indexOfSyncMasterChild;                                            // 0x98
    hkFlags<LayerFlagBits, unsigned short> m_flags;                              // 0x9A
    int m_numActiveLayers;                                                      // 0x9C
    hkArray<LayerInternalState, hkContainerHeapAllocator> m_layerInternalStates;  // 0xA0
    hkBool m_initSync;                                                          // 0xB0
};

// src: PC_PDB_2019 0x141eeafc0
void hkbLayerGenerator::updateSync(const hkbContext& context)
{
    hkbBehaviorGraph* rootBehavior = context.m_rootBehavior;
    if (rootBehavior == 0)
    {
        rootBehavior = context.m_character->m_behaviorGraph;
    }

    hkbGeneratorThisView* thisView = (hkbGeneratorThisView*)this;
    if (m_syncInfo == 0)
    {
        thisView->m_syncInfo = new hkbGeneratorSyncInfo;
    }

    hkbGeneratorSyncInfo* syncInfo = thisView->m_syncInfo;
    const bool syncAll = (m_flags.get() & FLAG_SYNC) != 0;

    hkLocalArray<hkbGenerator*> activeGenerators(m_numActiveLayers);
    hkLocalArray<hkbGenerator*> newGenerators(m_numActiveLayers);
    hkLocalArray<hkbGeneratorSyncInfo*> activeSyncInfos(m_numActiveLayers);
    hkLocalArray<hkbGeneratorSyncInfo*> newSyncInfos(m_numActiveLayers);
    hkLocalArray<float> activeBlendWeights(m_numActiveLayers);
    hkLocalArray<float> newBlendWeights(m_numActiveLayers);

    syncInfo->m_isCyclic = true;
    syncInfo->m_isAdditive = true;

    for (int i = 0; i < m_layers.getSize(); i++)
    {
        if (m_layerInternalStates[i].m_isActive != false)  // Q14: hkBool operator!= spelling; the plain operator bool test swaps base/index in the address
        {
            hkbGenerator* node = static_cast<hkbGenerator*>(rootBehavior->getNodeClone(m_layers[i]->getGenerator()));
            if (node->m_syncInfo == 0)
            {
                node->m_syncInfo = new hkbGeneratorSyncInfo;
            }
            hkbGeneratorSyncInfo* nodeSyncInfo = node->m_syncInfo;

            if (!nodeSyncInfo->m_isCyclic)
            {
                syncInfo->m_isCyclic = false;
            }
            if (!nodeSyncInfo->m_isAdditive)
            {
                syncInfo->m_isAdditive = false;
            }

            if (nodeSyncInfo->m_duration != 0.0f)
            {
                float blendWeight = 0.0f;
                if (m_indexOfSyncMasterChild != -1)
                {
                    if (i == m_indexOfSyncMasterChild)
                    {
                        blendWeight = 1.0f;
                    }
                    else
                    {
                        blendWeight = 0.0f;
                    }
                }
                else if (!nodeSyncInfo->m_isAdditive)
                {
                    blendWeight = m_layerInternalStates[i].m_weight;
                }

                if (m_layerInternalStates[i].m_syncNextFrame != false)  // Q14: as above
                {
                    newGenerators.pushBack(m_layers[i]->m_generator);
                    newSyncInfos.pushBack(nodeSyncInfo);
                    newBlendWeights.pushBack(blendWeight);
                    m_layerInternalStates[i].m_syncNextFrame = false;
                }
                else
                {
                    activeGenerators.pushBack(m_layers[i]->m_generator);
                    activeSyncInfos.pushBack(nodeSyncInfo);
                    activeBlendWeights.pushBack(blendWeight);
                }
            }
        }
    }

    if (syncAll)
    {
        hkbSyncUtils::computePlaybackSpeeds(activeSyncInfos.begin(), activeBlendWeights.begin(),
                                           activeSyncInfos.getSize(), newSyncInfos.begin(),
                                           newBlendWeights.begin(), newSyncInfos.getSize(), syncInfo);
        for (int j = 0; j < newGenerators.getSize(); j++)
        {
            if (newSyncInfos[j]->m_activeInterval.m_fraction != -1.0f)
            {
                rootBehavior->setActiveGeneratorLocalTime(context, newGenerators[j],
                                                         newSyncInfos[j]->m_localTime);
            }
        }
    }
    else
    {
        syncInfo->m_numSyncPoints = 0;
        syncInfo->m_duration = 0.0f;
        syncInfo->m_localTime = 0.0f;
        syncInfo->m_playbackSpeed = 1.0f;
        syncInfo->m_nativePlaybackSpeed = 1.0f;
        syncInfo->m_activeInterval.m_fraction = -1.0f;
    }
}
