#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkbContext.h"
#include "shared/hkbEvent.h"
#include "hkbGeneratorOutput.h"
#include "shared/BSIntToType.h"
#include "shared/BSTScatterTableScrapAllocator.h"

// src: PC_PDB_2019 0x141732110 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names are ours; bytes no member names are gaps
// named by their offset)

class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbCharacter;
class hkbNodeInternalStateInfo;
class hkbNodeInfo;
struct hkbNodeChildInfo;
struct hkbSyncVariableSetup;
class ScrapHeap;
class hkbBlenderGenerator;
class hkbClipGenerator;
class hkbGenerator;
class hkbModifier;
class hkbStateMachine;
template <class T> class BSScrapArray;
template <class TLookup, class TStored, template <class, class> class TTable> class BSTHashMap;
template <class TLookup, class TStored> struct BSTDefaultScatterTable;

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 0x141b41ca0, 0x141b41d40, 0x141b41e60, 0x141b41ed0; src: PDB 1.10.155 (its member)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& arString);
    const char* QString() const;

    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (class template FixedLengthMemoryManagementPol: the buffer member; the size, 0x104 for a
// 260-character buffer)
template <class T0, unsigned int I0>
class FixedLengthMemoryManagementPol
{
public:
    T0 pMemberString[I0];
};

// src: PDB 1.10.155 (class template BSStringT: the private buffer-policy base, the members, the default constructor
// and QString; the size, 0x118 for a 260-character buffer)
template <class TChar, unsigned int N, template <class, unsigned int> class TPol>
class BSStringT : private TPol<TChar, N>
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}

    const char* QString() const { return pString ? pString : ""; }

protected:
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// src: PDB 1.10.155 (class template BSStaticStringT: the public string base and the default constructor)
template <unsigned int N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol>
{
public:
    BSStaticStringT() {}
};

// src: PC_PDB_2019 0x141b10830
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}


namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC: the eight-byte form and the one that picks it by size)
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

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the members, QKey and QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base, pNext, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members and the two GetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::EntryType EntryType;

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = &apTable[aHashValue & (uiSize - 1)];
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

    bool FindEntry(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const EntryType*& apOut) const
    {
        const EntryType* pEntry = GetAt(apTable, auiHashValue, aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            apOut = pEntry;
        return bFound;
    }

    template <class TResult>
    bool GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, TResult& aValue) const
    {
        const EntryType* pEntry = GetAt(apTable, auiHashValue, aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};


// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table and GetAtImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const { return this->GetAt(pTable, this->Hash(aKey), aKey, aValue); }
    bool FindEntryImpl(const KeyType& aKey, const typename TTraits::EntryType*& apOut) const { return this->FindEntry(pTable, this->Hash(aKey), aKey, apOut); }

private:
    typename TTraits::EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScrapScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScrapScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableScrapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and GetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
    bool FindEntry(const typename TTraits::KeyType& aKey, const typename TTraits::TableType::EntryType*& apOut) const { return this->FindEntryImpl(aKey, apOut); }
};

// src: PDB 1.10.155 (class template BSTScrapHashMap: base)
template <class TLookup, class TStored>
class BSTScrapHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, BSTDefaultScrapScatterTable<TLookup, TStored> > >
{
};

namespace BShkbUtils
{
    struct ClipGeneratorSaveData;
    struct SavedActiveTransitionInfo;
    struct SavedDirectAtModifierData;
    struct SavedIntervalTransitionInfo;
    struct SavedLayerData;
    struct SavedLookAtModifierData;
    struct SavedStateMachineData;
    struct SavedSyncClipGenData;
    struct SavedTweenerModifierData;
    struct StateRecursionData;

    // src: PDB 1.10.155 (struct, the constructors and parameter names, members at their offsets, the size, 0x14)
    struct SavedPoseMatchingGenData
    {
        SavedPoseMatchingGenData(int aiCurrentMatch, int aiBestMatch, float afTimeSinceBetterMatch, float afError, short asMode, bool abResetCurrentMatchLocalTime);
        SavedPoseMatchingGenData() : iCurrentMatch(-1), iBestMatch(-1), fTimeSinceBetterMatch(0), fError(0), sMode(0), bResetCurrentMatchLocalTime(false) {}

        int iCurrentMatch;
        int iBestMatch;
        float fTimeSinceBetterMatch;
        float fError;
        short sMode;
        bool bResetCurrentMatchLocalTime;
    };

    // src: PDB 1.10.155 (struct, the constructors, members at their offsets and the size, 0x8)
    struct SavedLayerGeneratorData
    {
        SavedLayerGeneratorData() {}

        unsigned int LayerStartIndex;
        unsigned int NumberOfLayers;
    };

    // src: PDB 1.10.155 (struct, the constructors, members at their offsets and the size, 0x10)
    struct SavedManualSelectorGeneratorData
    {
        SavedManualSelectorGeneratorData(const BSFixedString& arCurrentGeneratorName, short asCurrentGeneratorIndex, unsigned int auiActiveTransitionInfoArrayIndex, unsigned int auiNumActiveTransitions);
        SavedManualSelectorGeneratorData() : CurrentGeneratorIndex(-1), ActiveTransitionInfoArrayIndex(0), NumActiveTransitions(0) {}

        BSFixedString CurrentGeneratorName;
        short CurrentGeneratorIndex;
        unsigned short ActiveTransitionInfoArrayIndex;
        unsigned short NumActiveTransitions;
    };

    // src: PDB 1.10.155 (struct, members at their offsets and the size, 0xc)
    struct RecursionParameters
    {
        RecursionParameters(bool abUseNodeMap);

        float fBlendWeight;
        float fMotionWeight;
        unsigned short usUserData;
        unsigned char InactiveAndDepth;
        bool bUseNodeMap;
    };

    // src: PDB 1.10.155 (struct, the constructors, the reference members at their offsets and the size, 0x90)
    struct DataToLoad
    {
        DataToLoad(const DataToLoad& arDataToLoad);
        DataToLoad(const BSTScrapHashMap<BSFixedString, SavedStateMachineData>& arStateMachineData,
                   const BSTScrapHashMap<BSFixedString, ClipGeneratorSaveData>& arClipData,
                   const BSTScrapHashMap<BSFixedString, float>& arSequenceData,
                   const BSTScrapHashMap<BSFixedString, bool>& arEventDrivenModifierData,
                   const BSScrapArray<SavedActiveTransitionInfo>& arActiveTransitionDataA,
                   const BSScrapArray<SavedIntervalTransitionInfo>& arIntervalTransitionDataA,
                   const BSTScrapHashMap<BSFixedString, float>& arTimerModifierData,
                   const BSTScrapHashMap<BSFixedString, float>& arLimbIKModifierData,
                   const BSTScrapHashMap<BSFixedString, SavedLookAtModifierData>& arLookAtModifierData,
                   const BSTScrapHashMap<BSFixedString, bool>& arPassByTargetTriggerModifierData,
                   const BSTScrapHashMap<BSFixedString, SavedTweenerModifierData>& arTweenerModifierData,
                   const BSTScrapHashMap<BSFixedString, SavedSyncClipGenData>& arSyncClipGeneratorData,
                   const BSTScrapHashMap<BSFixedString, SavedPoseMatchingGenData>& arPoseMatchGeneratorData,
                   const BSTScrapHashMap<BSFixedString, SavedDirectAtModifierData>& arDirectAtModifierData,
                   const BSTScrapHashMap<BSFixedString, SavedLayerGeneratorData>& arLayerGeneratorData,
                   const BSScrapArray<SavedLayerData>& arLayerData,
                   const BSTScrapHashMap<BSFixedString, short>& arLimbCycleData,
                   const BSTScrapHashMap<BSFixedString, SavedManualSelectorGeneratorData>& arManualSelectorData);
        DataToLoad& operator=(const DataToLoad& arDataToLoad);

        const BSTScrapHashMap<BSFixedString, SavedStateMachineData>& rStateMachineData;
        const BSTScrapHashMap<BSFixedString, ClipGeneratorSaveData>& rClipData;
        const BSTScrapHashMap<BSFixedString, float>& rSequenceData;
        const BSTScrapHashMap<BSFixedString, bool>& rEventDrivenModifierData;
        const BSScrapArray<SavedActiveTransitionInfo>& rActiveTransitionDataA;
        const BSScrapArray<SavedIntervalTransitionInfo>& rIntervalTransitionDataA;
        const BSTScrapHashMap<BSFixedString, float>& rTimerModifierData;
        const BSTScrapHashMap<BSFixedString, float>& rLimbIKModifierData;
        const BSTScrapHashMap<BSFixedString, SavedLookAtModifierData>& rLookAtModifierData;
        const BSTScrapHashMap<BSFixedString, bool>& rPassByTargetTriggerModifierData;
        const BSTScrapHashMap<BSFixedString, SavedTweenerModifierData>& rTweenerModifierData;
        const BSTScrapHashMap<BSFixedString, SavedSyncClipGenData>& rSyncClipGeneratorData;
        const BSTScrapHashMap<BSFixedString, SavedPoseMatchingGenData>& rPoseMatchGeneratorData;
        const BSTScrapHashMap<BSFixedString, SavedDirectAtModifierData>& rDirectAtModifierData;
        const BSTScrapHashMap<BSFixedString, SavedLayerGeneratorData>& rLayerGeneratorData;
        const BSScrapArray<SavedLayerData>& rLayerData;
        const BSTScrapHashMap<BSFixedString, short>& rLimbCycleData;
        const BSTScrapHashMap<BSFixedString, SavedManualSelectorGeneratorData>& rManualSelectorData;
    };

    // src: PC_PDB_2019 0x141705fa0
    void CreateBehaviorPrependedName(const hkbBehaviorGraph* apBehaviorGraph, const hkStringPtr& arGeneratorName, BSStaticStringT<260>& arOutName);

    // src: PDB 1.10.155 (class, the constructors, virtual slots 1 to 5 with the operator() overload group in
    // descending slot order and the size, 0x8)
    class GraphInspectionFunctor
    {
    public:
        GraphInspectionFunctor(const GraphInspectionFunctor& arOther);
        GraphInspectionFunctor();
        GraphInspectionFunctor& operator=(const GraphInspectionFunctor& arOther);

        virtual ~GraphInspectionFunctor();
        virtual bool operator()(const hkbContext&, hkbStateMachine&, RecursionParameters&, BSScrapArray<StateRecursionData>&);
        virtual bool operator()(const hkbContext&, float, hkbClipGenerator&, RecursionParameters&);
        virtual bool operator()(const hkbContext&, hkbModifier&, RecursionParameters&);
        virtual void operator()(const hkbContext&, hkbGenerator&, RecursionParameters&);
        virtual void ActivateBlenderGeneratorChild(const hkbContext&, hkbBlenderGenerator&, const RecursionParameters&, int, RecursionParameters&);
    };
}

// src: PDB 1.10.155 (enumeration hkbNodeType; the values the code uses)
enum hkbNodeType
{
    HKB_NODE_TYPE_BLENDER_GENERATOR = 3,
    HKB_NODE_TYPE_MANUAL_SELECTOR_GENERATOR = 5,
    HKB_NODE_TYPE_LAYER_GENERATOR = 10,
    HKB_NODE_TYPE_BS_GAMEBRYO_SEQUENCE_GENERATOR = 15
};

// src: PDB 1.10.155 (class, base and virtual slots 4 to 6; the size, 0x30)
class hkbBindable : public hkReferencedObject
{
public:
    virtual void collectBindables(hkbBindableCollector& collector);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup& syncVariableSetup, hkbBehaviorGraph& rootBehavior, bool reverse);
    virtual void copyVariableToEnable(hkbSyncVariableSetup& syncVariableSetup, hkbBehaviorGraph& rootBehavior);

    unsigned char unknown010[0x20];
};

// src: PDB 1.10.155 (class, base, members, virtual slots 7 to 22 and the nested ChildrenInfo; the size, 0x50)
class hkbNode : public hkbBindable
{
public:
    enum CloneState
    {
        CLONE_STATE_DEFAULT = 0,
        CLONE_STATE_TEMPLATE = 1,
        CLONE_STATE_CLONE = 2
    };

    struct ChildrenInfo;

    virtual void activate(const hkbContext& context);
    virtual void update(const hkbContext& context, float timestep);
    virtual void handleEvent(const hkbContext& context, const hkbEvent event);
    virtual void deactivate(const hkbContext& context);
    virtual int getMaxNumChildren(int flags);
    virtual void getChildren(int flags, hkbNode::ChildrenInfo& childrenInfo);
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;
    virtual void precompute(const hkbContext& context);
    virtual hkbNode* cloneNode(hkbBehaviorGraph& rootBehavior) const;
    virtual hkReferencedObject* createInternalState();
    virtual void getInternalState(hkReferencedObject& internalState) const;
    virtual void getInternalStateUser(const hkbBehaviorGraph& rootBehavior, hkReferencedObject& internalState) const;
    virtual void setInternalState(const hkReferencedObject& internalState);
    virtual void setInternalStateUser(const hkbContext& context, const hkReferencedObject& internalState, hkPointerMap<short, hkbNodeInternalStateInfo const*, hkContainerHeapAllocator>& nodeIdToInternalStateMap);
    virtual void getActiveEvents(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeEvents) const;
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeVariables) const;

    hkbNodeType getType() const { return m_type; }

    unsigned __int64 m_userData;
    hkStringPtr m_name;
    unsigned short m_id;
    hkEnum<CloneState, signed char> m_cloneState;
    hkEnum<hkbNodeType, unsigned char> m_type;
    unsigned char unknown044[4];
    hkbNodeInfo* m_nodeInfo;
};

// src: PDB 1.10.155 (class, base, virtual slots 23 to 29; the size, 0x88)
class hkbGenerator : public hkbNode
{
public:
    virtual void generate(const hkbContext&, const hkbGeneratorOutput**, hkbGeneratorOutput&, float) const = 0;
    virtual bool canRecycleOutput() const;
    virtual void updateSync(const hkbContext& context);
    virtual void setLocalTime(const hkbContext& context, float seconds);
    virtual void startEcho(float echoDuration);
    virtual void preUpdate(const hkbContext& context, float timestep);
    virtual void computePartitionInfo(const hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>& activeChildren, const hkbContext& context);

    unsigned char unknown050[0x38];
};

// src: PDB 1.10.155 (class, base; the size, 0xe0)
class hkbBlenderGenerator : public hkbGenerator
{
public:
    virtual void generate(const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput, hkbGeneratorOutput& output, float timeOffset) const;

    unsigned char unknown088[0x58];
};

// src: PDB 1.10.155 (class, base, members, the nested Mode enumeration and the size, 0x130)
class hkaPoseMatchingUtility;
class hkbPoseMatchingGenerator : public hkbBlenderGenerator
{
public:
    enum Mode
    {
        MODE_MATCH = 0,
        MODE_PLAY = 1
    };

    hkQuaternionf m_worldFromModelRotation;
    float m_blendSpeed;
    float m_minSpeedToSwitch;
    float m_minSwitchTimeNoError;
    float m_minSwitchTimeFullError;
    int m_startPlayingEventId;
    int m_startMatchingEventId;
    short m_rootBoneIndex;
    short m_otherBoneIndex;
    short m_anotherBoneIndex;
    short m_pelvisIndex;
    // src: PDB 1.10.155 hkbPoseMatchingGenerator::staticClass
    static const hkClass& staticClass();

    hkEnum<Mode, signed char> m_mode;
    int m_currentMatch;
    int m_bestMatch;
    float m_timeSinceBetterMatch;
    float m_error;
    hkBool m_resetCurrentMatchLocalTime;
    unsigned char unknown125[3];
    hkaPoseMatchingUtility* m_poseMatchingUtility;
};

// src: PDB 1.10.155 (class, base and the size, 0xb8; the members past the base are one gap)
class hkbLayerGenerator : public hkbGenerator
{
public:
    unsigned char unknown088[0x30];
};

// src: PDB 1.10.155 (class, base and the size, 0xd0; the members past the base are one gap)
class hkbManualSelectorGenerator : public hkbGenerator
{
public:
    unsigned char unknown088[0x48];
};

// src: PDB 1.10.155 (class, base and the size, 0xb8; the members past the base are one gap)
class BGSGamebryoSequenceGenerator : public hkbGenerator
{
public:
    unsigned char unknown088[0x30];
};

namespace
{
    void ApplyLoadedPoseMatchingGeneratorData(const BSFixedString& arPrependedGeneratorName,
                                              const BSTScrapHashMap<BSFixedString, BShkbUtils::SavedPoseMatchingGenData>& arPoseMatchData,
                                              hkbPoseMatchingGenerator& arPoseMatchingToLoad);
    void ApplyLoadedGamebryoSequenceGenertorData(const hkbContext& arContext,
                                                 const BSFixedString& arPrependedGeneratorName,
                                                 const BSTScrapHashMap<BSFixedString, float>& arSequenceData,
                                                 BGSGamebryoSequenceGenerator& arSequenceGeneratorToLoad);
    void ApplyLoadedLayerGeneratorData(const hkbContext& arContext,
                                       hkbLayerGenerator& arLayerGeneratorToLoad,
                                       const BShkbUtils::SavedLayerGeneratorData& arLayerGeneratorData,
                                       const BSScrapArray<BShkbUtils::SavedLayerData>& arLayerData);
    void ApplyManualSelectorGeneratorData(const hkbContext& arContext,
                                                hkbManualSelectorGenerator& arManualSelectorGeneratorToLoad,
                                                const BShkbUtils::SavedManualSelectorGeneratorData& arManualSelectorData,
                                                const BSScrapArray<BShkbUtils::SavedActiveTransitionInfo>& arActiveTransitionDataA);

    // src: PDB 1.10.155 (class, base, members at their offsets and the size, 0x20)
    class SaveDataRestoreFunctor : public BShkbUtils::GraphInspectionFunctor
    {
    public:
        void operator()(const hkbContext& arContext, hkbGenerator& arGenerator, BShkbUtils::RecursionParameters& arRecursionParameters);

        const BShkbUtils::DataToLoad& rDataToLoadC;
        const BSTHashMap<BSFixedString, int, BSTDefaultScatterTable>& rEventToIDC;
        const unsigned char SaveVersionC;
    };

    void SaveDataRestoreFunctor::operator()(const hkbContext& arContext, hkbGenerator& arGenerator, BShkbUtils::RecursionParameters&)
{
    if (arContext.m_behavior)
    {
        BSStaticStringT<260> generatorName;
        BShkbUtils::CreateBehaviorPrependedName(arContext.m_behavior, arGenerator.m_name, generatorName);
        BSFixedString appendedGeneratorName(generatorName.QString());
        const hkbNodeType nodeType = arGenerator.getType();
        if (nodeType == HKB_NODE_TYPE_BLENDER_GENERATOR)
        {
            if (arGenerator.getClassType() == &hkbPoseMatchingGenerator::staticClass())
                ApplyLoadedPoseMatchingGeneratorData(appendedGeneratorName, rDataToLoadC.rPoseMatchGeneratorData,
                                                     static_cast<hkbPoseMatchingGenerator&>(arGenerator));
        }
        else if (nodeType == HKB_NODE_TYPE_BS_GAMEBRYO_SEQUENCE_GENERATOR)
        {
            ApplyLoadedGamebryoSequenceGenertorData(arContext, appendedGeneratorName, rDataToLoadC.rSequenceData,
                                                    static_cast<BGSGamebryoSequenceGenerator&>(arGenerator));
        }
        else if (nodeType == HKB_NODE_TYPE_LAYER_GENERATOR)
        {
            const BSTDefaultScrapScatterTable<BSFixedString, BShkbUtils::SavedLayerGeneratorData>::EntryType* pFound = nullptr;
            if (rDataToLoadC.rLayerGeneratorData.FindEntry(appendedGeneratorName, pFound))
            {
                const BSScrapArray<BShkbUtils::SavedLayerData>& rLayerData = rDataToLoadC.rLayerData;
                ApplyLoadedLayerGeneratorData(arContext, static_cast<hkbLayerGenerator&>(arGenerator),
                                              BShkbUtils::SavedLayerGeneratorData(pFound->QValue()), rLayerData);
            }
        }
        else if (nodeType == HKB_NODE_TYPE_MANUAL_SELECTOR_GENERATOR)
        {
            BShkbUtils::SavedManualSelectorGeneratorData manualSelectorData;
            if (rDataToLoadC.rManualSelectorData.GetAt(appendedGeneratorName, manualSelectorData))
                ApplyManualSelectorGeneratorData(arContext, static_cast<hkbManualSelectorGenerator&>(arGenerator), manualSelectorData,
                                                       rDataToLoadC.rActiveTransitionDataA);
        }
    }
    }
}
