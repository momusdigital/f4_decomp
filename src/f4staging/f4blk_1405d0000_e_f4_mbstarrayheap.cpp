// src/f4staging/f4blk_1405d0000_e_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x1405de630
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1405de630 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1405de630 (function name and its parameter)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and layout names of the stand-in types; untouched
// ranges are gaps named by their offset)

class BGSBaseAlias;
class BGSScene;
class BGSLocation;
class BGSQuestInstanceText;
class BGSQuestObjective;
class BGSStoryEvent;
class TESFile;
class TESGlobal;
class TESQuest;
class TESQuestStage;
class TESTopic;
class TESTopicInfo;
class BGSDialogueBranch;
class QueuedPromoteQuestTask;
struct BSStringPoolEntry;

namespace BSContainer
{
// src: PDB 1.10.155 (enumeration, the enumerators)
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

// src: PDB 1.10.155 (member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TAllocator>
    friend class BSTArray;

public:
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

    ~BSTArrayConstIterator() {}

protected:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the dereference and the increment)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator() : BSTArrayConstIterator<T>(0) {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the constructor, the destructor, QEmpty,
// QSize, begin, end, GetIndex, RemoveFast, Clear and the member template ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    bool QEmpty() const { return size == 0; }
    unsigned int QSize() const { return size; }

    __forceinline BSTArrayIterator<T> begin()
    {
        return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()));
    }
    __forceinline BSTArrayIterator<T> end()
    {
        return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size);
    }

    __forceinline unsigned int GetIndex(BSTArrayIterator<T> aWhere) const
    {
        return static_cast<unsigned int>(aWhere.pCurrent - static_cast<const T*>(this->QBuffer()));
    }

    unsigned int GetIndex(BSTArrayConstIterator<T> aWhere) const
    {
        return static_cast<unsigned int>(aWhere.pCurrent - static_cast<const T*>(this->QBuffer()));
    }

    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
    {
        const unsigned int uiRemaining = size - aiIndex - aiHowMany;
        const unsigned int uiMoveCount = uiRemaining < aiHowMany ? uiRemaining : aiHowMany;
        this->MoveItems(static_cast<T*>(this->QBuffer()), aiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= aiHowMany;
    }

    __forceinline BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere)
    {
        const unsigned int uiIndex = GetIndex(aWhere);
        RemoveFast(uiIndex, 1);
        aWhere = BSTArrayIterator<T>(!size ? static_cast<T*>(0) : static_cast<T*>(this->QBuffer()) + uiIndex);
        return aWhere;
    }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

    template <class TFunctor>
    __forceinline BSContainer::ForEachResult ForEach(const TFunctor& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (BSTArrayIterator<T> iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
        {
            eResult = arFunctor(*iter);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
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

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base, pNext, QKey and
// QValue)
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
    void Deallocate(TEntry* apBlock) const { MemoryManager::Instance().Deallocate(apBlock, false); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const;
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator,
          unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members and the static NoOpFunctor)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;

    // BSTScatterTableKernel<...>::NoOpFunctor, the static member that does nothing; no map name
    static void FUN_1405f4df0(const typename TTraits::KeyType&, const typename TTraits::ValueType&);

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table, ClearImpl and KillTable)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::EntryType EntryType;

protected:
    void ClearImpl(bool abFreeMemory) { KillTable(BSTScatterTableKernel<TTraits>::FUN_1405f4df0, abFreeMemory); }

private:
    template <class TFunctor>
    void KillTable(TFunctor& aFunctor, bool abFreeMemory)
    {
        EntryType* pEntry = pTable;
        if (pEntry)
        {
            unsigned int uiCount = this->uiSize;
            while (uiCount--)
            {
                if (pEntry->pNext)
                {
                    aFunctor(pEntry->QKey(), pEntry->QValue());
                    pEntry->pNext = 0;
                }
                ++pEntry;
            }
            if (abFreeMemory)
            {
                this->Deallocate(pTable);
                this->uiSize = 0;
                pTable = 0;
            }
        }
        else
        {
            this->uiSize = 0;
        }
        this->uiFree = this->uiSize;
        this->uiLastFree = this->uiSize;
    }

public:
    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: the base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<
                            TLookup, TStored, TStorage, THashPolicy<TLookup>,
                            TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable
    : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy,
                             BSTScatterTableHeapAllocator, 8>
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

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and Clear)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    void Clear(bool abFreeMemory) { this->ClearImpl(abFreeMemory); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (the virtual destructor and the size, 0x20); a private stand-in until include/ has it
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (base and the member; the size, 0x28)
class BGSStoryManagerTreeForm : public TESForm
{
public:
    unsigned int iLastVisitorID;
    uint8_t unknown024[0x4];
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x10); a private stand-in until include/ has it
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

// src: PDB 1.10.155 (base and the member; the size, 0x10)
class TESFullName : public BaseFormComponent
{
public:
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (struct QUEST_DATA: the members)
struct QUEST_DATA
{
    float fQuestDelayTime;
    unsigned short usFlags;
    unsigned char ucPriority;
    unsigned char ucQuestType;
};

// src: PDB 1.10.155 (class TESCondition: the member)
class TESCondition
{
public:
    class TESConditionItem* pHead;
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x8)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

// src: PDB 1.10.155 (base)
class TESTopicInfo : public TESForm
{
};

// src: PC_PDB_2019 0x14058da70 (SetSceneActive); src: PDB 1.10.155 (bases, the members with their offsets; the
// size, 0xe8)
class BGSScene : public TESForm, public IKeywordFormBase
{
public:
    virtual ~BGSScene();

    void SetSceneActive(bool abActive);

    uint8_t unknown028[0x80];
    TESQuest* pParentQuest;       // a8
    BGSScene* pTemplateScene;     // b0
    uint8_t unknown0B8[0x30];
};

// src: PC_PDB_2019 0x140cdc9d0 (UnloadForm with its parameters); src: PDB 1.10.155 (class)
class BGSSaveLoadGame
{
public:
    void UnloadForm(TESForm* apForm, bool abUnloadWhileLoadingSaveGame);
};

// pSaveLoadGame (src: PDB 1.10.155): a global the shared map does not name, read through its placeholder
extern BGSSaveLoadGame* DAT_145a73360;

// src: PC_PDB_2019 0x14010ec30 (ReleaseForm with its parameter); src: PDB 1.10.155 (class)
class TESDataHandler
{
public:
    void ReleaseForm(TESForm* apForm);
};

// the data handler (src: PDB 1.10.155): a global the shared map does not name, read through its placeholder
extern TESDataHandler* DAT_1458cf080;

// src: PDB 1.10.155 (member, the dereference)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (the member at its offset)
class PlayerCharacter
{
public:
    uint8_t unknown000[0xd70];
    BGSScene* pAllowDialogueCameraScene;   // d70
    uint8_t unknown0D78[0x98];
};

// pPlayer (src: PDB 1.10.155): a global the shared map does not name, read through its placeholder
extern NiPointer<PlayerCharacter> DAT_145aa4388;

// The lambda of this function, written out as the closure the compiler generates (its captures and its call
// operator), because the checker binds only placeholders. The shared map names its type for the ForEachTopicInfo
// instance below; its call operator is declared only: it runs only inside that instance.
// src: PDB 1.10.155 (the closure (no captures), its call operator with its parameter)
class QuestTopicInfoUnloader
{
public:
    BSContainer::ForEachResult operator()(TESTopicInfo* apInfo) const;
};

// src: PDB 1.10.155 (the class, its bases and members at their offsets; the size, 0x2f0)
class TESQuest : public BGSStoryManagerTreeForm, public TESFullName
{
public:
    // src: PDB 1.10.155 (the nested functor class and its call operator)
    class ClearArraysFunctor
    {
    public:
        ClearArraysFunctor() {}

        BSContainer::ForEachResult operator()(BGSDialogueBranch* apBranch,
                                              BSTArray<TESTopic*, BSTArrayHeapAllocator>* apTopics) const;
    };

    template <class TFunctor>
    BSContainer::ForEachResult ForEachTopicInfo(const TFunctor& arFunctor) const;

    template <class TFunctor>
    void ForEachTopicArray(const TFunctor& arFunctor);

    bool QHasDialogueData() const { return ((data.usFlags >> 15) & 1) != 0; }
    bool GetStartsEnabled() const { return ((data.usFlags >> 4) & 1) != 0; }
    bool QWantDormant() const { return ((data.usFlags >> 14) & 1) != 0; }

    void FreeAllChildData(bool abForce);

    uint8_t unknown038[0xa0];
    BGSLocation* pNonDormantLocation;   // d8
    TESGlobal* pQuestCompleteXPGlobal;  // e0
    BSFixedString cSWFFile;             // e8
    QUEST_DATA data;                    // f0
    unsigned int uiEventID;             // f8
    uint8_t unknown0FC[0x4];
    BSTArray<TESQuestStage*, BSTArrayHeapAllocator> m_listStages;        // 100
    BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator> m_listObjectives;   // 118
    uint8_t unknown130[0x60];
    TESCondition objConditions;             // 190
    TESCondition StoryManagerConditions;    // 198
    BSTHashMap<BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>*, BSTDefaultScatterTable>
        BranchedDialogueA[2];   // 1a0
    BSTArray<TESTopic*, BSTArrayHeapAllocator> TopicsA[6];   // 200
    BSTArray<BGSScene*, BSTArrayHeapAllocator> ScenesA;       // 290
    uint8_t unknown2A8[0x48];
};

// src: PC_PDB_2019 0x1405de630
void TESQuest::FreeAllChildData(bool abForce)
{
    if (!abForce && (!QHasDialogueData() || (GetStartsEnabled() && !QWantDormant())))
        return;

    ForEachTopicInfo(QuestTopicInfoUnloader());

    ScenesA.ForEach(
        [](BGSScene* apScene) -> BSContainer::ForEachResult
        {
            DAT_145a73360->UnloadForm(apScene, false);
            return BSContainer::Continue;
        });

    data.usFlags &= 0x7fff;
    if (!abForce)
    {
        ScenesA.ForEach(
            [](BGSScene* apScene) -> BSContainer::ForEachResult
            {
                if (apScene)
                    apScene->SetSceneActive(false);
                return BSContainer::Continue;
            });
    }

    ForEachTopicArray(ClearArraysFunctor());
    for (unsigned int uiIndex = 0; uiIndex < 2; ++uiIndex)
        BranchedDialogueA[uiIndex].Clear(false);

    BSTArray<BGSScene*, BSTArrayHeapAllocator>& rScenes = ScenesA;
    BSTArrayIterator<BGSScene*> iter = rScenes.begin();
    while (iter != rScenes.end() && true)
    {
        BGSScene* pScene = *iter;
        if (pScene && pScene->pTemplateScene)
        {
            DAT_1458cf080->ReleaseForm(pScene);
            pScene->pParentQuest = 0;
            if (DAT_145aa4388 && DAT_145aa4388->pAllowDialogueCameraScene == pScene)
                DAT_145aa4388->pAllowDialogueCameraScene = 0;
            delete pScene;
            iter = rScenes.RemoveFast(iter);
        }
        else
        {
            ++iter;
        }
    }

    ScenesA.ForEach(
        [](BGSScene* apScene) -> BSContainer::ForEachResult
        {
            if (apScene)
            {
                if (DAT_145aa4388 && DAT_145aa4388->pAllowDialogueCameraScene == apScene)
                    DAT_145aa4388->pAllowDialogueCameraScene = 0;
                DAT_1458cf080->ReleaseForm(apScene);
                apScene->pParentQuest = 0;
                delete apScene;
            }
            return BSContainer::Continue;
        });

    ScenesA.Clear(true);
}
}   // namespace f4m_1405de630
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
