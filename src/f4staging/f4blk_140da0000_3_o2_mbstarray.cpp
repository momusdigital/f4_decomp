// src/f4staging/f4blk_140da0000_3_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "NiPoint3.h"

// @f4 0x140da3190
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140da3190 {
#define BSTARRAY_SPECIAL_MEMBERS

enum FIGHT_REACTION {
  FIGHT_REACTION_NEUTRAL,
  FIGHT_REACTION_ENEMY,
  FIGHT_REACTION_ALLY,
  FIGHT_REACTION_FRIEND
};
class BSFixedStringCS {
  BSStringPool::Entry *pData;
};
class BGSLocalizedString {
  BSFixedStringCS StringData;
};
class TESFullName : public BaseFormComponent {
  BGSLocalizedString strFullName;
};
class TESReactionForm : public BaseFormComponent {
public:
  FIGHT_REACTION GetFactionCombatRelation(TESForm *) throw();
};
class TESFaction : public TESForm, public TESFullName, public TESReactionForm {
public:
  bool GetPCAnEnemy() throw();
};
struct FACTION_RANK;
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {};
typedef BSTArray<FACTION_RANK, BSTArrayHeapAllocator> FactionRanks;
class ExtraFactionChanges;
class ExtraDataList {
public:
  ExtraFactionChanges *GetFactionChangesExtra() const throw();
};
class ExtraFactionChanges : public BSExtraData {
public:
  bool bRemoveCrimeFaction;
  FactionRanks FactionChangesA;
};
class TESBoundObject : public TESForm {
  char boundObjectComponents[0x68 - sizeof(TESForm)];
};
class TESNPC : public TESBoundObject {
public:
  char actorBaseData[0xb8 - sizeof(TESBoundObject)];
  FactionRanks FactionsA;
};
class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *pBuffer;
    unsigned char internal[sizeof(void *)];
  } Buffer;
  void Deallocate();
};
template <class T, unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    struct {
      unsigned capacityAndFlag;
      T items[N];
    } local;
  } extended;
  BSTSmallArrayHeapAllocator() {
    extended.allocator.uiAllocSize = 0;
    extended.allocator.uiUsingInternalBuffer = 1;
  }
  T *data() {
    return extended.allocator.uiUsingInternalBuffer
               ? extended.local.items
               : static_cast<T *>(extended.allocator.Buffer.pBuffer);
  }
};
template <class T, unsigned N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>, public BSTArrayBase {
public:
  BSTSmallArray() throw() {}
  ~BSTSmallArray() throw() {
    if (this->data()) {
      this->extended.allocator.Deallocate();
      size = 0;
    }
  }
  class iterator {
    T *item;

  public:
    iterator(T *p) : item(p) {}
    bool operator!=(const iterator &other) const { return item != other.item; }
    iterator &operator++() {
      ++item;
      return *this;
    }
    T &operator*() const { return *item; }
  };
  iterator begin() { return size == 0 ? 0 : this->data(); }
  iterator end() { return size == 0 ? 0 : this->data() + size; }
};
typedef BSTSmallArray<TESFaction *, 128> FactionArray;
namespace FactionUtil {
void IntegrateFactionArrays(FactionArray &, const FactionRanks &, const FactionRanks &) throw();
void CopyFactionArray(FactionArray &, const FactionRanks &) throw();
} // namespace FactionUtil
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
struct OBJ_REFR {
  NiPoint3A Angle, Location;
  TESBoundObject *pObjectReference;
};
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class TESObjectREFR : public TESForm {
protected:
  char referenceComponents[0xb8 - sizeof(TESForm)];
  TESObjectCELL *pParentCell;
  OBJ_REFR data;
  LOADED_REF_DATA *pLoadedData;
  BGSInventoryList *pInventoryList;
  ExtraDataList *spExtraList;
};
class Actor : public TESObjectREFR {
  TESNPC *GetActorBase() const { return static_cast<TESNPC *>(data.pObjectReference); }
  void IntegrateFactionArrays(FactionArray &out) const {
    TESNPC *base = GetActorBase();
    ExtraFactionChanges *changes = spExtraList->GetFactionChangesExtra();
    if (changes)
      FactionUtil::IntegrateFactionArrays(out, base->FactionsA, changes->FactionChangesA);
    else
      FactionUtil::CopyFactionArray(out, base->FactionsA);
  }

public:
  TESFaction *GetCrimeTrackingFaction() const throw();
  bool IsAngryWithPlayer() throw();
  FIGHT_REACTION CalculateFactionFightReaction(Actor *, bool);
};
class PlayerCharacter : public Actor {
public:
  Actor *GetAssumedIdentity() const;
  int GetRelationshipValue(Actor *) throw();
};
extern Actor *DAT_1459d6fd0;
extern PlayerCharacter *DAT_145aa4388;
class BGSRelationship {
public:
  enum RELATIONSHIP_LEVEL { AllyThreshold = 2, FriendThreshold = 4, EnemyThreshold = 6 };
  static int GetRelationshipLevelValue(const TESNPC *, const TESNPC *) throw();
  static int GetRelationshipValue(RELATIONSHIP_LEVEL) throw();
};

// src: PC_PDB_2019 0x140da3190
FIGHT_REACTION Actor::CalculateFactionFightReaction(Actor *apActor, bool abIgnoreCrimeFaction) {
  if (apActor && apActor == DAT_1459d6fd0) {
    Actor *identity = DAT_145aa4388->GetAssumedIdentity();
    if (identity) {
      if (identity == this)
        return FIGHT_REACTION_ALLY;
      apActor = identity;
    }
  }
  if (apActor) {
    FIGHT_REACTION result = FIGHT_REACTION_NEUTRAL;
    FactionArray myfactionsArray;
    IntegrateFactionArrays(myfactionsArray);
    bool inEnemyFaction = false;
    PlayerCharacter *player = DAT_145aa4388;
    if (apActor == player) {
      TESFaction *crimeFaction = GetCrimeTrackingFaction();
      if (!abIgnoreCrimeFaction &&
          ((crimeFaction && crimeFaction->GetPCAnEnemy()) || IsAngryWithPlayer()))
        return FIGHT_REACTION_ENEMY;
      for (unsigned i = 0; i < myfactionsArray.size; ++i)
        if (myfactionsArray.data()[i]->GetPCAnEnemy() &&
            (!abIgnoreCrimeFaction || myfactionsArray.data()[i] != crimeFaction)) {
          inEnemyFaction = true;
          break;
        }
    }
    if (!inEnemyFaction) {
      player = DAT_145aa4388;
      int relationship =
          apActor == player
              ? player->GetRelationshipValue(this)
              : BGSRelationship::GetRelationshipLevelValue(GetActorBase(), apActor->GetActorBase());
      if (relationship >= BGSRelationship::GetRelationshipValue(BGSRelationship::AllyThreshold))
        return FIGHT_REACTION_ALLY;

      if (relationship > BGSRelationship::GetRelationshipValue(BGSRelationship::FriendThreshold))
        result = FIGHT_REACTION_FRIEND;
      else if (relationship <
               BGSRelationship::GetRelationshipValue(BGSRelationship::EnemyThreshold))
        result = FIGHT_REACTION_ENEMY;
      FactionArray hisfactionsArray;
      apActor->IntegrateFactionArrays(hisfactionsArray);
      bool searching = true;
      for (TESFaction *mine : myfactionsArray) {
        for (TESFaction *his : hisfactionsArray) {
          if (his) {
            FIGHT_REACTION next = result;
            FIGHT_REACTION relation = mine->GetFactionCombatRelation(his);
            switch (result) {
            case FIGHT_REACTION_NEUTRAL:
              next = relation;
              break;
            case FIGHT_REACTION_ENEMY:
              if (relation != FIGHT_REACTION_NEUTRAL)
                next = relation;
              break;
            case FIGHT_REACTION_FRIEND:
              if (relation == FIGHT_REACTION_ALLY)
                next = FIGHT_REACTION_ALLY;
              break;
            }
            result = next;
            searching = result != FIGHT_REACTION_ALLY;
            if (!searching)
              break;
          }
        }
        if (!searching)
          break;
      }
    } else
      result = FIGHT_REACTION_ENEMY;
    return result;
  }
  return FIGHT_REACTION_NEUTRAL;
}
}   // namespace f4m_140da3190
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
