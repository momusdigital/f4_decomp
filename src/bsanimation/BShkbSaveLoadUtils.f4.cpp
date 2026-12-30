// Functions of bsanimation/BShkbSaveLoadUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include <new>
#include "shared/BSIntToType.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "BSScrapArray.h"
#include "hkbContext.h"
#include "shared/hkbEvent.h"
#include "hkbGeneratorOutput.h"
#include "shared/BSTScatterTableScrapAllocator.h"
#include "shared/BSStaticStringT.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/ScrapHeap.h"

// @f4 0x14172faa0  bsanimation/BShkbSaveLoadUtils.cpp:1099
namespace ns_ValidateTransitionIndex {
namespace BSStringPool { struct Entry; }
class BSFixedString
{
public:
    BSStringPool::Entry* pData;
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned __int64, unsigned int); }

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const Key& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(aKey.pData), 0);
        return uiCRC;
    }
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHashValue,
                            const typename Traits::key_type& aKey) const
    {
        const entry_type* pResult = 0;
        if (apTable)
        {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pResult;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
protected:
    bool GetAtImpl(const typename Traits::key_type& aKey, typename Traits::value_type& arValue) const
    {
        const typename Traits::entry_type* pEntry = this->GetAt(pTable, this->Hash(aKey), aKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    typename Traits::entry_type* pTable;
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapTraits<Key, Value, Table<Key, Value> >, public Table<Key, Value>
{
public:
    bool GetAt(const Key& aKey, Value& arValue) const { return this->GetAtImpl(aKey, arValue); }
};

class hkbStateMachine
{
public:
    struct TimeInterval
    {
        unsigned int uiUnknown00, uiUnknown04, uiUnknown08, uiUnknown0C;
    };

    class TransitionInfo
    {
    public:
        TimeInterval unknown00, unknown10;
        void* pUnknown20;
        void* pUnknown28;
        int iEventID, iToStateID;
        unsigned int uiUnknown38, uiUnknown3C, uiUnknown40;
    };
};

class hkbBehaviorGraph
{
public:
    struct StateMachineInfo
    {
        void* pUnknown00;
        hkbBehaviorGraph* pBehavior;
        void* pUnknown10;
        void* pUnknown18;
        void* pUnknown20;
        int iUnknown28, iUnknown2C;
    };

    class GlobalTransitionData : public hkReferencedObject
    {
    public:
        hkArray<StateMachineInfo> machineInfoA;
        hkArray<int> unknown20;
        hkPointerMap<hkbStateMachine*, int> machineIndexMap;
    };

    const GlobalTransitionData* getGlobalTransitionData() const;
};

class BSBehaviorGraphSwapSingleton
{
public:
    int GetInternalEventID(const hkbBehaviorGraph&, hkbBehaviorGraph&, int);
};

extern BSBehaviorGraphSwapSingleton* BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton;  // pinstanceS

namespace
{
// src: PC_PDB_2019 0x14172faa0
void ValidateTransitionIndex(const hkbBehaviorGraph& arRootBehaviorC,
    hkbStateMachine& arStateMachineTemplate,
    const hkArray<hkbStateMachine::TransitionInfo>& arTransitionInfoAC,
    const BSFixedString& arEventNameC, int aToStateID,
    const BSTHashMap<BSFixedString, int>& arEventToID, short& arTransitionIndex)
{
    const hkbBehaviorGraph::GlobalTransitionData* transitionData = arRootBehaviorC.getGlobalTransitionData();
    if (!transitionData)
        return;
    hkRefPtr<const hkbBehaviorGraph::GlobalTransitionData> data = transitionData;
    int eventID;
    if (!arEventToID.GetAt(arEventNameC, eventID))
        return;

    int index = data->machineIndexMap.getWithDefault(&arStateMachineTemplate, -1);
    if (index >= 0 && index < data->machineInfoA.getSize())
    {
        hkbBehaviorGraph* behavior = data->machineInfoA[index].pBehavior;
        if (behavior)
            eventID = BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton->GetInternalEventID(arRootBehaviorC, *behavior, eventID);
    }

    if (eventID == -1 || (arTransitionIndex >= 0 && arTransitionIndex < arTransitionInfoAC.getSize()
        && arTransitionInfoAC[arTransitionIndex].iEventID == eventID))
        return;

    bool found = false;
    for (unsigned short i = 0; i < arTransitionInfoAC.getSize() && !found; ++i)
    {
        if (arTransitionInfoAC[i].iEventID == eventID)
        {
            arTransitionIndex = i;
            found = aToStateID == arTransitionInfoAC[i].iToStateID;
        }
    }
}
}
}   // namespace ns_ValidateTransitionIndex

// @f4 0x141730000  bsanimation/BShkbSaveLoadUtils.cpp:1249
namespace ns_ApplyLoadedPoseMatchingGeneratorData {
// src: PC_PDB_2019 0x141730000 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names are ours; bytes with no member names are gaps
// named by their offset)

class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbCharacter;
class hkbNodeInternalStateInfo;
class hkbNodeInfo;
struct hkbNodeChildInfo;
struct hkbSyncVariableSetup;
class ScrapHeap;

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

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const { return this->GetAt(pTable, this->Hash(aKey), aKey, aValue); }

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
};

// src: PDB 1.10.155 (class template BSTScrapHashMap: base)
template <class TLookup, class TStored>
class BSTScrapHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, BSTDefaultScrapScatterTable<TLookup, TStored> > >
{
};

namespace BShkbUtils
{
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
    hkEnum<Mode, signed char> m_mode;
    int m_currentMatch;
    int m_bestMatch;
    float m_timeSinceBetterMatch;
    float m_error;
    hkBool m_resetCurrentMatchLocalTime;
    unsigned char unknown125[3];
    hkaPoseMatchingUtility* m_poseMatchingUtility;
};

// src: PDB 1.10.155 (class, base, the default constructor and members; the size, 0x28)
class hkbPoseMatchingGeneratorInternalState : public hkReferencedObject
{
public:
    hkbPoseMatchingGeneratorInternalState() {}

    int m_currentMatch;
    int m_bestMatch;
    float m_timeSinceBetterMatch;
    float m_error;
    hkBool m_resetCurrentMatchLocalTime;
};

namespace
{
    void ApplyLoadedPoseMatchingGeneratorData(const BSFixedString& arPrependedGeneratorName,
                                              const BSTScrapHashMap<BSFixedString, BShkbUtils::SavedPoseMatchingGenData>& arPoseMatchData,
                                              hkbPoseMatchingGenerator& arPoseMatchingToLoad)
    {
        BShkbUtils::SavedPoseMatchingGenData saveData;
        if (arPoseMatchData.GetAt(arPrependedGeneratorName, saveData))
        {
            arPoseMatchingToLoad.m_mode = static_cast<hkbPoseMatchingGenerator::Mode>(saveData.sMode);
            hkbPoseMatchingGeneratorInternalState internalState;
            internalState.m_bestMatch = saveData.iBestMatch;
            internalState.m_currentMatch = saveData.iCurrentMatch;
            internalState.m_timeSinceBetterMatch = saveData.fTimeSinceBetterMatch;
            internalState.m_error = saveData.fError;
            internalState.m_resetCurrentMatchLocalTime = saveData.bResetCurrentMatchLocalTime;
            arPoseMatchingToLoad.setInternalState(internalState);
        }
    }
}
}   // namespace ns_ApplyLoadedPoseMatchingGeneratorData

// @f4 0x141732390  bsanimation/BShkbSaveLoadUtils.cpp:765
namespace ns_SaveDataRestoreFunctor_operator_call_hkbModifier {
class BSFixedString {
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    const char* data;
};

extern "C" const char str_empty[];

// A text read back from the save file into a local buffer.
struct SaveText {
    char buffer[260];
    char* data;
    uint32_t length;
    SaveText() : data(0), length(0) {}
    const char* c_str() const { return data ? data : str_empty; }
};

// The name pointer of a setting; the low bit is a flag.
struct hkStringPtr {
    uint64_t m_stringAndFlag;
    const char* Get() const { return (const char*)(m_stringAndFlag & ~(uint64_t)1); }
};

struct Block48 {
    __m128 rows[3];
};

struct Tracks {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    int16_t blockOffset;    // 14
};

struct hkbGeneratorOutput {
    Tracks* header;
};

class hkbBehaviorGraph;
struct hkbCharacter {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_nearbyCharacters_m_data;
    uint64_t unk18;
    uint64_t m_userData;
    uint64_t unk28;
    hkbGeneratorOutput* blocks;       // 30
    uint64_t m_name;
    uint64_t m_ragdollDriver;
    uint64_t m_ragdollInterface;
    uint64_t m_characterControllerDriver;
    uint64_t m_footIkDriver;
    uint64_t m_handIkDriver;
    uint64_t m_dockingDriver;
    uint64_t m_aiControlDriver;
    uint64_t m_setup;
    hkbBehaviorGraph* defaultTarget;    // 80
};

struct hkbContext {
    hkbCharacter* owner;    // 00
    hkbBehaviorGraph* m_rootBehavior;           // 08
    hkbBehaviorGraph* m_behavior;         // 10
};

struct hkbNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_variableBindingSet;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_userData;
    hkStringPtr m_name;       // 38
    uint8_t unk40;
    uint8_t unk41;
    uint8_t m_cloneState;
    uint8_t m_type;           // 43
    uint32_t unk44;
};

struct BoolItem : hkbNode {
    uint64_t unk0x48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint8_t unk68;
    uint8_t value;          // 69
};

struct ColorItem : hkbNode {
    uint64_t unk0x48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint8_t enabled;        // c0
    float unkc4;
    float unkc8;
    uint8_t unkcc[1];
    float unkd0;
    Block48 blockE0;
    Block48 block110;
    __m128 block140;
    uint8_t unk150;
};

struct FloatItem : hkbNode {
    uint64_t unk48;
    uint64_t unk50;
    uint32_t unk58;
    float value;            // 5c
};

struct BSLookAtModifierBoneData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint32_t m_currentOffsetFwd;
    uint32_t m_currentOffsetVert;
    uint64_t unk208;
};

struct ListItem : hkbNode {
    uint64_t unk0x48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    BSLookAtModifierBoneData* listA;       // 270
    int32_t listACount;     // 278
    uint32_t unk27c;
    BSLookAtModifierBoneData* listB;       // 280
    int32_t listBCount;     // 288
    uint32_t unk28c;
    uint64_t unk0x290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint32_t unk2f8;
    uint8_t unk2fc;
    uint8_t flagA;          // 2fd
    uint8_t flagB;          // 2fe
    uint8_t flagC;          // 2ff
    float amount[1];        // 300
    uint8_t flagD;          // 304
};

struct ByteItem : hkbNode {
    uint64_t unk0x48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint8_t value;          // a0
};

struct ShortItem : hkbNode {
    uint64_t unk0x48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint16_t value;         // a0
};

struct TimeItem : hkbNode {
    uint64_t unk0x48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint32_t unk70;
    float value;            // 74
};

struct MatrixItem : hkbNode {
    uint64_t unk0x48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    float unk80;
    Block48 block90;
    float unkc0;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* result, const void* key, uint32_t seed);
void BShkbUtils_CreateBehaviorPrependedName(void* saveData, hkStringPtr* name, SaveText* out);
void hkbBehaviorGraph_requestUpdateActiveNodes(void* target, hkbContext* context, hkbNode* item, bool notify);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);

struct SavedLookAtModifierBoneData {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t fCurrentGain;
    uint32_t fDefaultOffsetFwd;
    uint32_t fDefaultOffsetVert;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint32_t unk6c;
    uint32_t unk70;
    uint32_t unk74;
    uint32_t unk78;
    uint32_t unk7c;
    uint32_t unk80;
    uint32_t unk84;
    uint32_t unk88;
    uint32_t fCustomOffsetFwd;
    uint32_t fCustomOffsetVert;
    uint32_t unk94;
    uint32_t unk98;
    uint32_t unk9c;
    uint32_t unka0;
    uint32_t unka4;
    uint32_t unka8;
    uint32_t unkac;
    uint32_t unkb0;
    uint32_t unkb4;
    uint32_t unkb8;
    uint32_t unkbc;
    uint32_t unkc0;
    uint32_t unkc4;
    uint32_t unkc8;
    uint32_t unkcc;
    uint32_t unkd0;
    uint32_t unkd4;
    uint32_t unkd8;
    uint32_t unkdc;
    uint32_t unke0;
    uint32_t unke4;
    uint32_t unke8;
    uint32_t unkec;
    uint32_t unkf0;
    uint32_t fCurrentOffsetFwd;
    uint32_t fCurrentOffsetVert;
};

struct BSScrapArrayAllocator {
    ScrapHeap* owner;
    SavedLookAtModifierBoneData* data;
    uint32_t capacity;
};

void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);

struct SavedList : BSScrapArrayAllocator, BSTArrayBase {
    SavedList() { owner = 0; data = 0; capacity = 0; BSTArrayBase_ctor(this); }
    ~SavedList()
    {
        if (data) {
            BSScrapArrayAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    SavedList& operator=(const SavedList& other);
    SavedLookAtModifierBoneData& operator[](uint32_t index) { return data[index]; }
};

void BSTArray_CopyTo_BShkbUtils(const SavedList* source, SavedList* dest);

inline SavedList& SavedList::operator=(const SavedList& other)
{
    BSTArray_CopyTo_BShkbUtils(&other, this);
    return *this;
}

struct SavedLists {
    uint8_t flagA;
    uint8_t flagB;
    uint8_t flagC;
    float amount;
    uint8_t flagD;
    SavedList listA;
    SavedList listB;
    SavedLists() : flagA(0), flagB(0), flagC(0), amount(0.0f), flagD(0) {}
};

void CopyToLookAtModifierBoneData(SavedLookAtModifierBoneData* source, BSLookAtModifierBoneData* dest);

struct SavedColor {
    uint8_t enabled;
    float unk04;
    float unk08;
    uint8_t unk0c;
    float unk10;
    float block14[12];
    float block44[12];
    float block74[4];
    uint8_t unk84;
    SavedColor() : enabled(0), unk04(0.0f), unk08(0.0f), unk0c(0), unk10(0.0f), unk84(0) {}
};

struct SavedMatrix {
    float block00[12];
    float block30[12];
    float unk60;
    float unk64;
    SavedMatrix() : unk60(0.0f), unk64(0.0f) {}
};

template <class V>
struct SettingEntry {
    const char* key;
    V value;
    SettingEntry* next;
};

template <class V>
struct SettingMap {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SettingEntry<V>* sentinel;
    uint64_t unk18;
    SettingEntry<V>* entries;

    bool BSTScatterTableKernel_GetAt_SavedDirectAtModifierData(SettingEntry<V>* table, uint32_t hash, const BSFixedString* key, V* out);
    bool BSTScatterTableKernel_GetAt_SavedTweenerModifierData(SettingEntry<V>* table, uint32_t hash, const BSFixedString* key, V* out);

    bool GetColor(const BSFixedString& key, V& out)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key.data, 0);
        return BSTScatterTableKernel_GetAt_SavedDirectAtModifierData(entries, hash, &key, &out);
    }

    bool GetMatrix(const BSFixedString& key, V& out)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key.data, 0);
        return BSTScatterTableKernel_GetAt_SavedTweenerModifierData(entries, hash, &key, &out);
    }

    bool Get(const BSFixedString& key, V& out)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key.data, 0);
        SettingEntry<V>* found = 0;
        if (entries) {
            SettingEntry<V>* e = &entries[size_t(hash) & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key.data) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        bool ok = found != 0;
        if (ok)
            out = found->value;
        return ok;
    }
};

template <class V>
struct SettingTable {
    void* unk00;
    SettingMap<V> map;
};


struct SettingTables {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    SettingTable<bool>* bools;          // 18
    uint64_t unk20;
    uint64_t unk28;
    SettingTable<float>* times;         // 30
    SettingTable<float>* floats;        // 38
    SettingTable<SavedLists>* lists;    // 40
    SettingTable<uint8_t>* bytes;       // 48
    SettingTable<SavedMatrix>* matrices; // 50
    uint64_t unk58;
    uint64_t unk60;
    SettingTable<SavedColor>* colors;   // 68
    uint64_t unk70;
    uint64_t unk78;
    SettingTable<uint16_t>* shorts;     // 80
};

// Puts the values kept in the save file back into one setting.
class SaveDataRestoreFunctor {
public:
    bool SaveDataRestoreFunctor_operator_call(hkbContext* context, hkbNode* item);

    void* vtable;
    SettingTables* tables;  // 08
};

bool SaveDataRestoreFunctor::SaveDataRestoreFunctor_operator_call(hkbContext* context, hkbNode* item)
{
    uint32_t kind = item->m_type;
    void* saveData = context->m_behavior;
    if (kind == 0x4b) {
        SaveText text;
        BShkbUtils_CreateBehaviorPrependedName(saveData, &item->m_name, &text);
        BSFixedString name(text.c_str());
        bool value;
        if (tables->bools->map.Get(name, value)) {
            BoolItem* it = static_cast<BoolItem*>(item);
            if ((it->value != 0) != value) {
                it->value = value;
                void* target = context->m_rootBehavior;
                if (!target)
                    target = context->owner->defaultTarget;
                hkbBehaviorGraph_requestUpdateActiveNodes(target, context, item, true);
            }
        }
    } else if (kind == 0x6a) {
        SaveText text;
        BShkbUtils_CreateBehaviorPrependedName(saveData, &item->m_name, &text);
        BSFixedString name(text.c_str());
        SavedColor saved;
        ColorItem* it = static_cast<ColorItem*>(item);
        if (tables->colors->map.GetColor(name, saved)) {
            it->enabled = saved.enabled;
            it->unkc4 = saved.unk04;
            it->unkc8 = saved.unk08;
            it->unkcc[0] = saved.unk0c;
            it->unkd0 = saved.unk10;
            memcpy_s(&it->blockE0, sizeof(saved.block14), saved.block14, sizeof(saved.block14));
            memcpy_s(&it->block110, sizeof(saved.block44), saved.block44, sizeof(saved.block44));
            memcpy_s(&it->block140, sizeof(saved.block74), saved.block74, sizeof(saved.block74));
            it->unk150 = saved.unk84;
        }
    } else if (kind == 0x73) {
        SaveText text;
        BShkbUtils_CreateBehaviorPrependedName(saveData, &item->m_name, &text);
        BSFixedString name(text.c_str());
        float value;
        if (tables->floats->map.Get(name, value))
            static_cast<FloatItem*>(item)->value = value;
    } else if (kind == 0x74) {
        SaveText text;
        BShkbUtils_CreateBehaviorPrependedName(saveData, &item->m_name, &text);
        BSFixedString name(text.c_str());
        SavedLists saved;
        ListItem* it = static_cast<ListItem*>(item);
        SettingTable<SavedLists>* lists = tables->lists;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, name.data, 0);
        SettingEntry<SavedLists>* found = 0;
        if (lists->map.entries) {
            SettingEntry<SavedLists>* e = &lists->map.entries[size_t(hash) & (lists->map.capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == name.data) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != lists->map.sentinel);
            }
        }
        bool ok = found != 0;
        if (ok)
            saved = found->value;
        if (ok) {
            it->flagA = saved.flagA;
            it->flagB = saved.flagB;
            it->flagC = saved.flagC;
            it->amount[0] = saved.amount;
            it->flagD = saved.flagD;
            for (int32_t i = 0; i < it->listACount; ++i) {
                if (i < (int32_t)saved.listA.size)
                    CopyToLookAtModifierBoneData(&saved.listA[i], &it->listA[i]);
            }
            for (int32_t i = 0; i < it->listBCount; ++i) {
                if (i < (int32_t)saved.listB.size)
                    CopyToLookAtModifierBoneData(&saved.listB[i], &it->listB[i]);
            }
        }
    } else if (kind == 0x76) {
        SaveText text;
        BShkbUtils_CreateBehaviorPrependedName(saveData, &item->m_name, &text);
        BSFixedString name(text.c_str());
        uint8_t value;
        if (tables->bytes->map.Get(name, value))
            static_cast<ByteItem*>(item)->value = value;
    } else if (kind == 0x7b) {
        BSFixedString name(item->m_name.Get());
        float value;
        if (tables->times->map.Get(name, value))
            static_cast<TimeItem*>(item)->value = value;
    } else if (kind == 0x7c) {
        SaveText text;
        BShkbUtils_CreateBehaviorPrependedName(saveData, &item->m_name, &text);
        BSFixedString name(text.c_str());
        SavedMatrix saved;
        if (tables->matrices->map.GetMatrix(name, saved)) {
            MatrixItem* it = static_cast<MatrixItem*>(item);
            Block48 currentTransform;
            memcpy_s(&currentTransform, sizeof(currentTransform), saved.block00, sizeof(currentTransform));
            Block48 second;
            memcpy_s(&second, sizeof(second), saved.block30, sizeof(second));
            Tracks* header = context->owner->blocks->header;
            Block48* dst = (Block48*)(header->blockOffset + (uint8_t*)header);
            dst->rows[0] = currentTransform.rows[0];
            dst->rows[1] = currentTransform.rows[1];
            dst->rows[2] = currentTransform.rows[2];
            it->block90.rows[0] = second.rows[0];
            it->block90.rows[1] = second.rows[1];
            it->block90.rows[2] = second.rows[2];
            it->unk80 = saved.unk60;
            it->unkc0 = saved.unk64;
        }
    } else if (kind == 0x7f) {
        SaveText text;
        BShkbUtils_CreateBehaviorPrependedName(saveData, &item->m_name, &text);
        BSFixedString name(text.c_str());
        uint16_t value;
        if (tables->shorts->map.Get(name, value))
            static_cast<ShortItem*>(item)->value = value;
    }
    return true;
}
}   // namespace ns_SaveDataRestoreFunctor_operator_call_hkbModifier

// @f4 0x141733510  bsanimation/BShkbSaveLoadUtils.cpp:726
namespace ns_SaveDataRestoreFunctor_operator_call_float {
namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    explicit BSFixedString(const char* text);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);
    const char* QString() const;

    BSStringPool::Entry* pData;
};

class hkbBehaviorGraph;
class hkbCharacter;

class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
};

class hkaDefaultAnimationControl {
public:
    char pad00[0x10];
    float m_localTime;
};

class hkbClipGenerator {
public:
    virtual ~hkbClipGenerator();
    virtual void NodeSlot1();
    virtual void NodeSlot2();
    virtual void NodeSlot3();
    virtual void NodeSlot4();
    virtual void NodeSlot5();
    virtual void NodeSlot6();
    virtual void activate(const hkbContext& context);

    float getDurationLocalTime() const;

    char pad08[0x28];
    unsigned __int64 m_runtimeFlags;
    hkStringPtr m_name;
    char pad40[0x50];
    hkStringPtr m_animationName;
    char pad98[0x0c];
    float m_cropStartAmountLocalTime;
    char padA8[0x16];
    signed char m_mode;
    char padBF[0x11];
    hkaDefaultAnimationControl* m_animationControl;
    char padD8[0x68];
    float m_localTime;
    char pad144[0x0c];
    bool m_atEnd;
    bool m_ignoreStartTime;

    void RestorePlaybackTime(float time);

private:
    void computeBeginAndEndLocalTime(float time, float& begin, float& end,
                                    float& localTime, int& loops, bool& atEnd) const;
};

void hkbClipGenerator_setLocalLocalTime(hkbClipGenerator* clip, float time);

__forceinline void hkbClipGenerator::RestorePlaybackTime(float time)
{
    hkbClipGenerator_setLocalLocalTime(this, time);
    if (m_animationControl) {
        m_animationControl->m_localTime = m_localTime;
        m_atEnd = false;
        m_ignoreStartTime = true;
        float localTime = 0.0f;
        int loops = 0;
        bool atEnd = false;
        computeBeginAndEndLocalTime(0.0f, localTime, localTime, localTime, loops, atEnd);
        m_atEnd = atEnd;
    }
}

extern "C" const char str_empty[];


namespace BShkbUtils {
    struct RecursionParameters;
    void CreateBehaviorPrependedName(const hkbBehaviorGraph* behavior, const hkStringPtr& name,
                                     BSStaticStringT<260>& result);
}

namespace BSCRC32 {
    void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

class IAnimationClipLoaderSingleton {
public:
    virtual ~IAnimationClipLoaderSingleton();
    virtual void ListenerSlot1();
    virtual void ListenerSlot2();
    virtual void ListenerSlot3();
    virtual hkBool activateClip(const hkbContext& context, hkbClipGenerator& clip);
};

extern "C" IAnimationClipLoaderSingleton* IAnimationClipLoaderSingleton_pInstance;

struct ClipSaveDataStorage {
    BSFixedString animationName;
    union {
        unsigned int initialTime;
        float localTime;
    };

    ClipSaveDataStorage() : initialTime(0) {}
};

// Q14: The lookup assigns the playback time before the restore code reads it.
struct ClipSaveData : ClipSaveDataStorage {
    ClipSaveData& operator=(const ClipSaveData& other)
    {
        animationName = other.animationName;
        localTime = other.localTime;
        return *this;
    }
};

class ClipSaveMap {
public:
    struct Entry {
        BSFixedString key;
        ClipSaveData value;
        const Entry* next;
    };

    __forceinline bool GetAt(const BSFixedString& key, ClipSaveData& value) const
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(key.pData), 0);
        const Entry* found = 0;
        if (entries) {
            const Entry* entry = &entries[static_cast<size_t>(capacity - 1) & crc];
            if (entry && entry->next) {
                do {
                    if (entry->key.pData == key.pData) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool exists = found != 0;
        if (exists) {
            value = found->value;
        }
        return exists;
    }

private:
    char pad00[0x0c];
    unsigned int capacity;
    char pad10[8];
    const Entry* sentinel;
    char pad20[8];
    Entry* entries;
};

struct BehaviorSaveData {
    char pad00[8];
    const ClipSaveMap* clips;
};

struct SaveDataRestoreFunctor {
    virtual bool operator()(const hkbContext& context, float, hkbClipGenerator& clip,
                            BShkbUtils::RecursionParameters& parameters);

    const BehaviorSaveData* saveData;
};

// src: PC_PDB_2019 0x141733510
bool SaveDataRestoreFunctor::operator()(const hkbContext& context, float, hkbClipGenerator& clip,
                                        BShkbUtils::RecursionParameters&)
{
    BSStaticStringT<260> behaviorClipName;
    BShkbUtils::CreateBehaviorPrependedName(context.m_behavior, clip.m_name, behaviorClipName);
    BSFixedString key(behaviorClipName.c_str());
    ClipSaveData clipSaveData;

    if (saveData->clips->GetAt(key, clipSaveData)) {
        float localTime = clipSaveData.localTime;
        if (clip.m_runtimeFlags & 8) {
            clip.m_animationName = clipSaveData.animationName.QString();
            if (IAnimationClipLoaderSingleton_pInstance && !IAnimationClipLoaderSingleton_pInstance->activateClip(context, clip)) {
                clip.m_runtimeFlags |= 0x10;
            } else {
                clip.activate(context);
            }
        }

        const float duration = clip.getDurationLocalTime();
        const float cropStart = clip.m_cropStartAmountLocalTime;
        if (localTime - cropStart > duration) {
            localTime = cropStart;
        }
        if (clip.m_mode != 2) {
            clip.RestorePlaybackTime(localTime);
        }
    }
    return true;
}
}   // namespace ns_SaveDataRestoreFunctor_operator_call_float

// @f4 0x141733850  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_BShkbSaveLoadUtils {
// src: PC_PDB_2019 0x141733850
// BSTObjectArena<BSTTuple<BSFixedString, float>>::Add: reserves a slot, copy-constructs the element into it and
// returns the new element's index.


class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);

    const char* pData;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};


template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    unsigned int Add(const T& arElem);

private:
    void* Reserve();

    uint8_t unk00[0x38];
    unsigned int uiSize;
};

template <>
unsigned int BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::Add(
    const BSTTuple<BSFixedString, float>& arElem)
{
    void* pSlot = Reserve();
    new (pSlot) BSTTuple<BSFixedString, float>(arElem);
    return uiSize - 1;
}
}   // namespace ns_BSTObjectArena_Add_BShkbSaveLoadUtils

// @f4 0x1417338a0  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_ClipGeneratorSaveData {
// src: PC_PDB_2019 0x1417338a0
// BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::ClipGeneratorSaveData>>::Add: reserves a slot,
// copy-constructs the element into it and returns the new element's index.


class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);

    const char* pData;
};

namespace BShkbUtils
{
struct ClipGeneratorSaveData
{
    BSFixedString name;
    unsigned int value;
};
struct SavedPoseMatchingGenData
{
    unsigned int data[5];
};
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};


template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    unsigned int Add(const T& arElem);

private:
    void* Reserve();

    uint8_t unk00[0x38];
    unsigned int uiSize;
};

template <>
unsigned int BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::ClipGeneratorSaveData>, BSTObjectArenaScrapAlloc, 32>::Add(const BSTTuple<BSFixedString, BShkbUtils::ClipGeneratorSaveData>& arElem)
{
    void* pSlot = Reserve();
    new (pSlot) BSTTuple<BSFixedString, BShkbUtils::ClipGeneratorSaveData>(arElem);
    return uiSize - 1;
}
}   // namespace ns_BSTObjectArena_Add_ClipGeneratorSaveData

// @f4 0x141733940  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_SavedLookAtModifierData {
// src: PC_PDB_2019 0x141733940
// BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedLookAtModifierData>>::Add: reserves a slot,
// copy-constructs the element into it and returns the new element's index.


class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);

    const char* pData;
};

namespace BShkbUtils
{
struct SavedLookAtModifierBoneData;
}


template <class T, class Allocator>
class BSTArray
{
public:
    BSTArray(const BSTArray& arArray);

    void* data[4];
};

namespace BShkbUtils
{
struct SavedLookAtModifierData
{
    bool bFlag0;
    bool bFlag1;
    bool bFlag2;
    unsigned int uiValue;
    bool bFlag3;
    BSTArray<SavedLookAtModifierBoneData, BSScrapArrayAllocator> BonesA;
    BSTArray<SavedLookAtModifierBoneData, BSScrapArrayAllocator> BonesB;
};
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};


template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    unsigned int Add(const T& arElem);

private:
    void* Reserve();

    uint8_t unk00[0x38];
    unsigned int uiSize;
};

template <>
unsigned int BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedLookAtModifierData>, BSTObjectArenaScrapAlloc, 32>::Add(const BSTTuple<BSFixedString, BShkbUtils::SavedLookAtModifierData>& arElem)
{
    void* pSlot = Reserve();
    new (pSlot) BSTTuple<BSFixedString, BShkbUtils::SavedLookAtModifierData>(arElem);
    return uiSize - 1;
}
}   // namespace ns_BSTObjectArena_Add_SavedLookAtModifierData

// @f4 0x1417339c0  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_SavedPoseMatchingGenData {
// src: PC_PDB_2019 0x1417339c0
// BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedPoseMatchingGenData>>::Add: reserves a slot,
// copy-constructs the element into it and returns the new element's index.


class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);

    const char* pData;
};

namespace BShkbUtils
{
struct ClipGeneratorSaveData
{
    BSFixedString name;
    unsigned int value;
};
struct SavedPoseMatchingGenData
{
    unsigned int data[5];
};
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};


template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    unsigned int Add(const T& arElem);

private:
    void* Reserve();

    uint8_t unk00[0x38];
    unsigned int uiSize;
};

template <>
unsigned int BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedPoseMatchingGenData>, BSTObjectArenaScrapAlloc, 32>::Add(const BSTTuple<BSFixedString, BShkbUtils::SavedPoseMatchingGenData>& arElem)
{
    void* pSlot = Reserve();
    new (pSlot) BSTTuple<BSFixedString, BShkbUtils::SavedPoseMatchingGenData>(arElem);
    return uiSize - 1;
}
}   // namespace ns_BSTObjectArena_Add_SavedPoseMatchingGenData

// @f4 0x141733ab0  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_BSFixedString_bool {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other);
    const char* pString;
};

template <class K, class V>
struct BSTTuple
{
    K First;
    V Second;
};


template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char data[N * sizeof(T)];
        Page* pNext;
    };

    unsigned int Add(const T& arElem);

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

private:
    void* Reserve();
};

// src: PC_PDB_2019 0x141733ab0
template <>
unsigned int BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Add(const BSTTuple<BSFixedString, bool>& arElem)
{
    typedef BSTTuple<BSFixedString, bool> T;
    new (Reserve()) T(arElem);
    return Size - 1;
}
}   // namespace ns_BSTObjectArena_Add_BSFixedString_bool
