// Functions of shared/tesforms/character/TESRace in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include <string.h>
#include "types/TESRace.h"

// @f4 0x140603bd0  shared/tesforms/character/TESRace.cpp:3286
float TESRace_GetOnCrippleGenericDebrisScale(uint64_t self, uint64_t apBodyPart)
{
    const float value1 = *reinterpret_cast<const float*>(self + 0x220);
    if (!(apBodyPart == 0)) {
        const float value131 = *reinterpret_cast<const float*>(apBodyPart + 0xc8);
        if (!(value131 == _mm_cvtss_f32(_mm_setzero_ps()))) {
            return value131;
        } else {
            return value1;
        }
    } else {
        return value1;
    }
}

// @f4 0x140603cf0  shared/tesforms/character/TESRace.cpp:3391
float TESRace_GetDismemberGenericDebrisScale(uint64_t self, uint64_t apBodyPart)
{
    const float value1 = *reinterpret_cast<const float*>(self + 0x240);
    if (!(apBodyPart == 0)) {
        const float value131 = *reinterpret_cast<const float*>(apBodyPart + 0xb0);
        if (!(value131 == _mm_cvtss_f32(_mm_setzero_ps()))) {
            return value131;
        } else {
            return value1;
        }
    } else {
        return value1;
    }
}

// @f4 0x140603e10  shared/tesforms/character/TESRace.cpp:3493
float TESRace_GetExplosionGenericDebrisScale(uint64_t self, uint64_t apBodyPart)
{
    const float value1 = *reinterpret_cast<const float*>(self + 0x260);
    if (!(apBodyPart == 0)) {
        const float value131 = *reinterpret_cast<const float*>(apBodyPart + 0x98);
        if (!(value131 == _mm_cvtss_f32(_mm_setzero_ps()))) {
            return value131;
        } else {
            return value1;
        }
    } else {
        return value1;
    }
}

// @f4 0x1406112e0  shared/tesforms/character/TESRace.h:949

// src: TESRace record loader and its idle chatter subrecords.

struct IdleChatterTime {
  float minimum, maximum;
};
struct IdleChatterTimeEntry {
  TESRace *key;
  IdleChatterTime value;
  IdleChatterTimeEntry *next;
};
struct OverwriteExisting {};
extern void BSCRC32_GenerateCRC_uint64(unsigned *result, TESRace *key, unsigned seed);
struct IdleChatterTimeMap {
  unsigned state, capacity, freeCount, lastFree;
  IdleChatterTimeEntry *end;
  void *allocator;
  IdleChatterTimeEntry *entries;
  bool BSTScatterTableKernel_SetAt_TESRace_IDLE_CHATTER_VALUE_NoOpPreviousValueFunctor(IdleChatterTimeEntry *, unsigned, TESRace *const &,
                     const IdleChatterTime &, const OverwriteExisting &);
  void BSTScatterTableBase_Rehash_TESRace();

  static unsigned hash(TESRace *key) {
    unsigned result;
    BSCRC32_GenerateCRC_uint64(&result, key, 0);
    return result;
  }
  bool find(TESRace *const &key, IdleChatterTime &result) const {
    size_t index = hash(key);
    IdleChatterTimeEntry *match = 0;
    if (entries) {
      IdleChatterTimeEntry *entry = entries + ((capacity - 1) & index);
      if (entry && entry->next) {
        while (entry && entry->key != key) {
          entry = entry->next;
          if (!entry)
            break;
          if (entry == end)
            return false;
        }
        match = entry;
      }
    }
    if (match) {
      result = match->value;
      return true;
    }
    return false;
  }
  void insert(TESRace *key, const IdleChatterTime &value) {
    unsigned index = hash(key);
    OverwriteExisting overwrite;
    while (!BSTScatterTableKernel_SetAt_TESRace_IDLE_CHATTER_VALUE_NoOpPreviousValueFunctor(entries, index, key, value, overwrite))
      BSTScatterTableBase_Rehash_TESRace();
  }
};
extern IdleChatterTimeMap TESRace_AllIdleChatterMinMaxMap_at_8;

void TESRace::SetChatterMaxValue(float amount) {
  IdleChatterTime value = {0.0f, 0.0f};
  TESRace *target = this;
  bool found = TESRace_AllIdleChatterMinMaxMap_at_8.find(target, value);
  if ((!found || value.minimum == 0.0f) && amount == 0.0f) {
    size_t index = TESRace_AllIdleChatterMinMaxMap_at_8.hash(this);
    if (!TESRace_AllIdleChatterMinMaxMap_at_8.entries)
      return;
    IdleChatterTimeEntry *entry =
        TESRace_AllIdleChatterMinMaxMap_at_8.entries + ((TESRace_AllIdleChatterMinMaxMap_at_8.capacity - 1) & index);
    if (!entry->next)
      return;
    IdleChatterTimeEntry *previous = 0;
    do {
      if (entry->key == this) {
        IdleChatterTimeEntry *next = entry->next;
        if (next == TESRace_AllIdleChatterMinMaxMap_at_8.end) {
          if (previous)
            previous->next = TESRace_AllIdleChatterMinMaxMap_at_8.end;
          entry->next = 0;
        } else {
          entry->next = 0;
          memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
          next->next = 0;
        }
        ++TESRace_AllIdleChatterMinMaxMap_at_8.freeCount;
        return;
      }
      previous = entry;
      entry = entry->next;
    } while (entry != TESRace_AllIdleChatterMinMaxMap_at_8.end);
  } else {
    value.maximum = amount;
    TESRace_AllIdleChatterMinMaxMap_at_8.insert(this, value);
  }
}


// @f4 0x140611520  shared/tesforms/character/TESRace.h:935
namespace ns_TESRace_SetChatterMinValue {
// src: TESRace record loader and its idle chatter subrecords.
struct TESRace;
struct IdleChatterTime {
  float minimum, maximum;
};
struct IdleChatterTimeEntry {
  TESRace *key;
  IdleChatterTime value;
  IdleChatterTimeEntry *next;
};
struct OverwriteExisting {};
extern void BSCRC32_GenerateCRC_uint64(unsigned *result, TESRace *key, unsigned seed);
struct IdleChatterTimeMap {
  unsigned state, capacity, freeCount, lastFree;
  IdleChatterTimeEntry *end;
  void *allocator;
  IdleChatterTimeEntry *entries;
  bool BSTScatterTableKernel_SetAt_TESRace_IDLE_CHATTER_VALUE_NoOpPreviousValueFunctor(IdleChatterTimeEntry *, unsigned, TESRace *const &,
                     const IdleChatterTime &, const OverwriteExisting &);
  void BSTScatterTableBase_Rehash_TESRace();

  static unsigned hash(TESRace *key) {
    unsigned result;
    BSCRC32_GenerateCRC_uint64(&result, key, 0);
    return result;
  }
  bool find(TESRace *const &key, IdleChatterTime &result) const {
    size_t index = hash(key);
    IdleChatterTimeEntry *match = 0;
    if (entries) {
      IdleChatterTimeEntry *entry = entries + ((capacity - 1) & index);
      if (entry && entry->next) {
        while (entry && entry->key != key) {
          entry = entry->next;
          if (!entry)
            break;
          if (entry == end)
            return false;
        }
        match = entry;
      }
    }
    if (match) {
      result = match->value;
      return true;
    }
    return false;
  }
  void insert(TESRace *key, const IdleChatterTime &value) {
    unsigned index = hash(key);
    OverwriteExisting overwrite;
    while (!BSTScatterTableKernel_SetAt_TESRace_IDLE_CHATTER_VALUE_NoOpPreviousValueFunctor(entries, index, key, value, overwrite))
      BSTScatterTableBase_Rehash_TESRace();
  }
};
extern IdleChatterTimeMap TESRace_AllIdleChatterMinMaxMap_at_8;

void TESRace_SetChatterMinValue(TESRace *key, float afMin) {
  IdleChatterTime chatterdata = {0.0f, 0.0f};
  TESRace *target = key;
  bool found = TESRace_AllIdleChatterMinMaxMap_at_8.find(target, chatterdata);
  if ((!found || chatterdata.maximum == 0.0f) && afMin == 0.0f) {
    size_t index = TESRace_AllIdleChatterMinMaxMap_at_8.hash(key);
    if (!TESRace_AllIdleChatterMinMaxMap_at_8.entries)
      return;
    IdleChatterTimeEntry *entry =
        TESRace_AllIdleChatterMinMaxMap_at_8.entries + ((TESRace_AllIdleChatterMinMaxMap_at_8.capacity - 1) & index);
    if (!entry->next)
      return;
    IdleChatterTimeEntry *previous = 0;
    do {
      if (entry->key == key) {
        IdleChatterTimeEntry *next = entry->next;
        if (next == TESRace_AllIdleChatterMinMaxMap_at_8.end) {
          if (previous)
            previous->next = TESRace_AllIdleChatterMinMaxMap_at_8.end;
          entry->next = 0;
        } else {
          entry->next = 0;
          memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
          next->next = 0;
        }
        ++TESRace_AllIdleChatterMinMaxMap_at_8.freeCount;
        return;
      }
      previous = entry;
      entry = entry->next;
    } while (entry != TESRace_AllIdleChatterMinMaxMap_at_8.end);
  } else {
    chatterdata.minimum = afMin;
    TESRace_AllIdleChatterMinMaxMap_at_8.insert(key, chatterdata);
  }
}
}   // namespace ns_TESRace_SetChatterMinValue
