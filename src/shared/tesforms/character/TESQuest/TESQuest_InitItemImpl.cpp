#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTArrayIterator.h"
#include "shared/QUEST_DATA.h"
#include "BSTSingletonImplicit.h"
#include "types/TESFullName.h"
#include "types/QUEST_STAGE_DATA.h"

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x1405d57f0 (function name and the locals)
// src: PDB 1.10.155 (enum, class, struct, member, method and layout names of the stand-in types; untouched ranges
// are gaps named by their offset)

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator set here)
enum MEM_CONTEXT
{
    MC_GAME_QUESTS = 0x6c
};

// the thread's memory context (src: PDB 1.10.155): a thread-local global the shared map does not name, read
// through its placeholder
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (AutoMemContext: saving and restoring the thread's memory context, with their parameters)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
        : iOldMemContext(etMemContextS)
    {
        etMemContextS = memContext;
    }

    ~AutoMemContext()
    {
        etMemContextS = iOldMemContext;
    }

private:
    MEM_CONTEXT iOldMemContext;
};

class BGSBaseAlias;
class BGSLocation;
class BGSQuestObjective;
class TESFile;
class TESGlobal;
class TESQuest;
class TESQuestStageItem;



// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the constructor, the destructor, QEmpty,
// QSize, begin, end, operator[], GetIndex, Remove, RemoveFast, Clear and the member template ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    bool QEmpty() const { return size == 0; }
    unsigned int QSize() const { return size; }

    BSTArrayIterator<T> begin()
    {
        return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()));
    }
    BSTArrayIterator<T> end()
    {
        return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size);
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }

    unsigned int GetIndex(BSTArrayIterator<T> aWhere) const
    {
        return static_cast<unsigned int>(aWhere.pCurrent - this->QBuffer());
    }

    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
    {
        const unsigned int uiRemaining = size - aiIndex - aiHowMany;
        const unsigned int uiMoveCount = uiRemaining < aiHowMany ? uiRemaining : aiHowMany;
        this->MoveItems(this->QBuffer(), aiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= aiHowMany;
    }

    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere)
    {
        const unsigned int uiIndex = GetIndex(aWhere);
        RemoveFast(uiIndex, 1);
        aWhere = BSTArrayIterator<T>(size ? this->QBuffer() + uiIndex : 0);
        return aWhere;
    }

    void Remove(unsigned int aiIndex, unsigned int aiHowMany)
    {
        if (aiHowMany == size)
        {
            if (this->QBuffer())
                size = 0;
        }
        else
        {
            this->MoveItems(this->QBuffer(), aiIndex, aiIndex + aiHowMany,
                            size - aiIndex - aiHowMany, sizeof(T));
            size -= aiHowMany;
        }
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
};

// src: PDB 1.10.155 (the virtual destructor, the virtual functions up to the quest slot, the members and the
// non-virtual methods with their parameters; a private stand-in until include/ has it)
class TESForm
{
public:
    virtual ~TESForm();                                   // slot 0 (+0x0)
    virtual void unknownVirtual008(void);               // slot 1 (+0x8)
    virtual void InitializeDataComponent(void);                        // slot 2 (+0x10)
    virtual void ClearDataComponent(void);                        // slot 3 (+0x18)
    virtual void InitComponent(void);                        // slot 4 (+0x20)
    virtual void unknown028(void);                        // slot 5 (+0x28)
    virtual void unknown030(void);                        // slot 6 (+0x30)
    virtual void InitializeData(void);                        // slot 7 (+0x38)
    virtual void ClearData(void);                        // slot 8 (+0x40)
    virtual void Load(void);                        // slot 9 (+0x48)
    virtual void LoadPartial(void);                        // slot 10 (+0x50)
    virtual void LoadEdit(void);                        // slot 11 (+0x58)
    virtual void CreateDuplicateForm(void);                        // slot 12 (+0x60)
    virtual bool AddChange(int aiChangeFlags);            // slot 13 (+0x68)
    virtual void RemoveChange(void);                        // slot 14 (+0x70)
    virtual void FindInFileFast(void);                        // slot 15 (+0x78)
    virtual void CheckSaveGame(void);                        // slot 16 (+0x80)
    virtual void SaveGame(void);                        // slot 17 (+0x88)
    virtual void LoadGame(void);                        // slot 18 (+0x90)
    virtual void InitLoadGame(void);                        // slot 19 (+0x98)
    virtual void FinishLoadGame(void);                        // slot 20 (+0xa0)
    virtual void Revert(void);                        // slot 21 (+0xa8)
    virtual void InitItemImpl();                          // slot 22 (+0xb0)
    virtual void GetRevertFile(void);                        // slot 23 (+0xb8)
    virtual void GetDescriptionOwnerFile(void);                        // slot 24 (+0xc0)
    virtual void GetSavedFormType(void);                        // slot 25 (+0xc8)
    virtual void GetFormDetailedString(void);                        // slot 26 (+0xd0)
    virtual void GetKnown(void);                        // slot 27 (+0xd8)
    virtual void GetRandomAnim(void);                        // slot 28 (+0xe0)
    virtual void GetPlayable(void);                        // slot 29 (+0xe8)
    virtual void IsHeadingMarker(void);                        // slot 30 (+0xf0)
    virtual void IsHeadtrackMarker(void);                        // slot 31 (+0xf8)
    virtual void GetDangerous(void);                        // slot 32 (+0x100)
    virtual void QHasCurrents(void);                        // slot 33 (+0x108)
    virtual void GetObstacle(void);                        // slot 34 (+0x110)
    virtual void QIsLODLandObject(void);                        // slot 35 (+0x118)
    virtual void GetOnLocalMap(void);                        // slot 36 (+0x120)
    virtual void GetMustUpdate(void);                        // slot 37 (+0x128)
    virtual void SetOnLocalMap(void);                        // slot 38 (+0x130)
    virtual void GetIgnoredBySandbox(void);                        // slot 39 (+0x138)
    virtual void SetDelete(void);                        // slot 40 (+0x140)
    virtual void SetAltered(void);                        // slot 41 (+0x148)
    virtual void SaveObjectBound(void);                        // slot 42 (+0x150)
    virtual void LoadObjectBound(void);                        // slot 43 (+0x158)
    virtual void SavePreviewTransform(void);                        // slot 44 (+0x160)
    virtual void LoadPreviewTransform(void);                        // slot 45 (+0x168)
    virtual void IsBoundObject(void);                        // slot 46 (+0x170)
    virtual void IsObject(void);                        // slot 47 (+0x178)
    virtual void IsMagicItem(void);                        // slot 48 (+0x180)
    virtual void IsWater(void);                        // slot 49 (+0x188)
    virtual void unknown190(void);                        // slot 50 (+0x190)
    virtual void unknown198(void);                        // slot 51 (+0x198)
    virtual void GetRefCount(void);                        // slot 52 (+0x1a0)
    virtual void GetTextForParsedSubTag(void);                        // slot 53 (+0x1a8)
    virtual void Copy(void);                        // slot 54 (+0x1b0)
    virtual void BelongsInGroup(void);                        // slot 55 (+0x1b8)
    virtual void CreateGroupData(void);                        // slot 56 (+0x1c0)
    virtual void GetFormEditorIDLength(void);                        // slot 57 (+0x1c8)
    virtual void GetFormEditorID(void);                        // slot 58 (+0x1d0)
    virtual void SetFormEditorID(void);                        // slot 59 (+0x1d8)
    virtual void IsParentForm(void);                        // slot 60 (+0x1e0)
    virtual void IsParentFormTree(void);                        // slot 61 (+0x1e8)
    virtual void IsFormTypeChild(void);                        // slot 62 (+0x1f0)
    virtual void LoopingActivate(void);                        // slot 63 (+0x1f8)
    virtual void Activate(void);                        // slot 64 (+0x200)
    virtual void SetFormID(void);                        // slot 65 (+0x208)
    virtual void GetObjectTypeName(void);                        // slot 66 (+0x210)
    virtual void QAvailableInGame(void);                        // slot 67 (+0x218)
    virtual void GetObjectTemplate(void);                        // slot 68 (+0x220)
    virtual void GetPreviewTransform(void);                        // slot 69 (+0x228)
    virtual void GetSoundTagComponent(void);                        // slot 70 (+0x230)
    virtual void GetFilledSlots(void);                        // slot 71 (+0x238)
    virtual void GetFilledSlotsImpl(void);                        // slot 72 (+0x240)
    virtual void GetDesirability(void);                        // slot 73 (+0x248)

    // src: PC_PDB_2019 0x140153690 (GetFile with its parameter)
    TESFile* GetFile(int aiIndex) const;
    // src: PC_PDB_2019 0x1401549f0 (AddCompileIndex with its parameters)
    static void AddCompileIndex(unsigned int& auiFormID, TESFile* apFile);
    // src: PC_PDB_2019 0x140152c90 (GetFormByNumericID with its parameter)
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    bool GetInitialized() const { return ((iFormFlags >> 3) & 1) != 0; }

    // src: PC_PDB_2019 0x140153d70 (SetInitialized with its parameter)
    void SetInitialized(bool abInitialized);

    uint8_t unknown008[0x8];
    unsigned int iFormFlags;              // 0x10
    unsigned int iFormID;                 // 0x14
    unsigned short sInGameFormFlags;      // 0x18
    unsigned char cFormType;              // 0x1a
    uint8_t unknown01B[0x5];
};


// src: PDB 1.10.155 (base and the member; the size, 0x28)
class BGSStoryManagerTreeForm : public TESForm
{
public:
    virtual void QChildCount(void);   // slot 74 (+0x250)
    virtual void GetChild(void);   // slot 75 (+0x258)

    unsigned int iLastVisitorID;
    uint8_t unknown024[0x4];
};


// src: PDB 1.10.155 (class TESCondition: the member)
class TESCondition
{
public:
    class TESConditionItem* pHead;

    // src: PC_PDB_2019 0x14072aae0 (InitItem with its parameter)
    void InitItem(TESForm* apForm);
};


// src: PDB 1.10.155 (the class, its bases and members at their offsets; the size, 0x2f0)
class TESQuest : public BGSStoryManagerTreeForm, public TESFullName
{
public:
    virtual ~TESQuest();
    virtual void InitItemImpl();
    virtual TESCondition* QConditions();
    virtual void unknown268(void);   // slot 77 (+0x268)

    // src: PC_PDB_2019 0x1405e07d0 (InitSearchTables)
    void InitSearchTables();
    // src: PC_PDB_2019 0x1405d9ab0 (UpdateAliasForcedFromFlags)
    void UpdateAliasForcedFromFlags();
    // src: PC_PDB_2019 0x1405d6b10 (CheckForRepeatConditions)
    void CheckForRepeatConditions();

    bool QEnabled() const { return ((data.usFlags >> 0) & 1) != 0; }
    bool QWantDormant() const { return ((data.usFlags >> 14) & 1) != 0; }

    uint8_t InitializeData[0x38];
    BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> pAliasesA;   // 70
    uint8_t SaveGame[0x50];
    BGSLocation* pNonDormantLocation;                            // d8
    TESGlobal* pQuestCompleteXPGlobal;                            // e0
    uint8_t unknown0E8[0x8];
    QUEST_DATA data;                                              // f0
    unsigned int uiEventID;                                       // f8
    uint8_t unknown0FC[0x4];
    BSTArray<class TESQuestStage*, BSTArrayHeapAllocator> m_listStages;        // 100
    BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator> m_listObjectives;      // 118
    uint8_t SetOnLocalMap[0x60];
    TESCondition objConditions;                                   // 190
    TESCondition StoryManagerConditions;                          // 198
    uint8_t unknown1A0[0x108];
    BSTArray<TESGlobal*, BSTArrayHeapAllocator>* pTextGlobalA;    // 2a8
    uint8_t unknown2B0[0x40];
};

// src: PDB 1.10.155 (bases, the members at their offsets; the size, 0x140)
class BGSLocation : public TESForm
{
public:
    uint8_t InitComponent[0x120];
};

// src: PDB 1.10.155 (base, the members; the size, 0x38)
class TESGlobal : public TESForm
{
public:
    uint8_t InitComponent[0x18];
};

// src: PDB 1.10.155 (the virtual functions and the member; the size, 0x28)
class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();
    virtual void Load(void);
    virtual void InitItem(TESForm* apForm) = 0;

    uint8_t unknown008data[0x20];
};


// src: PDB 1.10.155 (the members at their offsets; the size, 0x28)
class TESQuestStageItem
{
public:
    bool GetEndQuest() const { return (m_Data & 1) != 0; }

    TESCondition objConditions;                    // 0
    TESQuest* m_pNextQuest;                        // 8
    uint8_t InitializeDataComponent[0x4];                       // 10
    unsigned char m_Data;                          // 14
    unsigned char ucIndex;                         // 15
    bool m_bHasLogEntry;                           // 16
    uint8_t unknown017;                            // 17
    TESQuest* m_pOwner;                            // 18
};

// src: PDB 1.10.155 (the members; the size, 0x20)
class TESQuestStage
{
public:
    // src: PC_PDB_2019 0x1405f9010 (InitItem with its parameter)
    void InitItem(TESForm* apForm);

    BSTArray<TESQuestStageItem*, BSTArrayHeapAllocator> ListStageItemsA;   // 0
    QUEST_STAGE_DATA m_Data;                                               // 18
};

// src: PDB 1.10.155 (the member; the size, 0x28)
class BGSQuestObjective
{
public:
    // src: PC_PDB_2019 0x140577410 (InitItem with its parameter)
    void InitItem(TESQuest* apQuest);

    uint8_t unknown000[0x28];
};


// src: PDB 1.10.155 (base, GetEventIndex with its parameter)
class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager>
{
public:
    // src: PC_PDB_2019 0x1407ed270 (GetEventIndex with its parameter)
    unsigned int GetEventIndex(unsigned int auiEventID) const;

    uint8_t unknown000[0x68];
};

// src: PDB 1.10.155 (the member at its offset; the size, 0x370)
class BGSSaveLoadGame
{
public:
    bool GetSaveGameLoading() const { return (iGlobalFlags >> 1) & 1; }

    uint8_t unknown000[0x360];
    unsigned int iGlobalFlags;   // 360
    uint8_t unknown364[0xC];
};

// pSaveLoadGame (src: PDB 1.10.155): a global the shared map does not name, read through its placeholder
extern BGSSaveLoadGame* pSaveLoadGame;

// src: PC_PDB_2019 0x1407fa850 (HandleGoDormant with its parameter); src: PDB 1.10.155 (class)
class BGSStoryTeller
{
public:
    void HandleGoDormant(TESQuest& arQuest);
};

// the story teller (src: PDB 1.10.155): a global the shared map does not name, read through its placeholder
extern BGSStoryTeller* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;

// src: PC_PDB_2019 0x1405d57f0
void TESQuest::InitItemImpl()
{
    AutoMemContext memContext(MC_GAME_QUESTS, false, __FILE__, __LINE__);

    unsigned int uitempint;
    float fDummy = 0.0f; (void)fDummy;

    if (GetInitialized())
        return;

    if (pSaveLoadGame->GetSaveGameLoading())
        InitSearchTables();

    if (uiEventID != 0xffffffff)
    {
        unsigned int uiIdx = BGSStoryEventManager::QInstance().GetEventIndex(uiEventID);
        uiEventID = (uiIdx == 0xffffffff) ? 0xffffffff : uiIdx;
        if (QEnabled())
        {
            data.usFlags &= 0xfffe;
            AddChange(2);
        }
    }

    unsigned int uiAliasCount = pAliasesA.QSize();
    for (unsigned int uiAlias = 0; uiAlias < uiAliasCount; ++uiAlias)
    {
        BGSBaseAlias* pAlias = pAliasesA[uiAlias];
        if (pAlias)
            pAlias->InitItem(this);
    }

    UpdateAliasForcedFromFlags();

    if (pTextGlobalA)
    {
        unsigned int uiGlobalCount = pTextGlobalA->QSize();
        for (unsigned int uiGlobal = 0; uiGlobal < uiGlobalCount; ++uiGlobal)
        {
            unsigned int uiglobid = static_cast<unsigned int>(reinterpret_cast<unsigned __int64>((*pTextGlobalA)[uiGlobal]));
            if (uiglobid == 0)
                continue;

            TESFile* pFile = GetFile(-1);
            AddCompileIndex(uiglobid, pFile);
            TESForm* pForm = GetFormByNumericID(uiglobid);
            if (pForm && pForm->cFormType == 0xb)
            {
                (*pTextGlobalA)[uiGlobal] = static_cast<TESGlobal*>(pForm);
            }
            else
            {
                pTextGlobalA->Remove(uiGlobal, 1);
                --uiGlobal;
                --uiGlobalCount;
            }
        }

        if (pTextGlobalA->QSize() == 0)
        {
            delete pTextGlobalA;
            pTextGlobalA = 0;
        }
    }

    QConditions()->InitItem(this);
    StoryManagerConditions.InitItem(this);

    for (TESQuestStage* pStage : m_listStages)
        pStage->InitItem(this);

    for (BGSQuestObjective* pObj : m_listObjectives)
        pObj->InitItem(this);

    uitempint = static_cast<unsigned int>(reinterpret_cast<unsigned __int64>(pNonDormantLocation));
    if (uitempint != 0)
    {
        TESFile* pFile = GetFile(-1);
        AddCompileIndex(uitempint, pFile);
        BGSLocation* pLoc = dynamic_cast<BGSLocation*>(GetFormByNumericID(uitempint));
        pNonDormantLocation = pLoc;
        if (!pLoc)
            goto SkipDormant;
    }

    if (pNonDormantLocation && !QWantDormant())
    {
        data.usFlags |= 0x4000;
        BSTSingletonSDMBase_pinstanceS_BGSStoryTeller->HandleGoDormant(*this);
        AddChange(2);
    }

SkipDormant:
    uitempint = static_cast<unsigned int>(reinterpret_cast<unsigned __int64>(pQuestCompleteXPGlobal));
    if (uitempint != 0)
    {
        TESFile* pFile = GetFile(-1);
        AddCompileIndex(uitempint, pFile);
        pQuestCompleteXPGlobal = dynamic_cast<TESGlobal*>(GetFormByNumericID(uitempint));
    }

    if (m_listObjectives.QSize() != 0 && data.ucQuestType != 6 && data.ucQuestType != 0)
    {
        bool questCompletes;
        for (TESQuestStage* pStage : m_listStages)
        {
            for (TESQuestStageItem* pItem : pStage->ListStageItemsA)
            {
                bool* apQC[1] = { &questCompletes };
                *apQC[0] = pItem->GetEndQuest();
                if (*apQC[0])
                    goto DoneCompletes;
            }
        }
    }
DoneCompletes:;

    if (QEnabled())
        data.usFlags |= 0x10;
    else
        data.usFlags &= 0xffef;

    CheckForRepeatConditions();
    SetInitialized(true);
}
