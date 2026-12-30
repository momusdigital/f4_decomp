// Functions of shared/formcomponents/BGSAttachParentArray in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdio.h>
#include <new>

// @f4 0x140046f80  shared/formcomponents/BGSAttachParentArray.cpp:124
class BGSKeyword;
class BGSAttachParentArray {
public:
  void SetParentGroupNumber(BGSKeyword *, unsigned);
};
struct ParentGroup {
  BGSKeyword *parent;
  unsigned group;
  ParentGroup &operator=(const ParentGroup &rhs) {
    if (&rhs != this) {
      parent = rhs.parent;
      group = rhs.group;
    }
    return *this;
  }
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
struct Allocation : BSTArrayHeapAllocator {
  Allocation() { BSTArrayHeapAllocator_ctor(this); }
};
struct Count : BSTArrayBase {
  Count() { BSTArrayBase_ctor(this); }
};
struct ParentGroups : Allocation, Count {
  unsigned find(BGSKeyword *parent) const {
    unsigned index = ~0u;
    for (unsigned i = 0; i < size && index == ~0u; ++i)
      if (parent == static_cast<ParentGroup *>(data)[i].parent)
        index = i;
    return index;
  }
};
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);

struct Entry {
  const BGSAttachParentArray *key;
  ParentGroups *value;
  Entry *next;
};
extern void BSCRC32_GenerateCRC_uint64(unsigned &, unsigned __int64, unsigned);
extern bool BSTScatterTableKernel_SetAt_BGSAttachParentArray(void *, Entry *, unsigned,
                          const BGSAttachParentArray *const &,
                          ParentGroups *const &, void *);
extern void BSTScatterTableBase_Rehash_BGSAttachParentArray_BGSKeyword(void *);
extern unsigned BSTArray_Add_BSTTuple_BGSKeyword(ParentGroups *, BGSKeyword *, unsigned);
extern void BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSTArrayHeapAllocator_Remove(ParentGroups *, unsigned, unsigned);
extern void *BSTArray_scalar_deleting_dtor_BGSKeyword(ParentGroups *, unsigned);
extern void BSTScatterTableKernel_NoOpFunctor_BGSAttachParentArray_BGSKeyword(const BGSAttachParentArray *const &,
                          ParentGroups *const &);
struct ParentTable {
  unsigned allocator, capacity;
  struct Availability {
    unsigned freeCount, freeIndex;
  } availability;
  Entry *sentinel;
  void *context;
  Entry *entries;
  static unsigned Hash(const BGSAttachParentArray *key) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<unsigned __int64>(key), 0);
    return hash;
  }
  bool Get(const BGSAttachParentArray *key, ParentGroups *&value) const {
    unsigned hash = Hash(key);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + (hash & (capacity - 1));
      if (e && e->next) {
        while (e && e->key != key) {
          e = e->next;
          if (!e)
            break;
          if (e == sentinel) {
            e = 0;
            break;
          }
        }
        found = e;
      }
    }
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
  void resetFreeSlots() {
    availability.freeCount = 0;
    availability.freeIndex = 0;
  }
};
extern ParentTable AttachParentGroupArrayMap_at_8;
// src: PC_PDB_2019 0x140046f80
void BGSAttachParentArray::SetParentGroupNumber(BGSKeyword *apParent,
                                                unsigned auiGroupID) {
  if (!apParent)
    return;
  ParentTable &table = AttachParentGroupArrayMap_at_8;
  ParentGroups *pgroupA = 0;
  table.Get(this, pgroupA);
  if (auiGroupID) {
    if (!pgroupA) {
      if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
      void *mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ParentGroups), 0, false);
      pgroupA = mem ? new (mem) ParentGroups : 0;
      ParentGroups *value = pgroupA;
      const BGSAttachParentArray *key = this;
      unsigned crc;
      struct NoOpPreviousValueFunctor {
      } previous;
      BSCRC32_GenerateCRC_uint64(crc, reinterpret_cast<size_t>(key), 0);
      unsigned hash = crc;
      while (!BSTScatterTableKernel_SetAt_BGSAttachParentArray(&table, table.entries, hash, key, value, &previous))
        BSTScatterTableBase_Rehash_BGSAttachParentArray_BGSKeyword(&table);
    }
    unsigned index = pgroupA->find(apParent);
    if (index != ~0u) {
      ParentGroup group = {apParent, auiGroupID};
      static_cast<ParentGroup *>(pgroupA->data)[index] = group;
    } else
      BSTArray_Add_BSTTuple_BGSKeyword(pgroupA, apParent, auiGroupID);
  } else if (pgroupA) {
    unsigned index = pgroupA->find(apParent);
    if (index == ~0u)
      return;
    BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSTArrayHeapAllocator_Remove(pgroupA, index, 1);
    if (!pgroupA->size) {
      unsigned hash = ParentTable::Hash(this);
      if (table.entries) {
        Entry *cursor = table.entries + (hash & (table.capacity - 1));
        if (cursor->next) {
          Entry *previous = 0;
          do {
            if (cursor->key == this) {
              Entry *next = cursor->next;
              if (next == table.sentinel) {
                if (previous)
                  previous->next = table.sentinel;
                cursor->next = 0;
              } else {
                cursor->next = 0;
                memcpy_s(cursor, sizeof(*cursor), next, sizeof(*next));
                next->next = 0;
              }
              ++table.availability.freeCount;
              break;
            }
            previous = cursor;
            cursor = cursor->next;
          } while (cursor != table.sentinel);
        }
      }
      BSTArray_scalar_deleting_dtor_BGSKeyword(pgroupA, 1);
      if (table.capacity == table.availability.freeCount) {
        if (table.entries) {
          Entry *e = table.entries;
          unsigned left = table.capacity;
          while (left--) {
            if (e->next) {
              BSTScatterTableKernel_NoOpFunctor_BGSAttachParentArray_BGSKeyword(e->key, e->value);
              e->next = 0;
            }
            ++e;
          }
          Entry *buffer = table.entries;
          if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer),
                          &MemoryManager_Instance_uiinitFence);
          MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buffer, false);
          table.entries = 0;
          table.capacity = 0;
        } else {
          table.capacity = 0;
        }
        table.resetFreeSlots();
      }
    }
  }
}
