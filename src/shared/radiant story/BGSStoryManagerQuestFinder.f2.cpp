// Functions of shared/radiant story/BGSStoryManagerQuestFinder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "types/BGSStoryManagerBranchNode.h"
#include "types/BGSStoryEvent.h"
#include "Actor.h"
#include "shared/BGSPackageDataList.h"
#include "types/BGSStoryManager.h"

// @f4 0x1407f2680  shared/radiant story/BGSStoryManagerQuestFinder.cpp:137
namespace ns_BGSStoryManagerQuestFinder_VisitQuestNode {
class BGSStoryManagerQuestFinder;
class BGSStoryManagerQuestNode;
// The story manager tree visitor.  src: PC_PDB_2019
class BGSStoryManagerTreeVisitor {
public:
    enum VisitControl { kStop = 0, kAbort = 1, kContinue = 2 };
    virtual ~BGSStoryManagerTreeVisitor();
    virtual VisitControl VisitBranchNode(BGSStoryManagerBranchNode& aNode) = 0;
    virtual VisitControl VisitQuestNode(BGSStoryManagerQuestNode& aNode, bool abCanReset) = 0;
};
// A story manager tree item (branch, quest or event node).  src: RTTI
class BGSStoryManagerTreeForm {
public:
    virtual void Unk_00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void Unk_05(); virtual void Unk_06(); virtual void InitializeData(); virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm();
    virtual void SetFlag(uint32_t flag);  // 68
    virtual void RemoveChange(); virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void Unk_32(); virtual void Unk_33(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID(); virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate();
    virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void QChildCount();
    virtual BGSStoryManagerTreeForm* GetChild(uint32_t index);       // 258
    virtual void* GetConditions();                                   // 260
    virtual BGSStoryManagerTreeVisitor::VisitControl AcceptVisitor(BGSStoryManagerTreeVisitor& visitor);  // 268
    virtual uint32_t GetActiveCount();                               // 270
    uint64_t SourceFiles_pArray;
    uint32_t formFlags;      // 10
    uint32_t iFormID;
    uint64_t unk18;
    uint32_t lastVisitor;    // 20
    uint32_t unk24;
    void* owner;             // 28
    uint64_t unk30;
    uint32_t maxActive;      // 38
    uint32_t nodeFlags;      // 3C
    uint64_t unk40;
    BGSStoryManagerTreeForm** children;  // 48
    int32_t childCapacity;  // 50
    int32_t unk54;
    uint32_t childCount;     // 58
    uint32_t unk5c;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint32_t uiNumQuestsToStart;        // C0
    uint32_t unkC4;
    float* ChildrenLastRunA;     // C8
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    int64_t unkE8;
    uint32_t unkF0;
    uint8_t unkF4;
    uint8_t questFlags;      // F5
};
// A quest node of the story manager tree.  src: PC_PDB_2019
class BGSStoryManagerQuestNode : public BGSStoryManagerTreeForm {
};
// The parameters of a condition test.  src: PC_PDB_2019 (the constructor)
struct ConditionCheckParams {
    ConditionCheckParams() {}
    TESObjectREFR* pSubject;
    TESObjectREFR* pTarget;
    const TESForm* pForm;
    BGSStoryEvent* pStoryEvent;  // 18
    Actor* pScopeActor;
    BGSPackageDataList* pRunningPackageData;
    void* pObjectTemplateItem;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
};
extern TESObjectREFR* pPlayer_2;
extern void* BSTSingletonSDMBase_pinstanceS_Calendar;
extern void* BSTSingletonSDMBase_pinstanceS_BGSStoryManager;
extern void* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
extern bool bDebugMessages;
extern const float real_3d2aaaab;
void* ConditionCheckParams_ctor_TESForm(ConditionCheckParams*, TESObjectREFR*, TESObjectREFR*, const TESForm*);
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* result, const void* key, uint32_t seed);
float Calendar_GetDaysPassedExact(void* calendar);
bool TESCondition_IsTrue_ConditionCheckParams(void* conditions, ConditionCheckParams* paramdata);
extern "C" void BGSStoryManager_AddLogEntry(void* log, int code, void* owner, BGSStoryManagerTreeForm* item, void* parent, bool flag, float a, float b);
extern "C" bool BGSStoryManagerQuestNode_ShouldRunQuest(BGSStoryManagerTreeForm* node, uint32_t visitor, uint32_t index, bool log);
extern "C" int BGSStoryManagerQuestNode_ResetRunStateForAllChildren(BGSStoryManagerTreeForm* node, uint32_t visitor);
float BGSStoryManagerQuestNode_GetQuestHoursUntilReset(BGSStoryManagerTreeForm* node, BGSStoryManagerTreeForm* quest);
extern "C" bool BGSStoryTeller_GetIsQuestStarted(void* manager, BGSStoryManagerTreeForm* item);
extern "C" int BSRandom_Int_2(int low, int high);
// Q14: the scatter tables' key hash as a small inline helper
static inline uint32_t HashKey(const void* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}
struct CountEntry {
    BGSStoryManagerTreeForm* key;
    uint32_t value;
    CountEntry* next;
};
struct CountMap;
bool BSTScatterTableKernel_SetAt_BGSStoryManagerQuestNode_NoOpPreviousValueFunctor(CountMap* map, CountEntry* entries, unsigned int hash, BGSStoryManagerQuestNode* const& key, const uint32_t* value, uint8_t* inserted);
extern "C" void BSTScatterTableBase_Rehash_BGSStoryManagerQuestNode(CountMap* map);
// Run count per tree item.
struct CountMap {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    CountEntry* sentinel;
    uint64_t unk18;
    CountEntry* entries;
    uint64_t unk28;
    // Q14: the map's lookup written as two small inline members (entry search, then the value copy)
    CountEntry* FindEntry(BGSStoryManagerTreeForm* const& key) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        CountEntry* found = 0;
        if (entries) {
            CountEntry* e = &entries[size_t(hash) & (capacity - 1)];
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
        return found;
    }
    bool Find(BGSStoryManagerTreeForm* const& key, uint32_t& value) const
    {
        CountEntry* found = FindEntry(key);
        bool ok = found != 0;
        if (ok)
            value = found->value;
        return ok;
    }
};
struct SetEntry {
    BGSStoryManagerTreeForm* key;
    SetEntry* next;
};
struct VisitedSet;
extern "C" void BSTScatterTableBase_Rehash_TESQuest_BSTSetKeyValuePolicy(VisitedSet* set);
// Tree items already tried.
struct VisitedSet {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* sentinel;
    uint64_t unk18;
    SetEntry* entries;
    uint64_t unk28;
    // Q14: the set's lookup written as a small inline member
    bool Contains(BGSStoryManagerTreeForm* key)
    {
        unsigned int hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        if (entries) {
            SetEntry* e = &entries[size_t(hash) & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key)
                        return true;
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return false;
    }
};
// Finds the quest a story manager event starts.  src: RTTI
class BGSStoryManagerQuestFinder : public BGSStoryManagerTreeVisitor {
public:
    virtual VisitControl VisitBranchNode(BGSStoryManagerBranchNode& aNode);
    virtual VisitControl VisitQuestNode(BGSStoryManagerQuestNode& aNode, bool abCanReset);
    uint64_t pTimer;
    int32_t depth;                       // 10
    uint32_t unk14;
    BGSStoryManagerTreeForm* current;    // 18
    BGSStoryManagerTreeForm** stack;     // 20
    uint32_t stackCapacity;              // 28
    uint32_t unk2c;
    uint32_t stackSize;                  // 30
    uint32_t unk34;
    uint32_t visitorID;                  // 38
    uint32_t unk3c;
    uint32_t uiEventID;                  // 40
    uint32_t unk44;
    BGSStoryEvent* pEvent;                    // 48
    uint64_t pFoundQuestA;
    uint8_t bSharedEvent;                     // 58
    uint8_t bStillLooking;                    // 59
    uint16_t unk5a;
    uint32_t unk5c;
    uint64_t unk60;
    CountMap NumQuestsStarted;                  // 68
    VisitedSet KnownFailures;                  // 98
};
// Visits a quest node: tries its quests (in order or at random) until one starts.
// src: PC_PDB_2019 0x1407f2680
BGSStoryManagerTreeVisitor::VisitControl BGSStoryManagerQuestFinder::VisitQuestNode(BGSStoryManagerQuestNode& aNode, bool abCanReset)
{
    // Q14: a local pointer to the node, used for every access (the parameter itself only serves as the map key)
    BGSStoryManagerQuestNode* node = &aNode;
    CountMap* counts = &NumQuestsStarted;
    // Q14: declared at function scope and initialized via its constructor address
    ConditionCheckParams paramdata;
    uint32_t uinumQuestsStarted = 0;
    // Q14: shared value slot for all three CountMap inserts
    uint32_t mapValue;
    NumQuestsStarted.Find(node, uinumQuestsStarted);
    VisitControl result = kContinue;
    current = node;
    if (depth >= 0) {
        result = stack[(uint32_t)depth]->AcceptVisitor(*this);
        if (result == 0) {
            uint32_t n = node->childCount;
            BGSStoryManagerTreeForm* const& item = stack[(uint32_t)depth];
            uint32_t found = (uint32_t)-1;
            for (uint32_t i = 0; i < n && found == (unsigned int)-1; ++i) {
                if (node->children[i] == item)
                    found = i;
            }
            if (found != (uint32_t)-1) {
                node->ChildrenLastRunA[found] = Calendar_GetDaysPassedExact(BSTSingletonSDMBase_pinstanceS_Calendar);
                node->SetFlag(0x80000000);
            }
            // Q14: single-bit flag tests written as a shift and a bool conversion
            if ((bool)((node->nodeFlags >> 18) & 1)) {
                ++uinumQuestsStarted;
                {
                  // Q14: the map's insert loop (SetAt, then Rehash and retry) written out at each call
                  mapValue = uinumQuestsStarted;
                      uint32_t hash = HashKey(node);
                      uint8_t inserted;
                      while (!BSTScatterTableKernel_SetAt_BGSStoryManagerQuestNode_NoOpPreviousValueFunctor(counts, counts->entries, hash, &aNode, &mapValue, &inserted))
                          BSTScatterTableBase_Rehash_BGSStoryManagerQuestNode(counts);
                }
                if (uinumQuestsStarted < node->uiNumQuestsToStart)
                    result = kContinue;
            }
        }
        if (result != 1)
            --depth;
    }
    if (result == 2) {
        ConditionCheckParams_ctor_TESForm(&paramdata, pPlayer_2, pPlayer_2, 0);
        paramdata.pStoryEvent = pEvent;
        bool done = false;
        uint32_t maxActive = node->maxActive;
        if (maxActive && node->GetActiveCount() >= maxActive) {
            BGSStoryManager_AddLogEntry(BSTSingletonSDMBase_pinstanceS_BGSStoryManager, 5, pEvent, node, node->owner, false, 0.0f, 0.0f);
        } else if (abCanReset && !TESCondition_IsTrue_ConditionCheckParams(node->GetConditions(), &paramdata)) {
            BGSStoryManager_AddLogEntry(BSTSingletonSDMBase_pinstanceS_BGSStoryManager, 4, pEvent, node, node->owner, false, 0.0f, 0.0f);
        } else {
            BGSStoryManager_AddLogEntry(BSTSingletonSDMBase_pinstanceS_BGSStoryManager, 3, pEvent, node, node->owner, false, 0.0f, 0.0f);
            uint32_t n = node->childCount;
              if (node->nodeFlags & 1) {
                  uint32_t remaining = n;
                  for (uint32_t i = 0; i < n; ++i) {
                      BGSStoryManagerTreeForm* child = node->GetChild(i);
                      if (KnownFailures.Contains(child) || !BGSStoryManagerQuestNode_ShouldRunQuest(node, visitorID, i, false) || (bool)((child->formFlags >> 5) & 1))
                          --remaining;
                  }
                  while (remaining && !done) {
                      int pick = BSRandom_Int_2(0, remaining);
                      for (uint32_t i = 0; i < n; ++i) {
                          BGSStoryManagerTreeForm* child = node->GetChild(i);
                          if (KnownFailures.Contains(child))
                              continue;
                          if (!BGSStoryManagerQuestNode_ShouldRunQuest(node, visitorID, i, bDebugMessages) || (bool)((child->formFlags >> 5) & 1))
                              continue;
                          if (pick == 0) {
                              result = node->children[i]->AcceptVisitor(*this);
                              switch (result) {
                              case 0:
                                  done = true;
                                  node->ChildrenLastRunA[i] = Calendar_GetDaysPassedExact(BSTSingletonSDMBase_pinstanceS_Calendar);
                                  node->SetFlag(0x80000000);
                                  if ((bool)((node->nodeFlags >> 18) & 1)) {
                                      ++uinumQuestsStarted;
                                      {
                                          mapValue = uinumQuestsStarted;
                                          uint32_t hash = HashKey(node);
                                          uint8_t inserted;
                                          while (!BSTScatterTableKernel_SetAt_BGSStoryManagerQuestNode_NoOpPreviousValueFunctor(counts, counts->entries, hash, &aNode, &mapValue, &inserted))
                                              BSTScatterTableBase_Rehash_BGSStoryManagerQuestNode(counts);
                                      }
                                      if (uinumQuestsStarted < node->uiNumQuestsToStart) {
                                          result = kContinue;
                                          done = false;
                                      }
                                  }
                                  break;
                              case 1:
                                  done = true;
                                  break;
                              case 2:
                                  {
                                      // Q14: the set's insert (BSTSet::Insert) written out at the call
                                      VisitedSet* set = &KnownFailures;
                                      BGSStoryManagerTreeForm* key = node->GetChild(i);
                                      uint32_t hash = HashKey(key);
                                      for (;;) {
                                          SetEntry* table = set->entries;
                                          if (table) {
                                              uint32_t mask = set->capacity - 1;
                                              SetEntry* bucket = &table[size_t(hash) & mask];
                                              if (!bucket->next) {
                                                  bucket->next = set->sentinel;
                                                  bucket->key = key;
                                                  --set->freeCount;
                                                  break;
                                              }
                                              SetEntry* e = bucket;
                                              bool present = false;
                                              do {
                                                  if (e->key == key) {
                                                      present = true;
                                                      break;
                                                  }
                                                  e = e->next;
                                              } while (e != set->sentinel);
                                              if (present)
                                                  break;
                                              uint32_t freeLeft = set->freeCount;
                                              SetEntry* slot = 0;
                                              if (freeLeft) {
                                                  do {
                                                      // Q14: inline cursor update keeps the mask live and preserves slot/home ordering
                                      SetEntry* c = &table[set->freeCursor = (set->freeCursor - 1) & mask];
                                                      if (!c->next)
                                                          slot = c;
                                                  } while (!slot);
                                                  set->freeCount = freeLeft - 1;
                                                  uint32_t residentHash;
                                                  BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
                                                  SetEntry* home = &table[size_t(residentHash) & (set->capacity - 1)];
                                                  if (bucket == home) {
                                                      SetEntry* next = bucket->next;
                                                      slot->key = key;
                                                      slot->next = next;
                                                      bucket->next = slot;
                                                  } else {
                                                      while (home->next != bucket)
                                                          home = home->next;
                                                      memcpy_s(slot, sizeof(*slot), bucket, sizeof(*bucket));
                                                      home->next = slot;
                                                      bucket->next = set->sentinel;
                                                      bucket->key = key;
                                                  }
                                                  break;
                                              }
                                          }
                                          BSTScatterTableBase_Rehash_TESQuest_BSTSetKeyValuePolicy(set);
                                      }
                                  }
                                  break;
                              }
                              --remaining;
                              break;
                          }
                          --pick;
                      }
                  }
              } else {
                  const float hoursToDays = real_3d2aaaab;
                  for (uint32_t i = 0; !done && i < n; ++i) {
                      BGSStoryManagerTreeForm* child = node->children[i];
                      // Q14: Keep each eligible child in a single block across the ordered checks.
                      if (child->lastVisitor != visitorID && !(bool)((child->formFlags >> 5) & 1)) {
                          bool ok = true;
                          ok &= !BGSStoryTeller_GetIsQuestStarted(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller, child);
                          if (!ok) {
                              BGSStoryManager_AddLogEntry(BSTSingletonSDMBase_pinstanceS_BGSStoryManager, BGSStoryManager::LOG_ENTRY_QUESTISRUNNING, pEvent, child, node, false, 0.0f, 0.0f);
                              continue;
                          }
                          if ((bool)((node->nodeFlags >> 16) & 1)) {
                              ok &= node->ChildrenLastRunA[i] == 0.0f;
                              if (!ok) {
                                  BGSStoryManager_AddLogEntry(BSTSingletonSDMBase_pinstanceS_BGSStoryManager, BGSStoryManager::LOG_ENTRY_ALREADYRANQUEST_DOALLNODE, pEvent, child, node, false, 0.0f, 0.0f);
                                  continue;
                              }
                          }
                          if (BGSStoryManagerQuestNode_GetQuestHoursUntilReset(node, child) * hoursToDays > 0.0f) {
                              float last = node->ChildrenLastRunA[i];
                              if (last != 0.0f) {
                                  // Q14: cache singleton pointers and reset threshold across calls
                                  void* calendar = BSTSingletonSDMBase_pinstanceS_Calendar;
                                  float fReset = BGSStoryManagerQuestNode_GetQuestHoursUntilReset(node, child) * hoursToDays;
                                  if (Calendar_GetDaysPassedExact(calendar) - last < fReset) {
                                      float fH = BGSStoryManagerQuestNode_GetQuestHoursUntilReset(node, child) * hoursToDays;
                                      void* calendarLog = BSTSingletonSDMBase_pinstanceS_Calendar;
                                      void* storyManager = BSTSingletonSDMBase_pinstanceS_BGSStoryManager;
                                      BGSStoryManager_AddLogEntry(storyManager, BGSStoryManager::LOG_ENTRY_WAITINGTORESETQUEST, pEvent, child, node, false, Calendar_GetDaysPassedExact(calendarLog) - last, fH);
                                      continue;
                                  }
                              }
                          }
                          if (!ok)
                              continue;
                          if ((child->questFlags & 1) && node->ChildrenLastRunA[i] > 0.0f) {
                              BGSStoryManager_AddLogEntry(BSTSingletonSDMBase_pinstanceS_BGSStoryManager, BGSStoryManager::LOG_ENTRY_ALREADYRANQUEST_DOONCE, pEvent, child, node, false, 0.0f, 0.0f);
                              continue;
                          }
                          result = node->children[i]->AcceptVisitor(*this);
                          switch (result) {
                          case 0:
                              done = true;
                              node->ChildrenLastRunA[i] = Calendar_GetDaysPassedExact(BSTSingletonSDMBase_pinstanceS_Calendar);
                              node->SetFlag(0x80000000);
                              if ((bool)((node->nodeFlags >> 18) & 1)) {
                                  ++uinumQuestsStarted;
                                  {
                                      mapValue = uinumQuestsStarted;
                                      uint32_t hash;
                                      hash = HashKey(node);
                                      uint8_t inserted;
                                      while (!BSTScatterTableKernel_SetAt_BGSStoryManagerQuestNode_NoOpPreviousValueFunctor(&NumQuestsStarted, NumQuestsStarted.entries, hash, &aNode, &mapValue, &inserted))
                                          BSTScatterTableBase_Rehash_BGSStoryManagerQuestNode(&NumQuestsStarted);
                                  }
                                  if (uinumQuestsStarted < node->uiNumQuestsToStart) {
                                      result = kContinue;
                                      done = false;
                                  }
                              }
                              break;
                          case 1:
                              done = true;
                              if ((bool)((node->nodeFlags >> 18) & 1) && uinumQuestsStarted < node->uiNumQuestsToStart)
                                  bStillLooking = 1;
                              break;
                          }
                      }
                  }
              }
            if (!done && (bool)((node->nodeFlags >> 16) & 1) && abCanReset) {
                void* owner = node->owner;
                BGSStoryManager_AddLogEntry(BSTSingletonSDMBase_pinstanceS_BGSStoryManager, BGSStoryManager::LOG_ENTRY_RESETTING_DOALLNODE, pEvent, node, owner, false, 0.0f, 0.0f);
                if (BGSStoryManagerQuestNode_ResetRunStateForAllChildren(node, visitorID))
                    result = VisitQuestNode(*node, false);
            }
        }
    }
    if (result != 1)
        node->lastVisitor = visitorID;
    if ((bool)((node->nodeFlags >> 17) & 1)) {
        bSharedEvent = 1;
        if (result == 0)
            result = kContinue;
    } else if (result == 2) {
        if (uinumQuestsStarted != 0)
            result = kStop;
    }
    return result;
}
}   // namespace ns_BGSStoryManagerQuestFinder_VisitQuestNode
