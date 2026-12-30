// Functions of shared/misc/BGSAnimationSequencer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include <string.h>
#include "shared/BSIntToType.h"
#include "ActorState.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "types/BGSAction.h"
#include "types/BGSLocation.h"
#include "types/ActionOutput.h"
#include "types/BSFixedStringCS.h"

// @f4 0x14016af20  shared/misc/BGSAnimationSequencer.cpp:98
namespace ns_BGSAnimationSequencer_TriggerNextAnim {
// src: PC_PDB_2019 0x14016af20 (function name, parameters and the local)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, the layouts of the stand-in types;
// untouched ranges are gaps named by their offset)

class ActionQueue;
class BGSActionData;
class BGSAnimationSequencer;
class NiPoint3;
class TESIdleForm;
class TESObjectREFR;
class TESTopicInfo;
struct BSAnimationGraphEvent;

namespace BSStringPool
{
    class Entry;
}


// src: PDB 1.10.155 (class, members, the constructors, the destructor, the assignments, the conversion and the accessors)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arString);
    BSFixedString(BSFixedString&& arString);
    BSFixedString(const BSFixedStringCS& arString);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& arString);
    BSFixedString& operator=(BSFixedString&& arString);
    BSFixedString& operator=(const BSFixedStringCS& arString);
    BSFixedString& operator<<(const char* apString);

    operator const char*() const;
    bool operator!() const;

    const char* QString() const;
    unsigned int QLength() const;
    bool QEmpty() const;
    static const BSFixedString& QEmptyString();
    int Compare(const BSFixedString& arString) const;

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (class template, member)
template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer<T>& arPtr);
    NiPointer(T* apObject);
    NiPointer();
    ~NiPointer();
    NiPointer<T>& operator=(const NiPointer<T>& arPtr);

    T* m_pObject;
};

// src: PDB 1.10.155 (struct, members at their offsets, the size, 0x18)
struct BSAnimationGraphEvent
{
    BSAnimationGraphEvent(const BSAnimationGraphEvent& arEvent);
    BSAnimationGraphEvent(const BSFixedString& arTagC, const BSFixedString& arPayloadC, const __int64 auiHolderIDC);
    BSAnimationGraphEvent(const BSFixedString& arTagC, const __int64 auiHolderIDC);
    BSAnimationGraphEvent& operator=(const BSAnimationGraphEvent& arEvent);

    const __int64 uiHolderIDC;
    const BSFixedString TagC;
    const BSFixedString PayloadC;
};

// src: PDB 1.10.155 (class, the virtual functions up to GetSequencer in the PDB's order, with the GetEditorLocation pair in
// descending slot order; the size, 0x110; the other bases and members are one gap)
class TESObjectREFR : public TESForm
{
public:
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual bool GetEditorLocation(NiPoint3& arLocation, NiPoint3& arAngle, TESForm*& apForm, TESForm* apContainer);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation* apLocation);
    virtual void Update3DPosition(bool abUpdated);
    virtual void UpdateSoundCallBack(bool abUpdated);
    virtual bool SetDialoguewithPlayer(bool abInDialogue, bool abFollowers, TESTopicInfo* apTopicInfo);
    virtual void AddDynamicIdleCRC(unsigned int auiCRC);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int* auiCRCs, unsigned int auiCount) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool abFullLOD);
    virtual BGSAnimationSequencer* GetSequencer() const;

    unsigned char unknown020[0xf0];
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

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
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

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash with its parameter)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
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

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members, the extract-value functor, ConditionalRemoveAt
// and RemoveAt with their parameters)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct AlwaysMatchExtractValueFunctor
    {
        AlwaysMatchExtractValueFunctor();
        AlwaysMatchExtractValueFunctor(const AlwaysMatchExtractValueFunctor& arFunctor);
        AlwaysMatchExtractValueFunctor(typename TTraits::ValueType* apValueStore) : pValueStore(apValueStore) {}

        bool operator()(const typename TTraits::KeyType& aKey, const typename TTraits::ValueType& aValue) const;

        AlwaysMatchExtractValueFunctor& operator=(const AlwaysMatchExtractValueFunctor& arFunctor);

        typename TTraits::ValueType* pValueStore;
    };

    template <class TFunctor>
    bool ConditionalRemoveAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& arKey, TFunctor& arFunctor);

    bool RemoveAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, ValueType& aValue)
    {
        AlwaysMatchExtractValueFunctor functor(&aValue);
        return ConditionalRemoveAt(apTable, auiHashValue, aKey, functor);
    }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table and RemoveAtImpl with its parameters)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;

    bool RemoveAtImpl(const KeyType& aKey, ValueType& aValue) { return this->RemoveAt(pTable, this->Hash(aKey), aKey, aValue); }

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

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and RemoveAt with its parameters)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool RemoveAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) { return this->RemoveAtImpl(aKey, aValue); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (class, the nested enumeration Data and its members, the destructor, the constructor, virtual slots 1 to 3,
// methods and members; the size, 0x28)
class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
        AP_IMPERATIVE = 0,
        AP_QUEUE = 1,
        AP_TRY = 2
    };

    struct Data
    {
        Data(float afData);
        Data(unsigned int auiData);
        Data(int aiData);
        Data(bool abData);

        // the PDB's anonymous union of fData, iData and uiData (size 4) is not used here: a gap at its size
        uint8_t unknown000[0x4];
    };

    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aActionData);

    virtual ~ActionInput();
    virtual ActorState* GetActorState() const;
    virtual ActionQueue* GetActionQueue() const;
    virtual BGSAnimationSequencer* GetAnimationSequencer() const;

    void SetRef(TESObjectREFR* apRef);
    const NiPointer<TESObjectREFR>& QRef() const;
    void SetTargetRef(TESObjectREFR* apTargetRef);
    const NiPointer<TESObjectREFR>& QTargetRef() const;
    void SetAction(BGSAction* apAction);
    BGSAction* QAction() const;
    void SetPriority(ACTIONPRIORITY aePriority);
    ACTIONPRIORITY QPriority() const;
    void SetActionData(const Data& arActionData);
    const Data& QActionData() const;
    void CopyTo(ActionInput& arInput) const;

    NiPointer<TESObjectREFR> spRef;
    NiPointer<TESObjectREFR> spTargetRef;
    BGSAction* pAction;
    ACTIONPRIORITY ePriority;
    Data ActionData;
};


// src: PDB 1.10.155 (class, bases, the destructor, the constructors, virtual slots 4 to 5, methods and the member; the size, 0x60)
class BGSActionData : public ActionInput, public ActionOutput
{
public:
    BGSActionData();
    BGSActionData(ActionInput::ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, ActionInput::Data aActionData);

    virtual ~BGSActionData();
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();

    void CopyTo(BGSActionData& arData) const;
    bool QOnlyGet();
    bool QOnlyRun();
    void OnlyGet();
    void OnlyRun();
    void ClearGetRun();

    unsigned int uiFlags;
};

// src: PC_PDB_2019 0x14016b230; src: PDB 1.10.155 (class, members and methods with their parameters, AnimNameFromEndEvent; the size, 0x38)
class BGSAnimationSequencer
{
public:
    BGSAnimationSequencer();
    ~BGSAnimationSequencer();

    static bool EvaluateSequence(BGSActionData& arData);
    static BGSActionData* TriggerNextAnim(const BSAnimationGraphEvent& arEventC, BSTEventSource<BSAnimationGraphEvent>* apSource);
    unsigned int QNumSequences() { return uiNumSequences; }
    BGSActionData* Do_TriggerNextAnim(const BSFixedString& arEvent);
    static bool AnimNameFromEndEvent(const BSFixedString& arEvent, BSFixedString& arAnimEvent);
    void AddSequence(const BGSActionData& arData);
    static bool NoAnimationEvent(const BSFixedString& arEvent);
    BGSActionData* RemoveSequence(const BSFixedString& arEvent);

    unsigned int uiNumSequences;
    BSTHashMap<BSFixedString, BGSActionData*, BSTDefaultScatterTable> ActionsM;
};

// src: PDB 1.10.155 (AnimNameFromEndEvent)
// @f4-second-body 0x14016b0a0
bool BGSAnimationSequencer::AnimNameFromEndEvent(const BSFixedString& arEvent, BSFixedString& arAnimEvent)
{
    char animName[260];
    const char* pcEvent = arEvent.QString();
    size_t uiLength = strlen(pcEvent);
    bool bResult = false;
    if (uiLength > 4 && _stricmp(pcEvent + uiLength - 4, "_End") == 0)
    {
        const size_t uiAnimLength = uiLength - 4;
        strncpy_s(animName, uiAnimLength + 1, pcEvent, uiAnimLength);
        arAnimEvent = BSFixedString(animName);
        bResult = true;
    }
    return bResult;
}

// src: PC_PDB_2019 0x14016b230
// @f4-second-body 0x14016b230
BGSActionData* BGSAnimationSequencer::RemoveSequence(const BSFixedString& arEvent)
{
    BGSActionData* pdata = 0;
    if (QNumSequences())
    {
        ActionsM.RemoveAt(arEvent, pdata);
        if (pdata)
        {
            pdata->ClearAnimEvent();
            --uiNumSequences;
        }
    }
    return pdata;
}

// src: PC_PDB_2019 0x14016af20
BGSActionData* BGSAnimationSequencer::TriggerNextAnim(const BSAnimationGraphEvent& arEventC, BSTEventSource<BSAnimationGraphEvent>* apSource)
{
    BGSActionData* pResult = 0;
    BSFixedString animName;
    if (AnimNameFromEndEvent(arEventC.TagC, animName))
    {
        TESObjectREFR* pHolder = reinterpret_cast<TESObjectREFR*>(arEventC.uiHolderIDC);
        if (pHolder)
        {
            BGSAnimationSequencer* pSequencer = pHolder->GetSequencer();
            if (pSequencer && pSequencer->QNumSequences()) pResult = pSequencer->RemoveSequence(animName);
        }
    }
    return pResult;
}
}   // namespace ns_BGSAnimationSequencer_TriggerNextAnim

// @f4 0x14016b0a0  shared/misc/BGSAnimationSequencer.cpp:148
namespace ns_BGSAnimationSequencer_AnimNameFromEndEvent {
// The engine's pooled string.  src: RTTI
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();

    const char* data;
};

const char* BSFixedString_QString(void* object);
void BSFixedString_operator_assign_2(BSFixedString* out, const BSFixedString& name);

// Gives the name without its "_End" suffix, when it has one.  src: reasoned
bool BGSAnimationSequencer_AnimNameFromEndEvent(void* arEvent, BSFixedString& arAnimEvent)
{
    const char* name = BSFixedString_QString(arEvent);
    size_t length = strlen(name);
    if (length > 4 && _stricmp(name + length - 4, "_End") == 0) {
        char animName[260];
        size_t count = length - 4;
        strncpy_s(animName, count + 1, name, count);
        BSFixedString_operator_assign_2(&arAnimEvent, BSFixedString(animName));
        return true;
    }
    return false;
}
}   // namespace ns_BGSAnimationSequencer_AnimNameFromEndEvent
