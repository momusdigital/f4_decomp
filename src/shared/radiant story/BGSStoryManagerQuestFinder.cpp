// Functions of shared/radiant story/BGSStoryManagerQuestFinder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include <intrin.h>
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/ScatterEntry.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "Actor.h"
#include "shared/BGSPackageDataList.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/BGSStoryEvent.h"
#include "types/BGSStoryManagerQuestNode.h"
#include "types/PeriodicUpdateTimer.h"
#include "types/TESConditionItem.h"
#include "types/BGSStoryManagerTreeForm.h"
#include "types/BGSStoryManagerEventNode.h"
#include "types/ScrapHeap.h"

// @f4 0x1407f23a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSStoryManagerQuestFinder_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSStoryManagerQuestFinder_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSStoryManagerQuestFinder_lambda_3917b636_operator_call

// @f4 0x1407f23f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSStoryManagerQuestFinder_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSStoryManagerQuestFinder_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSStoryManagerQuestFinder_lambda_4b841932_operator_call

// @f4 0x1407f2440  shared/radiant story/BGSStoryManagerQuestFinder.cpp:36
namespace ns_BGSStoryManagerQuestFinder_VisitBranchNode {
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    TESFileArray* SourceFiles;
    unsigned iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
};

class BGSStoryManagerBranchNode;
class TESQuest;
class BGSStoryManagerNodeBase;
class BGSStoryManagerTreeForm;

struct ConditionCheckParams {
    TESObjectREFR *actionRef;
    TESObjectREFR *targetRef;
    const TESQuest* scopeQuest;
    const BGSStoryEvent *scopeEvent;
    void *rest[10];
    ConditionCheckParams(TESObjectREFR *a, TESObjectREFR *b, const TESForm *c);
};

class TESCondition {
public:
    bool IsTrue(ConditionCheckParams &aParamData) const;
    TESConditionItem* pHead;
};

template <class T> class BSTArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
    T &operator[](unsigned i) { return ((T *)allocator.data)[i]; }
};

class BGSStoryManagerTreeVisitor {
public:
    enum VisitControl { kStop = 0, kSkip = 1, kContinue = 2 };
    virtual ~BGSStoryManagerTreeVisitor();
    virtual VisitControl VisitBranchNode(BGSStoryManagerBranchNode &aNode) = 0;
    virtual VisitControl VisitQuestNode(BGSStoryManagerQuestNode &aNode, bool abCanReset) = 0;
    virtual VisitControl VisitQuest(TESQuest &aQuest) = 0;
    virtual void Revert() = 0;
    PeriodicUpdateTimer *timer;
    int currentCursorDepth;
    BGSStoryManagerQuestNode *lastQuestParent;
    BSTArray<BGSStoryManagerTreeForm *> cursorAncestry;
    unsigned queryID;
};

class BGSStoryManagerTreeForm : public TESForm {
public:
    virtual unsigned QChildCount() const;
    virtual BGSStoryManagerTreeForm *GetChild(unsigned aIndex) const;
    virtual TESCondition *QConditions() = 0;
    virtual BGSStoryManagerTreeVisitor::VisitControl AcceptVisitor(BGSStoryManagerTreeVisitor &aVisitor) = 0;
    unsigned lastVisitorID;
};

class BGSStoryManagerNodeBase : public BGSStoryManagerTreeForm {
public:
    virtual unsigned GetQuestsStarted() const = 0;
    BGSStoryManagerBranchNode *parent;
    BGSStoryManagerNodeBase *prevSibling;
    unsigned maxQuests;
    unsigned flags;
    TESCondition conditions;
};

class BGSStoryManagerBranchNode : public BGSStoryManagerNodeBase {
public:
    BSTArray<BGSStoryManagerNodeBase *> children;
};

class BGSStoryManager {
public:
    enum LOG_ENTRY_TYPE { kEntry3 = 3, kEntry4 = 4 };
    void AddLogEntry(LOG_ENTRY_TYPE aeType, const BGSStoryEvent *apEvent, BGSStoryManagerTreeForm *apForm, BGSStoryManagerNodeBase *apParentForm, bool abConsumedEvent, float afTimePassed, float afTimeUntilReset);
};

namespace BSRandom {
int Int(int aMin, int aMax);
}

extern TESObjectREFR *pPlayer_2;
extern BGSStoryManager *BSTSingletonSDMBase_pinstanceS_BGSStoryManager;

class BGSStoryManagerQuestFinder : public BGSStoryManagerTreeVisitor {
public:
    VisitControl VisitBranchNode(BGSStoryManagerBranchNode &aNode);
    unsigned uiEventID;
    const BGSStoryEvent *pEvent;
};

// src: PC_PDB_2019 0x1407f2440
BGSStoryManagerTreeVisitor::VisitControl BGSStoryManagerQuestFinder::VisitBranchNode(BGSStoryManagerBranchNode &aNode) {
    VisitControl result = kContinue;
    if (currentCursorDepth >= 0) {
        BGSStoryManagerTreeForm *cursor = cursorAncestry[currentCursorDepth--];
        result = cursor->AcceptVisitor(*this);
    }
    if (result == kContinue) {
        ConditionCheckParams paramdata(pPlayer_2, pPlayer_2, 0);
        paramdata.scopeEvent = pEvent;
        unsigned maxQuests;
        if (aNode.QConditions()->IsTrue(paramdata) &&
            ((maxQuests = aNode.maxQuests) == 0 || aNode.GetQuestsStarted() < maxQuests)) {
            BSTSingletonSDMBase_pinstanceS_BGSStoryManager->AddLogEntry(BGSStoryManager::kEntry3, pEvent, &aNode, aNode.parent, false, 0.0f, 0.0f);
            unsigned count = aNode.children.count.size;
            if (aNode.flags & 1) {
                unsigned remaining = count;
                for (unsigned i = 0; i < count; ++i) {
                    BGSStoryManagerNodeBase *child = aNode.children[i];
                    if (child->lastVisitorID == queryID || child->IsDeleted())
                        --remaining;
                }

                while (result == kContinue && remaining) {
                    int pick = BSRandom::Int(0, remaining);
                    for (unsigned i = 0; i < count; ++i) {
                        BGSStoryManagerNodeBase *child = aNode.children[i];
                        if (child->lastVisitorID != queryID && !child->IsDeleted()) {
                            if (pick == 0) {
                                result = child->AcceptVisitor(*this);
                                --remaining;
                                break;
                            }
                            --pick;
                        }
                    }
                }
            } else {
                unsigned i = 0;
                do {
                    if (i >= count)
                        break;
                    BGSStoryManagerNodeBase *child = aNode.children[i];
                    if (child->lastVisitorID != queryID && !child->IsDeleted())
                        result = child->AcceptVisitor(*this);
                    ++i;
                } while (result == kContinue);
            }
        } else {
            BSTSingletonSDMBase_pinstanceS_BGSStoryManager->AddLogEntry(BGSStoryManager::kEntry4, pEvent, &aNode, aNode.parent, false, 0.0f, 0.0f);
        }
    }
    if (result != kSkip)
        aNode.lastVisitorID = queryID;
    return result;
}
}   // namespace ns_BGSStoryManagerQuestFinder_VisitBranchNode

// @f4 0x1407f3270  shared/radiant story/BGSStoryManagerQuestFinder.cpp:402
namespace ns_BGSStoryManagerQuestFinder_VisitQuest {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and
// BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class TESQuest;
class BGSStoryManagerBranchNode;

namespace BGSMod {
namespace Template {
class Item;
}  // namespace Template
}  // namespace BGSMod

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_ScrapFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_HeapFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSScrapArray<TESQuest*>.  src: PC_PDB_2019 (BSScrapArray layout)
class Unknown_QuestArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    TESQuest** Data() const { return static_cast<TESQuest**>(pBuffer); }

    void Add(TESQuest* const& item)
    {
        Unknown_ScrapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(TESQuest*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        TESQuest** slot = Data() + index;
        if (slot) {
            *slot = item;
        }
    }
};


// A BSTArray<BGSStoryManagerTreeForm*> on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown_TreeFormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // BSTArray<BGSStoryManagerTreeForm*>::Add<TESQuest*>.  src: f4decomp_symbols.json
    uint32_t BSTArray_BGSStoryManagerTreeForm_BSTArrayHeapAllocator_Add_TESQuest(TESQuest* item);

    BGSStoryManagerTreeForm** Data() const { return static_cast<BGSStoryManagerTreeForm**>(data); }

    void Clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

// The parameters of a condition check.  src: PC_PDB_2019 ConditionCheckParams
struct ConditionCheckParams {
    ConditionCheckParams(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef, const TESForm* apScopeForm);

    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    const TESQuest* pScopeQuest;
    const BGSStoryEvent* pScopeEvent;
    Actor* pScopeActor;
    const BGSPackageDataList* pRunningPackageData;
    BGSMod::Template::Item* pObjectTemplateItem;
    const TESForm* pExtraForms[5];
    uint32_t uiExtraFormCount;
    bool bOutDispFailure;
};

// A list of conditions.  src: PC_PDB_2019 TESCondition
class TESCondition {
public:
    bool IsTrue(ConditionCheckParams& arParams) const;

    TESConditionItem* pHead;
};



// A node of the story manager tree.  src: PC_PDB_2019 BGSStoryManagerNodeBase
class BGSStoryManagerNodeBase : public BGSStoryManagerTreeForm {
public:
    BGSStoryManagerBranchNode* pParent;
    BGSStoryManagerNodeBase* pPrevSibling;
    uint32_t iMaxQuests;
    uint32_t iFlags;
    TESCondition Conditions;
};

// A branch node of the story manager tree.  src: PC_PDB_2019 BGSStoryManagerBranchNode
class BGSStoryManagerBranchNode : public BGSStoryManagerNodeBase {
};

// A quest node of the story manager tree.  src: PC_PDB_2019 BGSStoryManagerQuestNode
class BGSStoryManagerQuestNode : public BGSStoryManagerNodeBase {
};

// A quest.  src: PC_PDB_2019 TESQuest
class TESQuest : public BGSStoryManagerTreeForm {
public:
    bool FillAliases(const BGSStoryEvent* apEvent, PeriodicUpdateTimer* apTimer, bool* apbTimedOut);

    uint64_t unk028;
    uint64_t strFullName_StringData_pData;
    uint64_t InstanceDataA_pBuffer;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t FileOffsetA_pBuffer;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t pAliasesA_pBuffer;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t pAliasedLocMap_pTerminator;
    uint64_t unk0a8;
    uint64_t pAliasedLocMap_pTable;
    uint64_t hAliasedHandlesA_pBuffer;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t pNonDormantLocation;
    uint64_t pQuestCompleteXPGlobal;
    uint64_t cSWFFile_pData;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t m_listStages_pBuffer;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t m_listObjectives_pBuffer;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t StageTable_pTableA;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t ObjectiveTable_pTableA;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t AliasesTable_pTableA;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t objConditions_pHead;
    TESCondition Conditions;
};

// The story manager.  src: PC_PDB_2019 BGSStoryManager
class BGSStoryManager {
public:
    enum LOG_ENTRY_TYPE {
    };

    void AddLogEntry(LOG_ENTRY_TYPE aeType, const BGSStoryEvent* apEvent, BGSStoryManagerTreeForm* apForm, BGSStoryManagerNodeBase* apNode, bool abFlag, float afValue1, float afValue2);
};

// A visitor of the story manager tree.  src: PC_PDB_2019 BGSStoryManagerTreeVisitor
class BGSStoryManagerTreeVisitor {
public:
    enum VisitControl {
        VISIT_STOP = 0,
        VISIT_SKIP_CHILDREN = 1,
        VISIT_CONTINUE = 2
    };

    virtual ~BGSStoryManagerTreeVisitor();
    virtual VisitControl VisitQuest(TESQuest& aQuest) = 0;

    PeriodicUpdateTimer* pTimer;
    int iCurrentCursorDepth;
    BGSStoryManagerQuestNode* pLastQuestParent;
    Unknown_TreeFormArray CursorAncestry;
    uint32_t iQueryID;
};

// Finds the quests an event starts.  src: PC_PDB_2019 BGSStoryManagerQuestFinder
class BGSStoryManagerQuestFinder : public BGSStoryManagerTreeVisitor {
public:
    virtual VisitControl VisitQuest(TESQuest& aQuest);

    uint32_t uiEventID;
    const BGSStoryEvent* pEvent;
    Unknown_QuestArray* pFoundQuestA;
    bool bSharedEvent;
    bool bStillLooking;
};

extern TESObjectREFR* pPlayer_2;
extern BGSStoryManager* BSTSingletonSDMBase_pinstanceS_BGSStoryManager;
extern TESQuest* TESQuest_pCurrPartialQuest;

// Tests a quest against the event and fills its aliases; records the quest when it can start.  src: PC_PDB_2019 0x1407f3270
BGSStoryManagerTreeVisitor::VisitControl BGSStoryManagerQuestFinder::VisitQuest(TESQuest& aQuest)
{
    VisitControl result = VISIT_CONTINUE;
    ConditionCheckParams paramdata(pPlayer_2, pPlayer_2, nullptr);
    paramdata.pScopeEvent = pEvent;
    if (iCurrentCursorDepth < 0 && !aQuest.Conditions.IsTrue(paramdata)) {
        BSTSingletonSDMBase_pinstanceS_BGSStoryManager->AddLogEntry(static_cast<BGSStoryManager::LOG_ENTRY_TYPE>(12), pEvent, &aQuest, pLastQuestParent, false, 0.0f, 0.0f);
    } else {
        bool btimedout = false;
        if (aQuest.FillAliases(pEvent, pTimer, &btimedout)) {
            pFoundQuestA->Add(&aQuest);
            BSTSingletonSDMBase_pinstanceS_BGSStoryManager->AddLogEntry(static_cast<BGSStoryManager::LOG_ENTRY_TYPE>(11), pEvent, &aQuest, pLastQuestParent, (pLastQuestParent->iFlags & 0x20000) == 0, 0.0f, 0.0f);
            result = VISIT_STOP;
        } else if (btimedout) {
            BSTSingletonSDMBase_pinstanceS_BGSStoryManager->AddLogEntry(static_cast<BGSStoryManager::LOG_ENTRY_TYPE>(14), pEvent, &aQuest, pLastQuestParent, false, 0.0f, 0.0f);
            Unknown_TreeFormArray& ancestry = CursorAncestry;
            ancestry.Clear();
            iCurrentCursorDepth = -1;
            if (&aQuest == TESQuest_pCurrPartialQuest) {
                iCurrentCursorDepth = 0;
                ancestry.BSTArray_BGSStoryManagerTreeForm_BSTArrayHeapAllocator_Add_TESQuest(&aQuest);
            }
            for (BGSStoryManagerNodeBase* pNode = pLastQuestParent; pNode && pNode->cFormType != 0x76; pNode = pNode->pParent) {
                ++iCurrentCursorDepth;
                Unknown_HeapFunctor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
                functor.allocator = &ancestry;
                uint32_t index = ancestry.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), ancestry.capacity, sizeof(BGSStoryManagerTreeForm*));
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                if (index != (uint32_t)-1) {
                    BGSStoryManagerTreeForm** slot = ancestry.Data() + index;
                    if (slot) {
                        *slot = pNode;
                    }
                }
            }
            result = VISIT_SKIP_CHILDREN;
        } else {
            BSTSingletonSDMBase_pinstanceS_BGSStoryManager->AddLogEntry(static_cast<BGSStoryManager::LOG_ENTRY_TYPE>(13), pEvent, &aQuest, pLastQuestParent, false, 0.0f, 0.0f);
        }
    }
    aQuest.iLastVisitorID = iQueryID;
    return result;
}
}   // namespace ns_BGSStoryManagerQuestFinder_VisitQuest

// @f4 0x1407f34f0  shared/radiant story/BGSStoryManagerQuestFinder.cpp:490
namespace ns_BGSStoryManagerQuestFinder_Revert {
class BGSRegisteredStoryEvent;
class TESQuest;
template <class T> class BSScrapArray;

template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned int Minimum>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
};

template <class Traits> class BSTScatterTableKernel {
public:
    static void NoOpFunctor(const typename Traits::KeyType& key, const typename Traits::ValueType& value);
};

template <class Key, class Value, class Storage> struct StoryTableKernel {
    typedef BSTScatterTableKernel<
        BSTScatterTableTraits<Key, Value, Storage, BSTScatterTableDefaultHashPolicy<Key>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, Storage>>, 8>>
        Type;
};

template <class Entry> struct StoryTable {
    unsigned char allocatorState[12];
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int nextFree;
    const Entry* endOfChain;
    unsigned char allocatorPadding[8];
    Entry* entries;

    void ResetFreeEntries() {
        freeCount = capacity;
        nextFree = capacity;
    }
};

struct StartedQuestEntry {
    union {
        BGSStoryManagerQuestNode* node;
        const BGSRegisteredStoryEvent* noOpKey;
    };
    union {
        unsigned int startedCount;
        BGSStoryManagerEventNode* noOpValue;
    };
    StartedQuestEntry* next;

    void Discard() const {
        // The shared no-op only takes references; it does not read the entry payload.
        StoryTableKernel<const BGSRegisteredStoryEvent*, BGSStoryManagerEventNode*,
                         BSTScatterTableDefaultKVStorage>::Type::NoOpFunctor(noOpKey, noOpValue);
    }
};

struct FailedQuestEntry {
    TESQuest* quest;
    FailedQuestEntry* next;

    void Discard() const {
        StoryTableKernel<TESQuest*, TESQuest*, BSTSetKeyValuePolicy>::Type::NoOpFunctor(quest, quest);
    }
};

struct StoryTraversalStack : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

class BGSStoryManagerTreeVisitor {
public:
    virtual void Revert();

protected:
    void ResetVisitCount() { visitCount = 0; }

    BGSStoryManagerTreeForm* root;
    int traversalIndex;
    BGSStoryManagerTreeForm* currentNode;
    StoryTraversalStack traversalStack;
    unsigned int visitCount;
};

class BGSStoryManagerQuestFinder : public BGSStoryManagerTreeVisitor {
public:
    virtual void Revert();

private:
    unsigned int uiEventID;
    const BGSStoryEvent* pEvent;
    BSScrapArray<TESQuest*>* pFoundQuestA;
    bool bSharedEvent;
    bool bStillLooking;
    StoryTable<StartedQuestEntry> NumQuestsStarted;
    StoryTable<FailedQuestEntry> KnownFailures;
};

// src: PC_PDB_2019 0x1407f34f0
void BGSStoryManagerQuestFinder::Revert() {
    traversalIndex = -1;
    uiEventID = 0;
    pEvent = nullptr;
    pFoundQuestA = nullptr;
    bSharedEvent = false;
    bStillLooking = false;
    root = nullptr;
    currentNode = nullptr;
    traversalStack.Clear();
    StartedQuestEntry* started = NumQuestsStarted.entries;
    if (started) {
        for (unsigned int remaining = NumQuestsStarted.capacity; remaining; ++started) {
            --remaining;
            if (started->next) {
                started->Discard();
                started->next = nullptr;
            }
        }
    } else {
        NumQuestsStarted.capacity = 0;
    }
    NumQuestsStarted.ResetFreeEntries();

    FailedQuestEntry* failed = KnownFailures.entries;
    if (failed) {
        for (unsigned int remaining = KnownFailures.capacity; remaining; ++failed) {
            --remaining;
            if (failed->next) {
                failed->Discard();
                failed->next = nullptr;
            }
        }
    } else {
        KnownFailures.capacity = 0;
    }
    KnownFailures.ResetFreeEntries();
    ResetVisitCount();
}
}   // namespace ns_BGSStoryManagerQuestFinder_Revert

// @f4 0x1407f35f0  shared/tesforms/character/BGSBaseAlias.h:166
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// BGSStoryManagerQuestFinder_lambda_e37ddb7f_operator_call: notify the optional object, then report success.
int BGSStoryManagerQuestFinder_lambda_e37ddb7f_operator_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}

// @f4 0x1407f3620  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSStoryManagerQuestFinder_lambda_e37ddb7f_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x1407f3660  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSStoryManagerQuestFinder_lambda_d637b4e9_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSStoryManagerQuestFinder_lambda_d637b4e9_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSStoryManagerQuestFinder_lambda_d637b4e9_operator_call

// @f4 0x1407f36e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSStoryManagerQuestFinder_lambda_c6f99800_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSStoryManagerQuestFinder_lambda_c6f99800_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSStoryManagerQuestFinder_lambda_c6f99800_operator_call

// @f4 0x1407f3770  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSStoryManagerQuestFinder_lambda_dd5dc2e4_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSStoryManagerQuestFinder_lambda_dd5dc2e4_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSStoryManagerQuestFinder_lambda_dd5dc2e4_operator_call

// @f4 0x1407f3790  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSStoryManagerQuestFinder_lambda_dd5dc2e4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSStoryManagerQuestFinder_lambda_dd5dc2e4_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSStoryManagerQuestFinder_lambda_dd5dc2e4_helper_func_cdecl

// @f4 0x1407f37e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSStoryManagerQuestFinder_lambda_a67ec6ab_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSStoryManagerQuestFinder_lambda_a67ec6ab_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSStoryManagerQuestFinder_lambda_a67ec6ab_operator_call

// @f4 0x1407f3830  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSStoryManagerQuestFinder_lambda_a67ec6ab_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1407f3890  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BGSStoryManagerTreeForm {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_BGSStoryManagerTreeForm(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_BGSStoryManagerTreeForm

// @f4 0x1407f38f0  bscore/BSTArray.inl:629
namespace ns_BSTArray_BGSStoryManagerTreeForm_BSTArrayHeapAllocator_Add_TESQuest {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_BGSStoryManagerTreeForm_BSTArrayHeapAllocator_Add_TESQuest(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_BGSStoryManagerTreeForm_BSTArrayHeapAllocator_Add_TESQuest

// @f4 0x1407f3950  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BGSStoryManagerQuestNode_BGSStoryManagerQuestFinder: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BGSStoryManagerQuestNode_BGSStoryManagerQuestFinder(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x1407f3970  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BGSStoryManagerQuestNode_BSIntToType {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_BGSStoryManagerQuestNode_BSIntToType(Key** aData, int aInitialValue, Context* context)
{
    Handle uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC.value;
}
}   // namespace ns_BSCRC32_CRC_BGSStoryManagerQuestNode_BSIntToType

// @f4 0x1407f3990  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_TESQuest_BGSStoryManagerQuestFinder: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_TESQuest_BGSStoryManagerQuestFinder(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x1407f39b0  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_TESQuest_BSIntToType {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_TESQuest_BSIntToType(Key** aData, int aInitialValue, Context* context)
{
    Handle uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC.value;
}
}   // namespace ns_BSCRC32_CRC_TESQuest_BSIntToType

// @f4 0x1407f3a30  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BGSStoryManagerTreeForm(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x1407f3a80  bscore/bstarrayalg.h:220
namespace ns_Find_TESQuest_BSTArrayHeapAllocator_BGSStoryManagerTreeForm {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_TESQuest_BSTArrayHeapAllocator_BGSStoryManagerTreeForm(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESQuest_BSTArrayHeapAllocator_BGSStoryManagerTreeForm

// @f4 0x1407f3ad0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BGSStoryManagerQuestFinder {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_BGSStoryManagerQuestFinder(Table* t, Entry* apTable, uint32_t auiHashValue, uint64_t* aKey, uint32_t* aValue) {
    Entry* found = 0;
    if (apTable) {
        Entry* e = &apTable[auiHashValue & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *aKey;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSStoryManagerQuestFinder

// @f4 0x1407f3ba0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSStoryManagerQuestNode_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSStoryManagerQuestNode(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BGSStoryManagerQuestNode_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, aKey, aValue, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSStoryManagerQuestNode(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, aKey, aValue, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, aKey, aValue, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSStoryManagerQuestNode_NoOpPreviousValueFunctor

// @f4 0x1407f3d10  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESQuest_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor {
struct ScatterEntry {
    uint64_t key;
    ScatterEntry* next;

    ScatterEntry(const uint64_t& newKey, ScatterEntry* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TESQuest_BSTSetKeyValuePolicy(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert 8-byte key into scatter set without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint64_t* key);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESQuest_BSTSetKeyValuePolicy(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESQuest_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor

// @f4 0x1407f3e40  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSStoryManagerQuestNode_uint_BSTScatterTableKernel {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool BSTScatterTableKernel_SetAt_BGSStoryManagerQuestNode_NoOpPreviousValueFunctor(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void BSTScatterTableBase_Rehash_BGSStoryManagerQuestNode(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey(uint64_t key)
{
    uint32_t result;
    BSCRC32_GenerateCRC_uint64(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void BSTScatterTableBase_SetAtImpl_BGSStoryManagerQuestNode_uint_BSTScatterTableKernel(ScatterTableHeader20* table, const uint64_t* aKey, void* aValue, void* arPreviousValue)
{
    const uint32_t hash = HashKey(*aKey);
    while (!BSTScatterTableKernel_SetAt_BGSStoryManagerQuestNode_NoOpPreviousValueFunctor(table, table->entries, hash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSStoryManagerQuestNode(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSStoryManagerQuestNode_uint_BSTScatterTableKernel

// @f4 0x1407f3ed0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESQuest_BSTSetKeyValuePolicy_BSTScatterTableKernel {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool BSTScatterTableKernel_SetAt_TESQuest_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void BSTScatterTableBase_Rehash_TESQuest_BSTSetKeyValuePolicy(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey(uint64_t key)
{
    uint32_t result;
    BSCRC32_GenerateCRC_uint64(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void BSTScatterTableBase_SetAtImpl_TESQuest_BSTSetKeyValuePolicy_BSTScatterTableKernel(ScatterTableHeader20* table, const uint64_t* aKey, void* aValue, void* arPreviousValue)
{
    const uint32_t hash = HashKey(*aKey);
    while (!BSTScatterTableKernel_SetAt_TESQuest_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(table, table->entries, hash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_TESQuest_BSTSetKeyValuePolicy(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESQuest_BSTSetKeyValuePolicy_BSTScatterTableKernel

// @f4 0x1407f4000  bscore/BSTArray.inl:602
namespace ns_BSTArray_TESQuest_BSScrapArrayAllocator_Add_BGSStoryManagerQuestFinder {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator
{
    BSTArrayBase count;
};

// Appends a pointer and hands back its index.
uint32_t BSTArray_TESQuest_BSScrapArrayAllocator_Add_BGSStoryManagerQuestFinder(ScrapPointerArray* array, void* const& amValue)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->count.AddUninitialized(allocator, available, sizeof(amValue));
    new (array->elements + index) void*(amValue);
    return index;
}
}   // namespace ns_BSTArray_TESQuest_BSScrapArrayAllocator_Add_BGSStoryManagerQuestFinder

// @f4 0x1407f4070  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSStoryManagerTreeForm_BSTArrayHeapAllocator_AddUninitialized {
struct BGSStoryManagerTreeForm;  // BGSStoryManagerTreeForm

// BSTArray<BGSStoryManagerTreeForm*, BSTArrayHeapAllocator>
struct BGSStoryManagerTreeFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSStoryManagerTreeFormPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSStoryManagerTreeForm*));
}
}   // namespace ns_BSTArray_BGSStoryManagerTreeForm_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1407f40b0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSStoryManagerQuestNode {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSStoryManagerQuestNode(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSStoryManagerQuestNode

// @f4 0x1407f4100  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESQuest_BSTSetKeyValuePolicy {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TESQuest_BSTSetKeyValuePolicy(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESQuest_BSTSetKeyValuePolicy

// @f4 0x1407f4200  bscore/BSTScatterTable.h:301
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_BGSStoryManagerQuestFinder_2(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

// @f4 0x1407f42b0  bscore/BSTScatterTable.h:1133
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_BGSStoryManagerQuestNode(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}

// @f4 0x1407f4350  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_TESQuest_BSTSetKeyValuePolicy {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct Entry {
    uint64_t val;
    Entry* next;
};

struct Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry* sentinel;
    uint64_t f18;
    Entry* entries;

    // Looks up a 64-bit key in the scatter table and stores it on hit.
    // src: reasoned name
    bool Find(const uint64_t* key, uint64_t* out);
};

bool Table::Find(const uint64_t* aKey, uint64_t* aValue) {
    uint32_t h;
    BSCRC32_GenerateCRC_uint64(&h, *aKey, 0);
    Entry* found = 0;
    if (entries) {
        Entry* cur = &entries[h & (capacity - 1)];
        if (cur && cur->next) {
            uint64_t k = *aKey;
            do {
                if (cur->val == k) {
                    found = cur;
                    break;
                }
                cur = cur->next;
            } while (cur && cur != sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESQuest_BSTSetKeyValuePolicy

// @f4 0x1407f43f0  bscore/bstset.h:68
namespace ns_BSTSetBase_GetIsElement_TESQuest {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    ScatterTable table;
};

// src: reasoned name (hash-set membership test)
bool ScatterSetContains(Owner* owner, const uint64_t& arElem)
{
    return owner->table.find(arElem) ? true : false;
}
}   // namespace ns_BSTSetBase_GetIsElement_TESQuest

// @f4 0x1407f4480  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSStoryManagerQuestNode {
// BSTScatterTableEntry: pNext at 0x10, 24 bytes total // src: PDB 1.10.155
struct ScatterEntry
{
    void* key;             // 0x00
    void* value;           // 0x08
    ScatterEntry* pNext;   // 0x10
};

// BSTScatterTableKernel: gap0@0 (1 byte), uiSize@4, uiFree@8, uiLastFree@C, pTerminator@10 // src: PDB 1.10.155
struct ScatterKernel
{
    char gap0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ScatterEntry* pTerminator;

    ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSStoryManagerQuestNode(ScatterEntry* apTable);
};

// BSTScatterTableKernel<...>::GetNewEntry  // src: PDB 1.10.155
ScatterEntry* ScatterKernel::BSTScatterTableKernel_GetNewEntry_BGSStoryManagerQuestNode(ScatterEntry* apTable)
{
    unsigned int freeCount = uiFree;
    ScatterEntry* result = nullptr;
    if (freeCount != 0)
    {
        unsigned int mask = uiSize - 1;
        do
        {
            uiLastFree = (uiLastFree - 1) & mask;
            if (apTable[uiLastFree].pNext == nullptr)
                result = &apTable[uiLastFree];
        } while (result == nullptr);
        uiFree = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSStoryManagerQuestNode

// @f4 0x1407f44e0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TESQuest_BSTSetKeyValuePolicy {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_TESQuest_BSTSetKeyValuePolicy(HashTable* table, HashEntry* apTable)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &apTable[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESQuest_BSTSetKeyValuePolicy

// @f4 0x1407f4530  shared/radiant story/BGSStoryManagerQuestNode.h:41
extern float real_3d2aaaab;
float BGSStoryManagerQuestNode_GetQuestHoursUntilReset();

float BGSStoryManagerQuestNode_GetQuestDaysUntilReset()
{
    return BGSStoryManagerQuestNode_GetQuestHoursUntilReset() * real_3d2aaaab;
}

// @f4 0x1407f4550  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BGSStoryManagerQuestNode_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_BGSStoryManagerQuestNode_Hash(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BGSStoryManagerQuestNode_Hash

// @f4 0x1407f4570  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_TESQuest_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_TESQuest_Hash(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_TESQuest_Hash

// @f4 0x1407f4710  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSStoryManagerQuestNode {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BGSStoryManagerQuestNode_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_BGSStoryManagerQuestNode();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BGSStoryManagerQuestNode() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BGSStoryManagerQuestNode_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSStoryManagerQuestNode

// @f4 0x1407f4820  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_TESQuest_BSTSetKeyValuePolicy {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_TESQuest_BSTSetKeyValuePolicy
{
    unsigned __int64 key;
    Entry_BSTScatterTableBase_Rehash_TESQuest_BSTSetKeyValuePolicy* next;
};

struct Table_BSTScatterTableBase_Rehash_TESQuest_BSTSetKeyValuePolicy
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_TESQuest_BSTSetKeyValuePolicy* entries;
};

void BSTScatterTableKernel_SetAt_TESQuest_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_TESQuest_BSTSetKeyValuePolicy* table, Entry_BSTScatterTableBase_Rehash_TESQuest_BSTSetKeyValuePolicy* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_TESQuest_BSTSetKeyValuePolicy* source);

void BSTScatterTableBase_Rehash_TESQuest_BSTSetKeyValuePolicy(Table_BSTScatterTableBase_Rehash_TESQuest_BSTSetKeyValuePolicy* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_TESQuest_BSTSetKeyValuePolicy* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_TESQuest_BSTSetKeyValuePolicy* entries = (Entry_BSTScatterTableBase_Rehash_TESQuest_BSTSetKeyValuePolicy*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_TESQuest_BSTSetKeyValuePolicy), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_TESQuest_BSTSetKeyValuePolicy* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_TESQuest_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESQuest_BSTSetKeyValuePolicy

// @f4 0x1407f4940  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSStoryManagerQuestNode_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSStoryManagerQuestNode(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BGSStoryManagerQuestNode_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSStoryManagerQuestNode(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSStoryManagerQuestNode_BSTScatterTableHeapAllocator

// @f4 0x1407f4a90  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESQuest_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_TESQuest_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESQuest_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x1407f4c30  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSStoryManagerQuestNode_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSStoryManagerQuestNode(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSStoryManagerQuestNode_uint_BSTScatterTableHeapAllocator(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSStoryManagerQuestNode_NoOpPreviousValueFunctor(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BGSStoryManagerQuestNode(map);
}

// @f4 0x1407f4cc0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESQuest_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESQuest_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TESQuest_BSTSetKeyValuePolicy(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESQuest_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESQuest_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_TESQuest_BSTSetKeyValuePolicy(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESQuest_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x142a6b2d0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSStoryManagerQuestFinder {
extern float DEG_1_BGSStoryManagerQuestFinder;
extern float DEG_15_BGSStoryManagerQuestFinder;

// Derives one global setting from another at startup.
void init_DEG_15_BGSStoryManagerQuestFinder()
{
    DEG_15_BGSStoryManagerQuestFinder = DEG_1_BGSStoryManagerQuestFinder * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSStoryManagerQuestFinder

// @f4 0x142a6b2f0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSStoryManagerQuestFinder {
extern float DEG_TO_RAD_BGSStoryManagerQuestFinder;
extern float DEG_1_BGSStoryManagerQuestFinder;

void init_DEG_1_BGSStoryManagerQuestFinder()
{
    DEG_1_BGSStoryManagerQuestFinder = DEG_TO_RAD_BGSStoryManagerQuestFinder;
}
}   // namespace ns_init_DEG_1_BGSStoryManagerQuestFinder

// @f4 0x142a6b310  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSStoryManagerQuestFinder[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSStoryManagerQuestFinder()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSStoryManagerQuestFinder, 0);
}

// @f4 0x142a6b320  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSStoryManagerQuestFinder {
extern float fHk2BSScaleSC_BGSStoryManagerQuestFinder;
extern float fBS2HkScaleSC_BGSStoryManagerQuestFinder;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSStoryManagerQuestFinder()
{
    fBS2HkScaleSC_BGSStoryManagerQuestFinder = 1.0f / fHk2BSScaleSC_BGSStoryManagerQuestFinder;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSStoryManagerQuestFinder

// @f4 0x142a6b340  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSStoryManagerQuestFinder {
extern float DEG_15_BGSStoryManagerQuestFinder;
extern float fMaxAngleToConsiderForwardC_BGSStoryManagerQuestFinder;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSStoryManagerQuestFinder()
{
    fMaxAngleToConsiderForwardC_BGSStoryManagerQuestFinder = DEG_15_BGSStoryManagerQuestFinder;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSStoryManagerQuestFinder

// @f4 0x142a6b360  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSStoryManagerQuestFinder {
extern float DEG_1_BGSStoryManagerQuestFinder;
extern float fSmallAngleS_BGSStoryManagerQuestFinder;

void init_Movement_Constants_fSmallAngleS_BGSStoryManagerQuestFinder()
{
    fSmallAngleS_BGSStoryManagerQuestFinder = DEG_1_BGSStoryManagerQuestFinder;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSStoryManagerQuestFinder

// @f4 0x142a6b380  bspathfinding/MovementDefines.h:208
extern float DEG_1_BGSStoryManagerQuestFinder;
extern float fSmallAngleSpeedS_BGSStoryManagerQuestFinder;

void init_Movement_Constants_fSmallAngleSpeedS_BGSStoryManagerQuestFinder()
{
    fSmallAngleSpeedS_BGSStoryManagerQuestFinder = DEG_1_BGSStoryManagerQuestFinder;
}

// @f4 0x142a6b3a0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSStoryManagerQuestFinder {
extern float fBS2HkScaleSC_BGSStoryManagerQuestFinder;
extern float vBS2HkScaleSC_BGSStoryManagerQuestFinder;
extern float vBS2HkScaleSC_m128_f32_1_BGSStoryManagerQuestFinder;
extern float vBS2HkScaleSC_m128_f32_2_BGSStoryManagerQuestFinder;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BGSStoryManagerQuestFinder()
{
    vBS2HkScaleSC_BGSStoryManagerQuestFinder = fBS2HkScaleSC_BGSStoryManagerQuestFinder;
    vBS2HkScaleSC_m128_f32_1_BGSStoryManagerQuestFinder = fBS2HkScaleSC_BGSStoryManagerQuestFinder;
    vBS2HkScaleSC_m128_f32_2_BGSStoryManagerQuestFinder = fBS2HkScaleSC_BGSStoryManagerQuestFinder;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSStoryManagerQuestFinder

// @f4 0x142a6b3d0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSStoryManagerQuestFinder {
extern float fHk2BSScaleSC_BGSStoryManagerQuestFinder;
extern float vHk2BSScaleSC_BGSStoryManagerQuestFinder;
extern float vHk2BSScaleSC_m128_f32_1_BGSStoryManagerQuestFinder;
extern float vHk2BSScaleSC_m128_f32_2_BGSStoryManagerQuestFinder;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BGSStoryManagerQuestFinder()
{
    vHk2BSScaleSC_BGSStoryManagerQuestFinder = fHk2BSScaleSC_BGSStoryManagerQuestFinder;
    vHk2BSScaleSC_m128_f32_1_BGSStoryManagerQuestFinder = fHk2BSScaleSC_BGSStoryManagerQuestFinder;
    vHk2BSScaleSC_m128_f32_2_BGSStoryManagerQuestFinder = fHk2BSScaleSC_BGSStoryManagerQuestFinder;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSStoryManagerQuestFinder

// @f4 0x142bc20c0
struct HandleReference
{
    virtual ~HandleReference();
    virtual void DeleteThis();

    volatile long packedCount;

    void Release()
    {
        if ((_InterlockedDecrement(&packedCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct HandleEntry
{
    HandleReference* reference;
    uint64_t generation;
};

const int32_t HandleCapacity = 0x200000;
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[HandleCapacity];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSStoryManagerQuestFinder()
{
    int32_t index = HandleCapacity - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + HandleCapacity;
    for (; index >= 0; --index)
    {
        HandleReference* reference = (--entry)->reference;
        if (reference)
            reference->Release();
    }
}
