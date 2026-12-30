#include "BSTArray.h"
#include <stdio.h>
#include <string>

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
extern void std_basic_string_char_std_char_traits_char_std_allocator_char_Copy(std::string *, size_t, size_t);
extern const char str_x_2[];
extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

inline void operator delete(void *block) throw() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

namespace std {
template <> inline void string::_Copy(size_t capacity, size_t oldLength) {
  std_basic_string_char_std_char_traits_char_std_allocator_char_Copy(this, capacity, oldLength);
}
}

struct KeyFunctor {
  const void *const *vtable;
  BSTArrayHeapAllocator *allocator;
};

struct KeyArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase base;
};

enum INPUT_DEVICE { kKeyboard };

class ControlMap {
public:
  void ParseInputKey(const char *apKeys, KeyArray &arKeys, INPUT_DEVICE aeDevice) const;
};

// src: PC_PDB_2019 0x141b28f50
void ControlMap::ParseInputKey(const char *apKeys, KeyArray &arInputKeyArray, INPUT_DEVICE aeDevice) const {
  std::string parseString(apKeys);
  std::string inputKeyEntry;
  while (!parseString.empty()) {
    size_t pos = parseString.find(',');
    int value = 0xff;
    inputKeyEntry = parseString.substr(0, pos);
    if (pos != std::string::npos)
      parseString = parseString.substr(pos + 1);
    else
      parseString.clear();
    sscanf_s(inputKeyEntry.c_str(), str_x_2, &value);
    KeyFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &arInputKeyArray.allocator;
    unsigned index = arInputKeyArray.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
                                                   arInputKeyArray.allocator.capacity, 4);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
      int *slot = static_cast<int *>(arInputKeyArray.allocator.data) + index;
      if (slot)
        *slot = value;
    }
  }
}
