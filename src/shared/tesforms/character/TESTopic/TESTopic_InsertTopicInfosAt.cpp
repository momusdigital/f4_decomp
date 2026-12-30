class MemoryManager {
public:
  void *Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
  void Deallocate(void *apMem, bool abAlignmentRequired);

protected:
  static void UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
  friend MemoryManager &GetMemoryManager();
};
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager &GetMemoryManager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return *(MemoryManager *)MemoryManager_Instance_cbuffer;
}
inline void *operator new[](unsigned __int64 aSize) {
  return GetMemoryManager().Allocate(aSize, 0, false);
}
inline void operator delete[](void *apMem) { GetMemoryManager().Deallocate(apMem, false); }

class ScrapHeap;
class TESTopicInfo;
template <class T> class BSScrapArray {
public:
  ScrapHeap *pHeap;
  T *pData;
  unsigned __int64 uiCapacity;
  unsigned int uiSize;
  T &operator[](unsigned int i) { return pData[i]; }
  unsigned int GetSize() const { return uiSize; }
};

class TESTopic {
  char form[0x50];

public:
  TESTopicInfo **pTopicInfosA;
  void *pInfoTree;
  unsigned int uiNumTopicInfos;
  unsigned int uiTopicInfoAllocSize;

private:
  void InsertTopicInfosAt(unsigned int auiIndex, BSScrapArray<TESTopicInfo *> &arInsertA);
};

// src: PC_PDB_2019 0x14061c240
void TESTopic::InsertTopicInfosAt(unsigned int auiIndex, BSScrapArray<TESTopicInfo *> &arInsertA) {
  if (arInsertA.GetSize()) {
    if (uiNumTopicInfos + arInsertA.GetSize() > uiTopicInfoAllocSize) {
      unsigned int uiNewCount = uiNumTopicInfos + arInsertA.GetSize();
      unsigned int uiDouble = uiTopicInfoAllocSize * 2;
      uiTopicInfoAllocSize = uiDouble > uiNewCount ? uiDouble : uiNewCount;
      TESTopicInfo **pNewA = new TESTopicInfo *[uiTopicInfoAllocSize];
      unsigned int i;
      for (i = 0; i < auiIndex; ++i)
        pNewA[i] = pTopicInfosA[i];
      for (i = 0; i < arInsertA.GetSize(); ++i)
        pNewA[auiIndex + i] = arInsertA[i];
      for (i = auiIndex; i < uiNumTopicInfos; ++i)
        pNewA[arInsertA.GetSize() + i] = pTopicInfosA[i];
      delete[] pTopicInfosA;
      pTopicInfosA = pNewA;
    } else {
      unsigned int uiDest = uiNumTopicInfos + arInsertA.GetSize() - 1;
      for (unsigned int i = uiNumTopicInfos; i > auiIndex; --i)
        pTopicInfosA[uiDest--] = pTopicInfosA[i - 1];
      for (unsigned int i = 0; i < arInsertA.GetSize(); ++i)
        pTopicInfosA[auiIndex + i] = arInsertA[i];
    }
    uiNumTopicInfos += arInsertA.GetSize();
  }
}
