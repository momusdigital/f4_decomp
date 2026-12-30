// Functions of game/interface/PipboyInventoryData in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "ENUM_FORM_ID.h"
#include "shared/PipboyValue.h"

// @f4 0x140c0f980  game/interface/PipboyInventoryData.cpp:757
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern void BSFixedString_ctor_char(BSFixedString *, const char *);
extern void BSFixedString_dtor(BSFixedString *);
class LocalFixedString : public BSFixedString {
public:
  explicit LocalFixedString(const char *text) { BSFixedString_ctor_char(this, text); }
  ~LocalFixedString() { BSFixedString_dtor(this); }
};
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};
namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned int auiData,
                 unsigned int aInitialValue);
void GenerateCRC(unsigned int &aiCRC, unsigned __int64 auiData,
                 unsigned int aInitialValue);
} // namespace BSCRC32

__forceinline void HashKey(unsigned &hash, int key) {
  BSCRC32::GenerateCRC(hash, (unsigned)key, 0);
}
__forceinline void HashKey(unsigned &hash, const BSFixedString &key) {
  BSCRC32::GenerateCRC(hash, (unsigned __int64)key.pData, 0);
}
__forceinline bool KeyEquals(int a, int b) { return a == b; }
__forceinline bool KeyEquals(const BSFixedString &a, const BSFixedString &b) {
  return a.pData == b.pData;
}

template <class Key, class Value> struct ScatterTable {
  struct Entry {
    Key key;
    Value value;
    Entry *next;
  };
  void *tableState;
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline Entry *Find(const Key &key) const {
    unsigned hash;
    HashKey(hash, key);
    Entry *match = 0;
    if (entries) {
      Entry *e = entries + ((capacity - 1) & hash);
      if (e && e->next) {
        do {
          if (KeyEquals(e->key, key)) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  __forceinline bool GetAt(const Key &key, Value &output) const {
    Entry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      output = e->value;
    return hit;
  }
};

struct PipboyUInt : PipboyValue {
  unsigned value;
};
struct PipboyArray : PipboyValue {
  PipboyValue **data;
};
class PipboyObject : public PipboyValue {
public:
  ScatterTable<BSFixedString, PipboyValue *> MemberMap;
  template <class T> __forceinline T *Get(const BSFixedString &key) const {
    PipboyValue *value = 0;
    MemberMap.GetAt(key, value);
    return static_cast<T *>(value);
  }
};
extern BSFixedString PipboyInventoryData_FormIDKeySC;
extern int BSsprintf_char_uint64(char *, size_t, const char *, ...);
extern unsigned PipboyArray_GetSize(const PipboyArray *);
class PipboyInventoryData {
public:
  struct StackEntry {
    PipboyObject *object;
  };
  struct StackList {
    struct Node {
      Node *next;
      Node *prev;
      StackEntry *value;
    };
    struct iterator {
      Node *node;
      bool operator!=(const iterator &arRhs) const {
        return node != arRhs.node;
      }
      void operator++() { node = node->next; }
      StackEntry *operator*() const { return node->value; }
    };
    Node *head;
    iterator begin() const {
      iterator it = {head ? head->next : 0};
      return it;
    }
    iterator end() const {
      iterator it = {head};
      return it;
    }
  };
  struct ItemEntry {
    StackList Stacks;
  };

private:
  void GetComparisonItems(ENUM_FORM_ID, BSScrapArray<StackEntry *> &);
  void PopulateComparisonInfo(ENUM_FORM_ID, PipboyObject *,
                              BSScrapArray<StackEntry *> &);
  void PopulateComparisonInfoForSection(ENUM_FORM_ID aItemTypeID);
  char dataGroupAndSinks[0xe8];
  PipboyObject &rInventoryObject;
  ScatterTable<int, ItemEntry *> ItemEntries;
};

// src: PC_PDB_2019 0x140c0f980
void PipboyInventoryData::PopulateComparisonInfoForSection(
    ENUM_FORM_ID aItemTypeID) {
  BSScrapArray<StackEntry *> comparisonItems;
  GetComparisonItems(aItemTypeID, comparisonItems);
  char arrayKeyChar[10];
  BSsprintf_char_uint64(arrayKeyChar, sizeof(arrayKeyChar), "%d", aItemTypeID);
  LocalFixedString arrayKey(arrayKeyChar);
  PipboyArray *items = rInventoryObject.Get<PipboyArray>(arrayKey);
  if (items) {
    for (unsigned i = 0; i < PipboyArray_GetSize(items); ++i) {
      PipboyObject *object = static_cast<PipboyObject *>(items->data[i]);
      int id = object->Get<PipboyUInt>(PipboyInventoryData_FormIDKeySC)->value;
      if (ItemEntries.Find(id)) {
        ItemEntry *pitemEntry;
        ItemEntries.GetAt(id, pitemEntry);
        for (StackList::iterator iter = pitemEntry->Stacks.begin();
             iter != pitemEntry->Stacks.end(); ++iter)
          PopulateComparisonInfo(aItemTypeID, (*iter)->object, comparisonItems);
      }
    }
  }
}
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
