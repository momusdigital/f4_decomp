#include "ActorValueOwner.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "shared/PipboyDataGroup.h"

class BSFixedStringCS {
public:
  BSFixedStringCS();
  BSFixedStringCS(const char *);
  BSFixedStringCS(const BSFixedStringCS &);
  ~BSFixedStringCS();
  BSFixedStringCS &operator=(BSFixedStringCS &&);
  BSStringPool::Entry *pData;
};
bool operator==(const BSFixedStringCS &, const char *);
bool operator!=(const BSFixedStringCS &, const char *);

class ActorValueInfo {
public:
  const char *GetActorValueName() const;
};
class TESObjectREFR : public TESForm {
public:
  char referenceState[0x38];
  ActorValueOwner actorValues;
};
class ActorValue {
public:
  char actorValues[0x3a0];
  ActorValueInfo *workshopPlayerOwned;
};
extern ActorValue &BSTSingletonImplicit_ActorValue_QInstance();

class PipboyValue {
public:
  virtual ~PipboyValue();
  virtual void CleanDirtyToGame();
  virtual void Serialize(void *);
  virtual void SerializeChanges(void *, bool);
  virtual unsigned char GetType();
  virtual void ValueChanged();
  unsigned id;
  bool dirtyGame, dirtyCompanion;
  PipboyValue *parent;
};
template <class T> class PipboyPrimitiveValue : public PipboyValue {
public:
  T value;
  T GetValue() const { return value; }
  void SetValue(T next) {
    if (value != next) {
      value = next;
      ValueChanged();
    }
  }
};
class PipboyObject : public PipboyValue {};
class PipboyArray : public PipboyValue {
public:
  BSTArrayHeapAllocator elements;
  unsigned GetSize() const;
  PipboyObject *GetObject(unsigned i) const {
    return static_cast<PipboyObject **>(elements.data)[i];
  }
};
extern PipboyPrimitiveValue<bool> *PipboyObject_GetMember_PipboyPrimitiveValue_bool_PipboyInventoryData(PipboyObject *,
                                                 const BSFixedString &);
extern PipboyArray *PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(PipboyObject *, const BSFixedString &);
extern PipboyPrimitiveValue<BSFixedStringCS> *
PipboyObject_GetMember_PipboyPrimitiveValue_BSFixedStringCS(PipboyObject *, const BSFixedString &);
extern PipboyPrimitiveValue<unsigned> *PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu(PipboyObject *,
                                                     const BSFixedString &);
extern const BSFixedString PipboyWorkshopData_OwnedKeySC, PipboyWorkshopData_WorkshopDataListKeySC, PipboyWorkshopData_TextKeySC,
    PipboyWorkshopData_ValueKeySC;

namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned, unsigned);
void GenerateCRC(unsigned &, uint64_t, unsigned);
} // namespace BSCRC32
inline void HashKey(unsigned &hash, unsigned key) {
  BSCRC32::GenerateCRC(hash, key, 0);
}
inline void HashKey(unsigned &hash, const BSFixedStringCS &key) {
  BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pData), 0);
}
inline bool SameKey(unsigned lhs, unsigned rhs) { return lhs == rhs; }
inline bool SameKey(const BSFixedStringCS &lhs, const BSFixedStringCS &rhs) {
  return lhs.pData == rhs.pData;
}

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
  struct Entry {
    K key;
    V value;
    Entry *next;
  };
  uint64_t allocatorState;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline Entry *Find(const K &key) const {
    unsigned hash;
    HashKey(hash, key);
    Entry *found = 0;
    if (entries) {
      Entry *entry = &entries[hash & (capacity - 1)];
      if (entry && entry->next) {
        do {
          if (SameKey(entry->key, key)) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found;
  }
  __forceinline bool Get(const K &key, V &out) const {
    Entry *entry = Find(key);
    bool found = entry != 0;
    if (found)
      out = entry->value;
    return found;
  }
};
namespace ActorValueEvents {
struct ActorValueChangedEvent {
  const ActorValueInfo &rActorValue;
  TESObjectREFR *pOwnerOfValue;
};
} // namespace ActorValueEvents
namespace Workshop {
struct WorkshopModeEvent;
}
enum BSEventNotifyControl { kContinue, kStop };
template <class E> class BSTEventSource;
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const E &, BSTEventSource<E> *) = 0;
};
typedef ActorValueEvents::ActorValueChangedEvent ChangedEvent;
class PipboyWorkshopData : public PipboyDataGroup,
                           public BSTEventSink<ChangedEvent>,
                           public BSTEventSink<Workshop::WorkshopModeEvent> {
  typedef unsigned (*GetValueFunction)(const TESObjectREFR &);
  typedef int (*RatingFunction)(const TESObjectREFR &);
  __forceinline bool GetWorkshopEntry(unsigned id, PipboyObject *&entry) const {
    auto slot = WorkshopMap.Find(id);
    if (slot)
      entry = slot->value;
    return slot != 0;
  }
  virtual BSEventNotifyControl ProcessEvent(const ChangedEvent &,
                                            BSTEventSource<ChangedEvent> *);
  void UpdateWorkshopRatings(PipboyObject &, TESObjectREFR &);
  PipboyArray &rWorkshopArray;
  BSTHashMap<unsigned, PipboyObject *, BSTDefaultScatterTable> WorkshopMap;
  BSTHashMap<BSFixedStringCS, RatingFunction, BSTDefaultScatterTable>
      RatingUpdateFunctions;
  BSTHashMap<BSFixedStringCS, GetValueFunction, BSTDefaultScatterTable>
      GetValueFunctions;
};

// src: PC_PDB_2019 0x140c48950
BSEventNotifyControl
PipboyWorkshopData::ProcessEvent(const ChangedEvent &arEvent,
                                 BSTEventSource<ChangedEvent> *) {
  TESObjectREFR *workshop = arEvent.pOwnerOfValue;
  if (workshop) {
    unsigned id = workshop->iFormID;
    PipboyObject *entry;
    if (GetWorkshopEntry(id, entry) && entry) {
      const ActorValueInfo *info = &arEvent.rActorValue;
      const char *name = info->GetActorValueName();
      GetValueFunction getValue = 0;
      unsigned value;
      if (GetValueFunctions.Get(BSFixedStringCS(name), getValue))
        value = getValue(*workshop);
      else
        value = static_cast<int>(workshop->actorValues.GetActorValue(*info));
      if (info == BSTSingletonImplicit_ActorValue_QInstance().workshopPlayerOwned) {
        PipboyObject_GetMember_PipboyPrimitiveValue_bool_PipboyInventoryData(entry, PipboyWorkshopData_OwnedKeySC)->SetValue(value != 0);
      } else {
        PipboyArray *items = PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(entry, PipboyWorkshopData_WorkshopDataListKeySC);
        unsigned count = items->GetSize();
        BSFixedStringCS workshopItemName;
        PipboyObject *item = 0;
        for (unsigned i = 0; i < count && workshopItemName != name; ++i) {
          item = items->GetObject(i);
          workshopItemName = PipboyObject_GetMember_PipboyPrimitiveValue_BSFixedStringCS(item, PipboyWorkshopData_TextKeySC)->GetValue();
        }
        if (workshopItemName == name && item) {
          PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu(item, PipboyWorkshopData_ValueKeySC)->SetValue(value);
          UpdateWorkshopRatings(*entry, *workshop);
        }
      }
    }
  }
  return kContinue;
}
