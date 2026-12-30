// Functions of shared/radiant story/BGSStoryManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <new>
#include "BSTArray_inst.h"
#include "TESForm.h"
#include <string.h>
#include <stddef.h>
#include <intrin.h>
#include "shared/Counts.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/ManagedObject.h"
#include "shared/OwnedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTableEntry.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "shared/BGSPackageDataList.h"
#include "BSTSingletonSDM.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "types/BGSStoryEvent.h"
#include "types/BGSStoryManagerBranchNode.h"
#include "types/BGSStoryManagerNodeBase.h"
#include "types/BGSStoryManagerEventNode.h"
#include "types/BGSStoryManagerQuestNode.h"
#include "types/BGSStoryManagerQuestFinder.h"
#include "enums/BSContainer.h"

// @f4 0x1407ee510  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSStoryManager_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSStoryManager_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSStoryManager_lambda_3917b636_operator_call

// @f4 0x1407ee560  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSStoryManager_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSStoryManager_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSStoryManager_lambda_4b841932_operator_call

// @f4 0x1407ee6b0  shared/radiant story/BGSStoryManager.cpp:60
namespace ns_BGSStoryManager_dtor {
struct BGSStoryManager;
class BGSStoryManagerQuestFinder;

struct Member20_Object
{
	char data[0x28];
};

struct BGSStoryManager
{
	void** pVtable;
	char pad08[0x18];
	Member20_Object k20;
	BGSStoryManagerQuestFinder* pVisitor;
	char pad50[0x8];
	unsigned __int64 pLog;
};

class BGSStoryManagerQuestFinder
{

public:
	virtual void V0(unsigned int);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BGSStoryManager;
extern void* BGSStoryManager_vftable[];
void BSLog_dtor(unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor_BGSRegisteredStoryEvent(void*);

void BGSStoryManager_dtor(BGSStoryManager* apThis)
{
	unsigned __int64 u582 = apThis->pLog;
	apThis->pVtable = BGSStoryManager_vftable;
	if (u582)
	{
	BSLog_dtor(u582);
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)u582, false);
	}
	BGSStoryManagerQuestFinder* p482 = apThis->pVisitor;
	if (p482)
	{
	p482->V0(1);
	}
	BSTScatterTableBase_dtor_BGSRegisteredStoryEvent(&apThis->k20);
	BSTSingletonSDMBase_pinstanceS_BGSStoryManager = 0;
}
}   // namespace ns_BGSStoryManager_dtor

// @f4 0x1407ee740  shared/radiant story/BGSStoryManager.cpp:96
namespace ns_BGSStoryManager_GetQuestsForEvent {

class BGSStoryManagerBranchNode;
class TESQuest;
class PeriodicUpdateTimer;
class BGSStoryManagerNodeBase;
class BGSStoryManagerTreeForm;

namespace BGSMod {
namespace Template {
class Item;
}
} // namespace BGSMod
struct ConditionCheckParams {
  TESObjectREFR *pActionRef;
  TESObjectREFR *pTargetRef;
  const TESQuest *pScopeQuest;
  const BGSStoryEvent *pScopeEvent;
  Actor *pScopeActor;
  const BGSPackageDataList *pRunningPackageData;
  BGSMod::Template::Item *pObjectTemplateItem;
  const TESForm *pExtraForms[5];
  unsigned uiExtraFormCount;
  bool bOutDispFailure;
  ConditionCheckParams(TESObjectREFR *a, TESObjectREFR *b, const TESForm *c);
};

class TESConditionItem;
class TESCondition {
public:
  bool IsTrue(ConditionCheckParams &aParamData) const;
  TESConditionItem* pHead;
};

template <class T> class BSTArray {
public:
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  T &operator[](unsigned i) { return (allocator.data)[i]; }
};

class BGSStoryManagerTreeVisitor {
public:
  enum VisitControl { kStop = 0, kTimedOut = 1, kContinue = 2 };
  virtual ~BGSStoryManagerTreeVisitor();
  virtual VisitControl VisitBranchNode(BGSStoryManagerBranchNode &aNode) = 0;
  virtual VisitControl VisitQuestNode(BGSStoryManagerQuestNode &aNode,
                                      bool abCanReset) = 0;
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
  virtual BGSStoryManagerTreeVisitor::VisitControl
  AcceptVisitor(BGSStoryManagerTreeVisitor &aVisitor) = 0;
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

class BGSStoryManagerEventNode : public BGSStoryManagerBranchNode {};
template <class T> class BSScrapArray;
class BGSStoryManagerQuestFinder : public BGSStoryManagerTreeVisitor {
public:
  unsigned uiEventID;
  const BGSStoryEvent *pEvent;
  BSScrapArray<TESQuest *> *pFoundQuestA;
  bool bSharedEvent, bStillLooking;
};
class BGSRegisteredStoryEvent {
public:
  const char *QName() const;
};
class BGSStoryEventManager {
public:
  const BGSRegisteredStoryEvent *GetEventData(unsigned) const;
  void BuildDisplayStringForEvent(char *, unsigned, const BGSStoryEvent &);
};
extern BGSStoryEventManager &BSTSingletonImplicit_BGSStoryEventManager_QInstance();
extern TESObjectREFR *pPlayer_2;
extern bool bEnableStoryManagerLogging_uValue_str;
extern unsigned iStoryManagerLoggingEvent_uValue_str;
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(void *, size_t, unsigned, bool);
extern int FormatTextBuffer(char *, size_t, const char *, ...);
class BSLog {
public:
  BSLog(const char *, const char *, bool, unsigned, unsigned) throw();
  bool WriteEntry(const char *, bool);
  void *sLogName, *sLogPath;
  bool bAddTimestamps;
  unsigned uiLogsToKeep;
  BSSpinLock kBufferLock;
  char *pBuffer;
  const unsigned uiBufferSizeC;
  char *pWritePos, *pReadPos;
  bool bFolderExists, bFileOpen;
  unsigned char kLog[16];
  static __forceinline void *operator new(size_t n) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, n, 0, false);
  }
};
class BGSStoryManager {
public:
  void *managerBase[2];
  BGSStoryManagerBranchNode *pRoot;
  unsigned char EventBranchMap[48];
  BGSStoryManagerQuestFinder *pVisitor;
  unsigned iNextQueryID;
  BSLog *pLog;
  BGSStoryManagerEventNode *
  GetNodeForEvent(const BGSRegisteredStoryEvent *) const;
  void GetQuestsForEvent(const BGSStoryEvent *, PeriodicUpdateTimer *, bool &,
                         bool &, bool &, BSScrapArray<TESQuest *> &);
  enum LOG_ENTRY_TYPE {
    Started,
    TimedOut,
    Finished,
    NodePassed,
    NodeFailed,
    NodeLimit,
    QuestRunning,
    WaitingForReset,
    QuestRunOnce,
    WaitingForSiblings,
    NodeReset,
    QuestPassed,
    ConditionsFailed,
    AliasesFailed,
    AliasesTimedOut
  };
  __forceinline void AddLogEntry(LOG_ENTRY_TYPE entry,
                                 const BGSStoryEvent *event,
                                 BGSStoryManagerTreeForm *form = 0,
                                 BGSStoryManagerNodeBase *parent = 0,
                                 bool consumed = false, float timePassed = 0.0f,
                                 float untilReset = 0.0f) {
    if (!bEnableStoryManagerLogging_uValue_str || !event ||
        (iStoryManagerLoggingEvent_uValue_str != ~0u && iStoryManagerLoggingEvent_uValue_str != event->uiIndex))
      return;
    char cbuf[1024], cparentDashes[260], peventbuf[1024];
    cbuf[0] = 0;
    unsigned depth = 0;
    for (const BGSStoryManagerNodeBase *ancestor = parent; ancestor;
         ancestor = ancestor->parent)
      ++depth;
    memset(cparentDashes, '-', depth);
    cparentDashes[depth] = 0;
    switch (entry) {
    case NodePassed:
      FormatTextBuffer(cbuf, sizeof(cbuf), "%sNode '%s' passed\r\n",
                       cparentDashes, form->GetFormEditorID());
      break;
    case NodeFailed:
      FormatTextBuffer(cbuf, sizeof(cbuf), "%sNode '%s' failed conditions\r\n",
                       cparentDashes, form->GetFormEditorID());
      break;
    case NodeLimit:
      FormatTextBuffer(
          cbuf, sizeof(cbuf),
          "%sNode '%s' has reached its maximum number of running quests\r\n",
          cparentDashes, form->GetFormEditorID());
      break;
    case QuestRunning:
      FormatTextBuffer(cbuf, sizeof(cbuf),
                       "%sQuest '%s' under Node '%s' is already running\r\n",
                       cparentDashes, form->GetFormEditorID(),
                       parent->GetFormEditorID());
      break;
    case WaitingForReset:
      FormatTextBuffer(cbuf, sizeof(cbuf),
                       "%sQuest '%s' under Node '%s' waiting for reset "
                       "(%4.2f/%4.2f hours)\r\n",
                       cparentDashes, form->GetFormEditorID(),
                       parent->GetFormEditorID(), timePassed * 24.0f,
                       untilReset * 24.0f);
      break;
    case QuestRunOnce:
      FormatTextBuffer(cbuf, sizeof(cbuf),
                       "%sQuest '%s' under Node '%s' has already been run and "
                       "cannot be run again.\r\n",
                       cparentDashes, form->GetFormEditorID(),
                       parent->GetFormEditorID());
      break;
    case WaitingForSiblings:
      FormatTextBuffer(
          cbuf, sizeof(cbuf),
          "%sQuest '%s' under Node '%s' has already been run and cannot be run "
          "again because it is under a do all before repeating node.\r\n",
          cparentDashes, form->GetFormEditorID(), parent->GetFormEditorID());
      break;
    case NodeReset:
      FormatTextBuffer(cbuf, sizeof(cbuf),
                       "%sNode '%s' is flagged as do all before repeating and "
                       "is resetting after failing to pick a quest.\r\n",
                       cparentDashes, form->GetFormEditorID());
      break;
    case QuestPassed:
      FormatTextBuffer(cbuf, sizeof(cbuf), "%sQuest '%s' passed %s\r\n",
                       cparentDashes, form->GetFormEditorID(),
                       consumed ? "(ate event)" : "(shared event)");
      break;
    case ConditionsFailed:
      FormatTextBuffer(cbuf, sizeof(cbuf), "%sQuest '%s' failed conditions\r\n",
                       cparentDashes, form->GetFormEditorID());
      break;
    case AliasesFailed:
      FormatTextBuffer(cbuf, sizeof(cbuf),
                       "%sQuest '%s' failed to fill aliases\r\n", cparentDashes,
                       form->GetFormEditorID());
      break;
    case AliasesTimedOut:
      FormatTextBuffer(cbuf, sizeof(cbuf),
                       "%sQuest '%s' timed out filling aliases\r\n",
                       cparentDashes, form->GetFormEditorID());
      break;
    case Started: {
      const unsigned eventIndex = event->uiIndex;
      const BGSRegisteredStoryEvent *record =
          BSTSingletonImplicit_BGSStoryEventManager_QInstance().GetEventData(eventIndex);
      BSTSingletonImplicit_BGSStoryEventManager_QInstance().BuildDisplayStringForEvent(peventbuf, sizeof(peventbuf),
                                                 *event);
      const unsigned eventID = event->uiID;
      FormatTextBuffer(cbuf, sizeof(cbuf),
                       "Started processing event %08X: %s - %s\r\n", eventID,
                       record->QName(), peventbuf);
      break;
    }
    case TimedOut:
      BSTSingletonImplicit_BGSStoryEventManager_QInstance().BuildDisplayStringForEvent(peventbuf, sizeof(peventbuf),
                                                 *event);
      FormatTextBuffer(cbuf, sizeof(cbuf), "Timed out processing event\r\n");
      break;
    case Finished:
      BSTSingletonImplicit_BGSStoryEventManager_QInstance().BuildDisplayStringForEvent(peventbuf, sizeof(peventbuf),
                                                 *event);
      FormatTextBuffer(cbuf, sizeof(cbuf), "Finished process event.\r\n");
      break;
    }
    if (strlen(cbuf)) {
      if (!pLog)
        pLog = new BSLog("StoryManager", "Logs/StoryManager", true, 4, 2048);
      pLog->WriteEntry(cbuf, false);
    }
  }
};
// src: PC_PDB_2019 0x1407ee740
void BGSStoryManager::GetQuestsForEvent(const BGSStoryEvent *apEvent,
                                        PeriodicUpdateTimer *apTimer,
                                        bool &arbTimedOut, bool &arbSharedEvent,
                                        bool &arbStillLooking,
                                        BSScrapArray<TESQuest *> &aOutArray) {
  arbTimedOut = false;
  ConditionCheckParams paramdata(pPlayer_2, pPlayer_2, 0);
  paramdata.pScopeEvent = apEvent;
  if (apEvent && pRoot->QConditions()->IsTrue(paramdata)) {
    const unsigned eventIndex = apEvent->uiIndex;
    BGSStoryManagerEventNode *node =
        GetNodeForEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance().GetEventData(eventIndex));
    if (node) {
      if (pVisitor->pEvent && apEvent->uiID == pVisitor->uiEventID) {
        if (pVisitor->pEvent != apEvent)
          pVisitor->pEvent = apEvent;
      } else {
        pVisitor->Revert();
        pVisitor->pEvent = apEvent;
        pVisitor->uiEventID = apEvent->uiID;
        pVisitor->queryID = iNextQueryID;
        ++iNextQueryID;
        AddLogEntry(Started, apEvent);
      }
      pVisitor->bSharedEvent = false;
      pVisitor->bStillLooking = false;
      pVisitor->pFoundQuestA = &aOutArray;
      pVisitor->timer = apTimer;
      if (node->AcceptVisitor(*pVisitor) ==
          BGSStoryManagerTreeVisitor::kTimedOut) {
        arbTimedOut = true;
        AddLogEntry(TimedOut, apEvent);
      } else {
        pVisitor->pEvent = 0;
        AddLogEntry(Finished, apEvent);
      }
      arbSharedEvent = pVisitor->bSharedEvent;
      arbStillLooking = pVisitor->bStillLooking;
      pVisitor->pFoundQuestA = 0;
    }
  }
}
}   // namespace ns_BGSStoryManager_GetQuestsForEvent

// @f4 0x1407eebb0  shared/radiant story/BGSStoryManager.cpp:158
namespace ns_BGSStoryManager_Revert {
class BGSStoryManagerQuestFinder {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Revert() = 0;
};

uint64_t BGSStoryManager_Revert(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x48);
    const uint64_t callResult1 = reinterpret_cast<BGSStoryManagerQuestFinder*>(value1)->Revert();
    *reinterpret_cast<uint32_t*>(self + 0x50) = (*reinterpret_cast<const uint32_t*>(self + 0x50) + 1);
    return callResult1;
}
}   // namespace ns_BGSStoryManager_Revert

// @f4 0x1407ef070  shared/radiant story/BGSStoryManager.cpp:68
namespace ns_BGSStoryManager_AddEventNode {
class BGSRegisteredStoryEvent;
class BSLog;
struct TESConditionItem;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiHash, unsigned __int64 auiData, unsigned int auiSize);
}



class BGSStoryManagerTreeForm : public TESForm
{
    unsigned int uiLastVisitorID;
};



class BGSStoryManagerEventNode : public BGSStoryManagerBranchNode
{
public:
    const BGSRegisteredStoryEvent* pEvent;
};


template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& arKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey), 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    uint64_t uiAllocatorHeader;
    Entry* pEntries;

    Entry* Allocate(uint32_t auiCount);
    void Deallocate(Entry* apEntries);
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableTraits Traits;
    typedef Key key_type;
    typedef Value mapped_type;
    typedef HashPolicy hash_policy;
    typedef Allocator allocator_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    static const unsigned int kMinSize = MinSize;
};

template <class Traits>
struct BSTScatterTableKernel
{
    struct NoOpPreviousValueFunctor
    {
        void operator()(const typename Traits::mapped_type&) const {}
    };

    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::hash_policy hash_policy;
    typedef typename Traits::entry_type entry_type;

    uint32_t uiFlags;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    entry_type* pSentinel;

    entry_type* GetFreeEntry(entry_type* apEntries);

    template <class Functor>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const mapped_type& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;

        entry_type* pBucket = &apEntries[auiHash & (uiSize - 1)];
        if (pBucket->pNext == 0)
        {
            pBucket->key = arKey;
            pBucket->value = arValue;
            pBucket->pNext = pSentinel;
            --uiFreeCount;
            return true;
        }

        for (entry_type* pCur = pBucket; pCur != pSentinel; pCur = pCur->pNext)
        {
            if (pCur->key == arKey)
            {
                arFunctor(pCur->value);
                pCur->value = arValue;
                return true;
            }
        }

        entry_type* pFree = GetFreeEntry(apEntries);
        if (!pFree)
            return false;

        unsigned int uiExistingHash = hash_policy()(pBucket->key);
        entry_type* pHome = &apEntries[uiExistingHash & (uiSize - 1)];
        if (pHome == pBucket)
        {
            pFree->key = arKey;
            pFree->value = arValue;
            pFree->pNext = pBucket->pNext;
            pBucket->pNext = pFree;
        }
        else
        {
            while (pHome->pNext != pBucket)
                pHome = pHome->pNext;

            memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
            pHome->pNext = pFree;
            pBucket->key = arKey;
            pBucket->value = arValue;
            pBucket->pNext = pSentinel;
        }

        return true;
    }
};

template <class Traits>
struct BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::hash_policy hash_policy;
    typedef typename Traits::allocator_type allocator_type;
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    allocator_type kAllocator;

    void SetAt(const key_type& arKey, const mapped_type& arValue)
    {
        unsigned int uiHash = hash_policy()(arKey);
        NoOpPreviousValueFunctor kNoOp;
        while (!BSTScatterTableKernel<Traits>::SetAt(kAllocator.pEntries, uiHash, arKey, arValue, kNoOp))
        {
            Rehash();
        }
    }

private:
    void Rehash()
    {
        uint32_t uiOldSize = this->uiSize;
        entry_type* pOldEntries = kAllocator.pEntries;
        uint32_t uiNewSize = uiOldSize ? (uiOldSize * 2) : Traits::kMinSize;
        entry_type* pNewEntries = kAllocator.Allocate(uiNewSize);
        if (!pNewEntries)
            return;

        for (uint32_t i = 0; i < uiNewSize; ++i)
            pNewEntries[i].pNext = 0;

        this->uiSize = uiNewSize;
        this->uiFreeCount = uiNewSize;
        this->uiLastFree = uiNewSize;
        kAllocator.pEntries = pNewEntries;

        if (pOldEntries)
        {
            NoOpPreviousValueFunctor kNoOp;
            for (uint32_t i = 0; i < uiOldSize; ++i)
            {
                if (pOldEntries[i].pNext != 0)
                {
                    unsigned int uiHash = hash_policy()(pOldEntries[i].key);
                    BSTScatterTableKernel<Traits>::SetAt(pNewEntries, uiHash, pOldEntries[i].key, pOldEntries[i].value, kNoOp);
                }
            }
            kAllocator.Deallocate(pOldEntries);
        }
    }
};

template <class Key, class Value>
struct BSTDefaultScatterTable : BSTScatterTableTraits<
    Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> {};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap
{
public:
    void SetAt(const Key& arKey, const Value& arValue)
    {
        TableImpl.SetAt(arKey, arValue);
    }

private:
    BSTScatterTableDefaultHashPolicy<Key> HashPolicy;
    BSTScatterTableBase<typename Table<Key, Value>::Traits> TableImpl;
};

class BGSStoryManager : public BSTSingletonSDM<BGSStoryManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BGSStoryManager();
    void AddEventNode(const BGSRegisteredStoryEvent* apEvent, BGSStoryManagerEventNode* apNode);

private:
    BGSStoryManagerBranchNode* pRoot;
    BSTHashMap<const BGSRegisteredStoryEvent*, BGSStoryManagerEventNode*, BSTDefaultScatterTable> EventBranchMap;
    BGSStoryManagerQuestFinder* pVisitor;
    unsigned int iNextQueryID;
    BSLog* pLog;
};

// src: PC_PDB_2019 0x1407ef070
void BGSStoryManager::AddEventNode(const BGSRegisteredStoryEvent* apEvent, BGSStoryManagerEventNode* apNode)
{
    apNode->pEvent = apEvent;
    EventBranchMap.SetAt(apEvent, apNode);
    pRoot->AddChild(apNode, -1, (apNode->iFormFlags & (1u << 3)) != 0);
}
}   // namespace ns_BGSStoryManager_AddEventNode

// @f4 0x1407ef130  shared/radiant story/BGSStoryManager.cpp:76
namespace ns_BGSStoryManager_RemoveEventNode {
class BGSRegisteredStoryEvent;

namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}

struct EventBranchMapType {
  struct Entry {
    const BGSRegisteredStoryEvent *key;
    BGSStoryManagerEventNode *value;
    Entry *next;
  };
  void *pad00;
  unsigned pad08, capacity, freeCount, pad14;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  static unsigned Hash(const BGSRegisteredStoryEvent *key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
    return hash;
  }
  bool Get(const BGSRegisteredStoryEvent *key, BGSStoryManagerEventNode *&value) const {
    unsigned hash = Hash(key);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + (hash & (capacity - 1));
      if (e && e->next) {
        do {
          if (e->key == key) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
};

class BGSStoryManager {
public:
  void RemoveEventNode(const BGSRegisteredStoryEvent *apEvent);

  char pad00[0x10];
  BGSStoryManagerBranchNode *pRoot;
  EventBranchMapType EventBranchMap;
};

// src: PC_PDB_2019 0x1407ef130
void BGSStoryManager::RemoveEventNode(const BGSRegisteredStoryEvent *apEvent) {
  BGSStoryManagerEventNode *pNode;
  if (!EventBranchMap.Get(apEvent, pNode) || !pNode)
    return;
  unsigned hash = EventBranchMapType::Hash(apEvent);
  if (EventBranchMap.entries) {
    EventBranchMapType::Entry *cursor = EventBranchMap.entries + (hash & (EventBranchMap.capacity - 1));
    if (cursor->next) {
      EventBranchMapType::Entry *previous = 0;
      do {
        if (cursor->key == apEvent) {
          EventBranchMapType::Entry *next = cursor->next;
          if (next == EventBranchMap.sentinel) {
            if (previous)
              previous->next = EventBranchMap.sentinel;
            cursor->next = 0;
          } else {
            cursor->next = 0;
            memcpy_s(cursor, sizeof(*cursor), next, sizeof(*next));
            next->next = 0;
          }
          ++EventBranchMap.freeCount;
          break;
        }
        previous = cursor;
        cursor = cursor->next;
      } while (cursor != EventBranchMap.sentinel);
    }
  }
  pRoot->RemoveChild(pNode, false);
}
}   // namespace ns_BGSStoryManager_RemoveEventNode

// @f4 0x1407ef270  shared/radiant story/BGSStoryManager.cpp:87
namespace ns_BGSStoryManager_GetNodeForEvent {
struct BGSStoryManager;

void BSCRC32_GenerateCRC_uint64(unsigned int*, unsigned __int64, unsigned int);

struct HashEntry0
{
	unsigned __int64 key;
	unsigned __int64 value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

inline HashIter0 Find(HashTable0& aTable, const unsigned __int64& arKey)
{
	unsigned int hash;
	BSCRC32_GenerateCRC_uint64(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

inline bool Get(HashTable0& aTable, const unsigned __int64& arKey, unsigned __int64& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

#pragma pack(push, 1)
struct BGSStoryManager
{
	char pad00[0x18];
	HashTable0 EventBranchMap;
    unsigned __int64 GetNodeForEvent(unsigned __int64 auiArg1);
};
#pragma pack(pop)

unsigned __int64 BGSStoryManager::GetNodeForEvent(unsigned __int64 apEvent)
{
	unsigned __int64 hv0;
	bool r0 = Get(EventBranchMap, apEvent, hv0);
	if (r0)
	{
	return hv0;
	}
	return 0;
}
}   // namespace ns_BGSStoryManager_GetNodeForEvent

// @f4 0x1407ef300  shared/radiant story/BGSStoryManager.cpp:169
struct SetEntry {
    void* key;
    void* value;
    SetEntry* next;
};

struct BGSStoryManager {
    uint8_t unk00[0x10];
    void* pRoot;
    uint8_t unk18[0x0c];
    uint32_t EventBranchMap_uiSize;
    uint32_t EventBranchMap_uiFree;
    uint32_t EventBranchMap_uiLastFree;
    uint8_t unk30[0x10];
    SetEntry* EventBranchMap_pTable;
    void ClearData();
};

void BSTScatterTableKernel_NoOpFunctor_BGSRegisteredStoryEvent(SetEntry* entry, void** value);

void BGSStoryManager::ClearData()
{
    SetEntry* entry = EventBranchMap_pTable;
    void* zero = 0;
    if (entry != 0) {
        uint32_t remaining = EventBranchMap_uiSize;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor_BGSRegisteredStoryEvent(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
    } else {
        EventBranchMap_uiSize = 0;
    }
    EventBranchMap_uiFree = EventBranchMap_uiSize;
    (&EventBranchMap_uiLastFree)[0] = EventBranchMap_uiSize;
    pRoot = zero;
}

// @f4 0x1407ef380  shared/tesforms/character/BGSBaseAlias.h:166
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// BGSStoryManager_lambda_91f50bad_operator_call: notify the optional object, then report success.
int BGSStoryManager_lambda_91f50bad_operator_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}

// @f4 0x1407ef3b0  shared/tesforms/character/BGSBaseAlias.h:166
namespace ns_BGSStoryManager_lambda_91f50bad_helper_func_cdecl {
class BGSBaseAlias
{
public:
    virtual void Unk000();
    virtual void Load();
    virtual void InitItem();
    virtual void QType();
    virtual void QExternalQuest();
    virtual void ClearExternalQuest();    virtual void Run(); // 0x30
};

// Reasoned: runs the object, if any; returns 1.
uint32_t BGSStoryManager_lambda_91f50bad_helper_func_cdecl(BGSBaseAlias* apAlias)
{
    if (apAlias)
        apAlias->Run();
    return BSContainer::Continue;
}
}   // namespace ns_BGSStoryManager_lambda_91f50bad_helper_func_cdecl

// @f4 0x1407ef3f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSStoryManager_lambda_9787774a_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSStoryManager_lambda_9787774a_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSStoryManager_lambda_9787774a_operator_call

// @f4 0x1407ef470  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSStoryManager_lambda_196a008e_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSStoryManager_lambda_196a008e_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSStoryManager_lambda_196a008e_operator_call

// @f4 0x1407ef500  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSStoryManager_lambda_00bb58af_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSStoryManager_lambda_00bb58af_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSStoryManager_lambda_00bb58af_operator_call

// @f4 0x1407ef520  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSStoryManager_lambda_00bb58af_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSStoryManager_lambda_00bb58af_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSStoryManager_lambda_00bb58af_helper_func_cdecl

// @f4 0x1407ef570  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSStoryManager_lambda_ab6103e6_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSStoryManager_lambda_ab6103e6_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSStoryManager_lambda_ab6103e6_operator_call

// @f4 0x1407ef5c0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSStoryManager_lambda_ab6103e6_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x1407ef620  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BGSRegisteredStoryEvent_BGSStoryManager: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BGSRegisteredStoryEvent_BGSStoryManager(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x1407ef640  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BGSRegisteredStoryEvent_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_BGSRegisteredStoryEvent_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_BGSRegisteredStoryEvent_BSIntToType

// @f4 0x1407ef660  bscore/BSTScatterTable.h:606
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}

// @f4 0x1407ef730  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BGSStoryManager {
struct HashEntry
{
    const void* key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t count;
    uint32_t capacity;
    HashEntry* entries;
    HashEntry* end;

    void Find(HashEntry*& found, HashEntry* buckets, uint32_t hash, const void* const& key) const
    {
        found = 0;
        if (buckets)
        {
            HashEntry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
    }

    bool BSTScatterTableKernel_GetAt_BGSStoryManager(HashEntry* buckets, uint32_t hash, const void* const& key, void*& value) const;
};

bool HashTable::BSTScatterTableKernel_GetAt_BGSStoryManager(HashEntry* apTable, uint32_t auiHashValue, const void* const& aKey, void*& aValue) const
{
    HashEntry* entry;
    Find(entry, apTable, auiHashValue, aKey);
    bool found = entry != 0;
    if (found)
        aValue = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSStoryManager

// @f4 0x1407ef7a0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSStoryManagerQuestNode {
// Clears an open-addressed table: hands every occupied entry to a callback and marks it empty, optionally returns
// the entry block to the pool, then resets the free counters to the capacity.

struct TablePool
{
	void MemoryManager_UpdateInitState(int32_t* a_initState);
	void MemoryManager_Deallocate(void* a_memory, int32_t a_flags);
};

extern TablePool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

static inline void TablePoolFree(void* a_memory)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
	MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(a_memory, 0);
}

struct TableEntry
{
	void* key;         // 00
	void* value;       // 08
	TableEntry* next;  // 10
};

typedef void (*TableEntryCallback)(TableEntry* a_entry, void** a_value);

struct EntryTable
{
	void BSTScatterTableBase_KillTable_BGSStoryManagerQuestNode(TableEntryCallback a_callback, bool a_freeEntries);

	uint32_t flags;        // 00
	uint32_t capacity;     // 04
	uint32_t freeCount;    // 08
	uint32_t goodCount;    // 0C
	uint64_t reserved;     // 10
	TableEntry* sentinel;  // 18
	TableEntry* entries;   // 20
};

void EntryTable::BSTScatterTableBase_KillTable_BGSStoryManagerQuestNode(TableEntryCallback aFunctor, bool abFreeMemory)
{
	TableEntry* entry = entries;
	if (entry) {
		uint32_t count = capacity;
		while (count--) {
			if (entry->next) {
				aFunctor(entry, &entry->value);
				entry->next = 0;
			}
			++entry;
		}
		if (abFreeMemory) {
			TablePoolFree(entries);
			capacity = 0;
			entries = 0;
		}
	} else {
		capacity = 0;
	}
	freeCount = capacity;
	goodCount = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSStoryManagerQuestNode

// @f4 0x1407ef860  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESQuest_BSTSetKeyValuePolicy {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t EntryPages_Root_pVoidNext;
    Entry* entries;
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_TESQuest_BSTSetKeyValuePolicy(EntryTable* table, void (*aFunctor)(Entry*, Entry*), bool abFreeMemory)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    aFunctor(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESQuest_BSTSetKeyValuePolicy

// @f4 0x1407ef920  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSRegisteredStoryEvent {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BGSRegisteredStoryEvent(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSRegisteredStoryEvent

// @f4 0x1407ef9e0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSStoryManager {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BGSRegisteredStoryEvent(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BGSStoryManager(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BGSStoryManager(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSRegisteredStoryEvent(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSStoryManager

// @f4 0x1407efb50  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSRegisteredStoryEvent_BGSStoryManagerEventNode_BSTScatterTableKernel {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool BSTScatterTableKernel_SetAt_BGSStoryManager(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void BSTScatterTableBase_Rehash_BGSRegisteredStoryEvent(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey(uint64_t key)
{
    uint32_t result;
    BSCRC32_GenerateCRC_uint64(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void BSTScatterTableBase_SetAtImpl_BGSRegisteredStoryEvent_BGSStoryManagerEventNode_BSTScatterTableKernel(ScatterTableHeader20* table, const uint64_t* aKey, void* aValue, void* arPreviousValue)
{
    const uint32_t hash = HashKey(*aKey);
    while (!BSTScatterTableKernel_SetAt_BGSStoryManager(table, table->entries, hash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSRegisteredStoryEvent(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSRegisteredStoryEvent_BGSStoryManagerEventNode_BSTScatterTableKernel

// @f4 0x1407efbe0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSStoryManagerTreeForm_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSStoryManagerTreeForm_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSStoryManagerTreeForm_BSTArrayHeapAllocator_ctor

// @f4 0x1407eff30  shared/radiant story/BGSStoryManagerQuestFinder.h:36
namespace ns_BGSStoryManagerQuestFinder_ctor {
void BSTArrayHeapAllocator_ctor(void* allocator);
void BSTArrayBase_ctor(void* base);

extern void* BSTScatterTableKernel_deadbeef_BGSStoryManagerQuestNode;
extern void* BSTScatterTableKernel_deadbeef_TESQuest_BSTSetKeyValuePolicy;

struct BSTArrayLike {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    BSTArrayLike() {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};

// src: RTTI
class PeriodicUpdateTimer;
class BGSStoryManagerQuestNode;
class BGSStoryManagerTreeVisitor {
public:
    BGSStoryManagerTreeVisitor()
        : unk08(0), unk10(0xffffffff), unk18(0), unk38(0), unk40(0), unk48(0), unk50(0), unk58(0) {}
    virtual void Unk_00() {}

    PeriodicUpdateTimer* unk08;
    uint32_t unk10;
    uint32_t unk14;
    BGSStoryManagerQuestNode* unk18;
    BSTArrayLike unk20;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    void* unk48;
    void* unk50;
    uint8_t unk58;
    uint8_t unk59[7];
};

struct QuestFinderSubObject {
    uint8_t unk00[0xc];
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    void* unk20;
    void* unk28;

    QuestFinderSubObject(void* data) : unk0c(0), unk10(0), unk14(0), unk18(data), unk28(0) {}
};

// src: RTTI
class BGSStoryManagerQuestFinder : public BGSStoryManagerTreeVisitor {
public:
    BGSStoryManagerQuestFinder();
    virtual void Unk_00() {}

    QuestFinderSubObject sub60;
    QuestFinderSubObject sub90;
};

BGSStoryManagerQuestFinder::BGSStoryManagerQuestFinder()
    : sub60(&BSTScatterTableKernel_deadbeef_BGSStoryManagerQuestNode), sub90(&BSTScatterTableKernel_deadbeef_TESQuest_BSTSetKeyValuePolicy) {}
}   // namespace ns_BGSStoryManagerQuestFinder_ctor

// @f4 0x1407effe0  shared/radiant story/BGSStoryManagerTreeVisitor.h:41
namespace ns_BGSStoryManagerTreeVisitor_ctor {
// The CursorAncestry array: a BSTArray of BGSStoryManagerTreeForm pointers with a heap allocator.
// src: PDB 1.10.155 (BSTArray<BGSStoryManagerTreeForm *,BSTArrayHeapAllocator>)
struct __declspec(align(8)) StoryManagerFormArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase are not declared in
// BSTArray.h yet; call them by placeholder as free functions taking the object pointer.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);  // src: PDB 1.10.155
void BSTArrayBase_ctor(BSTArrayBase* base);                // src: PDB 1.10.155

// `vftable' of BGSStoryManagerTreeVisitor  // src: PDB 1.10.155
extern const unsigned char BGSStoryManagerTreeVisitor_vftable[];

// BGSStoryManagerTreeVisitor  // src: PDB 1.10.155
class PeriodicUpdateTimer;
class BGSStoryManagerQuestNode;
struct BGSStoryManagerTreeVisitor
{
    const void* __vftable;                // 0x00
    PeriodicUpdateTimer* pTimer;                         // 0x08
    int iCurrentCursorDepth;              // 0x10
    BGSStoryManagerQuestNode* pLastQuestParent;               // 0x18
    StoryManagerFormArray CursorAncestry; // 0x20
    unsigned int iQueryID;                // 0x38
};

// BGSStoryManagerTreeVisitor::BGSStoryManagerTreeVisitor  // src: PDB 1.10.155
BGSStoryManagerTreeVisitor* BGSStoryManagerTreeVisitor_ctor(BGSStoryManagerTreeVisitor* thisPtr)
{
    StoryManagerFormArray* cursor = &thisPtr->CursorAncestry;
    thisPtr->pTimer = nullptr;
    thisPtr->iCurrentCursorDepth = -1;
    thisPtr->pLastQuestParent = nullptr;
    thisPtr->__vftable = BGSStoryManagerTreeVisitor_vftable;
    BSTArrayHeapAllocator_ctor(&cursor->allocator);
    BSTArrayBase_ctor(&cursor->base);
    thisPtr->iQueryID = 0;
    return thisPtr;
}
}   // namespace ns_BGSStoryManagerTreeVisitor_ctor

// @f4 0x1407f0040  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSStoryManagerTreeForm_BSTArrayHeapAllocator_dtor {
struct BGSStoryManagerTreeForm;  // BGSStoryManagerTreeForm
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSStoryManagerTreeForm*, BSTArrayHeapAllocator>
struct BGSStoryManagerTreeFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSStoryManagerTreeForm_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSStoryManagerTreeFormPtrArray::BSTArray_BGSStoryManagerTreeForm_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSStoryManagerTreeForm_BSTArrayHeapAllocator_dtor

// @f4 0x1407f0110  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSStoryManagerQuestNode {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BGSStoryManagerQuestNode(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSStoryManagerQuestNode(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BGSStoryManagerQuestNode(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSStoryManagerQuestNode

// @f4 0x1407f01d0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TESQuest_BSTSetKeyValuePolicy {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_TESQuest_BSTSetKeyValuePolicy(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_TESQuest_BSTSetKeyValuePolicy(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_TESQuest_BSTSetKeyValuePolicy(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_TESQuest_BSTSetKeyValuePolicy

// @f4 0x1407f0290  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSRegisteredStoryEvent {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BGSRegisteredStoryEvent(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSRegisteredStoryEvent(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BGSRegisteredStoryEvent(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSRegisteredStoryEvent

// @f4 0x1407f0470
namespace ns_BGSStoryManagerQuestFinder_dtor {
class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

class Array : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~Array() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

struct Member68_BSTScatterTableBase_dtor_BGSStoryManagerQuestNode
{
    ~Member68_BSTScatterTableBase_dtor_BGSStoryManagerQuestNode() throw();
    char pad[0x30];
};

struct Member98_BSTScatterTableBase_dtor_TESQuest_BSTSetKeyValuePolicy
{
    ~Member98_BSTScatterTableBase_dtor_TESQuest_BSTSetKeyValuePolicy() throw();
    char pad[0x30];
};

// src: RTTI (vtable ??_7BGSStoryManagerTreeVisitor@@6B@)
class BGSStoryManagerTreeVisitor
{
public:
    virtual ~BGSStoryManagerTreeVisitor() throw() {}

    char pad08[0x20 - 0x8];
    Array array;          // 0x20
    char pad38[0x68 - 0x38];
};

class StoryTreeVisitor : public BGSStoryManagerTreeVisitor
{
public:
    void BGSStoryManagerQuestFinder_dtor();

    Member68_BSTScatterTableBase_dtor_BGSStoryManagerQuestNode m68;     // 0x68
    Member98_BSTScatterTableBase_dtor_TESQuest_BSTSetKeyValuePolicy m98;     // 0x98
};


void StoryTreeVisitor::BGSStoryManagerQuestFinder_dtor()
{
    this->StoryTreeVisitor::~StoryTreeVisitor();
}
}   // namespace ns_BGSStoryManagerQuestFinder_dtor

// @f4 0x1407f04d0  shared/radiant story/BGSStoryManagerTreeVisitor.h:42
namespace ns_BGSStoryManagerTreeVisitor_dtor {
extern void* BGSStoryManagerTreeVisitor_vftable;
void BSTArrayBase_dtor(void* functor);
void BSTArrayHeapAllocator_dtor(void* array);

struct VisitorArray {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

struct BGSStoryManagerTreeVisitor {
    void* vtable;
    uint8_t unk08[0x18];
    VisitorArray CursorAncestry;
};

void BGSStoryManagerTreeVisitor_dtor(BGSStoryManagerTreeVisitor* visitor)
{
    visitor->vtable = &BGSStoryManagerTreeVisitor_vftable;
    VisitorArray* array = &visitor->CursorAncestry;

    if (array->allocator.data != 0)
    {
        array->allocator.Deallocate();
        array->size = 0;
    }

    BSTArrayBase_dtor(&array->size);
    BSTArrayHeapAllocator_dtor(array);
}
}   // namespace ns_BGSStoryManagerTreeVisitor_dtor

// @f4 0x1407f0570
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSStoryManagerQuestNode {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Object {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object* BSTScatterTableEntry_scalar_deleting_dtor_BGSStoryManagerQuestNode(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object* Object::BSTScatterTableEntry_scalar_deleting_dtor_BGSStoryManagerQuestNode(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSStoryManagerQuestNode

// @f4 0x1407f05c0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESQuest_BSTSetKeyValuePolicy {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_TESQuest_BSTSetKeyValuePolicy(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESQuest_BSTSetKeyValuePolicy

// @f4 0x1407f0610
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSRegisteredStoryEvent {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSRegisteredStoryEvent(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSRegisteredStoryEvent

// @f4 0x1407f0660
namespace ns_BGSStoryManager_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSStoryManager_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSStoryManager_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSStoryManager_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSStoryManager_scalar_deleting_dtor

// @f4 0x1407f06c0
namespace ns_BGSStoryManagerQuestFinder_scalar_deleting_dtor {
struct BGSStoryManagerQuestFinder;

struct BGSStoryManagerQuestFinder
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* CursorAncestry_pBuffer; // +0x20
    uint8_t pad28[0x8];
    int CursorAncestry_iSize; // +0x30
    uint8_t pad34[0x34];
    unsigned char m68; // +0x68
    uint8_t pad69[0x2f];
    unsigned char m98; // +0x98
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BGSStoryManagerTreeVisitor_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTScatterTableBase_dtor_BGSStoryManagerQuestNode(void*);
void* BSTScatterTableBase_dtor_TESQuest_BSTSetKeyValuePolicy(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void* BGSStoryManagerQuestFinder_scalar_deleting_dtor(BGSStoryManagerQuestFinder* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_TESQuest_BSTSetKeyValuePolicy(&apArg1->m98, apArg2);
    BSTScatterTableBase_dtor_BGSStoryManagerQuestNode(&apArg1->m68);
    apArg1->m0 = BGSStoryManagerTreeVisitor_vftable;
    if ((&apArg1->CursorAncestry_pBuffer)[0] != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->CursorAncestry_pBuffer);
        apArg1->CursorAncestry_iSize = 0;
    }
    BSTArrayBase_dtor(&apArg1->CursorAncestry_iSize);
    BSTArrayHeapAllocator_dtor(&apArg1->CursorAncestry_pBuffer);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BGSStoryManagerQuestFinder_scalar_deleting_dtor

// @f4 0x1407f0770
namespace ns_BGSStoryManagerTreeVisitor_scalar_deleting_dtor {
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);

struct ItemArray : BSTArrayHeapAllocator {
    BSTArrayBase items;

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct BGSStoryManagerTreeVisitor {
    void* vtable;
    uint64_t pTimer;
    uint64_t unk10;
    uint64_t pLastQuestParent;
    ItemArray items;
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void* BGSStoryManagerTreeVisitor_vftable;

void MemoryManager_UpdateInitState(uint64_t*, int*);

BGSStoryManagerTreeVisitor* BGSStoryManagerTreeVisitor_scalar_deleting_dtor(BGSStoryManagerTreeVisitor* visitor, int flags)
{
    visitor->vtable = &BGSStoryManagerTreeVisitor_vftable;
    visitor->items.Destroy();

    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(visitor, false);
    }

    return visitor;
}
}   // namespace ns_BGSStoryManagerTreeVisitor_scalar_deleting_dtor

// @f4 0x1407f0800
namespace ns_BSLog_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSLog_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSLog_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSLog_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSLog_scalar_deleting_dtor

// @f4 0x1407f0860  bscore/BSTScatterTable.h:1665
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSRegisteredStoryEvent(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}

// @f4 0x1407f08b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSStoryManagerTreeForm_BSTArrayHeapAllocator_Clear {
struct BGSStoryManagerTreeForm;  // BGSStoryManagerTreeForm

// BSTArray<BGSStoryManagerTreeForm*, BSTArrayHeapAllocator>
struct BGSStoryManagerTreeFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSStoryManagerTreeFormPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSStoryManagerTreeForm_BSTArrayHeapAllocator_Clear

// @f4 0x1407f0930  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSStoryManagerQuestNode {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSStoryManagerQuestNode(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSStoryManagerQuestNode

// @f4 0x1407f0970  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESQuest_BSTSetKeyValuePolicy {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESQuest_BSTSetKeyValuePolicy(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESQuest_BSTSetKeyValuePolicy

// @f4 0x1407f09b0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSRegisteredStoryEvent {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSRegisteredStoryEvent(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSRegisteredStoryEvent

// @f4 0x1407f0a40  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSStoryManager_2 {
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
ScatterEntry24* BSTScatterTableKernel_GetAt_BGSStoryManager_2(ScatterTable24* table, ScatterEntry24* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    ScatterEntry24* result = NULL;
    if (apTable) {
        ScatterEntry24* entry = SlotFor(table, apTable, aHashValue);
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSStoryManager_2

// @f4 0x1407f0aa0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSRegisteredStoryEvent {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_BGSRegisteredStoryEvent(HashTable *table, const void **aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSRegisteredStoryEvent

// @f4 0x1407f0b40  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSRegisteredStoryEvent {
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

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_BGSRegisteredStoryEvent(ScatterTable24* table, ScatterEntry24* apTable)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &apTable[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSRegisteredStoryEvent

// @f4 0x1407f0ba0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BGSRegisteredStoryEvent_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_BGSRegisteredStoryEvent_Hash(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BGSRegisteredStoryEvent_Hash

// @f4 0x1407f0c30  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSStoryManagerQuestNode {
// Empty stub: performs no work and returns to the caller.
void __stdcall BSTScatterTableKernel_NoOpFunctor_BGSStoryManagerQuestNode() {}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSStoryManagerQuestNode

// @f4 0x1407f0c40  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESQuest_BSTSetKeyValuePolicy {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESQuest_BSTSetKeyValuePolicy()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESQuest_BSTSetKeyValuePolicy

// @f4 0x1407f0c50  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSRegisteredStoryEvent {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSRegisteredStoryEvent()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSRegisteredStoryEvent

// @f4 0x1407f0c60  shared/events/BGSStoryEvent.h:64
// Reads the 32-bit value the pointer refers to.
int32_t BGSStoryEvent_QEventID(const int32_t* value)
{
    return *value;
}

// @f4 0x1407f0c70  bscore/BSTScatterTable.h:1615
// Returns the object pointer it is given.
void* BSTScatterTableDefaultKVStorage_QKey_BGSStoryManagerQuestNode(void* object)
{
    return object;
}

// @f4 0x1407f0c80  bscore/BSTScatterTable.h:1615
// Returns the object pointer it is given.
void* BSTScatterTableDefaultKVStorage_QKey_BGSRegisteredStoryEvent(void* object)
{
    return object;
}

// @f4 0x1407f0c90  bscore/BSTScatterTable.h:77
namespace ns_BSTScatterTableEntry_QKey_BGSStoryManagerQuestNode {
// Returns the object pointer it is given.
void* BSTScatterTableEntry_QKey_BGSStoryManagerQuestNode(void* object)
{
    return object;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BGSStoryManagerQuestNode

// @f4 0x1407f0ca0  bscore/BSTScatterTable.h:77
// Hands back the object pointer it was given.
// src: reasoned name from the returned pointer
void* BSTScatterTableEntry_TESQuest_TESQuest_BSTSetKeyValuePolicy_QKey(void* object)
{
    return object;
}

// @f4 0x1407f0cb0  bscore/BSTScatterTable.h:77
namespace ns_BSTScatterTableEntry_QKey_BGSRegisteredStoryEvent {
// Returns the object it was handed unchanged.
void* BSTScatterTableEntry_QKey_BGSRegisteredStoryEvent(void* object)
{
    return object;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BGSRegisteredStoryEvent

// @f4 0x1407f0cc0  bscore/bstset.h:32
// Returns the object pointer it is given.
void* BSTSetKeyValuePolicy_TESQuest_TESQuest_QKey(void* object)
{
    return object;
}

// @f4 0x1407f0cd0  shared/radiant story/BGSStoryManagerNodeBase.h:65
namespace ns_BGSStoryManagerNodeBase_QParent {
// An object whose 8-byte field at offset 0x28 is read and returned.
struct BGSStoryManagerNodeBase
{
    uint64_t unk00; // 000
    uint64_t SourceFiles; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t pParent; // 028
    uint64_t QParent();
};

uint64_t BGSStoryManagerNodeBase::QParent()
{
    return pParent;
}
}   // namespace ns_BGSStoryManagerNodeBase_QParent

// @f4 0x1407f0ce0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSStoryManagerQuestNode {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_BGSStoryManagerQuestNode[];

void* BSTScatterTableKernel_QTerminatorAddr_BGSStoryManagerQuestNode()
{
    return BSTScatterTableKernel_deadbeef_BGSStoryManagerQuestNode;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSStoryManagerQuestNode

// @f4 0x1407f0cf0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_TESQuest_BSTSetKeyValuePolicy {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_TESQuest_BSTSetKeyValuePolicy[];

void* BSTScatterTableKernel_QTerminatorAddr_TESQuest_BSTSetKeyValuePolicy()
{
    return BSTScatterTableKernel_deadbeef_TESQuest_BSTSetKeyValuePolicy;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_TESQuest_BSTSetKeyValuePolicy

// @f4 0x1407f0d00  bscore/BSTScatterTable.h:163
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_BGSRegisteredStoryEvent[];

void* BSTScatterTableKernel_QTerminatorAddr_BGSRegisteredStoryEvent()
{
    return BSTScatterTableKernel_deadbeef_BGSRegisteredStoryEvent;
}

// @f4 0x1407f0d10  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSStoryManagerQuestNode {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSStoryManagerQuestNode(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSStoryManagerQuestNode

// @f4 0x1407f0d20  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSRegisteredStoryEvent {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSRegisteredStoryEvent(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSRegisteredStoryEvent

// @f4 0x1407f0d30  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BGSStoryManagerQuestNode {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSStoryManagerQuestNode(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSStoryManagerQuestNode

// @f4 0x1407f0d40  bscore/BSTScatterTable.h:78
// Returns the object it is given unchanged.
void* BSTScatterTableEntry_TESQuest_TESQuest_BSTSetKeyValuePolicy_QValue(void* self)
{
    return self;
}

// @f4 0x1407f0d50  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BGSRegisteredStoryEvent {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSRegisteredStoryEvent(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSRegisteredStoryEvent

// @f4 0x1407f0d60  bscore/bstset.h:33
namespace ns_BSTSetKeyValuePolicy_TESQuest_TESQuest_QValue {
// Returns the object it is given unchanged.
void* BSTSetKeyValuePolicy_TESQuest_TESQuest_QValue(void* self)
{
    return self;
}
}   // namespace ns_BSTSetKeyValuePolicy_TESQuest_TESQuest_QValue

// @f4 0x1407f0d70  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSRegisteredStoryEvent {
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
extern "C" void BSTScatterTableKernel_SetAt_BGSStoryManager_2(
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
    void BSTScatterTableBase_Rehash_BGSRegisteredStoryEvent();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BGSRegisteredStoryEvent() {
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
                BSTScatterTableKernel_SetAt_BGSStoryManager_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSRegisteredStoryEvent

// @f4 0x1407f0e80  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BGSRegisteredStoryEvent {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BGSRegisteredStoryEvent(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BGSRegisteredStoryEvent(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BGSRegisteredStoryEvent(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSRegisteredStoryEvent

// @f4 0x1407f0ed0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BGSRegisteredStoryEvent {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSRegisteredStoryEvent(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSRegisteredStoryEvent(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSRegisteredStoryEvent(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSRegisteredStoryEvent

// @f4 0x1407f0ef0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BGSRegisteredStoryEvent {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSRegisteredStoryEvent(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BGSRegisteredStoryEvent(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BGSRegisteredStoryEvent(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSRegisteredStoryEvent

// @f4 0x1407f0f50  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSStoryManager_2 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSRegisteredStoryEvent(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BGSStoryManager_2(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSRegisteredStoryEvent(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSStoryManager_2

// @f4 0x1407f10a0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSRegisteredStoryEvent {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSStoryManager(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSRegisteredStoryEvent(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSRegisteredStoryEvent(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSStoryManager(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSRegisteredStoryEvent(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSRegisteredStoryEvent

// @f4 0x142a6af90  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSStoryManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSStoryManager();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSStoryManager() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSStoryManager);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSStoryManager

// @f4 0x142a6afc0  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSStoryManager(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a6afd0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSStoryManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSStoryManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSStoryManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSStoryManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSStoryManager

// @f4 0x142a6afe0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSStoryManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSStoryManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSStoryManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSStoryManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSStoryManager

// @f4 0x142a6aff0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSStoryManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSStoryManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSStoryManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSStoryManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSStoryManager

// @f4 0x142a6b000  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSStoryManager {
extern float DEG_1_BGSStoryManager;
extern float DEG_15_BGSStoryManager;

// Derives one global setting from another at startup.
void init_DEG_15_BGSStoryManager()
{
    DEG_15_BGSStoryManager = DEG_1_BGSStoryManager * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSStoryManager

// @f4 0x142a6b020  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSStoryManager {
extern float DEG_TO_RAD_BGSStoryManager;
extern float DEG_1_BGSStoryManager;

void init_DEG_1_BGSStoryManager()
{
    DEG_1_BGSStoryManager = DEG_TO_RAD_BGSStoryManager;
}
}   // namespace ns_init_DEG_1_BGSStoryManager

// @f4 0x142a6b040  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSStoryManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSStoryManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSStoryManager, 0);
}

// @f4 0x142a6b0b0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSStoryManager {
extern float fHk2BSScaleSC_BGSStoryManager;
extern float fBS2HkScaleSC_BGSStoryManager;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSStoryManager()
{
    fBS2HkScaleSC_BGSStoryManager = 1.0f / fHk2BSScaleSC_BGSStoryManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSStoryManager

// @f4 0x142a6b0d0  bspathfinding/MovementDefines.h:247
extern float DEG_15_BGSStoryManager;
extern float fMaxAngleToConsiderForwardC_BGSStoryManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSStoryManager()
{
    fMaxAngleToConsiderForwardC_BGSStoryManager = DEG_15_BGSStoryManager;
}

// @f4 0x142a6b0f0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSStoryManager {
extern float DEG_1_BGSStoryManager;
extern float fSmallAngleS_BGSStoryManager;

void init_Movement_Constants_fSmallAngleS_BGSStoryManager()
{
    fSmallAngleS_BGSStoryManager = DEG_1_BGSStoryManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSStoryManager

// @f4 0x142a6b110  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSStoryManager {
extern float DEG_1_BGSStoryManager;
extern float fSmallAngleSpeedS_BGSStoryManager;

void init_Movement_Constants_fSmallAngleSpeedS_BGSStoryManager()
{
    fSmallAngleSpeedS_BGSStoryManager = DEG_1_BGSStoryManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSStoryManager

// @f4 0x142a6b190  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSStoryManager {
extern float fBS2HkScaleSC_BGSStoryManager;
extern float vBS2HkScaleSC_BGSStoryManager;
extern float vBS2HkScaleSC_m128_f32_1_BGSStoryManager;
extern float vBS2HkScaleSC_m128_f32_2_BGSStoryManager;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BGSStoryManager()
{
    vBS2HkScaleSC_BGSStoryManager = fBS2HkScaleSC_BGSStoryManager;
    vBS2HkScaleSC_m128_f32_1_BGSStoryManager = fBS2HkScaleSC_BGSStoryManager;
    vBS2HkScaleSC_m128_f32_2_BGSStoryManager = fBS2HkScaleSC_BGSStoryManager;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSStoryManager

// @f4 0x142a6b1c0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSStoryManager {
extern float fHk2BSScaleSC_BGSStoryManager;
extern float vHk2BSScaleSC_BGSStoryManager;
extern float vHk2BSScaleSC_m128_f32_1_BGSStoryManager;
extern float vHk2BSScaleSC_m128_f32_2_BGSStoryManager;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BGSStoryManager()
{
    vHk2BSScaleSC_BGSStoryManager = fHk2BSScaleSC_BGSStoryManager;
    vHk2BSScaleSC_m128_f32_1_BGSStoryManager = fHk2BSScaleSC_BGSStoryManager;
    vHk2BSScaleSC_m128_f32_2_BGSStoryManager = fHk2BSScaleSC_BGSStoryManager;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSStoryManager

// @f4 0x142bc1f40
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSStoryManager {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSStoryManager()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSStoryManager

// @f4 0x142bc1fa0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSStoryManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSStoryManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSStoryManager

// @f4 0x142bc1fb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSStoryManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSStoryManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSStoryManager

// @f4 0x142bc1fc0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSStoryManager()
{
}
