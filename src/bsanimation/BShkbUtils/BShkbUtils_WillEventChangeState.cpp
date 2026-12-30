#include "f4_common.h"
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSIntToType.h"

// src: PDB 1.10.155 (operator== over two BSFixedString, the free function), with the body of the game's own copy
inline bool operator==(const BSFixedString& aLhs, const BSFixedString& aRhs)
{
    return aLhs.pData == aRhs.pData;
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: members, QKey, QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: base, pNext, QKey, QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};


namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}


namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: bases, members, HashToIndex, HashToEntry, GetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::EntryType EntryType;

    unsigned int HashToIndex(unsigned int aHash) const { return aHash & (uiSize - 1); }

    const EntryType* HashToEntry(const EntryType* apTable, unsigned int aHash) const { return &apTable[HashToIndex(aHash)]; }

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = HashToEntry(apTable, aHashValue);
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: bases, pTable, GetAtImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const unsigned int uiHash = this->Hash(aKey);
        const typename TTraits::EntryType* pEntry = this->GetAt(pTable, uiHash, aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

private:
    typename TTraits::EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: bases, GetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

class hkbBehaviorGraph;
class hkbNode;
class hkbStateMachine;
class hkbGenerator;
class hkbSymbolIdMap;
struct hkbNodeInfo;
struct hkbNodeChildInfo;
class hkbVariableBindingSet;
class hkbBehaviorGraphData;
class hkPseudoRandomGenerator;
class hkbTransitionEffect;
class hkbCondition;
class hkbGeneratorSyncInfo;
class hkbStateListener;
template <class T> class hkRefPtr;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbCharacterControllerDriver;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbDockingDriver;
class hkbCharacterSetup;
class hkbProjectData;
class hkbAnimationBindingSet;
class hkbSpatialQueryInterface;
class hkbWorld;
class hkaBoneAttachment;
class hkbEventQueue;
class hkbProjectAssetManager;
struct hkbGeneratorOutput;

// src: PDB 1.10.155 (enumeration hkbNodeType; only the enumerator this function tests)
enum hkbNodeType
{
    HKB_NODE_TYPE_STATE_MACHINE = 8
};

// src: PDB 1.10.155 (class hkbBindable: base, members; the size, 0x30)
class hkbBindable : public hkReferencedObject
{
public:
    uint8_t unknown010[0x8];
    hkArray<hkbBindable*> m_cachedBindables;  // 18
    unsigned char m_areBindablesCached;       // 28
    unsigned char m_hasEnableChanged;         // 29
    uint8_t unknown02a[0x6];
};

// src: PDB 1.10.155 (class hkbNode: base, members; the size, 0x50)
class hkbNode : public hkbBindable
{
public:
    enum CloneState
    {
    };

    unsigned __int64 m_userData;                                  // 30
    hkStringPtr m_name;                                           // 38
    unsigned short m_id;                                          // 40
    hkEnum<CloneState, signed char> m_cloneState;                 // 42
    hkEnum<hkbNodeType, unsigned char> m_type;                    // 43
    uint8_t unknown044[0x4];
    hkbNodeInfo* m_nodeInfo;                                      // 48
};

// src: PDB 1.10.155 (class hkbGenerator: base, members; the size, 0x88)
class hkbGenerator : public hkbNode
{
public:
    uint8_t unknown050[0x28];
    hkbGeneratorSyncInfo* m_syncInfo;  // 78
    signed char m_pad[4];              // 80
    uint8_t unknown084[0x4];
};

// src: PDB 1.10.155 (class hkbSymbolIdMap: base, members, the virtual functions getExternal and getInternal; the size, 0x30)
class hkbSymbolIdMap : public hkReferencedObject
{
public:
    virtual ~hkbSymbolIdMap();
    virtual int getExternal(int aInternal) const;
    virtual int getInternal(int external) const;

    hkArray<int> m_internalToExternalMap;                               // 10
    hkPointerMap<int, int> m_externalToInternalMap;                     // 20
};

// src: PDB 1.10.155 (struct hkbNodeInfo: members; the size, 0x40)
struct hkbNodeInfo
{
    hkbNode* m_nodeTemplate;                              // 00
    hkbNode* m_nodeClone;                                 // 08
    hkbBehaviorGraph* m_behavior;                         // 10
    hkbNode* m_rootwardmostParentClone;                   // 18
    hkbNode* m_parentClone;                               // 20
    hkArray<hkbNodeChildInfo> m_activeChildren;           // 28
    short m_index;                                        // 38
    unsigned char m_numParents;                           // 3a
    unsigned char m_countParents;                         // 3b
    signed char m_flags_m_storage;                               // 3c
    uint8_t unknown03d[0x3];
};

// src: PDB 1.10.155 (class hkbStateMachine: its nested types, members and getStateIndex; the size, 0x148)
class hkbStateMachine : public hkbGenerator
{
public:
    struct TimeInterval
    {
        int m_enterEventId;    // 00
        int m_exitEventId;     // 04
        float m_enterTime;     // 08
        float m_exitTime;      // 0c
    };

    struct TransitionInfoReference
    {
        short m_fromStateIndex;        // 00
        short m_transitionIndex;       // 02
        short m_stateMachineId;        // 04
    };

    class TransitionInfo
    {
    public:
        enum TransitionFlags
        {
            FLAG_DISABLED = 0x20
        };

        TimeInterval m_triggerInterval;                                // 00
        TimeInterval m_initiateInterval;                               // 10
        hkbTransitionEffect* m_transition;                             // 20
        hkbCondition* m_condition;                                     // 28
        int m_eventId;                                                 // 30
        int m_toStateId;                                               // 34
        int m_fromNestedStateId;                                       // 38
        int m_toNestedStateId;                                         // 3c
        short m_priority;                                              // 40
        hkFlags<TransitionFlags, short> m_flags;                       // 42
        uint8_t unknown044[0x4];
    };

    class TransitionInfoArray : public hkReferencedObject
    {
    public:
        hkArray<TransitionInfo> m_transitions;  // 10
        unsigned char m_hasEventlessTransitions;       // 20
        unsigned char m_hasTimeBoundedTransitions;     // 21
        uint8_t unknown022[0x6];
    };

    struct ProspectiveTransitionInfo
    {
        TransitionInfoReference m_transitionInfoReference;          // 00
        TransitionInfoReference m_transitionInfoReferenceForTE;     // 06
        int m_toStateId;                                            // 0c
    };

    struct ActiveTransitionInfo
    {
        hkbTransitionEffect* m_transitionEffect;                            // 00
        void* m_transitionEffectInternalStateInfo;                          // 08
        TransitionInfoReference m_transitionInfoReference;                  // 10
        TransitionInfoReference m_transitionInfoReferenceForTE;             // 16
        int m_fromStateId;                                                  // 1c
        int m_toStateId;                                                    // 20
        unsigned char m_isReturnToPreviousState;                            // 24
        uint8_t unknown025[0x3];
    };

    struct DelayedTransitionInfo
    {
        ProspectiveTransitionInfo m_delayedTransition;          // 00
        float m_timeDelayed;                                    // 10
        unsigned char m_isDelayedTransitionReturnToPreviousState;  // 14
        unsigned char m_wasInAbutRangeLastFrame;                // 15
        uint8_t unknown016[0x2];
    };

    class EventPropertyArray;

    class StateInfo : public hkbBindable
    {
    public:
        uint8_t unknown030[0x10];
        hkRefPtr<EventPropertyArray> m_enterNotifyEvents;   // 40
        hkRefPtr<EventPropertyArray> m_exitNotifyEvents;    // 48
        hkRefPtr<TransitionInfoArray> m_transitions;        // 50
        hkRefPtr<hkbGenerator> m_generator;                 // 58
        hkStringPtr m_name;                                 // 60
        int m_stateId;                                      // 68
        float m_probability;                                // 6c
        unsigned char m_enable;                             // 70
        unsigned char m_hasEventlessTransitions;            // 71
        uint8_t unknown072[0x6];
    };

    int getStateIndex(int stateId) const;
    int getCurrentStateId() const;

    // src: PDB 1.10.155 0x14170fd90 (getCurrentStateId), with the body of the game's own copy
    int getCurrentStateId(bool roundUp) const
    {
        if (m_activeTransitions.getSize() > 0)
        {
            const ActiveTransitionInfo& rActiveTransition = m_activeTransitions[m_activeTransitions.getSize() - 1];
            return roundUp ? rActiveTransition.m_toStateId : rActiveTransition.m_fromStateId;
        }
        return m_currentStateId;
    }

    // src: PDB 1.10.155 0x14170ffe0 (getTransitionsFromAnyState), with the body of the game's own copy
    hkArray<TransitionInfo>* getTransitionsFromAnyState() const { if (!m_wildcardTransitions) return 0; return &m_wildcardTransitions->m_transitions; }

    uint8_t unknown088[0x38];
    int m_currentStateId;                                            // c0
    uint8_t unknown0c4[0xc];
    hkArray<StateInfo*> m_states;                                    // d0
    TransitionInfoArray* m_wildcardTransitions;                      // e0
    hkPointerMap<int, int>* m_stateIdToIndexMap;                     // e8
    hkArray<ActiveTransitionInfo> m_activeTransitions;               // f0
    hkArray<unsigned char> m_transitionFlags;                        // 100
    hkArray<unsigned char> m_wildcardTransitionFlags;                // 110
    hkArray<DelayedTransitionInfo> m_delayedTransitions;             // 120
    uint8_t unknown130[0x18];
};

// src: PDB 1.10.155 (class hkbBehaviorGraph: base, its nested types, members and getGlobalTransitionData; the size, 0x1b0)
class hkbBehaviorGraph : public hkbGenerator
{
public:
    struct StateMachineInfo
    {
        hkbStateMachine* m_stateMachineTemplate;                                   // 00
        hkbBehaviorGraph* m_behaviorTemplate;                                      // 08
        hkArray<short>* m_eventlessGlobalTransitions;                              // 10
        hkPointerMap<int, short>* m_eventToGlobalTransitionMap;                    // 18
        hkArray<int>* m_childStateMachineInfoIndices;                              // 20
        int m_parentStateMachineInfoIndex;                                         // 28
        int m_stateIndexInParent;                                                  // 2c
    };

    class GlobalTransitionData : public hkReferencedObject
    {
    public:
        hkArray<StateMachineInfo> m_stateMachineInfos;                                  // 10
        hkArray<int> m_eventlessGlobalTransitionStateMachineIndices;                    // 20
        hkPointerMap<hkbStateMachine*, int> m_stateMachineTemplateToIndexMap;           // 30
        hkPointerMap<int, hkArray<int>*> m_eventToStateMachineInfoIndices;              // 40
        hkPointerMap<unsigned short, hkbStateMachine*> m_idToStateMachineTemplateMap;   // 50
    };

    const GlobalTransitionData* getGlobalTransitionData() const;

    uint8_t unknown088[0x8];
    hkArray<unsigned short> m_uniqueIdPool;                              // 90
    hkPointerMap<unsigned short, hkbStateMachine*>* m_idToStateMachineTemplateMap;  // a0
    hkArray<int> m_mirroredExternalIdMap;                                // a8
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;                    // b8
    hkRefPtr<hkbGenerator> m_rootGenerator;                              // c0
    hkRefPtr<hkbBehaviorGraphData> m_data;                               // c8
    hkRefPtr<hkbBehaviorGraph> m_template;                               // d0
    hkbGenerator* m_rootGeneratorClone;                                  // d8
    hkArray<hkbNodeInfo*>* m_activeNodes;                                // e0
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;               // e8
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;                               // f0
    uint8_t unknown0f8[0xb8];
};

// src: PDB 1.10.155 (class hkbCharacter: base, members; the size, 0xd8)
class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter*> m_nearbyCharacters;                    // 10
    unsigned __int64 m_userData;                                  // 20
    short m_currentLod;                                           // 28
    short m_numTracksInLod;                                       // 2a
    uint8_t unknown02c[0x4];
    hkbGeneratorOutput* m_generatorOutput;                        // 30
    hkStringPtr m_name;                                           // 38
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;                   // 40
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;             // 48
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;  // 50
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;                     // 58
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;                     // 60
    hkRefPtr<hkbDockingDriver> m_dockingDriver;                   // 68
    hkRefPtr<hkReferencedObject> m_aiControlDriver;               // 70
    hkRefPtr<hkbCharacterSetup> m_setup;                          // 78
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;                   // 80
    hkRefPtr<hkbProjectData> m_projectData;                       // 88
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;       // 90
    hkbSpatialQueryInterface* m_spatialQueryInterface;            // 98
    hkbWorld* m_world;                                            // a0
    hkArray<hkaBoneAttachment*> m_boneAttachments;                // a8
    hkbEventQueue* m_eventQueue;                                  // b8
    void* m_characterLuaState;                                    // c0
    hkbProjectAssetManager* m_assetManager;                       // c8
    int m_capabilities;                                           // d0
    int m_effectiveCapabilities;                                  // d4
};

namespace BShkbUtils
{
    // src: PC_PDB_2019 0x141704c80
    bool WillEventChangeState(const hkbCharacter& arCharacter, const BSTHashMap<BSFixedString, int, BSTDefaultScatterTable>& arEventMapC, const BSFixedString& arEventName)
    {
        hkbBehaviorGraph* pBehaviorGraph = arCharacter.m_behaviorGraph.val();
        bool bWillChangeState = false;
        int iEventId;
        if (arEventMapC.GetAt(arEventName, iEventId) && pBehaviorGraph)
        {
            const hkbBehaviorGraph::GlobalTransitionData* pGlobalTransitionData = pBehaviorGraph->getGlobalTransitionData();
            if (pGlobalTransitionData)
            {
                hkArray<int>* pStateMachineInfoIndices = 0;
                if (pGlobalTransitionData->m_eventToStateMachineInfoIndices.get(iEventId, &pStateMachineInfoIndices) == HK_SUCCESS)
                {
                    for (int iInfoIndex = 0; iInfoIndex < pStateMachineInfoIndices->getSize(); ++iInfoIndex)
                    {
                        if (bWillChangeState)
                            break;
                        const hkbBehaviorGraph::StateMachineInfo& rStateMachineInfo = pGlobalTransitionData->m_stateMachineInfos[(*pStateMachineInfoIndices)[iInfoIndex]];
                        const short sGlobalTransitionIndex = rStateMachineInfo.m_eventToGlobalTransitionMap ? rStateMachineInfo.m_eventToGlobalTransitionMap->getWithDefault(iEventId, -1) : static_cast<short>(-1);
                        if (rStateMachineInfo.m_stateMachineTemplate && rStateMachineInfo.m_stateMachineTemplate->getTransitionsFromAnyState() && sGlobalTransitionIndex >= 0 && sGlobalTransitionIndex < rStateMachineInfo.m_stateMachineTemplate->getTransitionsFromAnyState()->getSize())
                        {
                            bWillChangeState = !(*rStateMachineInfo.m_stateMachineTemplate->getTransitionsFromAnyState())[sGlobalTransitionIndex].m_flags.anyIsSet(hkbStateMachine::TransitionInfo::FLAG_DISABLED);
                        }
                    }
                }
            }

            if (!bWillChangeState)
            {
            for (hkbNodeInfo* pNodeInfo : *pBehaviorGraph->m_activeNodes)
            {
                if (!pNodeInfo)
                    continue;
                hkbNode* pNodeClone = pNodeInfo->m_nodeClone;
                if (!pNodeClone || pNodeClone->m_type != HKB_NODE_TYPE_STATE_MACHINE)
                    continue;

                const hkbStateMachine* pStateMachine = static_cast<const hkbStateMachine*>(pNodeClone);
                const int iCurrentEventId = pNodeInfo->m_behavior && pNodeInfo->m_behavior->m_eventIdMap.val() ? pNodeInfo->m_behavior->m_eventIdMap.val()->getInternal(iEventId) : iEventId;
                if (iCurrentEventId == -1)
                    continue;

                const int iCurrentStateId = pStateMachine->getCurrentStateId(false);
                const int iStateIndex = pStateMachine->getStateIndex(iCurrentStateId);
                if (iStateIndex >= 0 && iStateIndex < pStateMachine->m_states.getSize())
                {
                    const hkbStateMachine::StateInfo* pStateInfo = pStateMachine->m_states[iStateIndex];
                    for (int iTransitionIndex = 0; iTransitionIndex < (!pStateInfo->m_transitions.val() ? 0 : pStateInfo->m_transitions.val()->m_transitions.getSize()) && !bWillChangeState; ++iTransitionIndex)
                    {
                        const hkbStateMachine::TransitionInfo& rTransition = pStateInfo->m_transitions.val()->m_transitions[iTransitionIndex];
                        bWillChangeState = !rTransition.m_flags.anyIsSet(hkbStateMachine::TransitionInfo::FLAG_DISABLED) && rTransition.m_eventId == iCurrentEventId;
                    }
                }

                hkArray<hkbStateMachine::TransitionInfo>* pWildcardTransitions = pStateMachine->getTransitionsFromAnyState();
                const int iWildcardTransitionCount = pWildcardTransitions ? pWildcardTransitions->getSize() : 0;
                for (int iWildcardIndex = 0; iWildcardIndex < iWildcardTransitionCount; ++iWildcardIndex)
                {
                    if (bWillChangeState)
                        break;
                    bWillChangeState = !(*pWildcardTransitions)[iWildcardIndex].m_flags.anyIsSet(hkbStateMachine::TransitionInfo::FLAG_DISABLED) && (*pWildcardTransitions)[iWildcardIndex].m_eventId == iCurrentEventId;
                }
                if (bWillChangeState)
                    break;
            }
            }
        }
        return bWillChangeState;
    }
}
