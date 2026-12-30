#include <string.h>
#include "MemoryManager.h"

extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence);
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;

inline void *operator new[](size_t aSize) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState((char *)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return MemoryManager_Instance_cbuffer.Allocate(aSize, 0, false);
}
inline void operator delete[](void *apMem) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState((char *)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  MemoryManager_Instance_cbuffer.Deallocate(apMem, false);
}

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(etMemContextS) { etMemContextS = category; }
  ~MemoryContext() { etMemContextS = previous; }
};

class TESIdleForm;

class BGSIdleCollection {
  void *vtable;
  unsigned char cIdleFlags, cIdleCount;
  TESIdleForm **pIdleArray;
  float fTimerCheckForIdle;

public:
  void InsertIdleAtIndex(TESIdleForm *apIdle, unsigned aiIndex);
};

// src: PC_PDB_2019 0x140140550
void BGSIdleCollection::InsertIdleAtIndex(TESIdleForm *apIdle, unsigned aiIndex) {
  MemoryContext context(0x62);
  if (apIdle) {
    if (!cIdleCount) {
      cIdleCount = 1;
      pIdleArray = new TESIdleForm *[1];
      pIdleArray[0] = apIdle;
    } else {
      ++cIdleCount;
      if (aiIndex > static_cast<unsigned>(cIdleCount - 1))
        aiIndex = cIdleCount - 1;
      TESIdleForm **newArray = new TESIdleForm *[cIdleCount];
      if (aiIndex)
        memcpy(newArray, pIdleArray, aiIndex * sizeof(TESIdleForm *));
      newArray[aiIndex] = apIdle;
      unsigned remaining = cIdleCount - aiIndex - 1;
      if (remaining)
        memcpy(&newArray[aiIndex + 1], &pIdleArray[aiIndex], remaining * sizeof(TESIdleForm *));
      delete[] pIdleArray;
      pIdleArray = newArray;
    }
  }
}
